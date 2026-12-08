#include "control.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    const ControlConfig config = {
        .pv_current_limit_a = 20.0f, .battery_min_v = 44.0f, .battery_max_v = 58.0f,
        .bus_ready_v = 360.0f, .bus_max_v = 420.0f, .precharge_timeout_ticks = 3
    };
    Control control = {0};
    ControlInputs inputs = {.pv_voltage_v = 24.0f, .start = true, .measurements_valid = true};

    control_step(&control, &config, &inputs);
    assert(control.state == CONTROL_PRECHARGE && control.precharge_request);
    inputs.dc_link_voltage_v = 380.0f;
    control_step(&control, &config, &inputs);
    assert(control.state == CONTROL_BUS_READY && !control.precharge_request);
    assert(control.pv_power_ceiling_w == 480.0f);

    inputs.hardware_fault = true;
    control_step(&control, &config, &inputs);
    assert(control.state == CONTROL_FAULT && control.pv_power_ceiling_w == 0.0f);
    inputs.hardware_fault = false;
    inputs.reset = true;
    control_step(&control, &config, &inputs);
    assert(control.state == CONTROL_FAULT);
    inputs.start = false;
    control_step(&control, &config, &inputs);
    assert(control.state == CONTROL_IDLE);

    inputs.start = true;
    inputs.reset = false;
    inputs.dc_link_voltage_v = 0.0f;
    for (unsigned i = 0; i <= config.precharge_timeout_ticks; ++i) {
        control_step(&control, &config, &inputs);
    }
    assert(control.state == CONTROL_FAULT && !control.precharge_request);
    puts("PASS: precharge, PV power ceiling, hardware fault, reset and timeout");
}
