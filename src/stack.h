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

// Initialize a new stack before its first use.
void stack_init(stack_ds_t *stack);
// On failure, neither operation changes the stack or the output value.
int stack_push(stack_ds_t *stack, int value);
int stack_pop(stack_ds_t *stack, int *value);
// Release every node and leave the stack ready for reuse.
void stack_destroy(stack_ds_t *stack);

#endif
