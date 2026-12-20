# Structs and a Linked Stack in C

**School 21 Intensive · D10T07 · Elisei Lebedev**

This project uses C structs in two ways. The door manager sorts an array of records, keeping each ID paired with its status. The stack stores integers in a singly linked list and allocates one node per push.

[Browse the original solutions](https://github.com/eliseykrutoi/school21-c-structs-and-stack/tree/00fba1687f2170b1781dd30ae1e73c8e82a38df4) · [See the current source](https://github.com/eliseykrutoi/school21-c-structs-and-stack/tree/main/src)

## Build and run

Use a C11 compiler such as Clang or GCC and GNU Make. Run these commands from the repository root.

```sh
make
./build/Quest_1
make test
```

| Make target | Executable | Purpose |
| --- | --- | --- |
| `make door_struct` | `build/Quest_1` | Initialize the doors, close them and print the records in ascending ID order. |
| `make stack_test` | `build/Quest_3` | Build the stack test runner. Use `make test` to run it. |

Both programs run without input. Use `make clean` to remove the executables.

## Why test sorting separately?

The [door manager](./src/dmanager_module.c) closes every door before sorting. With every status set to zero, swapping only the IDs would produce the same output as swapping whole records. The revised [door module](./src/door_struct.c) lets the two operations run independently, so a test can sort mixed statuses and verify that each one stays with its ID.

## Stack behavior

The [stack](./src/stack.c) keeps a pointer to the top node and a count of the nodes it owns. Pushing 10 and then 20 makes 20 the next value to pop.

| Operation | Time | Effect |
| --- | --- | --- |
| `stack_push` | O(1) | Allocate a node before changing the top pointer. If allocation fails, the stack stays intact. |
| `stack_pop` | O(1) | Return the newest value and free its node. An empty stack or a missing output pointer leaves the stack unchanged. |
| `stack_destroy` | O(n) | Free the remaining nodes and reset the stack for reuse. |

## Verification

The [test runner](./src/stack_test.c) calls six tests through a table of function pointers. Each test starts with an empty stack. The runner cleans up after each test, including failures.

Both the standard build and a Clang build with AddressSanitizer and UndefinedBehaviorSanitizer passed all six tests. Additional local checks compared 20,000 stack operations against an array model, including 200 simulated allocation failures. All tracked nodes were released. A separate check compared 256 arrays of door records against a stable reference sort.

[Previous project · Modular Data Processing in C](https://github.com/eliseykrutoi/school21-c-modular-data-processing)
