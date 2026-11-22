#ifndef CRASH_H
#define CRASH_H

#include <stdint.h>

/* Les structures sont volontairement compactes (types les plus petits
 * possibles) car le gros fichier contient des millions de victimes. */

/* Une victime : chaînon de la liste chaînée de victimes d'un véhicule. */
typedef struct Victim {
    struct Victim *next;
    uint16_t birth_year; /* 0 = année de naissance inconnue */
    uint8_t user_type;    /* 1 conducteur, 2 passager, 3 piéton */
    uint8_t severity;      /* 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger */
    uint8_t gender;         /* 1 masculin, 2 féminin, autre = non relevé */
} Victim;

/* Un véhicule : chaînon de la liste chaînée de véhicules d'un accident. */
typedef struct Vehicle {
    struct Vehicle *next;
    Victim *victims;     /* liste chaînée des victimes de ce véhicule */
    uint16_t id;          /* vehicle_id */
    int8_t purpose;        /* type de trajet (-1/0 = non renseigné) */
    uint8_t has_driver;     /* 1 si purpose provient d'un conducteur */
} Vehicle;

/* Un accident : nœud de l'AVL.
 * La clé regroupe l'année et le collision_id : année * 10^8 + collision_id
 * (ex : 2005, 1  ->  200500000001). */
typedef struct CrashNode {
    uint64_t key;
    struct CrashNode *left;
    struct CrashNode *right;
    Vehicle *vehicles;     /* liste chaînée (triée par id) des véhicules */
    int8_t height;          /* hauteur du sous-arbre, pour l'équilibrage */
} CrashNode;

#define CRASH_ID_MODULO 100000000ULL   /* collision_id : 8 chiffres max */

/* Clé <-> (année, collision_id) */
uint64_t crash_make_key(uint16_t year, uint32_t collision_id);
uint16_t crash_key_year(uint64_t key);
uint16_t crash_key_id(uint64_t key);

/* Crée un nœud d'accident vide (quitte le programme si malloc échoue). */
CrashNode *crash_node_create(uint64_t key);

/* Renvoie le véhicule d'identifiant id dans l'accident, en le créant
 * (insertion triée par id) s'il n'existe pas encore. *created vaut 1
 * si le véhicule vient d'être créé, 0 sinon. */
Vehicle *crash_get_vehicle(CrashNode *crash, uint16_t id, int8_t purpose, int *created);

/* Ajoute une victime à un véhicule (insertion en tête de liste). */
void vehicle_add_victim(Vehicle *vehicle, uint16_t birth_year, uint8_t user_type, uint8_t severity, uint8_t gender);

/* Met à jour le trajet (purpose) du véhicule à partir d'une ligne du CSV.
 * Dans les données, purpose est propre à chaque personne (un passager ou
 * un piéton peut avoir 0) : le trajet du véhicule est celui de son
 * conducteur ; à défaut de conducteur, le premier trajet renseigné.
 * Le résultat ne dépend donc pas de l'ordre des lignes du fichier. */
void vehicle_update_purpose(Vehicle *vehicle, uint8_t user_type, int8_t purpose);

/* Remet les listes de victimes dans l'ordre de lecture du fichier
 * (l'insertion en tête les a inversées). Appelée une fois après chargement. */
void crash_node_finalize(CrashNode *crash);

/* Libère un nœud ainsi que ses véhicules et leurs victimes
 * (mais pas ses fils : c'est le rôle de l'AVL). */
void crash_node_free(CrashNode *crash);

/* Libellés lisibles pour l'affichage */
const char *severity_label(uint8_t severity);
const char *user_type_label(uint8_t user_type);
const char *gender_label(uint8_t gender);
const char *purpose_label(uint8_t purpose);  

#endif
