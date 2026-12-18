#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "argparse.h"
#include "file.h"
#include "graph.h"
#include "menu.h"

int main(int argc, char *argv[])
{
    switch (parse_arguments(argc, argv)) {
    case MODE_MENU:
        return run_menu();
    case MODE_FILE:
        if (!show_saved_rows(argv[2])) {
            fprintf(stderr, "Не удалось прочитать файл %s: %s\n", argv[2], strerror(errno));
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    case MODE_GRAPH:
        if (!build_sort_graph()) {
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    default:
        fprintf(stderr, "Использование: %s [-g | --file имя_файла]\n", argv[0]);
        return EXIT_FAILURE;
    }
}
