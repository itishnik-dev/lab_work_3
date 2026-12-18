#ifndef DEQUE_H
#define DEQUE_H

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

int deque_destroy(deque *items);
int free_on_error(deque *items);

int push_forward(deque *items, int data);
int push_backward(deque *items, int data);
int pop_forward(deque *items, int *out_data);
int pop_backward(deque *items, int *out_data);
int return_size_of_deque(deque *items);
int get_element_by_index(deque *items, int index, int *out_data);
int swap_elements_by_index(deque *items, int first_index, int second_index);
int write_row(deque *items);

#endif
