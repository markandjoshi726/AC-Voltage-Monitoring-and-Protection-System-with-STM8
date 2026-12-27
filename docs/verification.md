# Prototype evidence and verification

[Back to the project](../README.md)

## Original hardware

The two board renders in the README and the three photos below come from slides 33 and 34 of the internship review. The photos show the original prototype. They are historical records, not instructions for a mains test.

| Assembled prototype | Bench setup | Reference instrument |
|:---:|:---:|:---:|
| <img src="../assets/prototype.jpg" width="210" alt="Assembled board with illuminated display"> | <img src="../assets/test-setup.jpg" width="210" alt="Original test bench with variable input and multimeter"> | <img src="../assets/meter.jpg" width="210" alt="Multimeter during the original test"> |

Chapter 4, pages 46–47 of the internship report describes varying the input from 80 to 260 V AC. Its results agree with the operating logic on slide 29 and the design description in section 3.2. An earlier overview gives a conflicting description for the middle band. The reconstruction follows the detailed results.

| Voltage band in the original test | Reported relay response | Desktop boundary checks |
|---|---|---|
| Below 240 V | Relay 2 only | 239 V |
| 240 to 245 V inclusive | Relay 1 only | 240 V and 245 V |
| Above 245 V | Both off | 246 V |

The report describes a stable display. The pictures do not provide synchronised reference and display readings across the sweep, so no numerical accuracy, trip time or repeatability is claimed.

## Calibration review

The archived schematic and board disagree on the value of R7 in the sensing circuit. Assuming standard four-digit resistor markings and ignoring loading, the divider ratio is R7 / (R5 + R6 + R7).

| Source | R7 | Nominal ratio |
|---|---:|---:|
| Schematic | 3301 (3.3 kΩ) | 0.00744 |
| PCB value field | 4701 (4.7 kΩ) | 0.01057 |
| Report and reconstructed firmware | Unconfirmed | 0.01050 |

The board value is closer to the report. Neither design file establishes the fitted component. The report also mentions a 3.3 V ADC range, whereas the schematic labels the MCU supply +5 V. The reference voltage, divider and transfer function remain unverified. A change to any of these affects both the displayed voltage and relay decisions.

## What was checked

- **Board files.** KiCad 10.0.8 identified two copper layers and 56 footprints. The configured error-level check found no errors or unconnected pads. The full check also reported the R7 discrepancy and 56 footprint library warnings because local libraries were unavailable. This check does not establish electrical safety or production readiness.
- **Firmware reconstruction.** The schematic netlist identifies PD2 as the sensing input and PA1 and PA2 as the relay outputs. The display mapping reserves PC4 for the separate analog net. The [host test](../test_host.c) exercises all 256 display bit patterns, 1,024 ADC codes and four relay boundaries using simulated GPIO.
- **Scope.** The desktop checks verify software behaviour for the configured constants. They do not measure analog accuracy, relay timing or the physical display. The original firmware and raw measurement log are unavailable in this repository.
