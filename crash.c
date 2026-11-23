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

CrashNode *crash_node_create(uint64_t key)
{
    CrashNode *node = malloc(sizeof *node);
}
Vehicle *crash_get_vehicle(CrashNode *crash, uint16_t id, int8_t purpose, int *created)
{
    Vehicle **link = &crash->vehicles;
    Vehicle *vehicle;
}
