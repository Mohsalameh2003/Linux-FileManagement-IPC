#ifndef CONSTANTS_H
#define CONSTANTS_H
// Default constants for the project
#define DEFAULT_GENERATORS 20        // Default number of file generators
#define DEFAULT_CALCULATORS 5       // Default number of file calculators
#define DEFAULT_MOVERS 10          // Default number of file movers

#define DEFAULT_CALCULATED_FILES 100
#define DEFAULT_MOVED 200
#define DEFAULT_UNPROCESSED 10
#define DEFAULT_BACKUP 100
#define DEFAULT_DELETED 100
#define DEFAULT_TIME 120
#define DEFAULT 250



// Default values for generated files
#define DEFAULT_ROWS 10000    // Default number of rows per file
#define DEFAULT_COLUMNS 1000          // Default number of columns per file
#define DEFAULT_MISSING_PERCENTAGE 0.1 // Default missing value percentage
#define DEFAULT_MIN_VALUE 0.0       // Default 53minimum value for random values
#define DEFAULT_MAX_VALUE 100.0     // Default maximum value for random values

// Default values for random delay
#define DEFAULT_MIN_DELAY 1         // Default minimum delay (1 second)
#define DEFAULT_MAX_DELAY 3         // Default maximum delay (3 seconds

// Default values for inspectors
#define DEFAULT_INSPECTORS_TYPE1 5  // Default number of Type 1 inspectors
#define DEFAULT_INSPECTORS_TYPE2 3  // Default number of Type 2 inspectors
#define DEFAULT_INSPECTORS_TYPE3 3  // Default number of Type 3 inspectors

// Default threshold for old files (in seconds)
#define DEFAULT_OLD_THRESHOLD 5   // Default threshold to consider files as old (5 minutes)

#define PATH_MAX 4096

// Other constants
#define SEM_KEY 5678                // Semaphore key
#define HOME_DIR "home"             // Default home directory
#define PROCESSED_DIR "home/Processed" // Default processed directory


// Shared Data Structure
typedef struct {
    int total_generated;   // Number of files generated
    int total_calculated;  // Number of files calculated
    int total_moved;       // Number of files moved
    int total_unprocessed;  // Number of unprocessed files
    int total_backup;       // Number of files moved to backup
    int total_deleted;      // Number of files deleted
    int termination_flag;
} SharedData;

// Message structure
typedef struct {
    long msg_type;      // Message type (1: Generator -> Calculator, 2: Calculator -> Mover)
    char filename[150];  // Filename
} Message;


#endif // CONSTANTS_
