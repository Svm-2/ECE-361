#include "ht.h"
#include <stdlib.h>

struct node{
    int key;
    size_t count; 
    struct node *next; 
};

struct ht{
    size_t nbuckets;
    struct node **buckets;
};

ht_t *ht_create(size_t nbuckets){
    if(nbuckets == 0){
        return NULL;
    }

    ht_t *table = calloc(1, sizeof(struct ht));
    if(table == NULL){
        return NULL;
    }
    table->buckets = calloc(nbuckets, sizeof(struct node *));
    if(table->buckets == NULL){
        free(table);
        return NULL;
    }

    table->nbuckets = nbuckets;
    return table;
}

void ht_destroy(ht_t *t){
    if(t == NULL){
        return;
    }

    for(size_t i = 0; i < t->nbuckets; i++){
        struct node *n = t->buckets[i];
        while(n != NULL){
            struct node *next = n->next;
            free(n);
            n = next;
        }
    }
    free(t->buckets);
    free(t);
}

int ht_add(ht_t *t, int key){
    if(t == NULL){
        return -1;
    }

    size_t i = (size_t)key % t->nbuckets;
    struct node *n = t->buckets[i];

    for(; n!=NULL; n = n->next){
        if(n->key == key){
            n->count++;
            return 0;
        }
    }

    struct node *newnode = calloc(1, sizeof *newnode); 
    if(newnode == NULL){
        return -1;
    }
    newnode->key = key;
    newnode->count = 1;
    newnode->next = t->buckets[i];
    t->buckets[i] = newnode;

    return 0;
}

size_t ht_count(const ht_t *t, int key){
    if(t == NULL){
        return 0;
    }
    size_t i = (size_t)key % t->nbuckets;           //i picks the bucket
    const struct node *n = t->buckets[i];           //n is the head
    
    for(; n!=NULL; n = n->next){
        if(n->key == key)
            return n->count;                        //hit
    }
    return 0;                                       //miss
}

size_t ht_size(const ht_t *t){
    if(t == NULL){
        return 0;
    }
    size_t count = 0;

    for(size_t i = 0; i < t->nbuckets; i++){
        const struct node *n = t->buckets[i];
        for(; n!=NULL; n = n->next){
            count++;
        }
    }
    return count;
}

size_t ht_longest_chain(const ht_t *t){
    if(t == NULL){
        return 0;
    }
    size_t longest_chain = 0;

    for(size_t i = 0; i < t->nbuckets; i++){
        const struct node *n = t->buckets[i];
        size_t current_chain = 0;
        for(; n!=NULL; n = n->next){
            current_chain++;
        }
        if(current_chain > longest_chain)
            longest_chain = current_chain;
    }
    return longest_chain;
}