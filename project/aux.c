#include "aux.h"

struct aux{
    cmd_t items[AUX_CAPACITY];           //the ring
    size_t head;                        //index of front command
    size_t count;                       //commands waiting
    size_t dropped;                     //commands rejected
};

aux_t *aux_create(void){
    aux_t *q = calloc(1, sizeof *q);
    return q;
}

void aux_destroy(aux_t *q){
    free(q);
}

int aux_enqueue(aux_t *q, cmd_t c){
    if(q == NULL){
        return -1;
    }
    if(q->count == AUX_CAPACITY){
        q->dropped++;
        return -1;
    }
    size_t tail = (q->head + q->count) % AUX_CAPACITY; 
    q->items[tail] = c;
    q->count++;

    return 0;
}

int aux_dequeue(aux_t *q, cmd_t *out){
    if(q == NULL || out == NULL || q->count < 1){
        return -1;
    }
    *out = q->items[q->head];
    q->head = (q->head+1) % AUX_CAPACITY;
    q->count--;
    return 0;
}

int aux_peek(const aux_t *q, cmd_t *out){
    if(q == NULL || out == NULL || q->count < 1){
        return -1;
    }
    *out = q->items[q->head];

    return 0;
}

size_t aux_count(const aux_t *q){
    if(q == NULL){
        return 0;
    }
    return q->count;
}

int aux_is_empty(const aux_t *q){
    return q == NULL || q->count == 0;
}

int aux_is_full(const aux_t *q){
    return q != NULL && q->count == AUX_CAPACITY;
}

size_t aux_dropped(const aux_t *q){
    if(q == NULL){
        return 0;
    }
    return q->dropped;
}