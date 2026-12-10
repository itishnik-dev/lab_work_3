#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "deque.h"
#include "sort.h"

static int read_int(const char *prompt, int *value)
{
    char line[128];

    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int next;
            do {
                next = getchar();
            } while (next != '\n' && next != EOF);
            puts("Слишком длинная строка. Введите одно целое число.");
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
        puts("Введите одно целое число в диапазоне int.");
    }
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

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
         "10. Сортировка пузырьком\n"
         "11. Пирамидальная сортировка\n"
         "0. Выйти\n\n"
         "Индексы начинаются с 0.");

    int command;
    while (read_int("Команда: ", &command) && command != 0) {
        int value;
        int first_index;
        int second_index;
        int success;

        switch (command) {
        case 1:
        case 2:
            if (!read_int("Число: ", &value)) {
                goto cleanup;
            }
            if (command == 1) {
                success = push_forward(&items, value);
            } else {
                success = push_backward(&items, value);
            }
            if (success) {
                puts("Элемент добавлен.");
            } else {
                puts("Не удалось добавить элемент.");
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
                puts("Дек пуст.");
            }
            break;
        case 5:
            printf("Размер: %d\n", return_size_of_deque(&items));
            break;
        case 6:
            if (!read_int("Индекс: ", &first_index)) {
                goto cleanup;
            }
            if (get_element_by_index(&items, first_index, &value)) {
                printf("Элемент: %d\n", value);
            } else {
                puts("Не удалось получить элемент. Проверьте индекс.");
            }
            break;
        case 7:
            if (!read_int("Первый индекс: ", &first_index) ||
                !read_int("Второй индекс: ", &second_index)) {
                goto cleanup;
            }
            if (swap_elements_by_index(&items, first_index, second_index)) {
                puts("Обмен выполнен.");
            } else {
                puts("Не удалось обменять элементы. Проверьте индексы.");
            }
            break;
        case 8:
            if (return_size_of_deque(&items) == 0) {
                fputs("Дек пуст.", stdout);
                write_row(&items);
            } else {
                success = write_row(&items);
                putchar('\n');
                if (!success) {
                    puts("Не удалось вывести дек целиком.");
                }
            }
            break;
        case 9:
            if (deque_destroy(&items)) {
                puts("Дек очищен.");
            } else {
                puts("Не удалось очистить дек.");
            }
            break;
        case 10:
        case 11:
            if (command == 10) {
                success = bubble_sort(&items);
            } else {
                success = heap_sort(&items);
            }
            if (success) {
                puts("Сортировка выполнена.");
            } else {
                puts("Не удалось отсортировать дек.");
            }
            break;
        default:
            puts("Такой команды нет. Выберите число от 0 до 11.");
            break;
        }
    }

cleanup:
    if (!deque_destroy(&items)) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
