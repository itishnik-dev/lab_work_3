#include <string.h>

#include "argparse.h"

program_mode parse_arguments(int argc, char *argv[])
{
    if (argc == 1) {
        return MODE_MENU;
    }
    if (argc == 2) {
        if (strcmp(argv[1], "-g") == 0) {
            return MODE_GRAPH;
        }
    }
    if (argc == 3) {
        if (strcmp(argv[1], "--file") == 0) {
            return MODE_FILE;
        }
    }
    return MODE_INVALID;
}
