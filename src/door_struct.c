#include "door_struct.h"

void close_doors(struct door *doors, size_t count) {
    for (size_t i = 0; i < count; i++) {
        doors[i].status = 0;
    }
}

void sort_doors(struct door *doors, size_t count) {
    for (size_t end = count; end > 1; end--) {
        int swapped = 0;
        for (size_t i = 1; i < end; i++) {
            if (doors[i - 1].id > doors[i].id) {
                struct door temp = doors[i - 1];
                doors[i - 1] = doors[i];
                doors[i] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}
