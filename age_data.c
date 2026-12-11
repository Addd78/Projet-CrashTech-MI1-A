#include "age_data.h"
#include <stdlib.h>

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
  Maillon *nouveau = calloc(1, sizeof(Maillon));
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
  maillon->compteur[genre-1][user_type-1]+=1;
  return tete;   
}



Maillon *remplirListeAges(FILE *fichier)
{
    Maillon *tete = NULL;
    char ligne[256];
    int nbValeurs;
    // Passer la première ligne, qui contient les noms des colonnes
    fgets(ligne, sizeof(ligne), fichier);
    
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int anneeAccident, typeUsager, genre, anneeNaissance;

        nbValeurs = sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d", &anneeAccident, &typeUsager ,&genre, &anneeNaissance);

        if (nbValeurs != 4) {
            printf("Erreur lecture d'une ligne.\n");
            return NULL;
        }

        if ((genre == 1 || genre == 2) && typeUsager >= 1 && typeUsager <= 3 && anneeNaissance > 0 && anneeNaissance <= anneeAccident) {
            int age = calculeage(anneeAccident, anneeNaissance);
            Maillon *resultat = mettreAjoure(tete, age, genre, typeUsager);

            if (resultat == NULL) {
                printf("Impossible d'enregistrer une personne.\n");
                return NULL;
            }

            tete = resultat;
        }
    }

    return tete;
}
  
int compterPourAge(Maillon *maillon, int filtreGenre, int filtreType)
{
    int nombre = 0;

    for (int type = 1; type <= 3; type++) {
        if (filtreType == 0 || filtreType == type) {
            if (filtreGenre == 0 || filtreGenre == 1) {
                nombre += maillon->compteur[0][type - 1];
            }

            if (filtreGenre == 0 || filtreGenre == 2) {
                nombre += maillon->compteur[1][type - 1];
            }
        }
    }

    return nombre;
}

void afficherDiez(float pourcentage){

    int nombreDiez = (int)(pourcentage/ 0.2f+ 0.5f);

    for (int i = 0; i < nombreDiez; i++) {
        printf("#");
    }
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
    for(int age=0;age<150; age++){ 
      courant = rechercherage(tete,age);
      if (courant != NULL) {
          int nombre = compterPourAge(courant, filtreGenre, filtreType);
          pourcentage = 100.0f * nombre / total;

          printf("%3d ans : %6.2f %% ", courant->age, pourcentage);
          afficherDiez(pourcentage);
          printf("\n");
          
          courant = courant->suivant;
      }
    }
}



int main_age_data(const char *chemin){
    FILE *fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return 1;
    }

    Maillon *tete = remplirListeAges(fichier);
    fclose(fichier);

    if (tete == NULL) {
        printf("Aucune donnee chargee.\n");
        return 1;
    }
    int a, b;
    char c;
    while (1) {
        printf("\nGenre: 0 = tous, 1 = hommes, 2 = femmes, -1 = quitter\n");
        if (scanf("%d%c", &a,&c) != 2 || c!='\n') {
            printf("mauvais choix\n");
            break;
        }
        if (scanf("%d", &a) == -1 ) {
          
            break;
        }
        if (a < 0 || a > 2) {
            printf("mauvais choix\n");
            continue;
        }

        printf("Type: 0 = tous, 1 = conducteur, 2 = passager, 3 = pieton\n");
        if (scanf("%d%c", &b,&c) != 2 || c!='\n') {
            printf("mauvais choix");
            break;
        }
        if (b < 0 || b > 3) {
            printf("mauvais choix\n");
            continue;
        }

        afficherPourcentages(tete, a, b);
    }

    while (tete != NULL) {
        Maillon *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }

    return 0;
}
