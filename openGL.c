#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "Constants.h"
#include "config.h"
#include <unistd.h> // For fork
#include <sys/wait.h> // For wait
#include <sys/shm.h> // For Shared Memory
#include <sys/stat.h> // For mkdir
#include <sys/sem.h> // For Semaphore
#include <sys/ipc.h> // For Message Queue
#include <sys/msg.h> // For Message Queue
#include <time.h>
#include <errno.h>
#include <string.h>
#include <signal.h>


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Constants for simulation
#define NUM_FILES 5
#define SPEED 0.01

typedef struct {
    char Filename[256];
    int row_count;
    double column_averages[DEFAULT_COLUMNS];
} CalculatedData;


typedef struct {
    CalculatedData *Files[DEFAULT];
    double maximum_averages;
    double minimum_averages;
    char Filename_maximum[50];
    char Filename_minimum[50];
    int maximum_column;
    int minimum_column;
} Calculations;


Calculations *calculations_data;


// File struct for simulation
typedef struct {
    float x, y;     // Position of the file
    int state;      // Current state: 0 (Generator), 1 (Home), 2 (Processed), 3 (Backup), 4 (Deleted)
    float timeInState; // Time spent in the current state
    float speed;    // Speed of movement
} File;


File files[NUM_FILES];
typedef struct {
    float x, y;     // Position of the inspector
    int type;       // Inspector type: 1, 2, or 3
} Inspector;

Inspector inspectors[3];
float generatorAngle = 0.0; // Angle for gear rotation
float fileX = -0.9;         // Starting X position for files
float fileY = 0.5;          // Y position for files
float fileSpeed = 0.01;     // Speed at which files move to Home
int isGenerating = 0; 
// Directory positions
float homeX = -0.5, homeY = 0.5;
float processedX = 0.0, processedY = 0.5;
float unprocessedX = -0.8, unprocessedY = -0.5;
float backupX = 0.5, backupY = 0.5;
float deletedX = 1; 
float deletedY = 0.5;
char buffer[500];


void checkGLError() {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        printf("OpenGL Error: %s\n", gluErrorString(err));
    }
}
// Initialize files
void initFiles() {
    srand(time(0));
    for (int i = 0; i < NUM_FILES; i++) {
        files[i].x = -0.9;   // Start at the generator
        files[i].y = 0.5;    // Fixed Y position
        files[i].state = 0;  // Initial state (Generator)
        files[i].timeInState = 0;
        files[i].speed = 0.005 + (rand() % 10) / 1000.0; // Random speed for variety
    }
}

void initInspectors() {
    inspectors[0].x = homeX - 0.2; inspectors[0].y = homeY; inspectors[0].type = 1; // Type 1
    inspectors[1].x = processedX + 0.2; inspectors[1].y = processedY; inspectors[1].type = 2; // Type 2
    inspectors[2].x = backupX + 0.2; inspectors[2].y = backupY; inspectors[2].type = 3; // Type 3
}


// Draw a rectangle (for files or directories)
void drawRect(float x, float y, float width, float height, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}
void drawInspectors() {
    for (int i = 0; i < 3; i++) {
        glColor3f(1.0, 1.0, 1.0); // White for inspectors
        glBegin(GL_POLYGON);
        for (int j = 0; j < 360; j += 36) {
            float angle = j * 3.14159 / 180.0;
            glVertex2f(inspectors[i].x + cos(angle) * 0.05, inspectors[i].y + sin(angle) * 0.05);
        }
        glEnd();
    }
}
void updateInspectors() {
    for (int i = 0; i < 3; i++) {
        if (inspectors[i].type == 1) {
            // Type 1: Move files from Home to UnProcessed if idle too long
            for (int j = 0; j < NUM_FILES; j++) {
                 if (files[j].state == 0 && files[j].timeInState > 5.0) { // Idle too long
                    files[j].state = 2; // Move to UnProcessed
                    files[j].x = unprocessedX;
                    files[j].y = unprocessedY;
                    files[j].timeInState = 0; // Reset time in state
                        
                    
            }
        } } else if (inspectors[i].type == 2) {
            // Type 2: Move files from Processed to Backup
            for (int j = 0; j < NUM_FILES; j++) {
                if (files[j].state == 1 && files[j].timeInState > 5.0) {
                    files[j].state = 3; // Move to Backup
                    files[j].x = backupX;
                    files[j].y = backupY;
                }
            }
        } else if (inspectors[i].type == 3) {
            // Type 3: Delete files from Backup
            for (int j = 0; j < NUM_FILES; j++) {
                if (files[j].state == 3 && files[j].timeInState > 5.0) {
                    files[j].state = -1; // Mark as deleted
                }
            }
        }
    }
}

