#include <stdio.h>
#include <stdlib.h>
#include "util.h"

// affiche l'erreur sur stderr puis arrete le programme
void erreur(const char *message)
{
    fprintf(stderr, "Erreur : %s\n", message);
    exit(EXIT_FAILURE);
}
