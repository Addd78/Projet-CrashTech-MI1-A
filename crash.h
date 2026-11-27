#ifndef CRASH_H
#define CRASH_H

#define CRASH_ID 100000000LL

/* Une victime, maillon de la liste des victimes d'un véhicule. */
typedef struct Victim {
    int birth_year;
    int user_type;
    int severity;
    int gender;
    struct Victim *next;
} Victim;

/* Un véhicule, maillon de la liste des véhicules d'un accident. */
typedef struct Vehicle {
    int id;
    int purpose;
    int has_driver;
    Victim *victims;
    struct Vehicle *next;
} Vehicle;

/* Un accident, nœud de l'arbre AVL. */
typedef struct CrashNode {
    long long key;
    int height;
    Vehicle *vehicles;
    struct CrashNode *left;
    struct CrashNode *right;
} CrashNode;

long long crash_make_key(int year, long collision_id);
int crash_key_year(long long key);
long crash_key_id(long long key);

CrashNode *crash_node_create(long long key);
Vehicle *crash_find_vehicle(CrashNode *crash, int id);
Vehicle *crash_add_vehicle(CrashNode *crash, int id, int purpose);
void vehicle_update_purpose(Vehicle *vehicle, int user_type, int purpose);
void vehicle_add_victim(Vehicle *vehicle, int birth_year, int user_type,
                        int severity, int gender);
void crash_node_free(CrashNode *crash);

const char *user_type_label(int user_type);
const char *gender_label(int gender);
const char *severity_label(int severity);
const char *purpose_label(int purpose);

#endif
