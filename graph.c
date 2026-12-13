#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"

int save_graph(const char *name, const graph_point points[], int count)
{
    if (name == NULL || name[0] == '\0' || strpbrk(name, "/\\:") != NULL ||
        points == NULL || count <= 0) {
        errno = EINVAL;
        fprintf(stderr, "Не указано корректное имя графика или нет данных.\n");
        return 0;
    }

    double max_time = 0;
    for (int i = 0; i < count; i++) {
        if (points[i].size < 0 || (i > 0 && points[i].size <= points[i - 1].size) ||
            !isfinite(points[i].bubble_ms) || points[i].bubble_ms < 0 ||
            !isfinite(points[i].heap_ms) || points[i].heap_ms < 0) {
            errno = EINVAL;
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

    int max_size = points[count - 1].size;
    if (max_size == 0) {
        max_size = 1;
    }
    if (max_time == 0) {
        max_time = 1;
    } else if (isnormal(max_time)) {
        // Округляем шаг шкалы вверх, например 2.68 мс до 3 мс.
        double unit = pow(10, floor(log10(max_time)) - 1);
        double limit = 4 * unit * ceil(max_time / (4 * unit));
        if (isfinite(limit) && limit >= max_time) {
            max_time = limit;
        }
    }

    char path[256];
    int length = snprintf(path, sizeof path, "result/%s.svg", name);
    if (length < 0 || length >= (int)sizeof path) {
        errno = EINVAL;
        fprintf(stderr, "Слишком длинное имя графика.\n");
        return 0;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть %s: %s\n", path, strerror(errno));
        return 0;
    }

    fprintf(file,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 900 500\" "
        "width=\"900\" height=\"500\" font-family=\"sans-serif\" font-size=\"14\" fill=\"#475569\">\n"
        "<rect width=\"900\" height=\"500\" fill=\"white\"/>\n"
        "<text x=\"80\" y=\"60\" text-anchor=\"middle\">мс</text>\n"
        "<text x=\"875\" y=\"455\">n</text>\n");

    // Общая шкала времени для обеих сортировок.
    for (int i = 0; i <= 4; i++) {
        int y = 450 - i * 90;
        fprintf(file, "<line x1=\"80\" y1=\"%d\" x2=\"840\" y2=\"%d\" stroke=\"#e2e8f0\"/>\n",
                y, y);
        fprintf(file, "<text x=\"68\" y=\"%d\" text-anchor=\"end\">%.3g</text>\n",
                y + 5, max_time * (i / 4.0));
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
        "<rect x=\"468\" y=\"31\" width=\"6\" height=\"6\" fill=\"%s\"/>\n"
        "<text x=\"497\" y=\"39\">Пирамидальная</text>\n"
        "</g>\n", blue, blue, orange, orange);

    int prev_x = 0, prev_bubble = 0, prev_heap = 0;
    int gap = 6;
    if (count > 14) {
        gap = 44;
    }
    int right = 900;
    for (int i = count - 1; i >= 0; i--) {
        int x = 80 + (int)(760.0 * points[i].size / max_size + 0.5);
        int bubble_y = 450 - (int)(points[i].bubble_ms / max_time * 360 + 0.5);
        int heap_y = 450 - (int)(points[i].heap_ms / max_time * 360 + 0.5);

        if (i < count - 1) {
            fprintf(file, "<path d=\"M%d %d L%d %d\" stroke=\"%s\" stroke-width=\"3\"/>\n",
                    x, bubble_y, prev_x, prev_bubble, blue);
            fprintf(file, "<path d=\"M%d %d L%d %d\" stroke=\"%s\" stroke-width=\"3\"/>\n",
                    x, heap_y, prev_x, prev_heap, orange);
        }
        prev_x = x;
        prev_bubble = bubble_y;
        prev_heap = heap_y;

        // При тесном расположении точек пропускаем только метки и подписи.
        int half_width = 4 * snprintf(NULL, 0, "%d", points[i].size);
        if (x + half_width < right) {
            fprintf(file, "<circle cx=\"%d\" cy=\"%d\" r=\"5\" fill=\"%s\"/>\n",
                    x, bubble_y, blue);
            fprintf(file, "<rect x=\"%d\" y=\"%d\" width=\"6\" height=\"6\" fill=\"%s\"/>\n",
                    x - 3, heap_y - 3, orange);
            fprintf(file, "<text x=\"%d\" y=\"477\" text-anchor=\"middle\">%d</text>\n",
                    x, points[i].size);
            right = x - half_width - gap;
        }
    }
    fprintf(file, "</svg>\n");

    int error = ferror(file);
    if (fclose(file) == EOF || error) {
        errno = EIO;
        fprintf(stderr, "Не удалось записать график в %s.\n", path);
        return 0;
    }
    return 1;
}
