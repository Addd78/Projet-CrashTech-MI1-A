#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"
#include "crash_data.h"
#include "csv_loader.h"
#define INPUT_LEN 64

/* Lit une ligne sur stdin sans le retour à la ligne, renvoie 0 en fin de saisie */
static int read_line(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}
