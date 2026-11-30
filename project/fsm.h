/*An enum for the 5 states and an enum for events. A transition table: an array, indexed by state and event, 
that gives the next state and the action.*/
#ifndef FSM_H
#define FSM_H
#include <stdint.h>
/* Status word layout (one uint32_t):
 *   bits 0-2   state (IDLE=0, HS=1, CHARGING=2, THROTTLED=3 FAULT=4)
 *   bit  3     CONTACTOR
 *   bit  4     THROTTLE
 *   bit  5     FAULT_LAMP
 *   bit  6     cable plugged
 *   bits 7-31  unused, always 0
 */
#define ST_STATE_POS      0
#define ST_STATE_W        3
#define ST_CONTACTOR_POS  3
#define ST_THROTTLE_POS   4
#define ST_FAULT_POS      5
#define ST_PLUGGED_POS    6

typedef enum {IDLE, HANDSHAKE, CHARGING, THROTTLED, FAULT, N_STATES } state_t;
typedef enum {EV_UNPLUG, EV_PLUG, EV_TEMP_CRIT, EV_HS_TIMEOUT, EV_CAR_READY_ON, EV_CAR_READY_OFF, EV_STOP, EV_START, EV_START_EARLY, EV_TEMP_HIGH, EV_TEMP_NORMAL, N_EVENTS} event_t;
typedef enum {A_UNDEFINED, A_NONE, A_START_TIMER, A_STOP_TIMER, A_RESET, N_ACTIONS } action_t;
typedef struct {state_t next; action_t action; } transition_t;

extern const transition_t fsm_table[N_STATES][N_EVENTS];

state_t fsm_step(state_t s, event_t e, action_t *action);
const char *state_name(state_t s);
const char *event_name(event_t e);
const char *action_name(action_t a);

//Returns bits pos to pos+width-1 of word, shifted down to bit 0.
uint32_t get_field(uint32_t word, int pos, int width);

//Returns word with bits pos to pos+width-1 replaced by the lowest width bits of value. All other bits are unmodified
uint32_t set_field(uint32_t word, int pos, int width, uint32_t value);

typedef struct {state_t state; int contactor; int throttle; int fault; int plugged;} status_t;

uint32_t status_pack(status_t s);
status_t status_unpack(uint32_t word);
#endif