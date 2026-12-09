# Project Metal Detector

Group: Project Metal Detector

Members:
- Pichawee Rungwiboonthikun
- Sirawit Lila

Revision 04 uses a 3296W 100 kohm trimmer at R3.

This project studies a metal detector circuit with two BC547 transistors and a tapped search coil. This repository contains the project design, calculations and simulation results currently available.

## Schematic

![Project Metal Detector schematic](images/Schematic.png)

[Open full-size schematic](images/Schematic.png) | [Schematic PDF](docs/Schematic.pdf) | [KiCad schematic file](hardware/Project_Metal_Detector.kicad_sch)

## PCB layout

![Project Metal Detector PCB layout](images/PCB_Layout.png)

[Open full-size layout](images/PCB_Layout.png) | [PCB layout PDF](docs/PCB_Layout.pdf) | [KiCad PCB file](hardware/Project_Metal_Detector.kicad_pcb)

| Folder | Contents |
| --- | --- |
| hardware | KiCad schematic, PCB, required libraries, Gerber and drill files |
| simulation | KiCad simulation project, models and exported plots |
| docs | Schematic PDF, PCB layout, ERC, DRC, footprint details and simulation report with calculations |

Open `hardware/Project_Metal_Detector.kicad_pro` in KiCad 10. The PCB outline is 100 x 100 mm.

For simulation, open `simulation/kicad/project_metal_detector.kicad_sch`, then load `project_metal_detector.wbk` in the Simulator. See simulation/README.md for the model settings.

## Aim and circuit operation

The aim is to study how a coil and transistor circuit produce a changing electrical signal. A metal object near a coil can change its electrical behaviour. The current simulation checks the oscillator model. It does not directly model a metal object or establish a detection distance.

| Circuit part | Purpose |
| --- | --- |
| One 18650 cell | Supply: 3.7 V nominal, 4.2 V fully charged |
| D1 and R1 | Power indicator branch |
| L1 and C3 | Coil and capacitor in the oscillator |
| Q2, R2, R3 and C2 | Oscillator and feedback network |
| Q1 and BZ1 | Buzzer driver branch |
| C1 | 22 pF capacitor across the supply |

The coil has end A, a centre tap and end B. The centre tap connects to the supply. Feedback between the coil halves helps the Q2 circuit produce a repeated signal. Q2 also drives Q1, which controls current through the buzzer branch.

```mermaid
flowchart LR
    P[18650 supply] --> O[Q2 oscillator]
    P --> L[LED indicator]
    C[Tapped search coil] <--> O
    O --> D[Q1 driver]
    D --> B[Buzzer]
```

This diagram shows the functional blocks. Use the schematic for the electrical connections.

## Components

| Reference | Value or part | Quantity |
| --- | --- | ---: |
| Q1, Q2 | BC547 | 2 |
| R1 | 220 ohm | 1 |
| R2 | 2.2 kohm | 1 |
| R3 | 3296W 100 kohm trimmer | 1 |
| C1, C2 | 22 pF | 2 |
| C3 | 4.7 nF | 1 |
| D1 | LED | 1 |
| BZ1 | Active buzzer | 1 |
| L1 | Tapped coil with 0.30 mm enamelled copper wire | 1 |
| Supply | One 18650 cell | 1 |

The [parts list](docs/BOM.csv) is included. The selected buzzer is the 5 V version. Its operation from one 18650 cell has not been confirmed. The coil turn count, diameter and measured inductance also need to be recorded. Wire diameter alone does not determine inductance. A complete confirmed cost is not available.

## Calculations and power estimate

Assuming a 2.0 V LED drop, `I_LED = (V_supply - 2.0) / 220`.

| Supply | Estimated LED current | Power in R1 |
| --- | ---: | ---: |
| 3.7 V | 7.73 mA | 13.14 mW |
| 4.2 V | 10.00 mA | 22.00 mW |

These estimates cover only the LED branch. They are not the total board current. Battery life cannot be calculated reliably without the total current and the cell capacity.

For simulation, each coil half is assumed to be 100 uH with coupling 0.98. The series-aiding estimate is 396 uH. With C3 = 4.7 nF, a simple LC calculation gives about 116.7 kHz. This estimate leaves out transistor behaviour and loading, so it differs from the simulation result.

## Simulation result

The simulation was run in the KiCad Simulator using its ngspice engine. It uses a generic NPN model, a simple LED model and assumed coil values. A 1 kohm resistor represents the buzzer load; it does not simulate sound.

- Supply: 3.7 V.
- R3: 100 kohm total; RSET = 50 kohm between terminal 1 and joined terminals 2/3 for this run.
- Each coil half: 100 uH and 0.5 ohm; coupling 0.98.
- Transient analysis: 0 to 2 ms, maximum step 20 ns.
- Signal: `v(coil_b)`.

The repeated signal is about **118.41 kHz** in the last 0.5 ms. The model voltage ranges from about -4.15 V to 11.49 V. The basic transistor model does not include every breakdown effect. These peak values are not component ratings.

This image is a direct KiCad export of a zoomed part of the run:

![KiCad plot of v(coil_b)](simulation/graphs/KiCad_transient_zoom_04.png)

The [full plot](simulation/graphs/KiCad_transient_04.png) shows the complete 2 ms run. Both plots come from the same run. See the [simulation report and calculations](docs/Simulation_Report.pdf) and [model settings](simulation/README.md).

## PCB and file checks

The board outline is 100 x 100 mm, with the circuit near the centre and 28 through-hole pad locations. J1 is the existing pair of battery input pads: pad 1 = VBAT positive and pad 2 = ground. Solder the battery wires to these pads.

| Check | Recorded result |
| --- | --- |
| ERC | 0 violations |
| DRC | 0 violations |
| Unconnected items | 0 |
| Schematic-to-PCB parity issues | 0 |

The [ERC](docs/ERC_report.txt) and [DRC](docs/DRC_report.txt) reports list the configured exclusions. The [schematic](docs/Schematic.pdf), [PCB layout](docs/PCB_Layout.pdf) and [footprint dimensions](docs/Footprint_Check.md) are included. Gerber and drill files are in `hardware/fabrication` for design review.

## Assembly and remaining tests

Before assembly, print the layout at actual size and check the physical parts against the holes. Check the BC547 pin order and the polarity of the LED, buzzer and supply. Check the buzzer supply requirement before direct battery use.

For the first test, use a current-limited supply. Record supply voltage, total current and the coil signal. A detection test should record the object, material, distance and adjustment setting. No physical test results have been recorded here.

## Current result and limitations

The design files pass the recorded check settings, and the simulation produces a repeated signal. Physical fit, buzzer sound, current consumption, battery life and detection distance remain unverified. Simulation results are separate from hardware measurements.

## Member contributions

Pichawee Rungwiboonthikun and Sirawit Lila worked together on all parts of the project. Both members shared the work and helped each other throughout the project.

## Battery connection

J1 is the battery input, not a variable resistor. Use pad 1 for battery positive and pad 2 for battery negative. R3 is a 3296W 100 kohm trimmer used as a rheostat in the feedback/bias path. Terminal 1 connects to coil end A; the wiper (2) is joined to terminal 3 and connects to R2. The trimmer is separate from J1. With power disconnected, measure and set about 50 kohm between terminal 1 and joined terminals 2/3 as a starting point. This is a model test setting, not a verified detection adjustment. Confirm pin numbering on the actual part. The effective end resistance and total tolerance must be measured; the model does not promise zero ohms or an exact 100 kohm range.
