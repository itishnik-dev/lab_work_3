#ifndef ARGPARSE_H
#define ARGPARSE_H

typedef enum program_mode {
    MODE_MENU,
    MODE_FILE,
    MODE_GRAPH,
    MODE_INVALID
} program_mode;

program_mode parse_arguments(int argc, char *argv[]);

#endif
