#ifndef STORE_H
#define STORE_H
#include <stddef.h>
#include <stdint.h>
#include "sensor.h"
#include "fsm.h"

typedef struct {
    reading_t reading;
    state_t   state;
    uint32_t  status;
} record_t;

typedef struct store store_t;

int record_compare(const record_t *a, const record_t *b);
store_t  *store_create(void);
void store_destroy(store_t *s);
int store_insert(store_t *s, const record_t *r);
const record_t *store_find(const store_t *s, const record_t *key);
void store_walk(const store_t *s, void (*visit)(const record_t *r, void *ctx), void *ctx);
size_t store_count(const store_t *s);
size_t store_height(const store_t *s);

#endif