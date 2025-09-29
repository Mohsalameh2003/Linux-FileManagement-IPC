#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_csv(const char *filename, int rows, int cols, double missing_percentage, double min_value, double max_value) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Errrror creating file");
        return;
    } 

    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Generate a random value or leave it empty based on missing percentage
            if ((rand() % 100) < (missing_percentage * 100)) {
                fprintf(file, ","); // Leave empty (missing value)
            } else {
                double value = ((double)rand() / RAND_MAX) * (max_value - min_value) + min_value;
                fprintf(file, "%.2f", value); // Random value within range
            }

            if (j < cols - 1) {
                fprintf(file, ",");
            }
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("File %s generated with %d rows and %d columns.\n", filename, rows, cols);
}