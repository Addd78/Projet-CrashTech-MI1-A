#include <stdio.h>
#include "avl.h"
#include "crash_data.h"
#include "csv_loader.h"

#define TAILLE_SAISIE 64

// redemande jusqu'a avoir un nombre entre minimum et maximum, renvoie 0 si l'utilisateur tape q
static int demander_nombre(const char *question, long minimum, long maximum, long *resultat)
{
    char saisie[TAILLE_SAISIE];
    char reste;
    long nombre;
    int nb_lus;

    while (1) {
        printf("%s", question);

        if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL || saisie[0] == 'q') {
            return 0;
        }

        nb_lus = sscanf(saisie, "%ld %c", &nombre, &reste);
        if (nb_lus == 1 && nombre >= minimum && nombre <= maximum) {
            *resultat = nombre;
            return 1;
        }
        printf("Saisie invalide : entrez un nombre entre %ld et %ld (q pour quitter).\n", minimum, maximum);
    }
}

// affiche l'age de la victime (annee de l'accident moins annee de naissance)
static void afficher_age(int annee, int annee_naissance)
{
    int age = annee - annee_naissance;

    if (annee_naissance <= 0 || annee_naissance > annee) {
        printf("âge inconnu");
    } else if (age == 1) {
        printf("1 an");
    } else {
        printf("%d ans", age);
    }
}

// affiche une victime sur une ligne
static void afficher_victime(Victime *victime, int annee)
{
    printf("  - %s, ", texte_usager(victime->type_usager));
    afficher_age(annee, victime->annee_naissance);
    printf(", %s, %s\n", texte_genre(victime->genre), texte_gravite(victime->gravite));
}

// affiche un vehicule puis toutes ses victimes
static void afficher_vehicule(Vehicule *vehicule, int annee)
{
    Victime *victime = vehicule->victimes;

    printf("\nVéhicule %d - trajet : %s\n", vehicule->id, texte_trajet(vehicule->trajet));
    while (victime != NULL) {
        afficher_victime(victime, annee);
        victime = victime->suivante;
    }
}

// affiche un accident avec ses vehicules et leurs victimes
static void afficher_accident(Accident *accident)
{
    int annee = annee_de_cle(accident->cle);
    Vehicule *vehicule = accident->vehicules;

    printf("\nAccident %d-%ld\n", annee, id_de_cle(accident->cle));
    while (vehicule != NULL) {
        afficher_vehicule(vehicule, annee);
        vehicule = vehicule->suivant;
    }
    printf("\n");
}

// charge le fichier puis affiche les accidents demandes jusqu'a ce que l'utilisateur tape q
void lancer_crash_data(const char *chemin_csv)
{
    ArbreAccidents arbre;
    Accident *accident;
    long annee;
    long id_collision;

    charger_csv(chemin_csv, &arbre);
    if (arbre.nombre == 1) {
        printf("1 accident chargé.\n\n");
    } else {
        printf("%d accidents chargés.\n\n", arbre.nombre);
    }

    while (1) {
        if (!demander_nombre("Année (q pour quitter) : ", 1, 9999, &annee)) {
            break;
        }
        if (!demander_nombre("Identifiant : ", 0, FACTEUR_CLE - 1, &id_collision)) {
            break;
        }

        accident = chercher_accident(&arbre, creer_cle((int)annee, id_collision));
        if (accident == NULL) {
            printf("Aucun accident trouvé.\n\n");
        } else {
            afficher_accident(accident);
        }
    }

    liberer_arbre(&arbre);
}
