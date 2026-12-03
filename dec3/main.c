#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../helpers.h"
#include <string.h>
#include <assert.h>

#define INPUT "dec3/input.txt"

size_t count_rows(FILE* fptr) {
    size_t row_counter = 0;
    char* line = NULL;
    while ((line = read_dynamic_line(fptr)) != NULL) {
        row_counter++;
        free(line);
    }
    rewind(fptr);
    return row_counter;
}

size_t line_length(FILE* fptr) {
    char* line = read_dynamic_line(fptr);
    if (line == NULL) {
        return 0;
    }
    printf("%s", line);
    size_t length = strcspn(line, "\r\n");
    free(line);
    rewind(fptr);
    return length;
}

void file_to_array(FILE* fptr, size_t rows, size_t cols, char arr[rows][cols]) {
    for (size_t i = 0; i < rows; i++) {
        char* line = read_dynamic_line(fptr);
        if (line == NULL) {
            return;
        }
        for (size_t j = 0; j < cols; j++) {
            arr[i][j] = line[j];
        }
        free(line);
    }
    rewind(fptr);
}

int is_tree(size_t row, size_t col, size_t rows, size_t cols, char arr[][cols]) {
    assert(row < rows && col < cols);
    return arr[row][col] == '#';
}

int is_square(size_t kernel_side_len, size_t row, size_t col, size_t rows, size_t cols, char arr[rows][cols]) {
    // Top Left
    int tl = is_tree(row, col, rows, cols, arr);
    // Top Right
    int tr = is_tree(row, col + kernel_side_len - 1, rows, cols, arr);
    // Bottom Left
    int bl = is_tree(row + kernel_side_len - 1, col, rows, cols, arr);
    // Bottom Right
    int br = is_tree(row + kernel_side_len - 1, col + kernel_side_len - 1, rows, cols, arr); 
    return (tl && tr && bl && br);
}

int total_squares_in_kernel(size_t kernel_side_len, size_t row, size_t col, size_t rows, size_t cols, char arr[rows][cols]) {
    int total_squares = 0;
    // Check the whole top row, minus the last position, for any trees
    size_t max_col = col + kernel_side_len - 1;
    size_t max_row = row + kernel_side_len - 1;
    for (size_t i = col; i < max_col; i++) {
        // Checks "top left" corner of square
        if (is_tree(row, i, rows, cols, arr)) {
            size_t d = i - col;
            // Top Right
            int tr = is_tree(row + d, max_col, rows, cols, arr);
            // Bottom Right
            int br = is_tree(max_row, max_col - d, rows, cols, arr); 
            // Bottom Left
            int bl = is_tree(max_row - d, col, rows, cols, arr);
            if (tr && br && bl) {
                total_squares++;
            }
        }
    }
    return total_squares;
}

int count_squares(size_t kernel_side_len, size_t rows, size_t cols, char arr[rows][cols]) {
    int square_count = 0;
    for (size_t row = 0; row <= rows - kernel_side_len; row++) {
        for (size_t col = 0; col <= cols - kernel_side_len; col++) {
            // Part 1
            // int square = is_square(kernel_side_len, row, col, rows, cols, arr);
            // // printf("%d", square);
            // if (square == 1) {
            //     square_count++;
            // }
            // Part 2
            square_count += total_squares_in_kernel(kernel_side_len, row, col, rows, cols, arr);
        }
        // printf("\n");
    }
    return square_count;
}

int main(void) {
    FILE* fptr = open_file(INPUT);
    if (fptr == NULL) return 1;

    size_t rows = count_rows(fptr);
    if (rows == 0) {
        fclose(fptr);
        return 1;
    }

    size_t cols = line_length(fptr);
    if (cols == 0) {
        fclose(fptr);
        return 1;
    }

    printf("Rows: %zu Cols: %zu\n", rows, cols);

    // Load file into 2D array, then close file
    char forest[rows][cols];
    file_to_array(fptr, rows, cols, forest);
    fclose(fptr);

    size_t kernel_size = 2;
    int total_squares = 0;
    while (kernel_size <= cols) {
        total_squares += count_squares(kernel_size, rows, cols, forest);
        kernel_size++;
    }
    printf("Total Squares: %d\n", total_squares);
    return 0;
}