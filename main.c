#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For fork
#include <sys/wait.h> // For wait
#include <sys/shm.h> // For Shared Memory
#include <sys/stat.h> // For mkdir
#include <sys/sem.h> // For Semaphore
#include <sys/ipc.h> // For Message Queue
#include <sys/msg.h> // For Message Queue
#include <time.h>
#include "Constants.h"
#include <errno.h>
#include <string.h>
#include "config.h"
#include <signal.h>
#include <float.h> // For INFINITY and DBL_MAX
int *shared_data_t;
int *shared_data_g;     
int *shared_data_c; 
int *shared_data_m;
int *shared_data_i1 ;
int *shared_data_i2 ;
int *shared_data_i3;
int shm_id_t;
int shm_id_g;
int shm_id_c;
int shm_id_m;
int shm_id_i1;
int shm_id_i2;
int shm_id_i3;
int sem_id_calculator;
int sem_id_generator;
int sem_id_mover;
int shm_id_calculated_data;
int msg_id;
typedef struct {
    char Filename [256];
    int row_count;                  // Number of rows
    double column_averages[DEFAULT_COLUMNS]; // Average value for each column
} CalculatedData;

typedef struct {
    CalculatedData *Files[DEFAULT]; 
    double maximum_averages;
    double minimum_averages;
    char Filename_maximum [50];
    char Filename_minimum [50];
    int maximum_column;
    int minimum_column;
} Calculations;


Calculations *calculations_data;

CalculatedData *calculated_data; // Pointer to shared memory

void handle_time();

