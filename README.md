# Project Metal Detector

Group: Project Metal Detector

Members:
- Pichawee Rungwiboonthikun
- Sirawit Lila

This repository contains the files for the two project milestones.

| Folder | Contents |
| --- | --- |
| hardware | KiCad schematic, PCB, required libraries, Gerber and drill files |
| simulation | KiCad simulation project, models and exported plots |
| docs | Schematic PDF, PCB layout, ERC, DRC, footprint details and simulation report with calculations |
| submission | Separate ZIP files for the two milestones |

Open `hardware/Project_Metal_Detector.kicad_pro` in KiCad 10. The PCB outline is 100 x 100 mm.

For simulation, open `simulation/kicad/project_metal_detector.kicad_sch`, then load `project_metal_detector.wbk` in the Simulator. See simulation/README.md for the model settings.

The recorded checks have 0 ERC violations, 0 DRC violations, 0 unconnected items and 0 schematic parity issues. The reports list the configured exclusions. These checks do not prove physical fit or hardware operation.

RV1 uses two terminals across the supply. The wiper/end connection still needs review before direct battery use. The simulation fixes RV1 at 100 kohm.

The simulation report uses assumed coil values and generic models. It is separate from a hardware test.
