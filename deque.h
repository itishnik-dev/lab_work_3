#ifndef DEQUE_H
#define DEQUE_H

#include <stdio.h>

typedef struct deque_node {
    int data;
    struct deque_node *next;
    struct deque_node *prev;
} deque_node;

typedef struct deque {
    deque_node *head;
    deque_node *tail;
    int size_of_deque;
} deque;

// Удаляет все элементы дека.
int deque_destroy(deque *deque_pointer);

int push_forward(deque *deque_pointer, int data);
int push_backward(deque *deque_pointer, int data);
int pop_forward(deque *deque_pointer, int *out_data);
int pop_backward(deque *deque_pointer, int *out_data);
int return_size_of_deque(deque *deque_pointer);
int get_element_by_index(deque *deque_pointer, int index_of_search, int *out_data);
int swap_elements_by_index(deque *deque_pointer, int first_index, int second_index);
// Выводит элементы дека в строку и возвращает признак успешного вывода.
int write_row(deque *deque_pointer);

#endif
