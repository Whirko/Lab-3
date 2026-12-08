#include <stddef.h>

#include "stack.h"
#include "sort.h"

int main(void)
{
    Node *stack_top = NULL;

    push(&stack_top, 10);
    push(&stack_top, 20);
    push(&stack_top, 30);
    push(&stack_top, 30980);
    push(&stack_top, 30121);
    push(&stack_top, 36540);
    push(&stack_top, 3120);
    push(&stack_top, 30980);
    push(&stack_top, 366666660);
    push(&stack_top, 312120);
    push(&stack_top, 303);
    push(&stack_top, 310);

    print(stack_top);

    insertion_sort(&stack_top);

    print(stack_top);

    return 0;
}