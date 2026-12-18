#ifndef FILE_H
#define FILE_H

#include "deque.h"

#define RESULT_FILE "result.txt"

int copy_deque(deque *source, deque *copy);
int append_numbers(deque *items, char *line);
int read_test_file(char *filename, deque *items);
int save_sort_result(deque *items, int (*sort)(deque *));
int show_saved_rows(char *filename);

#endif
