#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"
#include "sort.h"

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
    char input[256], *p = input;
    int tmp_element;
    int n;

    if (!fgets(input, sizeof(input), stdin))
        return 0;

    if (!strchr(input, '\n'))
    {
        clear_input_buffer();
        return 0;
    }

    for (int i = 0; input[i]; i++)
    {
        if (input[i] == '\n')
            input[i] = '\0';
    }

    if (*p == '\0')
    {
        return 0;
    }

    while (*p)
    {
        if (sscanf(p, "%d%n", &tmp_element, &n) != 1)
            return 0;

        p += n;

        if (*p && *p != ' ')
            return 0;

        push(stack_top, tmp_element);

        while (*p == ' ')
            p++;
    }
    
    return 1;
}

int input_from_user(Node **stack_top)
{

    printf("Введите числа: ");

    while (1)
    {
        if (read_row(stack_top) == 1)
        {
            break;
        }
        printf("Ошибка, повторите ввод: ");
        clear(stack_top);
    }

    return 1;
}

int get_int_from_user(void)
{
    int number;
    char check;

    if (scanf("%d%c", &number, &check) != 2)
    {
        clear_input_buffer();
        return -1;
    }
    if (check != '\n')
    {
        clear_input_buffer();
        return -1;
    }
    return number;
}

int main(void)
{
    Node *stack_top = NULL;
    int choice;

    while (1)
    {
        puts("\n---------------------------------");
        puts("1) Сортировка прямым включением");
        puts("2) Сортировка слиянием");
        puts("0 Выход");

        printf("\nВыберите действие: ");

        choice = get_int_from_user();

        if (choice == 0)
            break;

        if (choice != 1 && choice != 2)
        {
            puts("Некорректный выбор.");
            continue;
        }

        input_from_user(&stack_top);

        printf("\n\nИсходные данные: ");
        print(stack_top);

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
        print(stack_top);

        clear(&stack_top);
    }

    return 0;
}