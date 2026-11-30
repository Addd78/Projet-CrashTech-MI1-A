#include <stdlib.h>
#include "avl.h"

/* Hauteur d'un nœud */
static int height(CrashNode *node)
{
    if (node == NULL)
        return 0;
    return node->height;
}
/* Recalcule la hauteur d'un nœud avec celle de ses deux fils */
static void update_height(CrashNode *node)
{
    int hl = height(node->left);
    int hr = height(node->right);

    if (hl > hr)
        node->height = hl + 1;
    else
        node->height = hr + 1;
}
