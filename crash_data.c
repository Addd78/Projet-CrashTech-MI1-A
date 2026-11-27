#include <stdio.h>
#include "avl.h"
#include "crash_data.h"
#include "csv_loader.h"

#define INPUT_LEN 64

/* Redemande tant que le nombre est pas bon (entre min et max), renvoie 0 si l'utilisateur tape q */
static int ask_number(const char *txt, long min, long max, long *out)
{
    char buf[INPUT_LEN];
    char extra;
    long value;

    while (1) {
        printf("%s", txt);
        if (fgets(buf, INPUT_LEN, stdin) == NULL || buf[0] == 'q')
            return 0;
        if (sscanf(buf, "%ld %c", &value, &extra) == 1 && value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("Saisie invalide : entrez un nombre entre %ld et %ld (q pour quitter).\n", min, max);
    }
}

/* Affiche un accident avec ses véhicules et leurs victimes */
static void print_crash(CrashNode *crash)
{
    int year = crash_key_year(crash->key);
    Vehicle *vehicle = crash->vehicles;
    Victim *victim;

    printf("\nAccident %d-%ld\n", year, crash_key_id(crash->key));
    while (vehicle != NULL) {
        printf("\nVéhicule %d - trajet : %s\n", vehicle->id, purpose_label(vehicle->purpose));
        victim = vehicle->victims;
        while (victim != NULL) {
            printf("  - %s, ", user_type_label(victim->user_type));
            /* âge = année de l'accident - année de naissance (0 = on sait pas) */
            if (victim->birth_year > 0 && victim->birth_year <= year)
                printf("%d ans, ", year - victim->birth_year);
            else
                printf("âge inconnu, ");
            printf("%s, %s\n", gender_label(victim->gender), severity_label(victim->severity));
            victim = victim->next;
        }
        vehicle = vehicle->next;
    }
    printf("\n");
}

/* Charge le fichier, puis affiche les accidents demandés jusqu'à ce qu'on tape q */
void crash_data_run(const char *csv_path)
{
    CrashTree tree;
    LoadStats stats;
    CrashNode *crash;
    long year, collision_id;

    csv_load(csv_path, &tree, &stats);
    if (tree.count == 1)
        printf("1 accident chargé.\n\n");
    else
        printf("%d accidents chargés.\n\n", tree.count);

    while (ask_number("Année (q pour quitter) : ", 1, 9999, &year)
           && ask_number("Identifiant : ", 0, CRASH_ID - 1, &collision_id)) {
        crash = avl_find(&tree, crash_make_key((int)year, collision_id));
        if (crash == NULL)
            printf("Aucun accident trouvé.\n\n");
        else
            print_crash(crash);
    }
    avl_free(&tree);
}
