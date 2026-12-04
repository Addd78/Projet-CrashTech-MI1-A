#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_loader.h"
#include "util.h"

#define LINE_MAX_LEN 256
#define NB_COLUMNS 9

#define COL_YEAR 0
#define COL_COLLISION 1
#define COL_VEHICLE 2
#define COL_USER_TYPE 4
#define COL_SEVERITY 5
#define COL_GENDER 6
#define COL_BIRTH_YEAR 7
#define COL_PURPOSE 8
/* nom et bornes de chaque colonne, pour vérifier les valeurs */
static const char *col_name[NB_COLUMNS] = {
    "year", "collision_id", "vehicle_id", "location", "user_type",
    "severity", "gender", "birth_year", "purpose"
};
static const long col_min[NB_COLUMNS] = { 1, 0, 0, -32768, 0, 0, 0, 0, -128 };
static const long col_max[NB_COLUMNS] = { 9999, 99999999, 65535, 32767, 255, 255, 255, 65535, 127 };
/* Lit un nombre dans line à partir de *pos, renvoie 0 si le champ est bon, -1 sinon */
static int read_field(const char *line, int *pos, long *value, int is_last)
{
    int i = *pos;
    int sign = 1;
    int nb_digits = 0;
    long result = 0;

    if (line[i] == '-') {
        sign = -1;
        i++;
    }
    while (line[i] >= '0' && line[i] <= '9') {
        result = result * 10 + (line[i] - '0');
        if (result > 999999999)
            return -1;
        nb_digits++;
        i++;
    }
    if (nb_digits == 0)
        return -1;
    if (is_last && line[i] != '\0')
        return -1;
    if (!is_last) {
        if (line[i] != ';')
            return -1;
        i++;
    }
    *value = sign * result;
    *pos = i;
    return 0;
}
/* Découpe une ligne en 9 nombres et arrête tout si une valeur est pas bonne */
static void parse_row(const char *line, long fields[], const char *path, int line_number)
{
    int pos = 0;
    int i;

    for (i = 0; i < NB_COLUMNS; i++) {
        if (read_field(line, &pos, &fields[i], i == NB_COLUMNS - 1) != 0) {
            fprintf(stderr, "Erreur : %s, ligne %d : colonne %d (%s) vide ou invalide.\n"
                    "  Ligne lue : \"%s\"\n", path, line_number, i + 1, col_name[i], line);
            exit(EXIT_FAILURE);
        }
        if (fields[i] < col_min[i] || fields[i] > col_max[i]) {
            fprintf(stderr, "Erreur : %s, ligne %d : colonne %d (%s) hors limites "
                    "(%ld, attendu entre %ld et %ld).\n", path, line_number, i + 1,
                    col_name[i], fields[i], col_min[i], col_max[i]);
            exit(EXIT_FAILURE);
        }
    }
}
/* Vérifie l'en-tête : 9 colonnes séparées par des ';' et la première c'est "year" */
static void check_header(const char *line, const char *path)
{
    int separators = 0;
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ';')
            separators++;
    }
    if (separators != NB_COLUMNS - 1 || strncmp(line, "year;", 5) != 0) {
        fprintf(stderr, "Erreur : %s : en-tête invalide (attendu %d colonnes séparées "
                "par ';', la première étant \"year\").\n", path, NB_COLUMNS);
        exit(EXIT_FAILURE);
    }
}
/* Range une ligne du fichier dans l'arbre : l'accident, puis le véhicule, puis la victime */
static void add_row(CrashTree *tree, LoadStats *stats, long f[])
{
    long long key = crash_make_key((int)f[COL_YEAR], f[COL_COLLISION]);
    CrashNode *crash = avl_find(tree, key);
    Vehicle *vehicle;

    if (crash == NULL) {
        crash = crash_node_create(key);
        avl_insert(tree, crash);
    }
    vehicle = crash_find_vehicle(crash, (int)f[COL_VEHICLE]);
    if (vehicle == NULL) {
        vehicle = crash_add_vehicle(crash, (int)f[COL_VEHICLE], (int)f[COL_PURPOSE]);
        stats->vehicles++;
    }
    vehicle_update_purpose(vehicle, (int)f[COL_USER_TYPE], (int)f[COL_PURPOSE]);
    vehicle_add_victim(vehicle, (int)f[COL_BIRTH_YEAR], (int)f[COL_USER_TYPE],
                       (int)f[COL_SEVERITY], (int)f[COL_GENDER]);
    stats->rows++;
}
