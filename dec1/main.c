#include <stdio.h>
#include <stdlib.h>
#include "helpers.h"

typedef struct {
    int id;
    int count;
} FreqEntry;

int compare_entries_asc(const void *a, const void *b) {
    const FreqEntry *fa = a;
    const FreqEntry *fb = b;

    if (fa->count < fb->count) {
        return 1;
    }
    if (fa->count > fb->count) {
        return -1;
    }
    if (fa->id < fb->id) {
        return 1;
    }
    if (fa->id > fb->id) {
        return -1;
    }
    return 0;
}

int compare_entries_desc(const void *a, const void *b) {
    return compare_entries_asc(b, a);
}

int main(void) {
    FILE *fptr;
    fptr = fopen("dec1/input.txt", "r");
    if (fptr == NULL) {
        perror("input.txt");
        return 1;
    }

    int num_ids = 0;
    int *ids_arr = read_ids(fptr, &num_ids);
    if (ids_arr == NULL || num_ids == 0) {
        free(ids_arr);
        fclose(fptr);
        return 1;
    }

    printf("Count of IDs: %d\n", num_ids);

    // Find the max ID
    int max_id = ids_arr[0];
    for (int i = 0; i < num_ids; i++) {
        if (ids_arr[i] > max_id) {
            max_id = ids_arr[i];
        }
    }

    // Define a frequency array with number of slots == largest number + 1
    int *frequency = calloc(max_id + 1, sizeof(int));
    if (frequency == NULL) {
        free(ids_arr);
        fclose(fptr);
        return 1;
    }

    // Compute frequency
    for (int i = 0; i < num_ids; i++) {
        frequency[ids_arr[i]]++;
    }

    int num_entries = 0;
    for (int i = 0; i < max_id + 1; i++) {
        if (frequency[i] > 0) {
            num_entries++;
        }
    }
    if (num_entries < 3) {
        free(frequency);
        free(ids_arr);
        fclose(fptr);
        return 1;
    }

    FreqEntry *entries = malloc(num_entries * sizeof *entries);
    if (entries == NULL) {
        free(frequency);
        free(ids_arr);
        fclose(fptr);
        return 1;
    }

    int idx = 0;
    for (int i = 0; i < max_id + 1; i++) {
        if (frequency[i] > 0) {
            entries[idx].id = i;
            entries[idx].count = frequency[i];
            idx++;
        }
    }

    qsort(entries, num_entries, sizeof(FreqEntry), compare_entries_desc);

    int final_val = 1;
    for (int i = 0; i < 3; i++) {
        printf("ID: %d Count: %d\n", entries[i].id, entries[i].count);
        final_val *= entries[i].id;
    }

    printf("%d\n", final_val);

    free(entries);
    free(frequency);
    free(ids_arr);
    fclose(fptr);
    return 0;
}

