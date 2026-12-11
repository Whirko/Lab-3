#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "stack.h"
#include "sort.h"
#include "file_io.h"

void clear_input_buffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }

    if (c == EOF)
    {
        puts("\nВыход из программы.");
        exit(0);
    }
}

int read_row(Node **stack_top)
{
    char *input = NULL;
    size_t capacity = 0;
    long int tmp_element;
    int chars_c;

    if (getline(&input, &capacity, stdin) < 0)
    {
        free(input);
        clear_input_buffer();
        return 0;
    }

    input[strcspn(input, "\n")] = '\0';
    char *cursor = input;

    if (*cursor == '\0')
    {
        free(input);
        return 0;
    }

    while (*cursor)
    {
        if (sscanf(cursor, "%12ld%n", &tmp_element, &chars_c) != 1 ||
            tmp_element < INT_MIN || tmp_element > INT_MAX)
        {
            free(input);
            return 0;
        }

        cursor += chars_c;

        if (*cursor != '\0' && *cursor != ' ')
        {
            free(input);
            return 0;
        }

        if (!push(stack_top, (int)tmp_element))
        {
            puts("Ошибка с памятью");
            free(input);
            return 0;
        }

        while (*cursor == ' ')
            cursor++;
    }

    free(input);
    return 1;
}

void input_from_user(Node **stack_top)
{

    printf("Введите числа: ");

    while (1)
    {
        if (read_row(stack_top) == 1)
        {
            break;
        }

        clear(stack_top);

        if (feof(stdin))
        {
            puts("\nВыход из программы.");
            exit(0);
        }

        printf("Ошибка, повторите ввод: ");
    }
}

int get_choice_from_user(int *value)
{
    int number;
    char check;

    if (scanf("%d%c", &number, &check) != 2 || check != '\n')
    {
        clear_input_buffer();
        return 0;
    }
    if (0 > number || number > 2)
    {
        return 0;
    }
    *value = number;
    return 1;
}

int main(int argc, char *argv[])
{
    Node *stack_top = NULL;
    int choice;

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        if (!file_read(argv[2]))
        {
            puts("Ошибка чтения файла.");
            return 1;
        }

        return 0;
    }

    if (argc != 1)
    {
        puts("Некорректные аргументы.");
        return 1;
    }

    while (1)
    {
        puts("\n---------------------------------");
        puts("1) Сортировка прямым включением");
        puts("2) Сортировка слиянием");
        puts("0) Выход");

        printf("\nВыберите действие: ");

        if (!get_choice_from_user(&choice))
        {
            puts("Некорректный выбор.");
            continue;
        }

        if (choice == 0)
        {
            return 0;
        }

        input_from_user(&stack_top);
        reverse(&stack_top);

        printf("\n\nИсходные данные: ");
        print_to(stdout, stack_top);

        if (!file_write("result.txt", stack_top, "w"))
        {
            puts("Ошибка записи файла.");
            clear(&stack_top);
            continue;
        }

        switch (choice)
        {
        case 1:
            insertion_sort(&stack_top);
            break;

        case 2:
            merge_sort(&stack_top);
            break;
        }

        printf("\nДанные после сортировки: ");
        print_to(stdout, stack_top);

        if (!file_write("result.txt", stack_top, "a"))
        {
            puts("Ошибка записи файла.");
        }

        clear(&stack_top);
    }
}