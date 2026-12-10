#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

int push(Node **stack_top, int new_value)
{
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return 0;

    new_node->value = new_value;
    new_node->next_node = *stack_top;

    *stack_top = new_node;

    return 1;
}

int pop(Node **stack_top, int *value)
{
    if (*stack_top == NULL)
        return 0;

    Node *old_top_node = *stack_top;

    *value = old_top_node->value;

    *stack_top = old_top_node->next_node;

    free(old_top_node);

    return 1;
}

int peek(Node *stack_top, int *value)
{
    if (stack_top == NULL)
        return 0;

    *value = stack_top->value;

    return 1;
}

int is_empty(Node *stack_top)
{
    return stack_top == NULL;
}

size_t size(Node *stack_top)
{
    size_t count = 0;

    while (stack_top != NULL)
    {
        count++;
        stack_top = stack_top->next_node;
    }

    return count;
}

int move_top(Node **source_top, Node **destination_top)
{
    if (is_empty(*source_top))
        return 0;

    if (source_top == destination_top)
        return 1;

    Node *node = *source_top;

    *source_top = node->next_node;

    node->next_node = *destination_top;

    *destination_top = node;

    return 1;
}

void reverse(Node **stack_top)
{
    Node *tmp_stack = NULL;

    while (move_top(stack_top, &tmp_stack))
    {
    }

    *stack_top = tmp_stack;
}

void print_to(FILE *file, Node *current_node)
{
    while (current_node != NULL)
    {
        fprintf(file, "%d ", current_node->value);
        current_node = current_node->next_node;
    }

    fprintf(file, "\n");
}

void clear(Node **stack_top)
{
    int value;

    while (pop(stack_top, &value))
    {
    }
}
