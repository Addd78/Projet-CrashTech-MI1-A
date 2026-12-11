#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "age_data.h"
#include "crash_data.h"
#include "year_data.h"

#ifdef _WIN32
#include <windows.h>
#endif

// affiche comment lancer le programme
static void afficher(const char *programme)
{
    fprintf(stderr, "Usage : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", programme);
}

// lance le mode demande (YEAR_DATA, AGE_DATA ou CRASH_DATA)
int main(int argc, char *argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    if (argc != 3) {
        afficher(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "CRASH_DATA") == 0) {
        lancer_crash_data(argv[2]);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        if (main_year(argv[2]) != 0) {
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "AGE_DATA") == 0) {
        if (main_age_data(argv[2]) != 0) {
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }

    fprintf(stderr, "Erreur : mode \"%s\" inconnu.\n", argv[1]);
    afficher(argv[0]);
    return EXIT_FAILURE;
}
