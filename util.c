#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "util.h"

/* Pour afficher un message d'erreur et quitter */
_Noreturn void die(const char *f, ...)
{
    va_list args;
    fprintf(stderr, "Erreur : ");
    va_start(args, f);
    vfprintf(stderr, f, args);
    va_end(args);
    fprintf(stderr, "\n");
    exit(EXIT_FAILURE);
}
