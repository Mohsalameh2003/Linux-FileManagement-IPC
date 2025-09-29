#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include "Constants.h"



// Attach shared memory
void* attach_shared_memory(int shm_id) {
    void *shm_ptr = shmat(shm_id, NULL, 0); // Attach shared memory to process address space
    if (shm_ptr == (void *)-1) {
        perror("shmat failed"); // Error if attaching shared memory fails
        exit(1);
    }
    return shm_ptr; // Return pointer to shared memory
}

// Detach shared memory
void detach_shared_memory(void *shm_ptr) {
    if (shmdt(shm_ptr) < 0) { // Detach shared memory from process address space
        perror("shmdt failed"); // Error if detaching shared memory fails
        exit(1);
    }
}

// Remove shared memory
void remove_shared_memory(int shm_id) {
    if (shmctl(shm_id, IPC_RMID, NULL) < 0) { // Mark shared memory for deletion
        perror("shmctl failed"); // Error if removing shared memory fails
        exit(1);
    }
}

// Create semaphore
int create_semaphore(key_t semkey) {
    int sem_id = semget(semkey, 1, IPC_CREAT | 0666); // Create a semaphore
    if (sem_id < 0) {
        perror("semget failed"); // Error if semaphore creation fails
        exit(1);
    }
    return sem_id; // Return semaphore ID
}

// Initialize semaphore
void init_semaphore(int sem_id, int value) {
    if (semctl(sem_id, 0, SETVAL, value) < 0) { // Set initial value of the semaphore
        perror("semctl failed"); // Error if semaphore initialization fails
        exit(1);
    }
}

// Remove semaphore
void remove_semaphore(int sem_id) {
    if (semctl(sem_id, 0, IPC_RMID) < 0) { // Mark semaphore for deletion
        perror("semctl failed"); // Error if removing semaphore fails
        exit(1);
    }
}

// Wait (lock) semaphore
void semaphore_lock(int sem_id) {
    struct sembuf sem_op = {0, -1, 0}; // Decrement semaphore (lock)
    if (semop(sem_id, &sem_op, 1) < 0) {
        perror("semop failed"); // Error if semaphore wait operation fails
        exit(1);
    }
}

// Signal (unlock) semaphore
void semaphore_unlock(int sem_id) {

    struct sembuf sem_op = {0, 1, 0}; // Increment semaphore (unlock)
    if (semop(sem_id, &sem_op, 1) < 0) {
        perror("semop failed"); // Error if semaphore signal operation fails
        exit(1);
    }
}

// Create message queue
int create_message_queue() {
    key_t msg_key = ftok(".", 'q'); // Generate unique key for message queue
    int msg_id = msgget(msg_key, IPC_CREAT | 0666); // Create message queue
    if (msg_id < 0) {
        perror("msgget failed"); // Error if message queue creation fails
        exit(1);
    }

    return msg_id; // Return message queue ID
}

// Remove message queue
void remove_message_queue(int msg_id) {
    if (msgctl(msg_id, IPC_RMID, NULL) < 0) { // Mark message queue for deletion
        perror("msgctl failed"); // Error if removing message queue fails
        exit(1);
    }
}