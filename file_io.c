#include <stdio.h>
#include <string.h>

#include "file_io.h"


int file_read(char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return 0;

    int c;

    while ((c = fgetc(file)) != EOF)
    {
        putchar(c);
    }

    int success = !ferror(file);

    fclose(file);

    return success;
}

int file_write(char *filename, Node *stack_top,
               char *mode)
{
    FILE *file = fopen(filename, mode);

    if (file == NULL)
        return 0;

    if (strcmp(mode, "w") == 0)
        fprintf(file, "Исходные данные: ");
    else
        fprintf(file, "Данные после сортировки: ");

    print_to(file, stack_top);

    int success = !ferror(file);

    if (fclose(file) != 0)
        return 0;

    return success;
}