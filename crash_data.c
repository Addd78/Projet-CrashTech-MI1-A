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
/* Charge le CSV dans l'AVL puis affiche les accidents demandés (année, id) jusqu'à 'q' */
void crash_data_run(const char *csv_path)
{
    CrashTree tree;
    LoadStats stats;
    CrashNode *crash;
    long year, collision_id;

    csv_load(csv_path, &tree, &stats);
    printf("%zu accidents chargés.\n\n", tree.count);

    while (ask_number("Année (q pour quitter) : ", 1, 9999, &year) &&
           ask_number("Identifiant : ", 0, CRASH_ID - 1, &collision_id)) {
        crash = avl_find(&tree, crash_make_key(year, collision_id));
        if (crash == NULL)
            printf("Aucun accident trouvé.\n\n");
        else
            print_crash(crash);
    }
    avl_free(&tree);
}
/* Demande un nombre entre min et max (redemandé si invalide), renvoie 0 si l'utilisateur tape 'q' */
static int ask_number(const char *txt, long min, long max, long *out)
{
    char buf[INPUT_LEN];
    long value;

    for (;;) {
        printf("%s", txt);
        if (fgets(buf, sizeof buf, stdin) == NULL || buf[0] == 'q')
            return 0;
        if (sscanf(buf, "%ld", &value) == 1 && value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("Saisie invalide : entrez un nombre entre %ld et %ld (q pour quitter).\n", min, max);
    }
}
