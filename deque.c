#include <stdlib.h>
#include <stdio.h>
#include "deque.h"

//если 1 - опреация удалась иначе 0
int push_forward(deque *deque_pointer, int data) {
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return 0;
    }

    new_node->data = data;
    new_node->next = deque_pointer->head;
    new_node->prev = NULL;

    if (deque_pointer->head == NULL) {
        deque_pointer->tail = new_node;
    } else {
        deque_pointer->head->prev = new_node;
    }
    deque_pointer->head = new_node;

    deque_pointer->size_of_deque += 1;

    return 1;
}

// Возвращает 1 при успехе или 0, если не удалось выделить память.
int push_backward(deque *deque_pointer, int data) {
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return 0;
    }

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = deque_pointer->tail;

    if (deque_pointer->tail == NULL) {
        deque_pointer->head = new_node;
    } else {
        deque_pointer->tail->next = new_node;
    }
    deque_pointer->tail = new_node;

    deque_pointer->size_of_deque += 1;

    return 1;
}


int pop_forward(deque *deque_pointer, int *out_data) {
    deque_node *old_head = deque_pointer->head;
    if (old_head == NULL) {
        return 0;
    }

    *out_data = old_head->data;
    deque_pointer->head = old_head->next;
    if (deque_pointer->head == NULL) {
        deque_pointer->tail = NULL;
    } else {
        deque_pointer->head->prev = NULL;
    }
    free(old_head);

    deque_pointer->size_of_deque -= 1;

    return 1;
}
int pop_backward(deque *deque_pointer, int *out_data) {
    deque_node *old_tail = deque_pointer->tail;
    if (old_tail == NULL) {
        return 0;
    }
    *out_data = old_tail->data;
    deque_pointer->tail = old_tail->prev;

    if (deque_pointer->tail == NULL) {
        deque_pointer->head = NULL;
    } else {
        deque_pointer->tail->next = NULL;
    }
    free(old_tail);

    deque_pointer->size_of_deque -= 1;

    return 1;
}

int return_size_of_deque(deque *deque_pointer) {
    return deque_pointer->size_of_deque;
}



int get_element_by_index(deque *deque_pointer, int index_of_search, int *out_data) {
    if (deque_pointer == NULL || out_data == NULL ||
        index_of_search < 0 || index_of_search >= return_size_of_deque(deque_pointer)) {
        return 0;
    }
    deque additional_deque = {0};
    int current_number = 0;
    for (int i = 0; i <= index_of_search; i++) 
    {
        if (!pop_forward(deque_pointer, &current_number)) 
        {
            return 0;
        }
        if (!push_backward(&additional_deque, current_number))
        {
            return 0;
        }
        if (i == index_of_search)
        {
            *out_data = current_number;
        }
    }

    for (int i = 0; i <= index_of_search; i++)
    {
        if (!pop_backward(&additional_deque, &current_number)) 
        {
            return 0;
        }
        if (!push_forward(deque_pointer, current_number))
        {
            return 0;
        }
    }
    return 1;
}
int write_row(deque *deque_pointer) {
    if (deque_pointer == NULL) 
    {
        return 0;
    }
    int current_size = deque_pointer->size_of_deque;
    if (current_size == 0) 
    {

        puts("");
        return 1;
    }
    int current_num = 0;
    for (int i = 0; i < current_size; i++)
    {
        if (!pop_forward(deque_pointer, &current_num)) {
            return 0;
        }
        printf("%d ", current_num);
        if (!push_backward(deque_pointer, current_num)) {
            return 0;
        }
    }
    return 1;
}

int deque_destroy(deque *deque_pointer) {
    if (deque_pointer == NULL) {
        return 0;
    }
    int current_len = deque_pointer->size_of_deque;
    int removed_value = 0;
    for (int i = 0; i < current_len; i++) {
        if (!pop_backward(deque_pointer, &removed_value)) {
            return 0;
        }
    }
    return 1;
}

int swap_elements_by_index(deque *deque_pointer, int first_index, int second_index) {
    if (deque_pointer == NULL) {
        return 0;
    } 
    if (first_index > second_index) {
        int buffer = second_index;
        second_index = first_index;
        first_index = buffer;
    }
    int length_of_deque = deque_pointer->size_of_deque;
    if (first_index < 0 || second_index < 0 || 
        second_index >= length_of_deque || first_index >= length_of_deque)  
        {
            return 0;
        }
    if (first_index == second_index)
    {
        return 1;
    }
    deque additional_deque = {0};
    int buffer = 0;
    int buffer_first = 0;
    int buffer_second = 0;
    for (int i = 0; i <= second_index; i++)
    {
        if (i == first_index)
        {
            if (!pop_forward(deque_pointer, &buffer_first))
            {
                return 0;
            }
            continue;
        }
        if (i == second_index)
        {
            if (!pop_forward(deque_pointer, &buffer_second))
            {
                return 0;
            }
            continue;
        }
        if (!pop_forward(deque_pointer, &buffer))
            {
                return 0;
            }
        if (!push_backward(&additional_deque, buffer))
            {
                return 0;
            }
    }

    for (int i = second_index; i >= 0; i--)
    {
        if (i == first_index)
        {
            if (!push_forward(deque_pointer, buffer_second))
            {
                return 0;
            }
            continue;
        }
        if (i == second_index)
        {
            if (!push_forward(deque_pointer, buffer_first))
            {
                return 0;
            }
            continue;
        }

        if (!pop_backward(&additional_deque, &buffer))
            {
                return 0;
            }
        if (!push_forward(deque_pointer, buffer))
            {
                return 0;
            }
    }
    return 1;
}