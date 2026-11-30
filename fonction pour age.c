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
    maillon->compteur[genre-1][user_type-1];
    return tete;
  }
   
    
}













