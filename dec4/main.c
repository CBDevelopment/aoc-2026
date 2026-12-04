#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../helpers.h"
#include <string.h>
#include <assert.h>

#define INPUT "dec4/input.txt"
#define BUF_SIZE 16

int fits_instruction_len(const char *line, size_t instruction_len) {
    char* slots = malloc(instruction_len);
    if (slots == NULL) exit(1);
    memset(slots, '?', instruction_len);

    for (size_t i = 0; line[i] != '\0'; i++) {
        size_t slot_num = i % instruction_len;
        // printf("position %zu, slot %zu, char %c\n", i, slot_num, line[i]);

        // Slot isn't filled
        if (slots[slot_num] == '?') {
            // Fill it if the incoming instruction is a color
            if (line[i] != '?') {
                slots[slot_num] = line[i];
            }
        // Slot is filled
        } else {
            // Filled slot isn't equal to the incoming instruction
            if (slots[slot_num] != line[i]) {
                // Incoming instruction is a color
                if (line[i] != '?') {
                    free(slots);
                    return 0;
                }
            }
        }
    }
    free(slots);
    return 1;
}

size_t calc_instructions(const char* line) {
    size_t line_len = strlen(line);
    size_t instruction_len = 1;

    while (instruction_len <= line_len) {
        // printf("Trying Length %zu\n", instruction_len);
        if (fits_instruction_len(line, instruction_len)) {
            // printf("Num Instructions: %zu\n", instruction_len);
            return instruction_len;
        } else {
            instruction_len++;
        }
    }
    return SIZE_MAX;
}

// Part 2
char* read_barcode(FILE* fptr, char* barcode) {
    size_t capacity = BUF_SIZE;
    size_t barcode_len = 0;

    barcode[barcode_len] = '\0';
    while(fgets(barcode + barcode_len, capacity - barcode_len, fptr) != NULL) {
        char* piece = barcode + barcode_len;
        piece[strcspn(piece, "\r\n")] = '\0';
        barcode_len += strlen(piece);

        if (barcode_len >= capacity - 1) {
            capacity *= 2;
            char* temp = realloc(barcode, capacity);
            if (temp == NULL) {
                free(barcode);
                return NULL;
            }
            barcode = temp;
        }
    }
    return barcode;
}

int main(void) {
    FILE* fptr = NULL;
    errno_t err = fopen_s(&fptr, INPUT, "r");
    if (err != 0 || fptr == NULL) {
        return 1;
    }

    size_t total_instructions = 0;

    // Part 1
    // char line[BUF_SIZE];
    // while(fgets(line, sizeof(line), fptr) != NULL) {
    //     line[strcspn(line, "\r\n")] = '\0';

    //     // printf("Line: %s\n", line);
    //     size_t num_instructions = calc_instructions(line);
    //     if (num_instructions == SIZE_MAX) {
    //         fclose(fptr);
    //         return 1;
    //     }

    //     total_instructions += num_instructions;
    // }

    // Part 2
    char* barcode = malloc(BUF_SIZE);
    if (barcode == NULL) {
        fclose(fptr);
        return 1;
    }
    barcode = read_barcode(fptr, barcode);
    if (barcode == NULL) {
        fclose(fptr);
        return 1;
    }
    // printf("%s\n", barcode);
    total_instructions = calc_instructions(barcode);
    free(barcode);


    printf("Total Instructions: %zu", total_instructions);

    fclose(fptr);
    return 0;
}