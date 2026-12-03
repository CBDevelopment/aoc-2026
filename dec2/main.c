#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../helpers.h"
#include <string.h>

#define INPUT "dec2/input.txt"
#define BUF_SIZE 4096

int color_index(char color) {
    switch (color) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

int compute_distance(char starting_point, char* program) {
    // Circular buffer roygbv to map position to steps
    // Go clockwise around the ring n steps to find the count from start to the next point
    // Robot currently starts at r, but could start at any point in the ring
    
    int total_distance = 0;
    int current_index = color_index(starting_point);
    if (current_index == -1) {
        return -1;
    }

    int next_index;
    for (int i = 0; program[i] != '\0'; i++) {
        next_index = color_index(program[i]);
        if (next_index == -1) {
            return -1;
        }

        int distance = next_index - current_index;
        // < case is when it has to make a loop back around, == case is when the steps are equivalent, full loop required
        if (distance <= 0) {
            distance += 6;
        }
        total_distance += distance;
        current_index = next_index;
    }
    return total_distance;
}

char* order_steps(char starting_point) {
    // Figure out the order the steps should go in given the starting point
    static const char step_order[] = "roygbv";
    const char* right_str = strchr(step_order, starting_point);
    if (right_str == NULL) return NULL;
    int right_len = strlen(right_str);

    int left_len = right_str - step_order;
    char left_str[left_len + 1];
    memcpy(left_str, step_order, left_len);
    left_str[left_len] = '\0';

    reverse_str(left_str);

    char* new_order = malloc(strlen(step_order) + 1);
    if (new_order == NULL) return NULL;
    new_order[0] = right_str[0];
    memcpy(new_order + 1, left_str, left_len);
    memcpy(new_order + 1 + left_len, right_str + 1, right_len - 1);
    new_order[strlen(step_order)] = '\0';
    reverse_str(new_order + 1 + left_len);
    return new_order;
}

char* rearrange_program(char starting_point, char* current_program) {
    char* order = order_steps(starting_point);
    if (order == NULL) return NULL;

    char* new_program = malloc(strlen(current_program) + 1);
    if (new_program == NULL) {
        free(order);   
        return NULL;
    }
    
    int write_counter = 0;
    size_t order_len = strlen(order);
    size_t cprog_len = strlen(current_program);
    for (size_t i = 0; i < order_len; i++) {
        for (size_t j = 0; j < cprog_len; j++) {
            if (current_program[j] == order[i]) {
                new_program[write_counter] = current_program[j];
                write_counter++;
            }
        }
    }
    new_program[write_counter] = '\0';

    free(order);
    return new_program;
}

int main(void) {
    FILE* fptr = open_file(INPUT);
    if (fptr == NULL) {
        perror(INPUT);
        return 1;
    }

    char program[BUF_SIZE];
    if (fgets(program, BUF_SIZE, fptr) == NULL) {
        fclose(fptr);
        return 1;
    }
    printf("%s\n", program);

    const char starting_point = 'r';
    char* rearranged = rearrange_program(starting_point, program);
    if (rearranged == NULL) {
        fclose(fptr);
        return 1;
    }
    printf("%s\n", rearranged);

    int total_distance = compute_distance(starting_point, rearranged);
    if (total_distance == -1) {
        free(rearranged);
        fclose(fptr);
        return 1;
    }

    printf("Distance: %d\n", total_distance);

    free(rearranged);
    fclose(fptr);
    return 0;
}