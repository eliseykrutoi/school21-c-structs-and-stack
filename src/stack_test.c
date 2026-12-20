#include "stack.h"

#include <stdio.h>

int test_push(void) {
    int result = SUCCESS;
    stack_ds_t stack;

    stack_init(&stack);

    if (stack_push(&stack, 10) != SUCCESS) result = FAIL;
    if (result == SUCCESS && stack.top->data != 10) result = FAIL;
    if (result == SUCCESS && stack.size != 1) result = FAIL;

    if (result == SUCCESS && stack_push(&stack, 20) != SUCCESS) result = FAIL;
    if (result == SUCCESS && stack.top->data != 20) result = FAIL;
    if (result == SUCCESS && stack.size != 2) result = FAIL;

    stack_destroy(&stack);
    return result;
}

int test_pop(void) {
    int result = SUCCESS;
    stack_ds_t stack;
    int value = 0;

    stack_init(&stack);

    if (stack_pop(&stack, &value) != FAIL) result = FAIL;

    if (result == SUCCESS && stack_push(&stack, 10) != SUCCESS) result = FAIL;
    if (result == SUCCESS && stack_push(&stack, 20) != SUCCESS) result = FAIL;

    if (result == SUCCESS && stack_pop(&stack, &value) != SUCCESS) result = FAIL;
    if (result == SUCCESS && value != 20) result = FAIL;
    if (result == SUCCESS && stack.size != 1) result = FAIL;

    if (result == SUCCESS && stack_pop(&stack, &value) != SUCCESS) result = FAIL;
    if (result == SUCCESS && value != 10) result = FAIL;
    if (result == SUCCESS && stack.size != 0) result = FAIL;

    stack_destroy(&stack);
    return result;
}

int main(void) {
    int result = SUCCESS;

    if (test_push() != SUCCESS) {
        printf("test_push failed\n");
        result = FAIL;
    } else {
        printf("test_push: SUCCESS\n");
    }

    if (test_pop() != SUCCESS) {
        printf("test_pop failed\n");
        result = FAIL;
    } else {
        printf("test_pop: SUCCESS\n");
    }

    if (result == SUCCESS) {
        printf("All tests passed\n");
    }

    return result;
}