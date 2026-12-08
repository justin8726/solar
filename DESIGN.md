# 5 kW solar hybrid inverter design review

## Proposed operating requirements

| Function | Working assumption |
| --- | --- |
| AC | 5 kW continuous output target, 230 V RMS, 60 Hz, single-phase, off-grid |
| Solar | 24–300 V DC provisional MPPT operating range, with current limiting at low input voltage |
| Battery | 48 V-class LiFePO4 battery with BMS. Final voltage window and charge and discharge current depend on the chosen battery. |
| Power flow | PV can supply the inverter or charge the battery. Battery power can support the inverter when PV power is insufficient. |

The maximum cold-weather PV open-circuit voltage is a separate electrical limit and is still unspecified. Continuous, peak and thermal ratings remain unverified.

## Power-stage implications

A current limit sets the first-order PV power ceiling, P = V × I, before efficiency and converter limits. An illustrative 20 A limit gives 480 W at 24 V, 2.0 kW at 100 V, and 6.0 kW at 300 V. The 6.0 kW figure is an arithmetic ceiling. The actual limit must also account for converter rating, AC demand, battery acceptance and temperature. PV alone would require an ideal 208 A to supply 5 kW at 24 V. At 230 V and unity power factor, 5 kW AC corresponds to 21.7 A RMS. An illustrative 48 V battery supplying 5 kW AC at 90% total efficiency would supply approximately 116 A.

The wide-range PV stage needs review of conversion ratio, startup and minimum-voltage current limit. The battery stage needs review of BMS limits and sizing across the actual battery voltage window. Off-grid operation requires voltage and frequency regulation into a local load. The TI grid-connected configuration does not establish that behavior for this design.

## Where to start

| Deliverable | Location |
| --- | --- |
| Editable Altium projects | TI-Altium-reference/AC-DC-inverter/Altium and TI-Altium-reference/DC-DC-MPPT-and-battery/Altium. Open each PrjPcb to see the SchDoc and PcbDoc files. |
| Component-level schematic PNGs | Previews inside each TI board folder |
| Routed bare-board PNGs and artwork | Bare-PCB inside each TI board folder |
| Assembly concept and proposed bare-board illustration | 5kW-concept/Previews |
| Prototype CONTROL C source | 5kW-concept/CONTROL |
| Reference F280039C firmware source retrieval and CCS build instructions | TI-Altium-reference/Firmware |

TI's [TIDA-010938 reference design](https://www.ti.com/tool/TIDA-010938) has a 4.6 kW, 230 V AC configuration and PV variants with minimum ratings of 80 V or higher. The Altium circuits, layout and artwork in this package are for the TI boards. The 5 kW images are concept illustrations. A custom component-level Altium schematic and routed PCB for the proposed specifications remain pending.

## CONTROL software

The included portable C prototype calculates a PV current-based power ceiling and exercises supervisory state transitions for precharge, a ready DC bus, faults and reset. Its demonstration thresholds are synthetic. It has no MCU peripheral mapping or PWM outputs. Run the host test from the package root:

```sh
cc -std=c11 -Wall -Wextra -Werror -pedantic \
  5kW-concept/CONTROL/control.c 5kW-concept/CONTROL/demo.c -o control-demo
./control-demo
```

The TI F280039C firmware is available separately from TI via the included retrieval helper. A custom MCU firmware build would need the final ADC and PWM map, current and voltage loops, battery interface, and hardware trip behavior. No on-target build, flash, or inverter hardware tests were performed.
