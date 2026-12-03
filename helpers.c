#include <stdlib.h>
#include <stdio.h>
#include "helpers.h"
#include <string.h>

FILE* open_file(const char* filename) {
    FILE* fptr = fopen(filename, "r");
    return fptr;
}

char* read_dynamic_line(FILE* fptr) {
    size_t capacity = 256;
    size_t str_len = 0;

    char* buffer = malloc(capacity);
    if (buffer == NULL) return NULL;

    while(fgets(buffer + str_len, capacity - str_len, fptr) != NULL) {
        str_len += strlen(buffer + str_len);

        // Stop at new line
        if (str_len > 0 && buffer[str_len - 1] == '\n') {
            break;
        }

        // Double the capacity since the buffer is full
        capacity *= 2;
        char* temp = realloc(buffer, capacity);
        if (temp == NULL) {
            free(buffer);
            return NULL;
        }
        buffer = temp;
    }

    // If the line was empty or error, free
    if (str_len == 0) {
        free(buffer);
        return NULL;
    }

    return buffer;
}

char* repeat_char(char c, int count) {
    char* str = malloc(count + 1);
    if (str == NULL) return NULL;

    memset(str, c, count);
    str[count] = '\0';
    return str;
}

void reverse_str(char* str) {
    if (str == NULL) return;

    size_t len = strlen(str);
    if (len < 2) return;

    size_t i = 0;
    size_t j = len - 1;

    while (i < j) {
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
        i++;
        j--;
    }
}

int* read_ids(FILE *fptr, int *id_count) {
    // Define the array as we go
    int capacity = 16;
    int count = 0;
    int *arr = malloc(capacity * sizeof(int));
    if (arr == NULL) {
        return NULL;
    }

    int value;
    while (fscanf(fptr, "%d", &value) == 1) {
        if (count == capacity) {
            capacity *= 2;
            int *bigger = realloc(arr, capacity * sizeof(int));
            if (bigger == NULL) {
                free(arr);
                return NULL;
            }
            arr = bigger;
        }

        arr[count] = value;
        count++;
    }
    *id_count = count;
    return arr;
}

void merge(int *arr, int l, int m, int r) {
    int num_l_items = m - l + 1;
    int num_r_items = r - m;

    int *l_arr = malloc(num_l_items * sizeof(int));
    int *r_arr = malloc(num_r_items * sizeof(int));
    if (!l_arr || !r_arr) {
        free(l_arr);
        free(r_arr);
        return;
    }

    // Copy data into the 2 arrays
    for (int i = 0; i < num_l_items; i++) {
        l_arr[i] = arr[l + i];
    }
    for (int i = 0; i < num_r_items; i++) {
        r_arr[i] = arr[m + 1 + i];
    }

    // Merge the 2 arrays
    int i = 0;
    int j = 0;
    int k = l;
    while (i < num_l_items && j < num_r_items) {
        if (l_arr[i] <= r_arr[j]) {
            arr[k] = l_arr[i];
            i++;
        } else {
            arr[k] = r_arr[j];
            j++;
        }
        k++;
    }

    while (i < num_l_items) {
        arr[k] = l_arr[i];
        i++;
        k++;
    }

    while (j < num_r_items) {
        arr[k] = r_arr[j];
        j++;
        k++;
    }

    free(l_arr);
    free(r_arr);
}

void merge_sort(int *arr, int l, int r) {
    if (l < r) {
        int m = l + ((r - l) / 2);
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}