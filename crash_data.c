#include <stdio.h>
#include "avl.h"
#include "crash_data.h"
#include "csv_loader.h"

#define INPUT_SIZE 64     /* taille max de ce que l'utilisateur peut taper */
/* Pose la question jusqu'à avoir un nombre entre min et max, et le range dans *result.*/
static int ask_number(const char *question, long min, long max, long *result)
{
    char text[INPUT_SIZE];   /* ce que l'utilisateur a tapé */
    char extra_char;         /* sert juste à repérer du texte après le nombre */
    long number;
    int nb_read;

    while (1) {
        printf("%s", question);

        /* fgets renvoie NULL si on ne peut plus lire (Ctrl+D) : on quitte aussi */
        if (fgets(text, INPUT_SIZE, stdin) == NULL || text[0] == 'q')
            return 0;

        /* On essaie de lire un nombre, puis un caractère.*/
        nb_read = sscanf(text, "%ld %c", &number, &extra_char);
        if (nb_read == 1 && number >= min && number <= max) {
            *result = number;
            return 1;
        }
        printf("Saisie invalide : entrez un nombre entre %ld et %ld (q pour quitter).\n", min, max);
    }
}
/* Affiche l'âge de la victime (année de l'accident - année de naissance) */
static void print_age(int year, int birth_year)
{
    int age = year - birth_year;

    /* 0 = année de naissance inconnue (une naissance après l'accident n'a pas de sens non plus) */
    if (birth_year <= 0 || birth_year > year)
        printf("âge inconnu");
    else if (age == 1)
        printf("1 an");
    else
        printf("%d ans", age);
}

/* Affiche une victime sur une ligne */
static void print_victim(Victim *victim, int year)
{
    printf("  - %s, ", user_type_label(victim->user_type));
    print_age(year, victim->birth_year);
    printf(", %s, %s\n", gender_label(victim->gender), severity_label(victim->severity));
}

/* Affiche un véhicule, puis toutes ses victimes */
static void print_vehicle(Vehicle *vehicle, int year)
{
    Victim *victim = vehicle->victims;

    printf("\nVéhicule %d - trajet : %s\n", vehicle->id, purpose_label(vehicle->purpose));
    while (victim != NULL) {
        print_victim(victim, year);
        victim = victim->next;
    }
}

/* Affiche un accident avec ses véhicules et leurs victimes */
static void print_crash(CrashNode *crash)
{
    int year = crash_key_year(crash->key);
    Vehicle *vehicle = crash->vehicles;

    printf("\nAccident %d-%ld\n", year, crash_key_id(crash->key));
    while (vehicle != NULL) {
        print_vehicle(vehicle, year);
        vehicle = vehicle->next;
    }
    printf("\n");
}
/* Charge le fichier, puis affiche les accidents demandés jusqu'à ce qu'on tape q */
void crash_data_run(const char *csv_path)
{
    CrashTree tree;
    CrashNode *crash;
    long year;
    long collision_id;

    csv_load(csv_path, &tree);
    if (tree.count == 1)
        printf("1 accident chargé.\n\n");
    else
        printf("%d accidents chargés.\n\n", tree.count);

    while (1) {
        /* si l'utilisateur tape q à une des deux questions, on sort de la boucle */
        if (!ask_number("Année (q pour quitter) : ", 1, 9999, &year))
            break;
        if (!ask_number("Identifiant : ", 0, CRASH_ID - 1, &collision_id))
            break;

        crash = avl_find(&tree, crash_make_key((int)year, collision_id));
        if (crash == NULL)
            printf("Aucun accident trouvé.\n\n");
        else
            print_crash(crash);
    }

    avl_free(&tree);
}
