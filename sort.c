#include "sort.h"

int bubble_sort(deque *deque_pointer)
{
    if (deque_pointer == NULL) {
        return 0;
    }

    int size = return_size_of_deque(deque_pointer);
    for (int unsorted_size = size; unsorted_size > 1; unsorted_size--) {
        int current = 0;
        if (!pop_forward(deque_pointer, &current)) {
            return 0;
        }

        // Большее из двух чисел оставляем для следующего сравнения.
        for (int i = 1; i < unsorted_size; i++) {
            int next = 0;
            if (!pop_forward(deque_pointer, &next)) {
                return 0;
            }

            int smaller = next;
            if (current <= next) {
                smaller = current;
                current = next;
            }
            if (!push_backward(deque_pointer, smaller)) {
                return 0;
            }
        }

        if (!push_backward(deque_pointer, current)) {
            return 0;
        }

        // Переносим уже отсортированные числа обратно в конец дека.
        for (int i = unsorted_size; i < size; i++) {
            if (!pop_forward(deque_pointer, &current) ||
                !push_backward(deque_pointer, current)) {
                return 0;
            }
        }
    }
    return 1;
}

int sift_down(deque *deque_pointer, int root, int heap_size)
{
    while (root < heap_size / 2) {
        int child = 2 * root + 1;
        int child_value = 0;
        int root_value = 0;

        if (!get_element_by_index(deque_pointer, child, &child_value) ||
            !get_element_by_index(deque_pointer, root, &root_value)) {
            return 0;
        }

        if (child + 1 < heap_size) {
            int right_value = 0;
            if (!get_element_by_index(deque_pointer, child + 1, &right_value)) {
                return 0;
            }
            if (right_value > child_value) {
                child++;
                child_value = right_value;
            }
        }

        if (root_value >= child_value) {
            break;
        }
        if (!swap_elements_by_index(deque_pointer, root, child)) {
            return 0;
        }
        root = child;
    }
    return 1;
}

int heap_sort(deque *deque_pointer)
{
    if (deque_pointer == NULL) {
        return 0;
    }

    int size = return_size_of_deque(deque_pointer);

    // Строим пирамиду от последнего родителя к корню.
    for (int root = size / 2 - 1; root >= 0; root--) {
        if (!sift_down(deque_pointer, root, size)) {
            return 0;
        }
    }

    // Ставим максимум в конец и восстанавливаем уменьшенную пирамиду.
    for (int end = size - 1; end > 0; end--) {
        if (!swap_elements_by_index(deque_pointer, 0, end) ||
            !sift_down(deque_pointer, 0, end)) {
            return 0;
        }
    }
    return 1;
}
