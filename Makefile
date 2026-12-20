CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
BUILD = build

.PHONY: all door_struct stack_test test clean
all: door_struct stack_test

door_struct: $(BUILD)/Quest_1
stack_test: $(BUILD)/Quest_3

$(BUILD)/Quest_1: src/dmanager_module.c src/door_struct.c src/door_struct.h
$(BUILD)/Quest_3: src/stack_test.c src/stack.c src/stack.h

$(BUILD)/Quest_1 $(BUILD)/Quest_3: Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD):
	mkdir -p $@

test: stack_test
	./$(BUILD)/Quest_3

clean:
	$(RM) $(BUILD)/Quest_1 $(BUILD)/Quest_3
