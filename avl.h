#ifndef AVL_H
#define AVL_H

#include "crash.h"

typedef struct {
    Accident *racine;
    int nombre;
} ArbreAccidents;

void initialiser_arbre(ArbreAccidents *arbre);
Accident *chercher_accident(ArbreAccidents *arbre, long long cle);
void inserer_accident(ArbreAccidents *arbre, Accident *accident);
int hauteur_arbre(ArbreAccidents *arbre);
int verifier_arbre(ArbreAccidents *arbre);
void liberer_arbre(ArbreAccidents *arbre);

#endif
