#include "stack.h"

#include <limits.h>
#include <stdio.h>

static int test_push(stack_ds_t *stack) {
    if (stack_push(stack, 10) != SUCCESS || !stack->top || stack->top->data != 10 || stack->size != 1)
        return FAIL;
    stack_node_t *first = stack->top;
    if (stack_push(stack, 20) != SUCCESS || !stack->top || stack->top->data != 20 || stack->size != 2)
        return FAIL;
    return stack->top->next == first ? SUCCESS : FAIL;
}

static int test_pop(stack_ds_t *stack) {
    int value;
    if (stack_push(stack, 10) != SUCCESS || stack_push(stack, 20) != SUCCESS) return FAIL;
    if (stack_pop(stack, &value) != SUCCESS || value != 20 || stack->size != 1) return FAIL;
    if (stack_pop(stack, &value) != SUCCESS || value != 10 || stack->size != 0) return FAIL;
    return stack->top == NULL ? SUCCESS : FAIL;
}

static int test_empty(stack_ds_t *stack) {
    int value = 42;
    if (stack_pop(stack, &value) != FAIL || value != 42) return FAIL;
    return stack->top == NULL && stack->size == 0 ? SUCCESS : FAIL;
}

static int test_invalid_arguments(stack_ds_t *stack) {
    int value = 42;
    if (stack_push(NULL, 1) != FAIL || stack_pop(NULL, &value) != FAIL || value != 42) return FAIL;
    if (stack_push(stack, 7) != SUCCESS || stack_pop(stack, NULL) != FAIL) return FAIL;
    if (stack->size != 1 || stack_pop(stack, &value) != SUCCESS || value != 7) return FAIL;
    return SUCCESS;
}

static int test_reuse(stack_ds_t *stack) {
    if (stack_push(stack, 1) != SUCCESS || stack_push(stack, 2) != SUCCESS) return FAIL;
    stack_destroy(stack);
    if (stack->top != NULL || stack->size != 0) return FAIL;
    stack_destroy(stack);
    if (stack_push(stack, 3) != SUCCESS) return FAIL;
    int value;
    return stack_pop(stack, &value) == SUCCESS && value == 3 ? SUCCESS : FAIL;
}

static int test_extremes(stack_ds_t *stack) {
    const int values[] = {INT_MIN, 0, -1, -1, INT_MAX};
    size_t count = sizeof values / sizeof values[0];
    for (size_t i = 0; i < count; i++) {
        if (stack_push(stack, values[i]) != SUCCESS) return FAIL;
    }
    while (count > 0) {
        int value;
        if (stack_pop(stack, &value) != SUCCESS || value != values[count - 1]) return FAIL;
        count--;
    }
    return SUCCESS;
}

int main(void) {
    const struct {
        const char *name;
        int (*run)(stack_ds_t *);
    } tests[] = {{"test_push", test_push},
                 {"test_pop", test_pop},
                 {"test_empty", test_empty},
                 {"test_invalid_arguments", test_invalid_arguments},
                 {"test_reuse", test_reuse},
                 {"test_extremes", test_extremes}};

    int result = SUCCESS;
    for (size_t i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        stack_ds_t stack;
        stack_init(&stack);
        int status = tests[i].run(&stack);
        stack_destroy(&stack);
        printf("%s: %s\n", tests[i].name, status == SUCCESS ? "SUCCESS" : "FAIL");
        if (status != SUCCESS) result = FAIL;
    }
    if (result == SUCCESS) puts("All tests passed");
    return result;
}
