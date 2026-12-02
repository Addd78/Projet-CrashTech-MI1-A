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