// Draw text
void drawText(float x, float y, const char* text) {
        glColor3f(1.0, 1.0, 1.0); // Set text color to white

    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

// Draw directories
void drawDirectories() {
    // Home
    drawRect(homeX - 0.1, homeY - 0.1, 0.2, 0.2, 0.5, 0.5, 1.0); // Blue
    drawText(homeX - 0.05, homeY - 0.02, "Home");

    // Processed
    drawRect(processedX - 0.1, processedY - 0.1, 0.2, 0.2, 0.0, 1.0, 0.0); // Green
    drawText(processedX - 0.1, processedY - 0.02, "Processed");

    // UnProcessed
    drawRect(unprocessedX - 0.1, unprocessedY - 0.1, 0.2, 0.2, 1.0, 0.0, 0.0); // Red
    drawText(unprocessedX - 0.15, unprocessedY - 0.02, "UnProcessed");

    // Backup
    drawRect(backupX - 0.1, backupY - 0.1, 0.2, 0.2, 1.0, 1.0, 0.0); // Yellow
    drawText(backupX - 0.08, backupY - 0.02, "Backup");
    drawRect(deletedX - 0.1, deletedY - 0.1, 0.2, 0.2, 1.0, 0.0, 0.0); // Red box
    drawText(deletedX - 0.07, deletedY - 0.02, "Deleted"); 
}

// Update file positions and states
void updateFiles(float deltaTime) {
    for (int i = 0; i < NUM_FILES; i++) {
        files[i].timeInState += deltaTime; // Update time in the current state

        // Update state and position based on the current state
        if (files[i].state == 0 && files[i].x < homeX) {
            // Moving from Generator to Home
            files[i].x += files[i].speed;
        } else if (files[i].state == 0) {
            // Reached Home
            files[i].state = 1;
            files[i].timeInState = 0; // Reset the time
        } else if (files[i].state == 1 && files[i].timeInState > 2.0) {
            // Move files from Home to Processed or Unprocessed
            if (rand() % 2 == 0) {
                files[i].state = 2; // Moving to Processed
                files[i].x = processedX;
                files[i].y = processedY;
            } else {
                files[i].state = 3; // Moving to Unprocessed
                files[i].x = unprocessedX;
                files[i].y = unprocessedY;
            }
            files[i].timeInState = 0;
        } else if (files[i].state == 2 && files[i].timeInState > 5.0) {
            // Move files from Processed to Backup
            files[i].state = 4;
            files[i].x = backupX;
            files[i].y = backupY;
            files[i].timeInState = 0;
        } else if (files[i].state == 4 && files[i].timeInState > 5.0) {
            // Move files from Backup to Deleted
            files[i].state = 5;
            files[i].x = deletedX;
            files[i].y = deletedY;
        }
    }
}


void drawGenerator() {
    glPushMatrix();
    glTranslatef(-0.9, 0.5, 0.0); // Center of the generator
    glRotatef(generatorAngle, 0.0, 0.0, 1.0); // Rotate around the center
    glColor3f(0.8, 0.8, 0.8); // Gray gear
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 36) { // Draw gear teeth
        float angle = i * M_PI / 180.0;
        float radius = (i % 72 == 0) ? 0.15 : 0.1; // Teeth alternate sizes
        glVertex2f(cos(angle) * radius, sin(angle) * radius);
    }
    glEnd();
    glPopMatrix();
        drawText(-0.95, 0.45, "File Generator");

}

// Draw files
void drawFiles() {
    for (int i = 0; i < NUM_FILES; i++) {
        if (files[i].state == 0) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 0.5, 0.5, 1.0); // Blue (Generator to Home)
        } else if (files[i].state == 1) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 0.0, 1.0, 0.0); // Green (Home to Processed or Unprocessed)
        } else if (files[i].state == 2) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 1.0, 1.0, 0.0); // Yellow (Processed to Backup)
        } else if (files[i].state == 3) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 1.0, 0.0, 0.0); // Red (Unprocessed)
        } else if (files[i].state == 4) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 1.0, 1.0, 0.0); // Yellow (Backup to Deleted)
        } else if (files[i].state == 5) {
            drawRect(files[i].x, files[i].y, 0.05, 0.05, 0.5, 0.0, 0.5); // Purple (Deleted)
        }
    }
}



