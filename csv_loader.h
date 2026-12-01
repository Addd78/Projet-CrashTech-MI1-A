#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include "avl.h"

typedef struct {
    int rows;
    int vehicles;
} LoadStats;

void csv_load(const char *path, CrashTree *tree, LoadStats *stats);

#endif
