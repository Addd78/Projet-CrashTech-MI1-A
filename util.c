#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "util.h"

/* Pour afficher un message d'erreur et quitter */
_Noreturn void die(const char *msg)
{
    fprintf(stderr, "Erreur : %s\n", msg);
    exit(EXIT_FAILURE);
}