int main(int argc, char *argv[]) {
    key_t SHM_KEY_G  = ftok(".", 1);             // Shared Memory key
    key_t SHM_KEY_C  = ftok(".", 2);             // Shared Memory key
    key_t SHM_KEY_M  = ftok(".", 3);             // Shared Memory key
    key_t SHM_KEY_I1  = ftok(".", 4);             // Shared Memory key
    key_t SHM_KEY_I2  = ftok(".", 5);             // Shared Memory key
    key_t SHM_KEY_I3  = ftok(".", 6);             // Shared Memory key
    key_t SHM_KEY_T  = ftok(".", 7);             // Shared Memory key
    key_t SHM_KEY_CALCULATED_DATA = ftok(".", 8);


    key_t SEM_KEY_GENERATOR  = ftok(".", 10); // Semaphore for file generators
    key_t SEM_KEY_CALCULATOR = ftok(".", 11); // Semaphore for file calculators
    key_t SEM_KEY_MOVER = ftok(".", 12); // Semaphore for file movers
    
    alarm(DEFAULT_TIME);
    signal(SIGALRM, handle_time);
    // Variables to store user-defined values or defaults
    int num_generators = (argc > 1) ? atoi(argv[1]) : DEFAULT_GENERATORS;
    int num_calculators = (argc > 2) ? atoi(argv[2]) : DEFAULT_CALCULATORS;
    int num_movers = (argc > 3) ? atoi(argv[3]) : DEFAULT_MOVERS;

    // Rows, columns, and missing percentage
    int min_rows = (argc > 4) ? atoi(argv[4]) : DEFAULT_ROWS / 2;
    int max_rows = (argc > 5) ? atoi(argv[5]) : DEFAULT_ROWS;
    int min_columns = (argc > 6) ? atoi(argv[6]) : DEFAULT_COLUMNS / 2;
    int max_columns = (argc > 7) ? atoi(argv[7]) : DEFAULT_COLUMNS;
    double missing_percentage = (argc > 8) ? atof(argv[8]) : DEFAULT_MISSING_PERCENTAGE;

    int min_delay = (argc > 9) ? atoi(argv[9]) : DEFAULT_MIN_DELAY; // Default minimum delay
    int max_delay = (argc > 10) ? atoi(argv[10]) : DEFAULT_MAX_DELAY; // Default maximum delay

    double min_value = (argc > 11) ? atof(argv[11]) : DEFAULT_MIN_VALUE; // Default minimum value
    double max_value = (argc > 12) ? atof(argv[12]) : DEFAULT_MAX_VALUE; // Default maximum value

    // Number of inspectors
    int num_inspectors_type1 = (argc > 13) ? atoi(argv[13]) : DEFAULT_INSPECTORS_TYPE1;
    int num_inspectors_type2 = (argc > 14) ? atoi(argv[14]) : DEFAULT_INSPECTORS_TYPE2;
    int num_inspectors_type3 = (argc > 15) ? atoi(argv[15]) : DEFAULT_INSPECTORS_TYPE3;
    int time_inspectors_type1 = (argc > 16) ? atoi(argv[16]) : 5;
    int time_inspectors_type2 = (argc > 17) ? atoi(argv[17]) : 5;
    int time_inspectors_type3 = (argc > 18) ? atoi(argv[18]) : 5;


    const char *home_dir = HOME_DIR;

    // Create home directory
    mkdir(home_dir, 0777);

    // Create shared memory
     shm_id_t = shmget(SHM_KEY_T, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_t < 0) {
        perror("shmget failedMT"); // Error if shared memory creation fails
        exit(1);
    }
     shm_id_g = shmget(SHM_KEY_G, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_g < 0) {
        perror("shmget failedMG"); // Error if shared memory creation fails
        exit(1);
    }
     shm_id_c = shmget(SHM_KEY_C, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_c < 0) {
        perror("shmget failedMC"); // Error if shared memory creation fails
        exit(1);
    }
     shm_id_m = shmget(SHM_KEY_M, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_m < 0) {
        perror("shmget failedMM"); // Error if shared memory creation fails
        exit(1);
    }
     shm_id_i1 = shmget(SHM_KEY_I1, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i1 < 0) {
        perror("shmget failedMI1"); // Error if shared memory creation fails
        exit(1);
    }
     shm_id_i2 = shmget(SHM_KEY_I2, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i2 < 0) {
        perror("shmget failedMI2"); // Error if shared memory creation fails
        exit(1);
    }
    shm_id_i3 = shmget(SHM_KEY_I3, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i3 < 0) {
        perror("shmget failedMI3"); // Error if shared memory creation fails
        exit(1);
    }

    shm_id_calculated_data = shmget(SHM_KEY_CALCULATED_DATA, sizeof(Calculations), IPC_CREAT | 0666);
    if (shm_id_calculated_data < 0) {
        perror("shmget failed for calculated data");
        exit(1);
    }

    calculations_data = (Calculations *)shmat(shm_id_calculated_data, NULL, 0);
    if (calculations_data == (void *)-1) {
        perror("shmat failed for calculated data");
        exit(1);
    }
    calculations_data->maximum_averages=0;
    calculations_data->minimum_averages=999;

    shared_data_t = (int *)attach_shared_memory(shm_id_t);
    *shared_data_t=0;
    shared_data_g = (int *)attach_shared_memory(shm_id_g);
    *shared_data_g=0;
    shared_data_c = (int *)attach_shared_memory(shm_id_c);
    *shared_data_c=0;
    shared_data_m = (int *)attach_shared_memory(shm_id_m);
    *shared_data_m=0;
    shared_data_i1 = (int *)attach_shared_memory(shm_id_i1);
    *shared_data_i1=0;
    shared_data_i2 = (int *)attach_shared_memory(shm_id_i2);
    *shared_data_i2=0;
    shared_data_i3 = (int *)attach_shared_memory(shm_id_i3);
    *shared_data_i3=0;

    // Create semaphore and initialize
     sem_id_generator = create_semaphore(SEM_KEY_GENERATOR);
    init_semaphore(sem_id_generator, 1);

    // Create message queue
    msg_id = create_message_queue();
    
    // File Generator Processes
    for (int i = 0; i < num_generators; i++) {
        if (fork() == 0) {

            srand(time(NULL) + i);
            while (1) {
                fflush(stdout);
                char filename[50];
                int rows = rand() % (max_rows - min_rows + 1) + min_rows;
                int cols = rand() % (max_columns - min_columns + 1) + min_columns;
                semaphore_lock(sem_id_generator);
                snprintf(filename, sizeof(filename), "%s/%d.csv", home_dir, *shared_data_g);
                (*shared_data_g)++;
                semaphore_unlock(sem_id_generator);
                generate_csv(filename, rows, cols, missing_percentage, min_value, max_value);
                Message msg;

                msg.msg_type = 1; // Generator -> Calculator
                snprintf(msg.filename, sizeof(msg.filename), "%s", filename);
                msgsnd(msg_id, &msg, sizeof(msg), 0);
                sleep(rand() % (max_delay - min_delay + 1) + min_delay); // Random delay
                if (*shared_data_t==1)
                {
                    exit(0);
                }
                


            }
            exit(0);
        }
    }
    sem_id_calculator = create_semaphore(SEM_KEY_CALCULATOR);
    init_semaphore(sem_id_calculator, 1);

    for (int i = 0; i < num_calculators; i++) {
        if (fork() == 0) {
            while (1) {
                Message msg;
                if (msgrcv(msg_id, &msg, (sizeof(msg)+50), 1, 0) == -1) {
                    perror("msgrcv failed calculator");
                    exit(1);
                }

                printf("[Calculator %d] Processing file: %s\n", i, msg.filename);

                int row_count;
                
                double column_averages[DEFAULT_COLUMNS];
                calculated_data = (CalculatedData*)malloc(sizeof(CalculatedData));

                // Process the CSV file
                process_csv_file(msg.filename, &row_count, column_averages);
                

                // Storing the calculated data in shared memory
                semaphore_lock(sem_id_calculator); // Lock shared memory access
                strcpy(calculated_data->Filename, msg.filename);               
                calculated_data->row_count = row_count;
                for (int j = 0; j < DEFAULT_COLUMNS; j++) {
                    calculated_data->column_averages[j] = column_averages[j];
                    if (column_averages[j] != DBL_MAX && column_averages[j] > calculations_data->maximum_averages) {
                        calculations_data->maximum_averages = column_averages[j];
                        strcpy(calculations_data->Filename_maximum, msg.filename);
                        calculations_data->maximum_column = j;
                    }
                    if (column_averages[j] != DBL_MAX && column_averages[j] < calculations_data->minimum_averages) {
                        calculations_data->minimum_averages = column_averages[j];
                        strcpy(calculations_data->Filename_minimum, msg.filename);
                        calculations_data->minimum_column = j;
                    }
                }
                semaphore_unlock(sem_id_calculator); // Unlock shared memory access

                // Update Shared Memory for processed files
                semaphore_lock(sem_id_calculator);
                calculations_data->Files[*shared_data_c] = calculated_data;
                (*shared_data_c)++;
                semaphore_unlock(sem_id_calculator);


                // Send the processed filename to the mover via Message Queue
                msg.msg_type = 2; // Calculator -> Mover
                if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
                    perror("msgsnd failed");
                    exit(1);
                }

                if(*shared_data_c >= DEFAULT_CALCULATED_FILES || *shared_data_t == 1){
                    *shared_data_t=1;  
       
                    printf("Total Calculated FIles Has Exceeded The Limit.. Terminating");
                    fflush(stdout);
                    //kill(0, SIGINT); 
                    exit(0);
                }

                printf("[Calculator %d] Finished processing file: %s\n", i, msg.filename);
            }
            exit(0);
        }
    }

   sem_id_mover = create_semaphore(SEM_KEY_MOVER);
    init_semaphore(sem_id_mover, 1);


    // File Mover Processes
    for (int i = 0; i < num_movers; i++) {
        if (fork() == 0) {
            // Ensure the Processed directory exists
            if (mkdir(PROCESSED_DIR, 0777) == -1 && errno != EEXIST) {
                perror("Error creating Processed directory");
                exit(1);
            }

            while (1) {
                // Receive filename from calculator via Message Queue
                Message msg;

                if (msgrcv(msg_id, &msg, sizeof(msg), 2, 0) == -1) {
                    perror("msgrcv failed mover ");
                    exit(1);
                }
                // Validate the filename
                if (strlen(msg.filename) == 0) {
                    fprintf(stderr, "Error: Received an empty filename.\n");
                    continue;
                }

                // Construct the destination path
                char destination[150];
                snprintf(destination, sizeof(destination), "%s/%s", PROCESSED_DIR,  strrchr(msg.filename, '/') + 1);

                // move the file
                move_csv_file(msg.filename, destination);

            
                semaphore_lock(sem_id_mover);
               
                (*shared_data_m)++;
                semaphore_unlock(sem_id_mover);
                

                // Send the processed filename to the mover via Message Queue
                snprintf(msg.filename, sizeof(msg.filename), "%s", destination);
                printf("msg file name is %s \n", msg.filename);
                msg.msg_type = 3; 
                if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
                    perror("msgsnd failed");
                    exit(1);
                }

                if(*shared_data_m >= DEFAULT_MOVED|| *shared_data_t == 1){
                    *shared_data_t=1;  
                    
                    printf("Total Moved FIles Has Exceeded The Limit.. Terminating \n");
                    fflush(stdout);
                    //kill(0, SIGINT);  
                    exit(0);
                }
            }
            
            exit(0);
        }
    }
    char inspectors_type1_str[10];
    snprintf(inspectors_type1_str, sizeof(inspectors_type1_str), "%d", num_inspectors_type1);
    char inspectors_type1_time_str[10];
    snprintf(inspectors_type1_time_str, sizeof(inspectors_type1_time_str), "%d", time_inspectors_type1);
    if(fork()==0){
    if (execlp("./Inspector1", "Inspector1",inspectors_type1_str,inspectors_type1_time_str, NULL) == -1) {
        perror("EXECLP For Inspector 1 Failed");
        exit(EXIT_FAILURE);
    } }
    char inspectors_type2_str[10];
    snprintf(inspectors_type2_str, sizeof(inspectors_type2_str), "%d", num_inspectors_type2);
    char inspectors_type2_time_str[10];
    snprintf(inspectors_type2_time_str, sizeof(inspectors_type2_time_str), "%d", time_inspectors_type2);
    if(fork()==0){
    if (execlp("./Inspector2", "Inspector2",inspectors_type2_str,inspectors_type2_time_str, NULL) == -1) {
        perror("EXECLP For Inspector 2 Failed");
        exit(EXIT_FAILURE);
    } }
    char inspectors_type3_str[10];
    snprintf(inspectors_type3_str, sizeof(inspectors_type3_str), "%d", num_inspectors_type3);
    char inspectors_type3_time_str[10];
    snprintf(inspectors_type3_time_str, sizeof(inspectors_type3_time_str), "%d", time_inspectors_type3);
    if(fork()==0){

    if (execlp("./Inspector3", "Inspector3",inspectors_type3_str,inspectors_type3_time_str, NULL) == -1) {
        perror("EXECLP For Inspector 3 Failed");
        exit(EXIT_FAILURE);
    }}
    if(fork()==0){

    if (execlp("./openGL", "openGL", NULL) == -1) {
        perror("EXECLP For OPENGL Failed");
        exit(EXIT_FAILURE);
    }}

    
    // Wait for all child processes to finish
    while (wait(NULL) > 0);

   printf("All inspectors executed successfully.\n");
    detach_shared_memory(shared_data_g);
    remove_shared_memory(shm_id_g);
    detach_shared_memory(shared_data_c);
    remove_shared_memory(shm_id_c);
    detach_shared_memory(shared_data_m);
    remove_shared_memory(shm_id_m);
    detach_shared_memory(shared_data_i1);
    remove_shared_memory(shm_id_i1);
    detach_shared_memory(shared_data_i2);
    remove_shared_memory(shm_id_i2);
    detach_shared_memory(shared_data_i3);
    remove_shared_memory(shm_id_i3);
    detach_shared_memory(shared_data_t);
    remove_shared_memory(shm_id_t);
    remove_semaphore(sem_id_calculator);
    remove_semaphore(sem_id_generator);
    remove_semaphore(sem_id_mover);
    remove_message_queue(msg_id);
    detach_shared_memory(calculations_data);
    remove_shared_memory(shm_id_calculated_data);
    printf("All processes completed successfully.\n");
    return 0;
}

void handle_time() {

    *shared_data_t=1;  

     printf("cleaning start.\n");
    detach_shared_memory(shared_data_g);
    remove_shared_memory(shm_id_g);
    detach_shared_memory(shared_data_c);
    remove_shared_memory(shm_id_c);
    detach_shared_memory(shared_data_m);
    remove_shared_memory(shm_id_m);
    detach_shared_memory(shared_data_i1);
    remove_shared_memory(shm_id_i1);
    detach_shared_memory(shared_data_i2);
    remove_shared_memory(shm_id_i2);
    detach_shared_memory(shared_data_i3);
    remove_shared_memory(shm_id_i3);
    detach_shared_memory(shared_data_t);
    remove_shared_memory(shm_id_t);
    remove_semaphore(sem_id_calculator);
    remove_semaphore(sem_id_generator);
    remove_semaphore(sem_id_mover);
    remove_message_queue(msg_id);
    detach_shared_memory(calculations_data);
    remove_shared_memory(shm_id_calculated_data);
    printf("cleaning end\n");
    printf("Time Limit Had Exceeded! ");
    fflush(stdout);
     kill(0, SIGTERM); 
    exit(0);
}
