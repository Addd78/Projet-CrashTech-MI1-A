#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"

// affiche comment lancer le programme
static void afficher(const char *programme)
{
    fprintf(stderr, "Usage : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", programme);
}

// lance le mode demande (pour l'instant seul CRASH_DATA est fait dans cette partie)
int main(int argc, char *argv[])
{
    if (argc != 3) {
        afficher(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "CRASH_DATA") == 0) {
        lancer_crash_data(argv[2]);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0 || strcmp(argv[1], "AGE_DATA") == 0) {
        fprintf(stderr, "Erreur : le mode %s n'est pas inclus dans cette partie du projet.\n", argv[1]);
        return EXIT_FAILURE;
    }

    fprintf(stderr, "Erreur : mode \"%s\" inconnu.\n", argv[1]);
    afficher(argv[0]);
    return EXIT_FAILURE;
}
