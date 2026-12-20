#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "door_struct.h"

#define DOORS_COUNT 15
#define MAX_ID_SEED 10000

void initialize_doors(struct door* doors);
void print_doors(const struct door* doors, int count);

int main(void) {
    struct door doors[DOORS_COUNT];

    initialize_doors(doors);
    close_doors(doors, DOORS_COUNT);
    sort_doors(doors, DOORS_COUNT);
    print_doors(doors, DOORS_COUNT);

    return 0;
}

void print_doors(const struct door* doors, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d, %d\n", doors[i].id, doors[i].status);
    }
}

void initialize_doors(struct door* doors) {
    srand(time(0));

    int seed = rand() % MAX_ID_SEED;
    for (int i = 0; i < DOORS_COUNT; i++) {
        doors[i].id = (i + seed) % DOORS_COUNT;
        doors[i].status = rand() % 2;
    }
}
