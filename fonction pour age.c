#include <stdio.h>
#include <stdlib.h>

typedef struct Maillonage{
  int age;
  int compteur [2][3];
  struct Maillonage *suivant;
} Maillon;

int calculeage(int anneeaccident,int anneenaissance){
  int age =0;
  age=anneeaccident-anneenaissance;
  return age;
}


Maillon *rechercherage(Maillon *tete, int agechercher){
  Maillon * recherche =tete;
  while (recherche!=NULL){
    if(recherche->age==agechercher){
      return recherche;
    }
    recherche = recherche->suivant;
  }
  return NULL;
}


Maillon *ajouterage(Maillon *tete,int age){
  Maillon *nouveau = malloc(sizeof(Maillon));
  if(nouveau==NULL){
    return NULL;
  }
  nouveau->age=age;
  nouveau->suivant=tete;
  return nouveau;
}

Maillon *mettreAjoure(Maillon* tete, int age, int genre, int user_type){
  if (user_type < 1 || user_type >3){
    return NULL;
  }
  if (genre < 1 || genre >2){
    return NULL;
  }
Maillon * maillon = rechercherage(tete ,age);
  if(maillon == NULL){
    maillon= ajouterage(tete,age);
    if(maillon==NULL){
      return NULL;
    }
    tete =maillon;
  }
  maillon->compteur[genre-1][user_type-1]+=1
  return tete;   
}

int compterPourAge(Maillon *maillon, int filtreGenre, int filtreType)
{
    int nombre = 0;

    for (int genre = 1; genre <= 2; genre++) {
        if (filtreGenre != 0 && filtreGenre != genre) {
            continue;
        }

        for (int type = 1; type <= 3; type++) {
            if (filtreType != 0 && filtreType != type) {
                continue;
            }

            nombre += maillon->compteur[genre - 1][type - 1];
        }
    }

    return nombre;
}

void afficherPourcentages(Maillon *tete, int filtreGenre, int filtreType){
    
    int total = 0;
    Maillon *courant = tete;
    float pourcentage;

    
    while (courant != NULL) {
        total = total + compterPourAge(courant, filtreGenre, filtreType);
        courant = courant->suivant;
    }

    if (total == 0) {
        printf("personne ne correspond aux filtres.\n");
        return;
    }

   
    courant = tete;

    while (courant != NULL) {
        int nombre = compterPourAge(courant, filtreGenre, filtreType);
        pourcentage = 100.0f * nombre / total;

        printf("%d ans : %.2f % \n", courant->age, pourcentage);
        courant = courant->suivant;
    }
}














