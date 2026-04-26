#include "cooling_state_machine.h"
#include "project_config.h"

typedef struct
{
    int16_t minimum_temperature_tenths_c;
    uint8_t duty_percent;
} DutyStep;

static const DutyStep g_duty_table[] =
{
    {TEMP_OVERHEAT_THRESHOLD_TENTHS, 100U},
    {TEMP_SPEED_100_THRESHOLD_TENTHS, 100U},
    {TEMP_SPEED_66_THRESHOLD_TENTHS, 66U},
    {TEMP_IDLE_THRESHOLD_TENTHS, 33U},
    {-32768, 0U}
};

void cooling_sm_init(CoolingStateMachine *machine)
{
    machine->state = COOLING_STATE_IDLE;
}

CoolingEvent cooling_sm_event_from_temperature(int16_t temperature_tenths_c)
{
    if (temperature_tenths_c >= TEMP_OVERHEAT_THRESHOLD_TENTHS)
    {
        return COOLING_EVENT_OVERHEAT_DETECTED;
    }

    return COOLING_EVENT_TEMPERATURE_READING;
}

uint8_t cooling_sm_map_duty_percent(int16_t temperature_tenths_c)
{
    for (uint8_t i = 0U; i < (uint8_t)(sizeof(g_duty_table) / sizeof(g_duty_table[0])); i++)
    {
        if (temperature_tenths_c >= g_duty_table[i].minimum_temperature_tenths_c)
        {
            return g_duty_table[i].duty_percent;
        }
    }

    return 0U;
}

static CoolingOutput make_output(uint8_t duty_percent,
                                 bool alarm_enabled,
                                 bool show_overheat_warning,
                                 CoolingState next_state)
{
    CoolingOutput output = {
        .fan_duty_percent = duty_percent,
        .alarm_enabled = alarm_enabled,
        .show_overheat_warning = show_overheat_warning,
        .next_state = next_state
    };

    return output;
}

static CoolingOutput handle_idle_state(CoolingEvent event, int16_t temperature_tenths_c)
{
    if (event == COOLING_EVENT_OVERHEAT_DETECTED)
    {
        return make_output(100U, true, true, COOLING_STATE_OVERHEAT);
    }

    const uint8_t duty_percent = cooling_sm_map_duty_percent(temperature_tenths_c);
    const CoolingState next_state = (temperature_tenths_c >= TEMP_IDLE_THRESHOLD_TENTHS)
                                  ? COOLING_STATE_COOLING
                                  : COOLING_STATE_IDLE;

    return make_output(duty_percent, false, false, next_state);
}

static CoolingOutput handle_cooling_state(CoolingEvent event, int16_t temperature_tenths_c)
{
    if (event == COOLING_EVENT_OVERHEAT_DETECTED)
    {
        return make_output(100U, true, true, COOLING_STATE_OVERHEAT);
    }

    const uint8_t duty_percent = cooling_sm_map_duty_percent(temperature_tenths_c);
    const CoolingState next_state = (temperature_tenths_c < TEMP_IDLE_THRESHOLD_TENTHS)
                                  ? COOLING_STATE_IDLE
                                  : COOLING_STATE_COOLING;

    return make_output(duty_percent, false, false, next_state);
}

static CoolingOutput handle_overheat_state(CoolingEvent event, int16_t temperature_tenths_c)
{
    if (event == COOLING_EVENT_OVERHEAT_DETECTED)
    {
        return make_output(100U, true, true, COOLING_STATE_OVERHEAT);
    }

    return make_output(cooling_sm_map_duty_percent(temperature_tenths_c),
                       false,
                       false,
                       COOLING_STATE_COOLING);
}

CoolingOutput cooling_sm_handle_temperature(CoolingStateMachine *machine,
                                            int16_t temperature_tenths_c)
{
    const CoolingEvent event = cooling_sm_event_from_temperature(temperature_tenths_c);
    CoolingOutput output;

    switch (machine->state)
    {
        case COOLING_STATE_IDLE:
            output = handle_idle_state(event, temperature_tenths_c);
            break;

        case COOLING_STATE_COOLING:
            output = handle_cooling_state(event, temperature_tenths_c);
            break;

        case COOLING_STATE_OVERHEAT:
        default:
            output = handle_overheat_state(event, temperature_tenths_c);
            break;
    }

    machine->state = output.next_state;
    return output;
}
