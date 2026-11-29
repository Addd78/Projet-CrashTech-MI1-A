#ifndef AVL_H
#define AVL_H

#include "crash.h"

/* L'arbre AVL des accidents (rangés par clé) */
typedef struct {
    CrashNode *root;
    int count;
} CrashTree;
void avl_init(CrashTree *tree);
CrashNode *avl_find(CrashTree *tree, long long key);
void avl_insert(CrashTree *tree, CrashNode *node);
int avl_height(CrashTree *tree);
int avl_check(CrashTree *tree);
void avl_free(CrashTree *tree);

#endif
