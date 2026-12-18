#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

#include "deque.h"

int push_forward(deque *items, int data)
{
    if (items == NULL) {
        errno = EINVAL;
        return 0;
    }
    if (items->size_of_deque == INT_MAX) {
        errno = ERANGE;
        return 0;
    }
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        errno = ENOMEM;
        return 0;
    }

    new_node->data = data;
    new_node->next = items->head;
    new_node->prev = NULL;

    if (items->head == NULL) {
        items->tail = new_node;
    } else {
        items->head->prev = new_node;
    }
    items->head = new_node;

    items->size_of_deque++;

    return 1;
}

int push_backward(deque *items, int data)
{
    if (items == NULL) {
        errno = EINVAL;
        return 0;
    }
    if (items->size_of_deque == INT_MAX) {
        errno = ERANGE;
        return 0;
    }
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        errno = ENOMEM;
        return 0;
    }

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = items->tail;

    if (items->tail == NULL) {
        items->head = new_node;
    } else {
        items->tail->next = new_node;
    }
    items->tail = new_node;

    items->size_of_deque++;

    return 1;
}

int pop_forward(deque *items, int *out_data)
{
    if (items == NULL || out_data == NULL) {
        errno = EINVAL;
        return 0;
    }
    deque_node *old_head = items->head;
    if (old_head == NULL) {
        errno = ENOENT;
        return 0;
    }

    *out_data = old_head->data;
    items->head = old_head->next;
    if (items->head == NULL) {
        items->tail = NULL;
    } else {
        items->head->prev = NULL;
    }
    free(old_head);

    items->size_of_deque--;

    return 1;
}

int pop_backward(deque *items, int *out_data)
{
    if (items == NULL || out_data == NULL) {
        errno = EINVAL;
        return 0;
    }
    deque_node *old_tail = items->tail;
    if (old_tail == NULL) {
        errno = ENOENT;
        return 0;
    }
    *out_data = old_tail->data;
    items->tail = old_tail->prev;

    if (items->tail == NULL) {
        items->head = NULL;
    } else {
        items->tail->next = NULL;
    }
    free(old_tail);

    items->size_of_deque--;

    return 1;
}

int return_size_of_deque(deque *items)
{
    if (items == NULL) {
        errno = EINVAL;
        return -1;
    }
    return items->size_of_deque;
}

int write_row(deque *items)
{
    if (items == NULL) {
        errno = EINVAL;
        return 0;
    }
    int current_size = items->size_of_deque;
    int output_failed = 0;
    if (current_size == 0) {
        output_failed = puts("") == EOF;
    }
    int current_num = 0;
    for (int i = 0; i < current_size; i++) {
        if (!pop_forward(items, &current_num)) {
            return 0;
        }
        if (!output_failed) {
            output_failed = printf("%d ", current_num) < 0;
        }
        if (!push_backward(items, current_num)) {
            return 0;
        }
    }
    if (output_failed) {
        errno = EIO;
        return 0;
    }
    if (fflush(stdout) == EOF) {
        errno = EIO;
        return 0;
    }
    return 1;
}

int deque_destroy(deque *items)
{
    if (items == NULL) {
        errno = EINVAL;
        return 0;
    }
    int current_len = items->size_of_deque;
    int removed_value = 0;
    for (int i = 0; i < current_len; i++) {
        if (!pop_backward(items, &removed_value)) {
            return 0;
        }
    }
    return 1;
}

int free_on_error(deque *items)
{
    int error = errno;
    deque_destroy(items);
    errno = error;
    return 0;
}

int get_element_by_index(deque *items, int index, int *out_data)
{
    if (items == NULL || out_data == NULL) {
        errno = EINVAL;
        return 0;
    }
    int size = return_size_of_deque(items);
    if (index < 0 || index >= size) {
        errno = ERANGE;
        return 0;
    }

    deque temp = {0};
    int value;
    for (int i = 0; i <= index; i++) {
        if (!pop_forward(items, &value)) {
            return free_on_error(&temp);
        }
        if (!push_backward(&temp, value)) {
            return free_on_error(&temp);
        }
    }
    *out_data = value;

    while (return_size_of_deque(&temp) > 0) {
        if (!pop_backward(&temp, &value)) {
            return free_on_error(&temp);
        }
        if (!push_forward(items, value)) {
            return free_on_error(&temp);
        }
    }
    return 1;
}

int swap_elements_by_index(deque *items, int first_index, int second_index)
{
    if (items == NULL) {
        errno = EINVAL;
        return 0;
    }
    if (first_index > second_index) {
        int temp = first_index;
        first_index = second_index;
        second_index = temp;
    }
    int size = return_size_of_deque(items);
    if (first_index < 0 || second_index >= size) {
        errno = ERANGE;
        return 0;
    }
    if (first_index == second_index) {
        return 1;
    }

    deque temp = {0};
    int first = 0, second = 0, value;
    for (int i = 0; i <= second_index; i++) {
        if (!pop_forward(items, &value)) {
            return free_on_error(&temp);
        }
        if (i == first_index) {
            first = value;
        } else if (i == second_index) {
            second = value;
        } else if (!push_backward(&temp, value)) {
            return free_on_error(&temp);
        }
    }

    for (int i = second_index; i >= 0; i--) {
        if (i == second_index) {
            value = first;
        } else if (i == first_index) {
            value = second;
        } else if (!pop_backward(&temp, &value)) {
            return free_on_error(&temp);
        }
        if (!push_forward(items, value)) {
            return free_on_error(&temp);
        }
    }
    return 1;
}
