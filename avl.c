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
/* Rotation à droite autour de y, renvoie la nouvelle racine */
static CrashNode *rotate_right(CrashNode *y)
{
    CrashNode *x = y->left;

    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
}
/* Rotation à gauche autour de x, renvoie la nouvelle racine */
static CrashNode *rotate_left(CrashNode *x)
{
    CrashNode *y = x->right;

    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
}
