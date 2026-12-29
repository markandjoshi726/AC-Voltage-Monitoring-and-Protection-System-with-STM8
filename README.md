# STM8 AC voltage monitor and dual-relay controller

[![STM8 host tests](https://github.com/markandjoshi726/stm8-ac-voltage-monitor/actions/workflows/verification.yml/badge.svg?branch=main)](https://github.com/markandjoshi726/stm8-ac-voltage-monitor/actions/workflows/verification.yml)

I designed a two-layer PCB for an AC voltage switch during my internship at Dazzle Robotics. An STM8S003F3P reads the voltage-sensing circuit, drives a three-digit display and selects one of two relays according to the estimated line voltage.

| Display side | Relay and supply side |
|:---:|:---:|
| ![KiCad render showing the three-digit display and STM8](assets/display-side.jpg) | ![Reverse side with the relay pair and power supply](assets/relay-side.jpg) |

[Prototype and bench photos](docs/verification.md) · [Firmware](main.c) · [Desktop tests](test_host.c)

**Project scope.** The original prototype was tested over 80 to 260 V AC. The C code here is a reconstruction based on the internship report and the KiCad pin mapping. The prototype results apply to the original board. This version has only been checked on a desktop.

**Safety.** Treat the controller as live whenever connected to mains. Use the desktop tests without powering a board. The [calibration review](docs/verification.md#calibration-review) identifies an unresolved divider value.

## Signal path

```mermaid
flowchart TD
    A["AC input"] --> B["Rectifier and voltage divider"]
    B --> C["STM8 ADC on PD2"]
    C --> D["Average 32 samples and estimate voltage"]
    D --> E["Multiplex three display digits"]
    D --> F["Select relay state"]
    F --> G["Transistor drivers"]
    G --> H["Relay 1"]
    G --> I["Relay 2"]
    C -->|Timeout| J["Disable both relays and show 000"]
```

## Relay logic

| Estimated AC voltage | Relay 1 | Relay 2 |
|---|---|---|
| Below 240 V | OFF | ON |
| 240 through 245 V | ON | OFF |
| Above 245 V | OFF | OFF |

On an ADC timeout, the firmware disables both relays and displays 000. A successful zero reading follows the below-240 V rule. The display alone cannot distinguish the two cases.

## Run the desktop checks

From the repository root with a C99 compiler, run

```sh
cc -std=c99 -Wall -Wextra test_host.c -o test_host
./test_host
```

[The test](test_host.c) calls the firmware functions with simulated GPIO registers. It checks all 256 segment patterns, monotonic conversion across all 1,024 ADC codes, the conversion endpoints, relay selection and the 239, 240, 245 and 246 V boundaries. It does not exercise ADC hardware, physical relay timing or electrical protection.

## Build in IAR

Use **IAR Embedded Workbench for STM8**, not IAR for ARM. Create a new project with the precise target device and add only [main.c](main.c) to the project. Exclude the desktop test. Keep [config.h](config.h) in the same directory. IAR generates its own `.ewp` and `.eww` project/workspace files.

## Hardware mapping and limits

- The KiCad design identifies IC3 as STM8S003F3P. The register definitions still require target verification.
- Schematic mapping checked against the exported netlist: voltage sense PD2, relay outputs PA1 and PA2, digit selects PD4 through PD6. Segments A through G map to PC7, PC6, PC5, PC3, PB4, PB5 and PD3. PA3 drives the decimal point. PC4 is reserved for a separate analog signal.
- The display is assumed common-anode, active-low segments, active-high digit selection. Relay drive is assumed active high.
- The schematic shows a +5 V MCU supply. The code assumes a 5 V ADC reference. Neither the actual reference nor the fitted divider has been measured for this reconstruction.
- The code uses the report’s nominal divider ratio of 0.0105, and the example approximates RMS using peak / sqrt(2). This is accurate only when the sensed rectified DC tracks the AC peak, waveform is sinusoidal and filtering/calibration are appropriate. Average samples alone do not compute true RMS.
- No hysteresis, timed display ISR, brownout recovery policy, watchdog servicing, independent protection path, sensor open-circuit detection, or verified mains fail-safe handling is included. **Do not deploy as a protection product.**
- This example has not been compiled/tested in IAR or validated on physical hardware.

## Critical safety

The report describes a non-isolated NCP1060 supply: the STM8 side may be **mains live**. Do not attach an earthed oscilloscope, SWIM/USB debugger or PC while powered from mains. Program with mains power disconnected; have qualified personnel set up any high-voltage tests with appropriate equipment.
