#ifndef HELPERS_H
#define HELPERS_H

char* read_dynamic_line(FILE* fptr);

void merge_sort(int *arr, int l, int r);

int* read_ids(FILE *fptr, int *id_count);

FILE* open_file(const char* filename);

char* repeat_char(char c, int count);

void reverse_str(char* str);

#endif
