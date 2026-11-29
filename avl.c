#include <stdlib.h>
#include "avl.h"

/* Hauteur d'un nœud */
static int height(CrashNode *node)
{
    if (node == NULL)
        return 0;
    return node->height;
}
