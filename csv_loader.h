#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include "avl.h"

/* Lit le fichier CSV et met tous les accidents dans l'arbre.*/
void csv_load(const char *path, CrashTree *tree);

#endif
