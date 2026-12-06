# Project Metal Detector

This project is a metal detector circuit with two BC547 transistors and a tapped search coil. The PCB outline is 100 x 100 mm. The circuit keeps the original hole spacing and sits near the board centre.

## Members

- Pichawee Rungwiboonthikun
- Sirawit Lila

## Files

| Folder | Contents |
| --- | --- |
| `hardware` | KiCad schematic, PCB, local libraries, Gerber and drill files |
| `simulation/kicad` | KiCad simulation projects and their circuit files |
| `simulation/results` | KiCad plot data and case results |
| `simulation/graphs` | Graphs exported or captured from KiCad |
| `docs` | Calculations, checks and short reports |
| `submission` | Separate folders for the two milestone submissions |

## Open the design

Open `hardware/Project_Metal_Detector.kicad_pro` in KiCad 10. The `NO_LABELS` PCB is a copy with the printed text hidden. The added battery connector and long supply tracks have been removed. The battery wires use the existing points.

## Open the simulation

Open `simulation/kicad/project_metal_detector.kicad_sch`. Select **Inspect > Simulator** and run the transient analysis. The circuit cards are kept in `nominal.inc`. R1 is exported from the schematic. The other symbols are a connection guide and are excluded from simulation. The included file supplies their models. Open `project_metal_detector.wbk` in the Simulator to load the saved trace.

The simulation is a separate study. It uses an assumed coil value, a simple NPN model and a resistor in place of the active buzzer. It is not a measured result from the assembled board.

## Current status

- ERC: 0 errors and 0 warnings in the recorded design check.
- DRC: 0 violations and 0 unconnected pads in the recorded design check.
- Schematic-to-PCB check: no differences in the recorded check.
- Simulation: transient and LED DC tests have run with the stated models.
- Hardware testing is outside this simulation report.

## Design note

RV1 has two terminals in the copied copper layout. These terminals are across the supply. The wiper connection is not confirmed. A very low resistance at this position can short the battery. This point still needs a circuit review before direct battery use.
