#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>

typedef struct Maillonage{
  int age;
  int compteur [2][3];
  struct Maillonage *suivant;
} Maillon;
int main_age_data(const char *chemin);
int calculeage(int anneeaccident, int anneenaissance);
Maillon *rechercherage(Maillon *tete, int agechercher);
Maillon *ajouterage(Maillon *tete, int age);
Maillon *mettreAjoure(Maillon *tete, int age, int genre, int user_type);
Maillon *remplirListeAges(FILE *fichier);
int compterPourAge(Maillon *maillon, int filtreGenre, int filtreType);
void afficherDiez(float pourcentage);
void afficherPourcentages(Maillon *tete, int filtreGenre, int filtreType);

#endif
