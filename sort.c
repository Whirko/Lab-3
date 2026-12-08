#include "sort.h"

#include <stddef.h>

void insertion_sort(Node **stack_top)
{
    Node *sorted_top = NULL;
    Node *temporary_top = NULL;

    int value;
    int sorted_value;

    while (pop(stack_top, &value))
    {

        while (peek(sorted_top, &sorted_value) &&
               sorted_value <= value)
        {
            move_top(&sorted_top, &temporary_top);
        }

        push(&sorted_top, value);

        while (!is_empty(temporary_top))
        {
            move_top(&temporary_top, &sorted_top);
        }
    }

    *stack_top = sorted_top;
}

Node *split(Node **stack_top, size_t count)
{
    Node *right = NULL;
    Node *temporary_top = NULL;

    for (size_t i = 0; i < count / 2; i++)
    {
        move_top(stack_top, &temporary_top);
    }

    right = *stack_top;
    *stack_top = NULL;

    while (!is_empty(temporary_top))
    {
        move_top(&temporary_top, stack_top);
    }

    return right;
}

Node *merge(Node *left, Node *right)
{
    Node *temporary_top = NULL;
    Node *result = NULL;

    int left_value;
    int right_value;

    while (peek(left, &left_value) &&
           peek(right, &right_value))
    {
        if (left_value <= right_value)
        {
            move_top(&left, &temporary_top);
        }
        else
        {
            move_top(&right, &temporary_top);
        }
    }

    while (!is_empty(left))
    {
        move_top(&left, &temporary_top);
    }

    while (!is_empty(right))
    {
        move_top(&right, &temporary_top);
    }

    while (!is_empty(temporary_top))
    {
        move_top(&temporary_top, &result);
    }

    return result;
}

void merge_sort(Node **stack_top)
{
    size_t count = size(*stack_top);

    if (count <= 1)
        return;

    Node *right = split(stack_top, count);

    merge_sort(stack_top);
    merge_sort(&right);

    *stack_top = merge(*stack_top, right);
}