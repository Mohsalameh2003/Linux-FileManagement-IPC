#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <errno.h>
#include <dirent.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include "Constants.h"
#include "config.h"
#include <sys/wait.h>
#include <signal.h>



#define inspectors_number 3
#define file_time 2
int shmid;

int *shared_data_i1;

void check_file_time(const char *UnProcessed_directory, const char *Home_directory, int semid, int semid2);
void move_to_unprocessed(const char *source_directory, const char *dest_directory, int semid);
int time_Inspectors;


struct message {
    long mtype; 
    char mtext[200]; 
};
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};


void sem_wait(int semid) {
    struct sembuf op = {0, -1, 0};
    if (semop(semid, &op, 1) == -1) {
        perror("sem_wait failed");
        exit(1);
    }
}

void sem_signal(int semid) {
    struct sembuf op = {0, 1, 0}; 
    if (semop(semid, &op, 1) == -1) {
        perror("sem_signal failed");
        exit(1);
    }
}
void* attach_shared_memory(int shm_id) {
    void *shm_ptr = shmat(shm_id, NULL, 0); // Attach shared memory to process address space
    if (shm_ptr == (void *)-1) {
        perror("shmat failed"); // Error if attaching shared memory fails
        exit(1);
    }
    return shm_ptr; // Return pointer to shared memory
}

// Remove semaphore
void remove_semaphore(int sem_id) {
    if (semctl(sem_id, 0, IPC_RMID) < 0) { // Mark semaphore for deletion
        perror("semctl failed"); // Error if removing semaphore fails
        exit(1);
    }
}


int main(int argc, char *argv[]) {
    key_t SHM_KEY_I1  = ftok(".", 4);             // Shared Memory key

    key_t SEM_KEY_INSPECTOR1 =ftok(".", 13);// Semaphore for Inspector1
    key_t SEM_KEY_GENERATOR  = ftok(".", 10); // Semaphore for file generators


    pid_t pid;
    int num_Inspectors = (argc > 1) ? atoi(argv[1]) : inspectors_number;
     time_Inspectors = (argc > 2) ? atoi(argv[2]) : file_time;

    int semid = semget(SEM_KEY_INSPECTOR1, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget failed");
        exit(1);
    }
    union semun sem_union;
    sem_union.val = 1; 
    if (semctl(semid, 0, SETVAL, sem_union) == -1) {
        perror("semctl failed");
        exit(1);
    }
     int semid2 = semget(SEM_KEY_GENERATOR, 1, IPC_CREAT | 0666);
    if (semid2 == -1) {
        perror("semget failed");
        exit(1);
    }
    union semun sem_union2;
    sem_union2.val = 1; 
    if (semctl(semid2, 0, SETVAL, sem_union2) == -1) {
        perror("semctl failed");
        exit(1);
    }

    const char *UnProcessed_directory = "./home/UnProcessed";
    const char *Home_directory = "./home";
    struct stat st;
    
    if ((shmid = shmget(SHM_KEY_I1, sizeof(int), 0666 | IPC_CREAT)) == -1) {
        perror("shmget failedI1S");
        exit(EXIT_FAILURE);
    }

    shared_data_i1 = (int *)attach_shared_memory(shmid);


  if (stat(Home_directory, &st) == -1) {
        if (mkdir(Home_directory, 0777) == 0) {
            printf("Directory '%s' created successfully.\n", Home_directory);
        } else {
            perror("Error creating directory Home");
        }
    }

    if (stat(UnProcessed_directory, &st) == -1) {

        if (mkdir(UnProcessed_directory, 0777) == 0) {
            printf("Directory '%s' created successfully.\n", UnProcessed_directory);
        } else {
            perror("Error creating directory Unprocessed");
        }
    }

  

    for (int i = 0; i < num_Inspectors; i++) {
        pid = fork();
        if (pid == -1) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            printf("Child process started (PID: %d)\n", getpid());
            fflush(stdout);

            while (1) {
                check_file_time(UnProcessed_directory, Home_directory, semid, semid2);
                sleep(5);
            }

            exit(EXIT_SUCCESS);
        }
    }

    while (wait(NULL) > 0);
    exit(0);

    return 0;
}


void check_file_time(const char *UnProcessed_directory, const char *Home_directory, int semid, int semid2) {
    printf("Checking directory: %s\n", Home_directory);
    fflush(stdout);
    struct stat file_info;
    key_t SHM_KEY_G  = ftok(".", 1);             // Shared Memory key
    int shm_id_g = shmget(SHM_KEY_G, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_g < 0) {
        perror("shmget failedI1C"); // Error if shared memory creation fails
        exit(1);
    }
    int *shared_data_g = (int *)attach_shared_memory(shm_id_g);
    key_t key = ftok(".", 'q'); 
    int msgid = msgget(key, 0666 | IPC_CREAT); 
    struct message msg;
    sem_wait(semid);
    sem_wait(semid2);
    int iterations = *shared_data_g - *shared_data_i1;
    sem_signal(semid);
    sem_signal(semid2);
    for (int  i = 0; i < iterations; i++)
    
    { 
        sleep(1);
        time_t current_time = time(NULL);
        ssize_t number_of_msgs = msgrcv(msgid, &msg, sizeof(msg.mtext), 1, IPC_NOWAIT);
        if (number_of_msgs == -1) {
             if (errno == ENOMSG) {
                printf("No more messages in the queue. Exiting...\n");
                break;
            } else {
                perror("msgrcv failed insp1");
                exit(EXIT_FAILURE);
            }
        }

        printf("Message read: %s \n", msg.mtext);
       
    
        if (stat(msg.mtext, &file_info) != 0) {
            perror("Error getting file info");
            continue;
        }
        double file_age = difftime(current_time, file_info.st_mtime);
        printf("File age: %.2lf seconds\n", file_age);
        fflush(stdout);

        if (file_age >= time_Inspectors) {
            printf("File '%s' is older than threshold time.\n", msg.mtext);
            move_to_unprocessed(msg.mtext, UnProcessed_directory, semid);
        }
        else {
        msg.mtype = 1;
        if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd failed");
        exit(EXIT_FAILURE);
        }
    }
} }

void move_to_unprocessed(const char *file_path, const char *UnProcessed_directory, int semid) {
    key_t SHM_KEY_T  = ftok(".", 7);             // Shared Memory key
    int shm_id_t = shmget(SHM_KEY_T, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_t < 0) {
        perror("shmget failed:i1T"); // Error if shared memory creation fails
        exit(1);
    }
    int *shared_data_t = (int *)attach_shared_memory(shm_id_t);
    char destination_path[256];
    snprintf(destination_path, sizeof(destination_path), "%s/%s", UnProcessed_directory, strrchr(file_path, '/') + 1);
    if (rename(file_path, destination_path) == 0) {
        printf("File '%s' moved to '%s '\n", file_path, destination_path);
        sem_wait(semid);
        (*shared_data_i1)++;
        sem_signal(semid);

        if( *shared_data_i1 >= DEFAULT_UNPROCESSED|| *shared_data_t == 1){
        *shared_data_t=1;  
        
        printf("Total UnProcessed FIles Has Exceeded The Limit.. Terminating");

        remove_semaphore(semid);
        pid_t pid =getpid();
        kill(pid, SIGTERM); 

            }
    } else {
        perror("Error moving file");
    }
}
