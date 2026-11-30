#ifndef SENSOR_H
#define SENSOR_H
#include <stdint.h>
#include "iom361_r4.h"
#include <time.h>

/*Reads TEMP_REG and HUMID_REG at base, converts and rounds to .1, sets r->t to now.
Return 0 when sucessful and -1 if r is NULL or the iom361 return code if a read fails; *r is left unchanged on a failure.*/

typedef struct{time_t t; float temp_c; float rh_pct;} reading_t;
int sensor_read(uint32_t *base, time_t now, reading_t *r);

#endif