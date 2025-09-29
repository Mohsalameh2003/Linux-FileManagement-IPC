#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Constants.h"
#include <unistd.h>
#include <float.h> // For INFINITY and DBL_MAX


void process_csv_file(const char *filename, int *row_count, double *column_averages) {
    sleep(1);
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[1024];
    double sums[DEFAULT_COLUMNS] = {0};
    int counts[DEFAULT_COLUMNS] = {0};

    *row_count = 0;
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        int col = 0;
        while (token != NULL && col < DEFAULT_COLUMNS) {
            if (strlen(token) > 0) {
                double value = atof(token);
                if (value != 0.0) { // Ignore zero or missing values
                    sums[col] += value;
                    counts[col]++;
                }
            }
            token = strtok(NULL, ",");
            col++;
        }
        (*row_count)++;
    }
    fclose(file);

    for (int i = 0; i < DEFAULT_COLUMNS; i++) {
        column_averages[i] = (counts[i] > 0) ? sums[i] / counts[i] : DBL_MAX; // Use DBL_MAX for empty columns
    }

    printf("Processed: %s\n", filename);
}
