#include <stddef.h>

#include "stack.h"
#include "sort.h"

int main(void)
{
    Node *stack_top = NULL;

    push(&stack_top, 10);
    push(&stack_top, 20);
    push(&stack_top, 30);

    print(stack_top);

    merge_sort(&stack_top);

    print(stack_top);

    return 0;
}