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
/* Rééquilibre le nœud si besoin, renvoie la nouvelle racine du sous-arbre */
static CrashNode *rebalance(CrashNode *node)
{
    int balance;

    update_height(node);
    balance = height(node->left) - height(node->right);

    /* trop lourd à gauche */
    if (balance > 1) {
        if (height(node->left->left) < height(node->left->right))
            node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    /* trop lourd à droite */
    if (balance < -1) {
        if (height(node->right->right) < height(node->right->left))
            node->right = rotate_right(node->right);
        return rotate_left(node);
    }
    return node;
}
/* Met le nœud dans le sous-arbre, renvoie la nouvelle racine */
static CrashNode *insert_rec(CrashNode *root, CrashNode *node)
{
    if (root == NULL)
        return node;
    if (node->key < root->key)
        root->left = insert_rec(root->left, node);
    else
        root->right = insert_rec(root->right, node);
    return rebalance(root);
}
/* Crée un arbre vide */
void avl_init(CrashTree *tree)
{
    tree->root = NULL;
    tree->count = 0;
}
/* Cherche l'accident avec cette clé, renvoie NULL s'il existe pas */
CrashNode *avl_find(CrashTree *tree, long long key)
{
    CrashNode *cur = tree->root;

    while (cur != NULL) {
        if (key == cur->key)
            return cur;
        if (key < cur->key)
            cur = cur->left;
        else
            cur = cur->right;
    }
    return NULL;
}
/* Ajoute un accident (qui doit pas déjà être dans l'arbre) */
void avl_insert(CrashTree *tree, CrashNode *node)
{
    tree->root = insert_rec(tree->root, node);
    tree->count++;
}
/* Hauteur de l'arbre */
int avl_height(CrashTree *tree)
{
    return height(tree->root);
}
/* Vérifie un sous-arbre (parcours infixe), renvoie sa hauteur ou -1 s'il est pas valide */
static int check_rec(CrashNode *node, long long *last_key, int *count)
{
    int hl, hr, h;

    if (node == NULL)
        return 0;
    hl = check_rec(node->left, last_key, count);
    if (hl == -1 || node->key <= *last_key)
        return -1;
    *last_key = node->key;
    (*count)++;
    hr = check_rec(node->right, last_key, count);
    if (hr == -1 || hl - hr > 1 || hr - hl > 1)
        return -1;
    if (hl > hr)
        h = hl + 1;
    else
        h = hr + 1;
    if (node->height != h)
        return -1;
    return h;
}
/* Renvoie 1 si c'est bien un AVL valide, 0 sinon */
int avl_check(CrashTree *tree)
{
    long long last_key = -1;
    int count = 0;

    if (check_rec(tree->root, &last_key, &count) == -1)
        return 0;
    return count == tree->count;
}
/* Libère tous les nœuds d'un sous-arbre */
static void free_rec(CrashNode *node)
{
    if (node == NULL)
        return;
    free_rec(node->left);
    free_rec(node->right);
    crash_node_free(node);
}
/* Libère tout l'arbre et le remet à vide */
void avl_free(CrashTree *tree)
{
    free_rec(tree->root);
    tree->root = NULL;
    tree->count = 0;
}
