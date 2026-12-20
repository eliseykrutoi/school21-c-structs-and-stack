#include "stack.h"

#include <stdlib.h>

static stack_node_t *create_node(int value, stack_node_t *next) {
    stack_node_t *node = malloc(sizeof(stack_node_t));

    if (node != NULL) {
        node->data = value;
        node->next = next;
    }

    return node;
}

void stack_init(stack_ds_t *stack) {
    stack->top = NULL;
    stack->size = 0;
}

int stack_push(stack_ds_t *stack, int value) {
    int error = 0;
    stack_node_t *node = create_node(value, stack->top);

    if (node == NULL) {
        error = 1;
    } else {
        stack->top = node;
        stack->size++;
    }

    return error ? FAIL : SUCCESS;
}

int stack_pop(stack_ds_t *stack, int *value) {
    int error = 0;

    if (stack->top == NULL) {
        error = 1;
    } else {
        stack_node_t *temp = stack->top;
        *value = temp->data;
        stack->top = temp->next;
        stack->size--;
        free(temp);
    }

    return error ? FAIL : SUCCESS;
}

void stack_destroy(stack_ds_t *stack) {
    stack_node_t *current = stack->top;

    while (current != NULL) {
        stack_node_t *next = current->next;
        free(current);
        current = next;
    }

    stack->top = NULL;
    stack->size = 0;
}