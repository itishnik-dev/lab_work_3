#ifndef GRAPH_H
#define GRAPH_H

typedef struct graph_point {
    int size;          // Количество элементов в деке
    double bubble_ms;  // Время пузырьковой сортировки в мс
    double heap_ms;    // Время пирамидальной сортировки в мс
} graph_point;

// Точки передаются по возрастанию размера дека, имя файла — без расширения.
// Записывает result/<name>.svg. Возвращает 1 при успехе и 0 при ошибке.
int save_graph(const char *name, const graph_point points[], int count);

#endif
