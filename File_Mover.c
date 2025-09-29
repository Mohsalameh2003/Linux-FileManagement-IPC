#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "Constants.h"

void move_csv_file(const char *source, const char *destination) {
    if (rename(source, destination) == 0) {
        printf("Moved: %s -> %s\n", source, destination);
    } else {
       
        perror("Error moving file");
        
    }
}
