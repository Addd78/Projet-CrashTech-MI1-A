#ifndef CRASH_H
#define CRASH_H

#include <stdint.h>

#define CRASH_ID 100000000ULL   /* clé = année * CRASH_ID + collision_id */

typedef struct Victim {
    struct Victim *next;
    uint16_t birth_year;    /* 0 = inconnue */
    uint8_t user_type;      /* 1 conducteur, 2 passager, 3 piéton */
    uint8_t severity;       /* 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger */
    uint8_t gender;         /* 1 homme, 2 femme */
} Victim;

typedef struct Vehicle {
    struct Vehicle *next;
    Victim *victims;
    uint16_t id;
    int8_t purpose;         /* -1 ou 0 = non renseigné */
    uint8_t has_driver;     /* 1 si purpose vient du conducteur */
} Vehicle;

typedef struct CrashNode {
    uint64_t key;
    struct CrashNode *left;
    struct CrashNode *right;
    Vehicle *vehicles;
    int8_t height;
} CrashNode;

uint64_t crash_make_key(uint16_t year, uint32_t collision_id);
uint16_t crash_key_year(uint64_t key);
uint32_t crash_key_id(uint64_t key);

CrashNode *crash_node_create(uint64_t key);
Vehicle *crash_get_vehicle(CrashNode *crash, uint16_t id, int8_t purpose, int *created);
void vehicle_update_purpose(Vehicle *vehicle, uint8_t user_type, int8_t purpose);
void vehicle_add_victim(Vehicle *vehicle, uint16_t birth_year, uint8_t user_type,
                        uint8_t severity, uint8_t gender);
void crash_node_finalize(CrashNode *crash);
void crash_node_free(CrashNode *crash);

const char *severity_label(uint8_t severity);
const char *user_type_label(uint8_t user_type);
const char *gender_label(uint8_t gender);
const char *purpose_label(int8_t purpose);

#endif
