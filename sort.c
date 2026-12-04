#include "sort.h"

#include <stddef.h>

void insertion_sort(Node **address_of_stack_top)
{
    Node *unsorted_top = *address_of_stack_top;
    Node *sorted_top = NULL;

    while (unsorted_top != NULL)
    {
        Node *node_to_insert = unsorted_top;
        unsorted_top = unsorted_top->next_node;

        if (sorted_top == NULL ||
            node_to_insert->value < sorted_top->value)
        {
            node_to_insert->next_node = sorted_top;
            sorted_top = node_to_insert;
        }
        else
        {
            Node *current_node = sorted_top;

            while (current_node->next_node != NULL &&
                   current_node->next_node->value <= node_to_insert->value)
            {
                current_node = current_node->next_node;
            }

            node_to_insert->next_node = current_node->next_node;
            current_node->next_node = node_to_insert;
        }
    }

    *address_of_stack_top = sorted_top;
}

Node *split(Node *address_of_stack_top)
{
    if (address_of_stack_top == NULL || address_of_stack_top->next_node == NULL)
        return NULL;

    Node *slow = address_of_stack_top;
    Node *fast = address_of_stack_top->next_node;

    while (fast != NULL && fast->next_node != NULL)
    {
        slow = slow->next_node;
        fast = fast->next_node->next_node;
    }

    Node *right = slow->next_node;
    slow->next_node = NULL;

    return right;
}

Node *merge(Node *left, Node *right)
{
    if (left == NULL)
        return right;
    if (right == NULL)
        return left;

    Node *result = NULL;
    Node *tail = NULL;

    if (left->value <= right->value)
    {
        result = left;
        left = left->next_node;
    }
    else
    {
        result = right;
        right = right->next_node;
    }

    tail = result;

    while (left != NULL && right != NULL)
    {
        if (left->value <= right->value)
        {
            tail->next_node = left;
            left = left->next_node;
        }
        else
        {
            tail->next_node = right;
            right = right->next_node;
        }
        tail = tail->next_node;
    }

    if (left != NULL)
    {
        tail->next_node = left;
    }
    else
    {
        tail->next_node = right;
    }

    return result;
}

void merge_sort(Node **address_of_stack_top)
{
    if (*address_of_stack_top == NULL || (*address_of_stack_top)->next_node == NULL)
        return;

    Node *right = split(*address_of_stack_top);
    merge_sort(address_of_stack_top);
    merge_sort(&right);
    *address_of_stack_top = merge(*address_of_stack_top, right);
}
