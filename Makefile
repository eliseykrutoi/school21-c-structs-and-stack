CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

SRC_DIR = src
BUILD_DIR = build

.PHONY: all door_struct stack_test clean

all: door_struct stack_test

door_struct: $(BUILD_DIR)/Quest_1

$(BUILD_DIR)/Quest_1: $(SRC_DIR)/dmanager_module.o $(SRC_DIR)/door_struct.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

stack_test: $(BUILD_DIR)/Quest_3

$(BUILD_DIR)/Quest_3: $(SRC_DIR)/stack_test.o $(SRC_DIR)/stack.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(SRC_DIR)/*.o
	rm -rf $(BUILD_DIR)