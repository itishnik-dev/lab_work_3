#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "deque.h"
#include "file.h"
#include "menu.h"
#include "sort.h"

int read_line(char *prompt, char *line, int capacity)
{
    fputs(prompt, stdout);
    fflush(stdout);
    if (fgets(line, capacity, stdin) == NULL) {
        if (ferror(stdin)) {
            fprintf(stderr, "Ошибка чтения из терминала.\n");
        }
        return 0;
    }

    if (strchr(line, '\n') == NULL) {
        int next = getchar();
        if (next != EOF && next != '\n') {
            do {
                next = getchar();
            } while (next != '\n' && next != EOF);
            fprintf(stderr, "Слишком длинная строка.\n");
            return -1;
        }
    }
    return 1;
}

int read_int(char *prompt, int *value)
{
    char line[128];
    int status;

    while ((status = read_line(prompt, line, sizeof line)) != 0) {
        if (status < 0) {
            continue;
        }

        char *end;
        errno = 0;
        long number = strtol(line, &end, 10);
        if (end != line && errno != ERANGE && number >= INT_MIN && number <= INT_MAX) {
            while (isspace((unsigned char)*end)) {
                end++;
            }
            if (*end == '\0') {
                *value = (int)number;
                return 1;
            }
        }
        fprintf(stderr, "Введите одно целое число в диапазоне int.\n");
    }
    return 0;
}

int ask_to_repeat(void)
{
    int value;
    while (read_int("Повторить работу? (1 — меню, 0 — выход): ", &value)) {
        if (value == 0 || value == 1) {
            return value;
        }
        fprintf(stderr, "Введите 1 или 0.\n");
    }
    return 0;
}

int sort_and_report(deque *items, int (*sort)(deque *))
{
    if (return_size_of_deque(items) == 0) {
        fprintf(stderr, "Дек пуст. Сначала добавьте числа.\n");
        return 0;
    }
    if (!save_sort_result(items, sort)) {
        fprintf(stderr, "Не удалось выполнить сортировку и сохранить %s: %s\n",
                RESULT_FILE, strerror(errno));
        return 0;
    }
    printf("Исходный и отсортированный ряды сохранены в %s.\n", RESULT_FILE);
    return 1;
}

int run_menu(void)
{
    deque items = {0};
    puts("1. Добавить в начало\n"
         "2. Добавить в конец\n"
         "3. Удалить из начала\n"
         "4. Удалить из конца\n"
         "5. Узнать размер\n"
         "6. Получить элемент по индексу\n"
         "7. Поменять два элемента местами\n"
         "8. Вывести дек\n"
         "9. Очистить дек\n"
         "10. Сортировка пузырьком с сохранением\n"
         "11. Пирамидальная сортировка с сохранением\n"
         "12. Ввести ряд, отсортировать пузырьком и сохранить\n"
         "0. Выйти\n\n"
         "Индексы начинаются с 0.");

    int command;
    int running = 1;
    while (running) {
        if (!read_int("Команда: ", &command)) {
            break;
        }
        if (command == 0) {
            break;
        }

        int value;
        int first_index;
        int second_index;
        int success;

        switch (command) {
        case 1:
        case 2:
            if (!read_int("Число: ", &value)) {
                running = 0;
                break;
            }
            if (command == 1) {
                success = push_forward(&items, value);
            } else {
                success = push_backward(&items, value);
            }
            if (success) {
                puts("Элемент добавлен.");
            } else {
                fprintf(stderr, "Не удалось добавить элемент: %s\n", strerror(errno));
            }
            break;
        case 3:
        case 4:
            if (command == 3) {
                success = pop_forward(&items, &value);
            } else {
                success = pop_backward(&items, &value);
            }
            if (success) {
                printf("Удалённый элемент: %d\n", value);
            } else {
                fprintf(stderr, "Дек пуст.\n");
            }
            break;
        case 5:
            printf("Размер: %d\n", return_size_of_deque(&items));
            break;
        case 6:
            if (!read_int("Индекс: ", &first_index)) {
                running = 0;
                break;
            }
            if (get_element_by_index(&items, first_index, &value)) {
                printf("Элемент: %d\n", value);
            } else {
                fprintf(stderr, "Не удалось получить элемент. Проверьте индекс.\n");
            }
            break;
        case 7:
            if (!read_int("Первый индекс: ", &first_index)) {
                running = 0;
                break;
            }
            if (!read_int("Второй индекс: ", &second_index)) {
                running = 0;
                break;
            }
            if (swap_elements_by_index(&items, first_index, second_index)) {
                puts("Обмен выполнен.");
            } else {
                fprintf(stderr, "Не удалось обменять элементы. Проверьте индексы.\n");
            }
            break;
        case 8:
            if (return_size_of_deque(&items) == 0) {
                puts("Дек пуст.");
            } else {
                success = write_row(&items);
                putchar('\n');
                if (!success) {
                    fprintf(stderr, "Не удалось вывести дек: %s\n", strerror(errno));
                }
            }
            break;
        case 9:
            deque_destroy(&items);
            puts("Дек очищен.");
            break;
        case 10:
        case 11:
            if (command == 10) {
                success = sort_and_report(&items, bubble_sort);
            } else {
                success = sort_and_report(&items, heap_sort);
            }
            if (success) {
                running = ask_to_repeat();
            }
            break;
        case 12: {
            char line[4096];
            deque row = {0};
            int status = read_line("Введите целые числа через пробел: ", line, sizeof line);
            if (status == 0) {
                running = 0;
            } else if (status > 0) {
                if (!append_numbers(&row, line)) {
                    fprintf(stderr, "Не удалось прочитать ряд: %s\n", strerror(errno));
                } else if (sort_and_report(&row, bubble_sort)) {
                    running = ask_to_repeat();
                }
            }
            deque_destroy(&row);
            break;
        }
        default:
            fprintf(stderr, "Такой команды нет. Выберите число от 0 до 12.\n");
            break;
        }
    }

    deque_destroy(&items);
    if (ferror(stdin)) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
