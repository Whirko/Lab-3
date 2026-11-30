#include "stack.h"

#include <stdio.h>
#include <stdlib.h>


void push(Node **address_of_stack_top, int new_value)
{
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return;

    new_node->value = new_value;
    new_node->next_node = *address_of_stack_top;

    *address_of_stack_top = new_node;
}

void pop(Node **address_of_stack_top)
{
    if (*address_of_stack_top == NULL)
        return;

    Node *old_top_node = *address_of_stack_top;

    *address_of_stack_top = old_top_node->next_node;

    free(old_top_node);
}

void print(Node *current_node)
{
    while (current_node != NULL)
    {
        printf("%d ", current_node->value);

        current_node = current_node->next_node;
    }

    printf("\n");
}

void clear(Node **address_of_stack_top)
{
    while (*address_of_stack_top != NULL)
    {
        pop(address_of_stack_top);
    }
}
