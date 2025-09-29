#ifndef CONFIG_H
#define CONFIG_H


#include <stddef.h> 

// Declare external functions
void generate_csv(const char *filename, int rows, int cols, double missing_percentage, double min_value, double max_value);
void process_csv_file(const char *filename, int *row_count, double *column_averages);
void move_csv_file(const char *source, const char *destination);

// Shared Memory Functions
int create_shared_memory(size_t size);
void* attach_shared_memory(int shm_id);
void detach_shared_memory(void *shm_ptr);
void remove_shared_memory(int shm_id);

// Semaphore Functions
int create_semaphore();
void init_semaphore(int sem_id, int value);
void semaphore_lock(int sem_id);   
void semaphore_unlock(int sem_id); 
void remove_semaphore(int sem_id);

// Message Queue Functions
int create_message_queue();
void remove_message_queue(int msg_id);

#endif // CONFIG_H
