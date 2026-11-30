
#include <stdio.h>
#include "../fsm.h"

static int passed = 0;
static int failed = 0;

//Records one check and only prints failures, so a sucessful run doesn't print anything.
static void check(int condition, const char *description) {
    if (condition) {
        passed++;
    } else {
        failed++;
        printf("FAIL: %s\n", description);
    }
}

//Checks a transition's next state and action.
static void check_step(state_t s, event_t e, state_t want_next, action_t want_action) {
    action_t a;
    state_t next = fsm_step(s, e, &a);

    char description[128];
    snprintf(description, sizeof description, "%s + %s -> %s / %s", state_name(s), event_name(e), state_name(want_next), action_name(want_action));

    check(next == want_next && a == want_action, description);
}

//Every cell of the table must be filled in: a missing cell has action A_UNDEFINED (0).
static void test_table_complete(void) {
    for (int s = 0; s < N_STATES; s++) {
        for (int e = 0; e < N_EVENTS; e++) {
            char description[128];
            snprintf(description, sizeof description, "table cell %s + %s is defined",
                     state_name((state_t)s), event_name((event_t)e));
            check(fsm_table[s][e].action != A_UNDEFINED, description);
        }
    }
}

static void test_transitions(void) {
    /* IDLE */
    check_step(IDLE, EV_PLUG, HANDSHAKE, A_START_TIMER);
    check_step(IDLE, EV_UNPLUG, IDLE, A_RESET);
    check_step(IDLE, EV_START, IDLE, A_NONE);

    /* HANDSHAKE */
    check_step(HANDSHAKE, EV_UNPLUG, IDLE, A_RESET);
    check_step(HANDSHAKE, EV_TEMP_CRIT, FAULT, A_RESET);
    check_step(HANDSHAKE, EV_HS_TIMEOUT, FAULT, A_RESET);
    check_step(HANDSHAKE, EV_CAR_READY_ON, HANDSHAKE, A_STOP_TIMER);
    check_step(HANDSHAKE, EV_CAR_READY_OFF, HANDSHAKE, A_START_TIMER);
    check_step(HANDSHAKE, EV_START, CHARGING, A_NONE);
    check_step(HANDSHAKE, EV_START_EARLY, HANDSHAKE, A_NONE);

    /* CHARGING */
    check_step(CHARGING, EV_UNPLUG, IDLE, A_RESET);
    check_step(CHARGING, EV_TEMP_CRIT, FAULT, A_RESET);
    check_step(CHARGING, EV_CAR_READY_OFF, HANDSHAKE, A_START_TIMER);
    check_step(CHARGING, EV_STOP, HANDSHAKE, A_NONE);
    check_step(CHARGING, EV_TEMP_HIGH, THROTTLED, A_NONE);

    /* THROTTLED */
    check_step(THROTTLED, EV_UNPLUG, IDLE, A_RESET);
    check_step(THROTTLED, EV_TEMP_CRIT, FAULT, A_RESET);
    check_step(THROTTLED, EV_CAR_READY_OFF, HANDSHAKE, A_START_TIMER);
    check_step(THROTTLED, EV_STOP, HANDSHAKE, A_NONE);
    check_step(THROTTLED, EV_TEMP_NORMAL, CHARGING, A_NONE);
    check_step(THROTTLED, EV_TEMP_HIGH, THROTTLED, A_NONE);

    /* FAULT */
    check_step(FAULT, EV_UNPLUG, IDLE, A_RESET);
    check_step(FAULT, EV_TEMP_NORMAL, FAULT, A_NONE);
    check_step(FAULT, EV_START, FAULT, A_NONE);
}

static void test_bad_input(void) {
    action_t a = A_START_TIMER;
    state_t next = fsm_step(N_STATES, EV_PLUG, &a);
    check(next == N_STATES && a == A_NONE, "out-of-range state is returned unchanged, action NONE");

    a = A_START_TIMER;
    next = fsm_step(IDLE, N_EVENTS, &a);
    check(next == IDLE && a == A_NONE, "out-of-range event leaves the state unchanged, action NONE");

    next = fsm_step(IDLE, EV_PLUG, NULL);
    check(next == HANDSHAKE, "a NULL action pointer is allowed");

    check(state_name(N_STATES)[0] == '?', "state_name of an out-of-range state is ?");
    check(event_name(N_EVENTS)[0] == '?', "event_name of an out-of-range event is ?");
    check(action_name(N_ACTIONS)[0] == '?', "action_name of an out-of-range action is ?");
}

int main(void) {
    test_table_complete();
    test_transitions();
    test_bad_input();

    printf("fsm: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
