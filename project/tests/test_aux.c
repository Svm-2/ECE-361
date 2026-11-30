
#include <stdio.h>
#include "../aux.h"

static int passed = 0;
static int failed = 0;

static void check(int condition, const char *description) {
    if (condition) {
        passed++;
    } else {
        failed++;
        printf("FAIL: %s\n", description);
    }
}

static void test_empty(void) {
    aux_t *q = aux_create();
    cmd_t c = CMD_STOP;
    check(q != NULL, "create gives a queue");
    check(aux_is_empty(q) && !aux_is_full(q), "a new queue is empty and not full");
    check(aux_count(q) == 0 && aux_dropped(q) == 0, "a new queue: count 0, dropped 0");
    check(aux_dequeue(q, &c) == -1, "dequeue from an empty queue returns -1");
    check(aux_peek(q, &c) == -1, "peek at an empty queue returns -1");
    aux_destroy(q);
}

static void test_fill_and_reject(void) {
    aux_t *q = aux_create();
    int ok = 1;
    for (int i = 0; i < AUX_CAPACITY; i++) {
        if (aux_enqueue(q, i % 2 ? CMD_STOP : CMD_START) != 0) {
            ok = 0;
        }
    }
    check(ok, "8 enqueues all succeed");
    check(aux_is_full(q) && aux_count(q) == AUX_CAPACITY, "after 8: full, count 8");
    check(aux_enqueue(q, CMD_START) == -1, "a 9th enqueue is rejected");
    check(aux_dropped(q) == 1, "the 9th is counted as dropped");
    check(aux_enqueue(q, CMD_STOP) == -1 && aux_dropped(q) == 2, "a 10th: dropped 2");
    check(aux_count(q) == AUX_CAPACITY, "rejected commands leave the queue unchanged");

    cmd_t c;
    int order = 1;
    for (int i = 0; i < AUX_CAPACITY; i++) {
        if (aux_dequeue(q, &c) != 0 || c != (i % 2 ? CMD_STOP : CMD_START)) {
            order = 0;
        }
    }
    check(order, "the 8 come out in the order they went in");
    check(aux_is_empty(q), "empty after 8 dequeues");
    aux_destroy(q);
}

static void test_wraparound(void) {
    aux_t *q = aux_create();
    cmd_t c;
    for (int i = 0; i < 6; i++) {
        aux_enqueue(q, CMD_START);
    }
    for (int i = 0; i < 6; i++) {
        aux_dequeue(q, &c);
    }
    aux_enqueue(q, CMD_START);
    aux_enqueue(q, CMD_STOP);
    aux_enqueue(q, CMD_START);
    aux_enqueue(q, CMD_STOP);

    check(aux_peek(q, &c) == 0 && c == CMD_START, "peek after wrap shows the front");
    check(aux_count(q) == 4, "peek does not remove");
    cmd_t want[4] = {CMD_START, CMD_STOP, CMD_START, CMD_STOP};
    int order = 1;
    for (int i = 0; i < 4; i++) {
        if (aux_dequeue(q, &c) != 0 || c != want[i]) {
            order = 0;
        }
    }
    check(order, "first in, first out after the ring wraps around");
    aux_destroy(q);
}

static void test_null(void) {
    cmd_t c;
    aux_t *q = aux_create();
    check(aux_enqueue(NULL, CMD_START) == -1, "enqueue NULL returns -1");
    check(aux_dequeue(NULL, &c) == -1, "dequeue NULL returns -1");
    check(aux_dequeue(q, NULL) == -1, "dequeue into NULL returns -1");
    check(aux_peek(NULL, &c) == -1, "peek NULL returns -1");
    check(aux_count(NULL) == 0 && aux_dropped(NULL) == 0, "count and dropped of NULL are 0");
    check(aux_is_empty(NULL) == 1 && aux_is_full(NULL) == 0, "NULL is empty, not full");
    aux_destroy(NULL);
    aux_destroy(q);
}

int main(void) {
    test_empty();
    test_fill_and_reject();
    test_wraparound();
    test_null();

    printf("aux: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
