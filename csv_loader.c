#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_loader.h"

#define TAILLE_LIGNE 256
#define NB_COLONNES 9

#define COL_ANNEE 0
#define COL_COLLISION 1
#define COL_VEHICULE 2
#define COL_TYPE_USAGER 4
#define COL_GRAVITE 5
#define COL_GENRE 6
#define COL_NAISSANCE 7
#define COL_TRAJET 8

const char *nom_colonne[NB_COLONNES] = {"year", "collision_id", "vehicle_id", "location", "user_type", "severity", "gender", "birth_year", "purpose"};
const long min_colonne[NB_COLONNES] = { 1, 0, 0, -32768, 0, 0, 0, 0, -128 };
const long max_colonne[NB_COLONNES] = { 9999, 99999999, 65535, 32767, 255, 255, 255, 65535, 127 };

// affiche une erreur sur le fichier (avec le numero de ligne si il est positif) puis arrete le programme
void erreur_fichier(const char *chemin, int numero_ligne, const char *message)
{
    if (numero_ligne > 0) {
        fprintf(stderr, "Erreur : %s, ligne %d : %s\n", chemin, numero_ligne, message);
    } else {
        fprintf(stderr, "Erreur : %s : %s\n", chemin, message);
    }
    exit(EXIT_FAILURE);
}

// verifie la premiere ligne : 9 colonnes separees par des ';' et la premiere s'appelle "year"
void verifier_entete(const char *ligne, const char *chemin)
{
    int nb_points_virgules = 0;
    int i;

    for (i = 0; ligne[i] != '\0'; i++) {
        if (ligne[i] == ';') {
            nb_points_virgules++;
        }
    }
    if (nb_points_virgules != NB_COLONNES - 1 || strncmp(ligne, "year;", 5) != 0) {
        erreur_fichier(chemin, 1, "en-tête invalide (il faut 9 colonnes séparées par des ';', la première est \"year\")");
    }
}

// lit les 9 nombres d'une ligne dans valeurs et verifie qu'ils sont dans les limites
void lire_ligne(const char *ligne, long valeurs[], const char *chemin, int numero_ligne)
{
    char reste;
    int nb_lus;
    int i;

    for (i = 0; ligne[i] != '\0'; i++) {
        if (ligne[i] == ' ' || ligne[i] == '\t') {
            erreur_fichier(chemin, numero_ligne, "ligne invalide (espace interdit)");
        }
    }

    nb_lus = sscanf(ligne, "%ld;%ld;%ld;%ld;%ld;%ld;%ld;%ld;%ld%c",
                    &valeurs[0], &valeurs[1], &valeurs[2], &valeurs[3], &valeurs[4],
                    &valeurs[5], &valeurs[6], &valeurs[7], &valeurs[8], &reste);
    if (nb_lus != NB_COLONNES) {
        erreur_fichier(chemin, numero_ligne, "ligne invalide (il faut exactement 9 nombres séparés par des ';')");
    }

    for (i = 0; i < NB_COLONNES; i++) {
        if (valeurs[i] < min_colonne[i] || valeurs[i] > max_colonne[i]) {
            fprintf(stderr, "Erreur : %s, ligne %d : colonne %d (%s) est hors limites\n",
                    chemin, numero_ligne, i + 1, nom_colonne[i]);
            exit(EXIT_FAILURE);
        }
    }
}

// range la ligne dans l'arbre : d'abord l'accident, puis le vehicule, puis la victime
void ajouter_ligne(ArbreAccidents *arbre, long valeurs[])
{
    long long cle = creer_cle((int)valeurs[COL_ANNEE], valeurs[COL_COLLISION]);
    int id_vehicule = (int)valeurs[COL_VEHICULE];
    int type_usager = (int)valeurs[COL_TYPE_USAGER];
    int trajet = (int)valeurs[COL_TRAJET];
    Accident *accident;
    Vehicule *vehicule;

    accident = chercher_accident(arbre, cle);
    if (accident == NULL) {
        accident = creer_accident(cle);
        inserer_accident(arbre, accident);
    }

    vehicule = chercher_vehicule(accident, id_vehicule);
    if (vehicule == NULL) {
        vehicule = ajouter_vehicule(accident, id_vehicule, trajet);
    }
    maj_trajet(vehicule, type_usager, trajet);

    ajouter_victime(vehicule, (int)valeurs[COL_NAISSANCE], type_usager,
                    (int)valeurs[COL_GRAVITE], (int)valeurs[COL_GENRE]);
}

// lit tout le fichier CSV ligne par ligne et construit l'arbre des accidents
void charger_csv(const char *chemin, ArbreAccidents *arbre)
{
    FILE *fichier;
    char ligne[TAILLE_LIGNE];
    long valeurs[NB_COLONNES];
    int numero_ligne = 0;

    initialiser_arbre(arbre);

    fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        erreur_fichier(chemin, 0, "impossible d'ouvrir le fichier");
    }

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        numero_ligne++;

        if (strchr(ligne, '\n') == NULL && !feof(fichier)) {
            erreur_fichier(chemin, numero_ligne, "ligne trop longue");
        }
        ligne[strcspn(ligne, "\r\n")] = '\0';

        if (numero_ligne == 1) {
            verifier_entete(ligne, chemin);
        } else if (ligne[0] != '\0') {
            lire_ligne(ligne, valeurs, chemin, numero_ligne);
            ajouter_ligne(arbre, valeurs);
        }
    }
    fclose(fichier);

    if (arbre->nombre == 0) {
        erreur_fichier(chemin, 0, "le fichier ne contient aucune donnée");
    }
}
