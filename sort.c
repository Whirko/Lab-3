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

void merge_sort(Node **address_of_stack_top)
{
}
