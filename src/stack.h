#ifndef STACK_H
#define STACK_H

#define SUCCESS 0
#define FAIL 1

typedef struct stack_node {
    int data;
    struct stack_node *next;
} stack_node_t;

typedef struct stack {
    stack_node_t *top;
    int size;
} stack_ds_t;

void stack_init(stack_ds_t *stack);
int stack_push(stack_ds_t *stack, int value);
int stack_pop(stack_ds_t *stack, int *value);
void stack_destroy(stack_ds_t *stack);

#endif