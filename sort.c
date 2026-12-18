#include "sort.h"

int bubble_sort(deque *items)
{
    int size = return_size_of_deque(items);
    if (size < 0) {
        return 0;
    }

    deque pass = {0};
    for (int remaining = size; remaining > 1; remaining--) {
        int largest;
        if (!pop_forward(items, &largest)) {
            return free_on_error(&pass);
        }

        for (int i = 1; i < remaining; i++) {
            int next;
            if (!pop_forward(items, &next)) {
                return free_on_error(&pass);
            }
            int smaller = next;
            if (largest <= next) {
                smaller = largest;
                largest = next;
            }
            if (!push_backward(&pass, smaller)) {
                return free_on_error(&pass);
            }
        }

        if (!push_forward(items, largest)) {
            return free_on_error(&pass);
        }
        while (return_size_of_deque(&pass) > 0) {
            int value;
            if (!pop_backward(&pass, &value)) {
                return free_on_error(&pass);
            }
            if (!push_forward(items, value)) {
                return free_on_error(&pass);
            }
        }
    }
    return 1;
}

int sift_down(deque *items, int root, int heap_size)
{
    while (root < heap_size / 2) {
        int child = 2 * root + 1;
        int root_value;
        int child_value;
        if (!get_element_by_index(items, root, &root_value)) {
            return 0;
        }
        if (!get_element_by_index(items, child, &child_value)) {
            return 0;
        }

        if (child + 1 < heap_size) {
            int right_value;
            if (!get_element_by_index(items, child + 1, &right_value)) {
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
        if (!swap_elements_by_index(items, root, child)) {
            return 0;
        }
        root = child;
    }
    return 1;
}

int heap_sort(deque *items)
{
    int size = return_size_of_deque(items);
    if (size < 0) {
        return 0;
    }

    for (int root = size / 2 - 1; root >= 0; root--) {
        if (!sift_down(items, root, size)) {
            return 0;
        }
    }

    deque sorted = {0};
    for (int end = size - 1; end > 0; end--) {
        int maximum;
        if (!swap_elements_by_index(items, 0, end)) {
            return free_on_error(&sorted);
        }
        if (!pop_backward(items, &maximum)) {
            return free_on_error(&sorted);
        }
        if (!push_forward(&sorted, maximum)) {
            return free_on_error(&sorted);
        }
        if (!sift_down(items, 0, end)) {
            return free_on_error(&sorted);
        }
    }
    while (return_size_of_deque(&sorted) > 0) {
        int value;
        if (!pop_forward(&sorted, &value)) {
            return free_on_error(&sorted);
        }
        if (!push_backward(items, value)) {
            return free_on_error(&sorted);
        }
    }
    return 1;
}
