#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "file.h"

#define TEMP_RESULT RESULT_FILE ".tmp"
#define BACKUP_RESULT RESULT_FILE ".bak"

int copy_deque(deque *source, deque *copy)
{
    if (source == NULL || copy == NULL || source == copy || return_size_of_deque(copy) != 0) {
        errno = EINVAL;
        return 0;
    }
    const deque_node *node = source->head;
    while (node != NULL) {
        if (!push_backward(copy, node->data)) {
            int error = errno;
            deque_destroy(copy);
            errno = error;
            return 0;
        }
        node = node->next;
    }
    return 1;
}

int write_deque_row(FILE *output, deque *items)
{
    const deque_node *node = items->head;
    while (node != NULL) {
        if (fprintf(output, "%d", node->data) < 0 ||
            (node->next != NULL && fputc(' ', output) == EOF)) {
            errno = EIO;
            return 0;
        }
        node = node->next;
    }
    if (fputc('\n', output) == EOF) {
        errno = EIO;
        return 0;
    }
    return 1;
}

int append_numbers(deque *items, char *line)
{
    if (items == NULL || line == NULL) {
        errno = EINVAL;
        return 0;
    }

    const char *current = line;
    while (isspace((unsigned char)*current)) {
        current++;
    }

    while (*current != '\0') {
        char *end;
        errno = 0;
        long number = strtol(current, &end, 10);
        if (current == end || (*end != '\0' && !isspace((unsigned char)*end))) {
            errno = EINVAL;
            return 0;
        }
        if (errno == ERANGE || number < INT_MIN || number > INT_MAX) {
            errno = ERANGE;
            return 0;
        }
        if (!push_backward(items, (int)number)) {
            return 0;
        }
        current = end;
        while (isspace((unsigned char)*current)) {
            current++;
        }
    }
    return 1;
}

int read_number_line(FILE *input, deque *items, int *has_line)
{
    size_t capacity = 128;
    size_t length = 0;
    char *line = malloc(capacity);
    if (line == NULL) {
        errno = ENOMEM;
        return 0;
    }

    int error = 0;
    int ch;
    while ((ch = fgetc(input)) != EOF && ch != '\n') {
        if (ch == '\0') {
            error = EINVAL;
            break;
        }
        if (length == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                error = ERANGE;
                break;
            }
            char *longer_line = realloc(line, capacity * 2);
            if (longer_line == NULL) {
                error = ENOMEM;
                break;
            }
            line = longer_line;
            capacity *= 2;
        }
        line[length++] = (char)ch;
    }

    if (ferror(input)) {
        error = EIO;
    }
    if (error == 0) {
        *has_line = ch == '\n' || length != 0;
        line[length] = '\0';
        if (*has_line && !append_numbers(items, line)) {
            error = errno;
        }
    }
    free(line);
    if (error != 0) {
        errno = error;
        return 0;
    }
    return 1;
}

int read_test_file(char *filename, deque *items)
{
    if (filename == NULL || return_size_of_deque(items) != 0) {
        errno = EINVAL;
        return 0;
    }
    FILE *input = fopen(filename, "r");
    if (input == NULL) {
        return 0;
    }

    int error = 0;
    int has_line = 1;
    while (has_line) {
        if (!read_number_line(input, items, &has_line)) {
            error = errno;
            break;
        }
    }
    if (fclose(input) == EOF && error == 0) {
        error = EIO;
    }
    if (error != 0) {
        deque_destroy(items);
        errno = error;
        return 0;
    }
    return 1;
}

int replace_result_file(void)
{
    if (rename(TEMP_RESULT, RESULT_FILE) == 0) {
        return 1;
    }
    if (errno != EEXIST) {
        return 0;
    }

    FILE *backup = fopen(BACKUP_RESULT, "r");
    if (backup != NULL) {
        fclose(backup);
        errno = EEXIST;
        return 0;
    }
    if (errno != ENOENT) {
        return 0;
    }

    FILE *previous = fopen(RESULT_FILE, "r");
    if (previous == NULL) {
        return 0;
    }
    fgetc(previous);
    int read_error = ferror(previous);
    if (fclose(previous) == EOF || read_error) {
        errno = EIO;
        return 0;
    }
    if (rename(RESULT_FILE, BACKUP_RESULT) != 0) {
        return 0;
    }
    if (rename(TEMP_RESULT, RESULT_FILE) != 0) {
        int error = errno;
        if (rename(BACKUP_RESULT, RESULT_FILE) != 0) {
            return 0;
        }
        errno = error;
        return 0;
    }
    remove(BACKUP_RESULT);
    return 1;
}

int save_sort_result(deque *items, int (*sort)(deque *))
{
    if (return_size_of_deque(items) <= 0 || sort == NULL) {
        errno = EINVAL;
        return 0;
    }

    deque sorted = {0};
    if (!copy_deque(items, &sorted)) {
        return 0;
    }

    FILE *output = fopen(TEMP_RESULT, "wx");
    int error = 0;
    if (output == NULL) {
        error = errno;
    } else {
        if (!write_deque_row(output, items) || !sort(&sorted) ||
            !write_deque_row(output, &sorted)) {
            error = errno;
        }
        if (fclose(output) == EOF && error == 0) {
            error = EIO;
        }
        if (error == 0 && !replace_result_file()) {
            error = errno;
        }
        if (error != 0) {
            remove(TEMP_RESULT);
        }
    }

    if (error != 0) {
        deque_destroy(&sorted);
        errno = error;
        return 0;
    }
    deque_destroy(items);
    *items = sorted;
    return 1;
}

int show_saved_rows(char *filename)
{
    if (filename == NULL) {
        errno = EINVAL;
        return 0;
    }
    FILE *input = fopen(filename, "r");
    if (input == NULL) {
        return 0;
    }

    deque original = {0};
    deque sorted = {0};
    int has_line;
    int error = 0;
    if (!read_number_line(input, &original, &has_line) ||
        !read_number_line(input, &sorted, &has_line)) {
        error = errno;
    } else if (return_size_of_deque(&original) == 0 ||
               return_size_of_deque(&original) != return_size_of_deque(&sorted)) {
        error = EINVAL;
    } else {
        int ch;
        while ((ch = fgetc(input)) != EOF && isspace((unsigned char)ch)) {
        }
        if (ferror(input)) {
            error = EIO;
        } else if (ch != EOF) {
            error = EINVAL;
        }
    }
    if (fclose(input) == EOF && error == 0) {
        error = EIO;
    }
    if (error == 0 && (!write_deque_row(stdout, &original) ||
                       !write_deque_row(stdout, &sorted) || fflush(stdout) == EOF)) {
        error = EIO;
    }
    deque_destroy(&original);
    deque_destroy(&sorted);
    if (error != 0) {
        errno = error;
        return 0;
    }
    return 1;
}
