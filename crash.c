#include <stdlib.h>
#include "crash.h"
#include "util.h"

/* Calcule la clé d'un accident à partir de son année et de son identifiant. */
long long crash_make_key(int year, long collision_id)
{
    return year * CRASH_ID + collision_id;
}

/* Retrouve l'année à partir de la clé. */
int crash_key_year(long long key)
{
    return (int)(key / CRASH_ID);
}

/* Retrouve l'identifiant de l'accident à partir de la clé. */
long crash_key_id(long long key)
{
    return (long)(key % CRASH_ID);
}

/* Crée un accident vide avec la clé donnée. */
CrashNode *crash_node_create(long long key)
{
    CrashNode *node = malloc(sizeof(CrashNode));

    if (node == NULL)
        die("mémoire insuffisante (création d'un accident)");
    node->key = key;
    node->height = 1;
    node->vehicles = NULL;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Cherche le véhicule d'identifiant id dans l'accident et renvoie NULL s'il n'existe pas. */
Vehicle *crash_find_vehicle(CrashNode *crash, int id)
{
    Vehicle *cur = crash->vehicles;

    while (cur != NULL) {
        if (cur->id == id)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

/* Ajoute un nouveau véhicule à l'accident en gardant la liste triée par identifiant. */
Vehicle *crash_add_vehicle(CrashNode *crash, int id, int purpose)
{
    Vehicle *vehicle = malloc(sizeof(Vehicle));
    Vehicle *prev = NULL;
    Vehicle *cur = crash->vehicles;

    if (vehicle == NULL)
        die("mémoire insuffisante (création d'un véhicule)");
    vehicle->id = id;
    vehicle->purpose = purpose;
    vehicle->has_driver = 0;
    vehicle->victims = NULL;

    while (cur != NULL && cur->id < id) {
        prev = cur;
        cur = cur->next;
    }
    vehicle->next = cur;
    if (prev == NULL)
        crash->vehicles = vehicle;
    else
        prev->next = vehicle;
    return vehicle;
}

/* Met à jour le trajet du véhicule : celui du conducteur en priorité, sinon le premier renseigné. */
void vehicle_update_purpose(Vehicle *vehicle, int user_type, int purpose)
{
    if (vehicle->has_driver == 1)
        return;
    if (user_type == 1) {
        vehicle->purpose = purpose;
        vehicle->has_driver = 1;
    } else if (vehicle->purpose <= 0 && purpose > 0) {
        vehicle->purpose = purpose;
    }
}

/* Ajoute une victime à la fin de la liste du véhicule pour garder l'ordre du fichier. */
void vehicle_add_victim(Vehicle *vehicle, int birth_year, int user_type,
                        int severity, int gender)
{
    Victim *victim = malloc(sizeof(Victim));
    Victim *cur;

    if (victim == NULL)
        die("mémoire insuffisante (création d'une victime)");
    victim->birth_year = birth_year;
    victim->user_type = user_type;
    victim->severity = severity;
    victim->gender = gender;
    victim->next = NULL;

    if (vehicle->victims == NULL) {
        vehicle->victims = victim;
    } else {
        cur = vehicle->victims;
        while (cur->next != NULL)
            cur = cur->next;
        cur->next = victim;
    }
}

/* Libère un accident avec tous ses véhicules et toutes leurs victimes. */
void crash_node_free(CrashNode *crash)
{
    Vehicle *vehicle = crash->vehicles;
    Vehicle *next_vehicle;
    Victim *victim;
    Victim *next_victim;

    while (vehicle != NULL) {
        victim = vehicle->victims;
        while (victim != NULL) {
            next_victim = victim->next;
            free(victim);
            victim = next_victim;
        }
        next_vehicle = vehicle->next;
        free(vehicle);
        vehicle = next_vehicle;
    }
    free(crash);
}

/* Renvoie le texte correspondant au type d'usager. */
const char *user_type_label(int user_type)
{
    switch (user_type) {
    case 1: return "Conducteur";
    case 2: return "Passager";
    case 3: return "Piéton";
    default: return "Usager (type non renseigné)";
    }
}

/* Renvoie le texte correspondant au genre. */
const char *gender_label(int gender)
{
    switch (gender) {
    case 1: return "homme";
    case 2: return "femme";
    default: return "genre non renseigné";
    }
}

/* Renvoie le texte correspondant à la gravité. */
const char *severity_label(int severity)
{
    switch (severity) {
    case 1: return "indemne";
    case 2: return "tué";
    case 3: return "blessé grave";
    case 4: return "blessé léger";
    default: return "gravité non renseignée";
    }
}

/* Renvoie le texte correspondant au type de trajet. */
const char *purpose_label(int purpose)
{
    switch (purpose) {
    case 1: return "domicile - travail";
    case 2: return "domicile - école";
    case 3: return "courses";
    case 4: return "déplacement professionnel";
    case 5: return "loisirs";
    }
    if (purpose >= 6)
        return "autre";
    return "non renseigné";
}
