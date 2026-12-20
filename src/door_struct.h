#ifndef DOOR_STRUCT_H
#define DOOR_STRUCT_H

#include <stddef.h>

struct door {
    int id;
    int status;
};

void close_doors(struct door *doors, size_t count);
void sort_doors(struct door *doors, size_t count);

#endif
