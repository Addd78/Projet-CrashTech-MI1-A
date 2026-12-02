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
