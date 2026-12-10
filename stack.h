#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdio.h>

typedef struct Node
{
    int value;
    struct Node *next_node;
} Node;

int push(Node **stack_top, int new_value);
int pop(Node **stack_top, int *value);
int peek(Node *stack_top, int *value);
int is_empty(Node *stack_top);
size_t size(Node *stack_top);
int move_top(Node **source_top, Node **destination_top);
void reverse(Node **stack_top);
void print_to(FILE *file, Node *current_node);
void clear(Node **stack_top);

#endif