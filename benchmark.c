#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "file.h"
#include "graph.h"
#include "sort.h"

int add_sort_time(deque *items, int (*sort)(deque *), double *total_ms)
{
    struct timespec start, finish;

    if (!timespec_get(&start, TIME_UTC)) {
        fprintf(stderr, "Не удалось запустить таймер.\n");
        return 0;
    }
    if (!sort(items)) {
        fprintf(stderr, "Не удалось отсортировать тестовый дек: %s\n", strerror(errno));
        return 0;
    }
    if (!timespec_get(&finish, TIME_UTC)) {
        fprintf(stderr, "Не удалось получить время окончания сортировки.\n");
        return 0;
    }

    double elapsed_ms = difftime(finish.tv_sec, start.tv_sec) * 1000.0
                        + (finish.tv_nsec - start.tv_nsec) / 1000000.0;
    if (elapsed_ms < 0) {
        fprintf(stderr, "Системное время изменилось во время замера.\n");
        return 0;
    }
    *total_ms += elapsed_ms;
    return 1;
}

int measure_file(char *filename, graph_point *point)
{
    deque bubble = {0};
    deque heap = {0};
    int success = 0;

    if (!read_test_file(filename, &bubble)) {
        fprintf(stderr, "Не удалось прочитать %s: %s\n", filename, strerror(errno));
    } else if (return_size_of_deque(&bubble) != point->size) {
        fprintf(stderr, "В %s ожидалось %d чисел, найдено %d.\n",
                filename, point->size, return_size_of_deque(&bubble));
    } else if (!copy_deque(&bubble, &heap)) {
        fprintf(stderr, "Не удалось скопировать дек: %s\n", strerror(errno));
    } else {
        success = add_sort_time(&bubble, bubble_sort, &point->bubble_ms);
        if (success) {
            success = add_sort_time(&heap, heap_sort, &point->heap_ms);
        }
    }

    deque_destroy(&bubble);
    deque_destroy(&heap);
    return success;
}

int build_sort_graph(void)
{
    graph_point points[10] = {0};
    const int count = sizeof points / sizeof points[0];

    for (int i = 0; i < count; i++) {
        char filename[32];
        points[i].size = (i + 1) * 100;
        snprintf(filename, sizeof filename, "data/n%d.txt", points[i].size);
        if (!measure_file(filename, &points[i])) {
            return 0;
        }
        printf("n = %d, пузырьковая: %.3f мс, пирамидальная: %.3f мс\n",
               points[i].size, points[i].bubble_ms, points[i].heap_ms);
    }

    if (!save_graph(points, count)) {
        return 0;
    }
    printf("График сохранён в %s\n", SORT_GRAPH_FILE);
    return 1;
}
