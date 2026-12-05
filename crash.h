#ifndef CRASH_H
#define CRASH_H

#define FACTEUR_CLE 100000000LL

typedef struct Victime {
    int annee_naissance;
    int type_usager;
    int gravite;
    int genre;
    struct Victime *suivante;
} Victime;

typedef struct Vehicule {
    int id;
    int trajet;
    int a_conducteur;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    long long cle;
    int hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

long long creer_cle(int annee, long id_collision);
int annee_de_cle(long long cle);
long id_de_cle(long long cle);

Accident *creer_accident(long long cle);
void liberer_accident(Accident *accident);

Vehicule *chercher_vehicule(Accident *accident, int id);
Vehicule *ajouter_vehicule(Accident *accident, int id, int trajet);
void maj_trajet(Vehicule *vehicule, int type_usager, int trajet);

void ajouter_victime(Vehicule *vehicule, int annee_naissance, int type_usager, int gravite, int genre);

const char *texte_usager(int type_usager);
const char *texte_genre(int genre);
const char *texte_gravite(int gravite);
const char *texte_trajet(int trajet);

#endif
