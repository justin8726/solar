#include "control.h"

#include <math.h>

static bool config_valid(const ControlConfig *config)
{
    return isfinite(config->pv_current_limit_a) &&
           isfinite(config->battery_max_v) && isfinite(config->bus_max_v) &&
           config->pv_current_limit_a > 0.0f &&
           config->pv_current_limit_a <= 5000.0f &&
           config->battery_min_v > 0.0f &&
           config->battery_max_v > config->battery_min_v &&
           config->bus_ready_v > 0.0f &&
           config->bus_max_v > config->bus_ready_v &&
           config->precharge_timeout_ticks > 0;
}

static bool inputs_valid(const ControlConfig *config, const ControlInputs *inputs)
{
    return inputs->measurements_valid && !inputs->hardware_fault &&
           isfinite(inputs->pv_voltage_v) && inputs->pv_voltage_v >= 0.0f &&
           isfinite(inputs->battery_voltage_v) && inputs->battery_voltage_v >= 0.0f &&
           isfinite(inputs->dc_link_voltage_v) && inputs->dc_link_voltage_v >= 0.0f &&
           inputs->dc_link_voltage_v < config->bus_max_v;
}

void control_step(Control *control, const ControlConfig *config,
                  const ControlInputs *inputs)
{
    control->precharge_request = false;
    control->pv_power_ceiling_w = 0.0f;
    if (!config_valid(config) || !inputs_valid(config, inputs)) {
        control->state = CONTROL_FAULT;
        return;
    }

    bool battery_ready = inputs->battery_permitted &&
                         inputs->battery_voltage_v >= config->battery_min_v &&
                         inputs->battery_voltage_v <= config->battery_max_v;
    bool pv_ready = inputs->pv_voltage_v >= 24.0f && inputs->pv_voltage_v <= 300.0f;

    if (control->state == CONTROL_FAULT) {
        if (inputs->reset && !inputs->start) {
            control->state = CONTROL_IDLE;
        }
        return;
    }
    if (!inputs->start || (!pv_ready && !battery_ready)) {
        control->state = CONTROL_IDLE;
        control->precharge_ticks = 0;
        return;
    }

    switch (control->state) {
    case CONTROL_IDLE:
        control->precharge_ticks = 0;
        control->state = CONTROL_PRECHARGE;
        control->precharge_request = true;
        break;
    case CONTROL_PRECHARGE:
        if (inputs->dc_link_voltage_v >= config->bus_ready_v) {
            control->state = CONTROL_BUS_READY;
        } else if (++control->precharge_ticks >= config->precharge_timeout_ticks) {
            control->state = CONTROL_FAULT;
        } else {
            control->precharge_request = true;
        }
        break;
    case CONTROL_BUS_READY:
        if (inputs->dc_link_voltage_v < config->bus_ready_v) {
            control->state = CONTROL_FAULT;
        }
        break;
    default:
        control->state = CONTROL_FAULT;
        break;
    }

    if (control->state == CONTROL_BUS_READY && pv_ready) {
        control->pv_power_ceiling_w = inputs->pv_voltage_v * config->pv_current_limit_a;
    }
}
