#ifndef STACK_H
#define STACK_H

typedef struct Node {
    int value;
    struct Node *next_node;
} Node;

void push(Node **address_of_stack_top, int new_value);
void pop(Node **address_of_stack_top);
void print(Node *current_node);
void clear(Node **address_of_stack_top);

#endif