// Display statistics
void displayStats() {
    
     key_t SHM_KEY_G  = ftok(".", 1);             // Shared Memory key
    key_t SHM_KEY_C  = ftok(".", 2);             // Shared Memory key
    key_t SHM_KEY_M  = ftok(".", 3);             // Shared Memory key
    key_t SHM_KEY_I1  = ftok(".", 4);             // Shared Memory key
    key_t SHM_KEY_I2  = ftok(".", 5);             // Shared Memory key
    key_t SHM_KEY_I3  = ftok(".", 6);  
    key_t SHM_KEY_CALCULATED_DATA = ftok(".", 8);


    int shm_id_g = shmget(SHM_KEY_G, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_g < 0) {
        perror("shmget failedMG"); // Error if shared memory creation fails
        exit(1);
    }
    int shm_id_c = shmget(SHM_KEY_C, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_c < 0) {
        perror("shmget failedMC"); // Error if shared memory creation fails
        exit(1);
    }
    int shm_id_m = shmget(SHM_KEY_M, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_m < 0) {
        perror("shmget failedMM"); // Error if shared memory creation fails
        exit(1); }
    int shm_id_i1 = shmget(SHM_KEY_I1, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i1 < 0) {
        perror("shmget failedMI1"); // Error if shared memory creation fails
        exit(1);
    }
    int shm_id_i2 = shmget(SHM_KEY_I2, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i2 < 0) {
        perror("shmget failedMI2"); // Error if shared memory creation fails
        exit(1);
    }
    int shm_id_i3 = shmget(SHM_KEY_I3, sizeof(int), IPC_CREAT | 0666); // Create shared memory segment
    if (shm_id_i3 < 0) {
        perror("shmget failedMI3"); // Error if shared memory creation fails
        exit(1);
    }

    int shm_id_calculated_data = shmget(SHM_KEY_CALCULATED_DATA, sizeof(Calculations), IPC_CREAT | 0666);
    if (shm_id_calculated_data < 0) {
        perror("shmget failed for calculated data");
        exit(1);
    }

    calculations_data = (Calculations *)shmat(shm_id_calculated_data, NULL, 0);
    if (calculations_data == (void *)-1) {
        perror("shmat failed for calculated data");
        exit(1);
    }
      
    int *shared_data_g = (int *)attach_shared_memory(shm_id_g);
    int *shared_data_c = (int *)attach_shared_memory(shm_id_c);
    int *shared_data_m = (int *)attach_shared_memory(shm_id_m);
    int *shared_data_i1 = (int *)attach_shared_memory(shm_id_i1); //unprocessed
    int *shared_data_i2 = (int *)attach_shared_memory(shm_id_i2); //backup
    int *shared_data_i3 = (int *)attach_shared_memory(shm_id_i3); //deleted
    snprintf(buffer, sizeof(buffer), "Generated: %d, Processed: %d, Backup: %d Deleted: %d , UnProcessed: %d", *shared_data_g, *shared_data_c, *shared_data_i2, *shared_data_i3, *shared_data_i1);
    drawText(-0.9, -0.9, buffer);
} 

void displayMinMaxAverages() {
    if (calculations_data == NULL) {
        return; // Ensure shared memory is attached
    }

    char maxBuffer[256];
    char minBuffer[256];

    // Format the text for maximum average
    snprintf(maxBuffer, sizeof(maxBuffer), "Max Avg: %.2f, File: %s, Column: %d",
             calculations_data->maximum_averages,
             calculations_data->Filename_maximum,
             calculations_data->maximum_column);

    // Format the text for minimum average
    snprintf(minBuffer, sizeof(minBuffer), "Min Avg: %.2f, File: %s, Column: %d",
             calculations_data->minimum_averages,
             calculations_data->Filename_minimum,
             calculations_data->minimum_column);

    // Display the text on the OpenGL screen
    drawText(-0.9, 0.8, maxBuffer); // Adjust positions as needed
    drawText(-0.9, 0.7, minBuffer); // Adjust positions as needed
}



// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawGenerator();
    checkGLError();
    drawDirectories();
    checkGLError();
    int i=0;
    while(i<10) {
        drawFiles(); 
        i++;
    }

    checkGLError();
    drawInspectors();

    // Display statistics
    displayStats();

    // Display Min/Max Averages
    displayMinMaxAverages();

    glutSwapBuffers();
} 
void updateGenerator() {
    generatorAngle += 2.0; // Rotate gear
    if (generatorAngle >= 360.0) {
        generatorAngle -= 360.0;
    }

    // File movement
    if (isGenerating) {
        fileX += fileSpeed; // Move file toward Home
        if (fileX >= homeX - 0.02) { // Check if file reached Home
            isGenerating = 0; // Stop generating when file reaches Home
            fileX = -0.9; // Reset file position to the generator
        }
    } else {
        // Start generating a new file after a delay
        if (rand() % 100 < 3) { // Random chance to start generating
            isGenerating = 1;
        }
    }
}

// Timer function for updates
void timer(int value) {
    float deltaTime = 0.1; // Example: 100 ms
    updateGenerator();
    updateFiles(deltaTime);
    updateInspectors();
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // 60 FPS
}

// OpenGL initialization
void initOpenGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
}
void* attach_shared_memory(int shm_id) {
    void *shm_ptr = shmat(shm_id, NULL, 0); // Attach shared memory to process address space
    if (shm_ptr == (void *)-1) {
        perror("shmat failed"); // Error if attaching shared memory fails
        exit(1);
    }
    return shm_ptr; // Return pointer to shared memory
}




// Main function
int main(int argc, char** argv) {
  
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("File Management Simulation");

    initFiles();
    initInspectors();

    initOpenGL();
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);


    glutDisplayFunc(display);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}