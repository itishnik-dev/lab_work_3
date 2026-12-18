#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"

int save_graph(graph_point points[], int count)
{
    if (points == NULL || count <= 0) {
        fprintf(stderr, "Нет данных для графика.\n");
        return 0;
    }

    double max_time = 0;
    for (int i = 0; i < count; i++) {
        int bubble_finite = isfinite(points[i].bubble_ms);
        int heap_finite = isfinite(points[i].heap_ms);
        if (points[i].size <= 0 || (i > 0 && points[i].size <= points[i - 1].size) ||
            !bubble_finite || points[i].bubble_ms < 0 ||
            !heap_finite || points[i].heap_ms < 0) {
            fprintf(stderr, "Некорректные данные в точке %d.\n", i + 1);
            return 0;
        }
        if (points[i].bubble_ms > max_time) {
            max_time = points[i].bubble_ms;
        }
        if (points[i].heap_ms > max_time) {
            max_time = points[i].heap_ms;
        }
    }

    if (max_time == 0) {
        max_time = 1;
    } else if (isnormal(max_time)) {
        double unit = pow(10, floor(log10(max_time)) - 1);
        double limit = 4 * unit * ceil(max_time / (4 * unit));
        int limit_finite = isfinite(limit);
        if (limit_finite && limit >= max_time) {
            max_time = limit;
        }
    }

    FILE *file = fopen(SORT_GRAPH_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть %s: %s\n", SORT_GRAPH_FILE, strerror(errno));
        return 0;
    }

    fprintf(file,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 900 525\" "
        "width=\"900\" height=\"525\" font-family=\"sans-serif\" font-size=\"14\" fill=\"#334155\">\n"
        "<title>Время сортировки дека</title>\n"
        "<rect width=\"900\" height=\"525\" fill=\"white\"/>\n"
        "<text x=\"80\" y=\"65\">Время, мс</text>\n"
        "<text x=\"460\" y=\"510\" text-anchor=\"middle\">Размер дека, n</text>\n");

    for (int i = 0; i <= 4; i++) {
        int y = 450 - i * 90;
        fprintf(file, "<line x1=\"80\" y1=\"%d\" x2=\"840\" y2=\"%d\" stroke=\"#e2e8f0\"/>\n",
                y, y);
        fprintf(file, "<text x=\"68\" y=\"%d\" text-anchor=\"end\">%.3g</text>\n",
                y + 5, max_time * i / 4.0);
    }
    fprintf(file, "<path d=\"M80 80 V450 H855\" fill=\"none\" stroke=\"#94a3b8\"/>\n");

    const char *blue = "#2563eb";
    const char *orange = "#c65313";
    fprintf(file,
        "<g font-size=\"16\" stroke-width=\"3\">\n"
        "<path d=\"M270 34 h32\" stroke=\"%s\"/>\n"
        "<circle cx=\"286\" cy=\"34\" r=\"5\" fill=\"%s\"/>\n"
        "<text x=\"312\" y=\"39\">Пузырьковая</text>\n"
        "<path d=\"M455 34 h32\" stroke=\"%s\"/>\n"
        "<rect x=\"468\" y=\"30\" width=\"8\" height=\"8\" fill=\"%s\"/>\n"
        "<text x=\"497\" y=\"39\">Пирамидальная</text>\n"
        "</g>\n", blue, blue, orange, orange);

    int max_size = points[count - 1].size;
    int prev_x = 0, prev_bubble = 0, prev_heap = 0;
    for (int i = 0; i < count; i++) {
        int x = 80 + (int)(760.0 * points[i].size / max_size + 0.5);
        int bubble_y = 450 - (int)(points[i].bubble_ms / max_time * 360 + 0.5);
        int heap_y = 450 - (int)(points[i].heap_ms / max_time * 360 + 0.5);

        if (i > 0) {
            fprintf(file, "<path d=\"M%d %d L%d %d\" stroke=\"%s\" stroke-width=\"3\"/>\n",
                    prev_x, prev_bubble, x, bubble_y, blue);
            fprintf(file, "<path d=\"M%d %d L%d %d\" stroke=\"%s\" stroke-width=\"3\"/>\n",
                    prev_x, prev_heap, x, heap_y, orange);
        }
        fprintf(file, "<circle cx=\"%d\" cy=\"%d\" r=\"5\" fill=\"%s\"/>\n",
                x, bubble_y, blue);
        fprintf(file, "<rect x=\"%d\" y=\"%d\" width=\"8\" height=\"8\" fill=\"%s\"/>\n",
                x - 4, heap_y - 4, orange);
        fprintf(file, "<text x=\"%d\" y=\"477\" text-anchor=\"middle\">%d</text>\n",
                x, points[i].size);
        prev_x = x;
        prev_bubble = bubble_y;
        prev_heap = heap_y;
    }
    fprintf(file, "</svg>\n");

    int write_error = ferror(file);
    int close_status = fclose(file);
    if (close_status == EOF || write_error) {
        fprintf(stderr, "Не удалось записать график в %s.\n", SORT_GRAPH_FILE);
        return 0;
    }
    return 1;
}
