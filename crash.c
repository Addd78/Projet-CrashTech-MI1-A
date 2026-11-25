#include <stdlib.h>
#include "crash.h"
#include "util.h"

/* Clé = année * CRASH_ID + collision_id (et les deux fonctions inverses) */
uint64_t crash_make_key(uint16_t year, uint32_t collision_id)
{
    return (uint64_t)year * CRASH_ID + collision_id;
}
uint16_t crash_key_year(uint64_t key)
{
    return (uint16_t)(key / CRASH_ID);
}
uint32_t crash_key_id(uint64_t key)
{
    return (uint32_t)(key % CRASH_ID);
}
/* Crée un accident vide, quitte si malloc échoue */
CrashNode *crash_node_create(uint64_t key)
{
    CrashNode *node = malloc(sizeof *node);
    if (node == NULL)
        die("mémoire insuffisante (création de l'accident %llu)",
            (unsigned long long)key);
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->vehicles = NULL;
    node->height = 1;
    return node;
}

/* Renvoie le véhicule d'id donné (créé et inséré dans la liste triée s'il n'existe pas) */
Vehicle *crash_get_vehicle(CrashNode *crash, uint16_t id, int8_t purpose, int *created)
{
    Vehicle **link = &crash->vehicles;
    Vehicle *vehicle;
    while (*link != NULL && (*link)->id < id)
        link = &(*link)->next;

    if (*link != NULL && (*link)->id == id) {
        *created = 0;
        return *link;
    }

    vehicle = malloc(sizeof *vehicle);
    if (vehicle == NULL)
        die("mémoire insuffisante (création d'un véhicule)");
    vehicle->id = id;
    vehicle->purpose = purpose;
    vehicle->has_driver = 0;
    vehicle->victims = NULL;
    vehicle->next = *link;
    *link = vehicle;
    *created = 1;
    return vehicle;
}
/* Inverse la liste des victimes de chaque véhicule pour retrouver l'ordre du fichier */
void crash_node_finalize(CrashNode *crash)
{
    Vehicle *vehicle;

    for (vehicle = crash->vehicles; vehicle != NULL; vehicle = vehicle->next) {
        Victim *prev = NULL;
        Victim *cur = vehicle->victims;

        while (cur != NULL) {
            Victim *next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        vehicle->victims = prev;
    }
/* Ajoute une victime en tête de la liste du véhicule */
void vehicle_add_victim(Vehicle *vehicle, uint16_t birth_year,
                        uint8_t user_type, uint8_t severity, uint8_t gender)
{
    Victim *victim = malloc(sizeof *victim);

    if (victim == NULL)
        die("mémoire insuffisante (création d'une victime)");
    victim->birth_year = birth_year;
    victim->user_type = user_type;
    victim->severity = severity;
    victim->gender = gender;
    victim->next = vehicle->victims;
    vehicle->victims = victim;
}
/* Met à jour le trajet du véhicule : celui du conducteur, sinon le premier renseigné */
void vehicle_update_purpose(Vehicle *vehicle, uint8_t user_type, int8_t purpose)
{
    if (vehicle->has_driver)
        return;                         /* le conducteur a déjà fixé le trajet */
    if (user_type == 1) {               /* conducteur : référence du véhicule */
        vehicle->purpose = purpose;
        vehicle->has_driver = 1;
    } else if (vehicle->purpose <= 0 && purpose > 0) {
        vehicle->purpose = purpose;     /* repli : premier trajet renseigné */
    }
}
/* Renvoie le label du type d'usager (1 conducteur, 2 passager, 3 piéton) */
const char *user_type_label(uint8_t user_type)
{
    switch (user_type) {
    case 1: return "Conducteur";
    case 2: return "Passager";
    case 3: return "Piéton";
    default: return "Usager (type non renseigné)";
    }
}
/* Renvoie le label du genre (1 homme, 2 femme, sinon non renseigné) */
const char *gender_label(uint8_t gender)
{
    switch (gender) {
    case 1: return "homme";
    case 2: return "femme";
    default: return "genre non renseigné";
    }
}
/* Renvoie le label de la gravité (1 indemne, 2 tué, 3 blessé grave, 4 blessé léger) */
const char *severity_label(uint8_t severity)
{
    switch (severity) {
    case 1: return "indemne";
    case 2: return "tué";
    case 3: return "blessé grave";
    case 4: return "blessé léger";
    default: return "gravité non renseignée";
    }
}
/* Renvoie le label du trajet (1 à 5 selon le motif, 6 et plus autre, sinon non renseigné) */
const char *purpose_label(uint8_t purpose)
{
    switch (purpose) {
    case 1: return "domicile - travail";
    case 2: return "domicile - école";
    case 3: return "courses";
    case 4: return "déplacement professionnel";
    case 5: return "loisirs";
    default:
        return (purpose >= 6) ? "autre" : "non renseigné";
    }
}
/* Libère l'accident, ses véhicules et leurs victimes */
void crash_node_free(CrashNode *crash)
{
    Vehicle *vehicle = crash->vehicles;

    while (vehicle != NULL) {
        Vehicle *next_vehicle = vehicle->next;
        Victim *victim = vehicle->victims;

        while (victim != NULL) {
            Victim *next_victim = victim->next;
            free(victim);
            victim = next_victim;
        }
        free(vehicle);
        vehicle = next_vehicle;
    }
    free(crash);
}
