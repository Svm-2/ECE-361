#include "store.h"

int record_compare(const record_t *a, const record_t *b){
    if(a->state != b->state){
        return (int)a->reading.t - (int)b->reading.t;
    }
    return (int)(a->reading.t - b->reading.t);
}