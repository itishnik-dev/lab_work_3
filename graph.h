#ifndef GRAPH_H
#define GRAPH_H

#define SORT_GRAPH_FILE "sorting.svg"

typedef struct graph_point {
    int size;
    double bubble_ms;
    double heap_ms;
} graph_point;

int build_sort_graph(void);

int save_graph(graph_point points[], int count);

#endif
