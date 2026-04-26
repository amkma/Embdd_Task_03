#ifndef COOLING_STATE_MACHINE_H
#define COOLING_STATE_MACHINE_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    COOLING_STATE_IDLE = 0,
    COOLING_STATE_COOLING,
    COOLING_STATE_OVERHEAT
} CoolingState;

typedef enum
{
    COOLING_EVENT_TEMPERATURE_READING = 0,
    COOLING_EVENT_OVERHEAT_DETECTED
} CoolingEvent;

typedef struct
{
    uint8_t fan_duty_percent;
    bool alarm_enabled;
    bool show_overheat_warning;
    CoolingState next_state;
} CoolingOutput;

typedef struct
{
    CoolingState state;
} CoolingStateMachine;

void cooling_sm_init(CoolingStateMachine *machine);
CoolingEvent cooling_sm_event_from_temperature(int16_t temperature_tenths_c);
uint8_t cooling_sm_map_duty_percent(int16_t temperature_tenths_c);
CoolingOutput cooling_sm_handle_temperature(CoolingStateMachine *machine,
                                            int16_t temperature_tenths_c);

#endif
