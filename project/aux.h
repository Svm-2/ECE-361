/*Pending START and STOP commands, first in, first out, at most 8. 
A ninth command while 8 are waiting is dropped and counted.*/
#ifndef AUX_H
#define AUX_H
#include <stddef.h>
#include <stdlib.h>

typedef enum {CMD_START, CMD_STOP} cmd_t;
typedef struct aux aux_t;

#define AUX_CAPACITY 8

aux_t *aux_create(void);                   /* NULL if out of memory */
void aux_destroy(aux_t *q);              /* NULL does nothing */
int aux_enqueue(aux_t *q, cmd_t c);     /* 0 ok; -1 if q is NULL or full (full: dropped++) */
int aux_dequeue(aux_t *q, cmd_t *out);  /* 0 ok; -1 if q is NULL or empty */
int aux_peek(const aux_t *q, cmd_t *out); /* looks at the value head points to */
size_t aux_count(const aux_t *q);
int aux_is_empty(const aux_t *q);
int aux_is_full(const aux_t *q);
size_t aux_dropped(const aux_t *q);
#endif
