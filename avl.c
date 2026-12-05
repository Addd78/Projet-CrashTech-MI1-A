#include <stdlib.h>
#include "avl.h"

// renvoie le plus grand des deux nombres
static int plus_grand(int a, int b)
{
    if (a > b) {
        return a;
    }
    return b;
}

// renvoie la hauteur d'un noeud (0 si le noeud n'existe pas)
static int hauteur_noeud(Accident *noeud)
{
    if (noeud == NULL) {
        return 0;
    }
    return noeud->hauteur;
}

// recalcule la hauteur d'un noeud a partir de ses deux fils
static void maj_hauteur(Accident *noeud)
{
    noeud->hauteur = 1 + plus_grand(hauteur_noeud(noeud->gauche), hauteur_noeud(noeud->droite));
}

// rotation a droite : le fils gauche monte, renvoie le nouveau noeud du haut
static Accident *rotation_droite(Accident *haut)
{
    Accident *nouveau_haut = haut->gauche;

    haut->gauche = nouveau_haut->droite;
    nouveau_haut->droite = haut;
    maj_hauteur(haut);
    maj_hauteur(nouveau_haut);
    return nouveau_haut;
}

// rotation a gauche : le fils droit monte, renvoie le nouveau noeud du haut
static Accident *rotation_gauche(Accident *haut)
{
    Accident *nouveau_haut = haut->droite;

    haut->droite = nouveau_haut->gauche;
    nouveau_haut->gauche = haut;
    maj_hauteur(haut);
    maj_hauteur(nouveau_haut);
    return nouveau_haut;
}

// reequilibre le noeud si un cote est trop haut, renvoie le noeud qui doit etre en haut
static Accident *reequilibrer(Accident *noeud)
{
    int equilibre;

    maj_hauteur(noeud);
    equilibre = hauteur_noeud(noeud->gauche) - hauteur_noeud(noeud->droite);

    if (equilibre > 1) {
        if (hauteur_noeud(noeud->gauche->gauche) < hauteur_noeud(noeud->gauche->droite)) {
            noeud->gauche = rotation_gauche(noeud->gauche);
        }
        return rotation_droite(noeud);
    }

    if (equilibre < -1) {
        if (hauteur_noeud(noeud->droite->droite) < hauteur_noeud(noeud->droite->gauche)) {
            noeud->droite = rotation_droite(noeud->droite);
        }
        return rotation_gauche(noeud);
    }

    return noeud;
}

// place le nouvel accident dans le sous-arbre, renvoie le noeud du haut de ce sous-arbre
static Accident *inserer_rec(Accident *racine, Accident *nouveau)
{
    if (racine == NULL) {
        return nouveau;
    }

    if (nouveau->cle < racine->cle) {
        racine->gauche = inserer_rec(racine->gauche, nouveau);
    } else {
        racine->droite = inserer_rec(racine->droite, nouveau);
    }

    return reequilibrer(racine);
}

// prepare un arbre vide
void initialiser_arbre(ArbreAccidents *arbre)
{
    arbre->racine = NULL;
    arbre->nombre = 0;
}

// cherche l'accident qui a cette cle, renvoie NULL s'il n'est pas dans l'arbre
Accident *chercher_accident(ArbreAccidents *arbre, long long cle)
{
    Accident *courant = arbre->racine;

    while (courant != NULL) {
        if (cle == courant->cle) {
            return courant;
        }
        if (cle < courant->cle) {
            courant = courant->gauche;
        } else {
            courant = courant->droite;
        }
    }
    return NULL;
}

// ajoute un accident dans l'arbre (il ne doit pas deja y etre)
void inserer_accident(ArbreAccidents *arbre, Accident *accident)
{
    arbre->racine = inserer_rec(arbre->racine, accident);
    arbre->nombre++;
}

// renvoie la hauteur de l'arbre
int hauteur_arbre(ArbreAccidents *arbre)
{
    return hauteur_noeud(arbre->racine);
}

// verifie que les cles arrivent dans l'ordre croissant en parcourant l'arbre de gauche a droite
static int cles_triees(Accident *noeud, long long *cle_precedente)
{
    if (noeud == NULL) {
        return 1;
    }
    if (!cles_triees(noeud->gauche, cle_precedente)) {
        return 0;
    }
    if (noeud->cle <= *cle_precedente) {
        return 0;
    }
    *cle_precedente = noeud->cle;
    return cles_triees(noeud->droite, cle_precedente);
}

// verifie que chaque noeud est equilibre et que sa hauteur est juste
static int est_equilibre(Accident *noeud)
{
    int hauteur_gauche;
    int hauteur_droite;
    int difference;

    if (noeud == NULL) {
        return 1;
    }
    hauteur_gauche = hauteur_noeud(noeud->gauche);
    hauteur_droite = hauteur_noeud(noeud->droite);
    difference = hauteur_gauche - hauteur_droite;
    if (difference > 1 || difference < -1) {
        return 0;
    }
    if (noeud->hauteur != 1 + plus_grand(hauteur_gauche, hauteur_droite)) {
        return 0;
    }
    if (!est_equilibre(noeud->gauche)) {
        return 0;
    }
    return est_equilibre(noeud->droite);
}

// compte les noeuds d'un sous-arbre
static int compter_noeuds(Accident *noeud)
{
    if (noeud == NULL) {
        return 0;
    }
    return 1 + compter_noeuds(noeud->gauche) + compter_noeuds(noeud->droite);
}

// renvoie 1 si l'arbre est un AVL valide, 0 sinon
int verifier_arbre(ArbreAccidents *arbre)
{
    long long cle_precedente = -1;

    if (!cles_triees(arbre->racine, &cle_precedente)) {
        return 0;
    }
    if (!est_equilibre(arbre->racine)) {
        return 0;
    }
    return compter_noeuds(arbre->racine) == arbre->nombre;
}

// libere tous les noeuds d'un sous-arbre
static void liberer_rec(Accident *noeud)
{
    if (noeud == NULL) {
        return;
    }
    liberer_rec(noeud->gauche);
    liberer_rec(noeud->droite);
    liberer_accident(noeud);
}

// libere tout l'arbre et le remet a vide
void liberer_arbre(ArbreAccidents *arbre)
{
    liberer_rec(arbre->racine);
    arbre->racine = NULL;
    arbre->nombre = 0;
}
