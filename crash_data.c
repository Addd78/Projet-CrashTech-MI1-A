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
