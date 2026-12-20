#include "stack.h"

#include <limits.h>
#include <stdlib.h>

void stack_init(stack_ds_t *stack) {
    if (stack == NULL) return;
    stack->top = NULL;
    stack->size = 0;
}

int stack_push(stack_ds_t *stack, int value) {
    if (stack == NULL || stack->size == INT_MAX) return FAIL;

    stack_node_t *node = malloc(sizeof *node);
    if (node == NULL) return FAIL;

    node->data = value;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return SUCCESS;
}

int stack_pop(stack_ds_t *stack, int *value) {
    if (stack == NULL || stack->top == NULL || value == NULL) return FAIL;

    stack_node_t *node = stack->top;
    *value = node->data;
    stack->top = node->next;
    stack->size--;
    free(node);
    return SUCCESS;
}

void stack_destroy(stack_ds_t *stack) {
    if (stack == NULL) return;

    while (stack->top != NULL) {
        stack_node_t *node = stack->top;
        stack->top = node->next;
        free(node);
    }
    stack->size = 0;
}
