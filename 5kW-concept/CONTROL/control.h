#ifndef HYBRID_CONTROL_H
#define HYBRID_CONTROL_H

#include <stdbool.h>

typedef enum {
    CONTROL_IDLE,
    CONTROL_PRECHARGE,
    CONTROL_BUS_READY,
    CONTROL_FAULT
} ControlState;

typedef struct {
    float pv_voltage_v;
    float battery_voltage_v;
    float dc_link_voltage_v;
    bool hardware_fault;
    bool battery_permitted;
    bool measurements_valid;
    bool start;
    bool reset;
} ControlInputs;

typedef struct {
    float pv_current_limit_a;
    float battery_min_v;
    float battery_max_v;
    float bus_ready_v;
    float bus_max_v;
    unsigned precharge_timeout_ticks;
} ControlConfig;

typedef struct {
    ControlState state;
    unsigned precharge_ticks;
    bool precharge_request;
    float pv_power_ceiling_w;
} Control;

void control_step(Control *control, const ControlConfig *config,
                  const ControlInputs *inputs);

#endif
