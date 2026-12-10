#include <stdio.h>
#include <time.h>

#include "stack.h"
#include "sort.h"

int main(void)
{
    const char *files[] = {
        "test_data/data100.txt",
        "test_data/data200.txt",
        "test_data/data500.txt",
        "test_data/data1000.txt",
        "test_data/data2000.txt",
        "test_data/data5000.txt"};

    puts("n,insertion_ms,merge_ms");

    for (int i = 0; i < 6; i++)
    {
        FILE *file = fopen(files[i], "r");
        Node *insertion = NULL;
        Node *merge = NULL;
        int number;
        int count = 0;

        while (fscanf(file, "%d", &number) == 1)
        {
            push(&insertion, number);
            push(&merge, number);
            count++;
        }

        fclose(file);

        clock_t start = clock();
        insertion_sort(&insertion);
        double insertion_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        merge_sort(&merge);
        double merge_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        printf("%d,%.6f,%.6f\n", count, insertion_ms, merge_ms);

        clear(&insertion);
        clear(&merge);
    }

    return 0;
}