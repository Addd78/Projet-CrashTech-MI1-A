#ifndef AVL_H
#define AVL_H

#include "crash.h"

/* L'arbre AVL des accidents (rangés par clé) */
typedef struct {
    CrashNode *root;
    int count;
} CrashTree;
