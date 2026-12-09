# Project Metal Detector: Footprint Details

The PCB outline is 100 x 100 mm. It has 28 through-hole pad locations. The table lists the footprint geometry saved in the PCB file. Pad positions are relative to each footprint origin, in millimetres.

| Part | Local pad positions (mm) | Drill diameter (mm) | Pad size (mm) |
| --- | --- | --- | --- |
| R3 (3296W) | 1: (0, 0); 2: (-2.54, 0); 3: (-5.08, 0) | 0.8 | 1.8 x 1.8 |
| C2 | (-2.54, 0), (2.54, 0) | 0.8 | 1.8 x 1.8 |
| R1 | (-5.08, 0), (5.08, 0) | 0.8 | 1.8 x 1.8 |
| Q1 | (0, 2.54), (0, 0), (0, -2.54) | 0.8 | 1.8 x 1.8 |
| R2 | (0, -5.08), (0, 5.08) | 0.8 | 1.8 x 1.8 |
| Q2 | (0, 2.54), (0, 0), (0, -2.54) | 0.8 | 1.8 x 1.8 |
| BZ1 | (0, 3.7973), (0, -3.7973) | 0.8 | 1.8 x 1.8 |
| L1 | (-0.01693, -4.9911), (0.00847, 0), (0.00847, 4.9911) | 0.8 | 1.8 x 1.8 |
| D1 | (0, 1.27), (0, -1.27) | 0.8 | 1.8 x 1.8 |
| C1 | (-2.54, 0), (2.54, 0) | 0.8 | 1.8 x 1.8 |
| J1 | (-2.54, 0), (2.54, 0) | 0.8 | 1.8 x 1.8 |
| C3 | (-2.54, 0), (2.54, 0) | 0.8 | 1.8 x 1.8 |

Q1 and Q2 use pin 1 = collector, pin 2 = base and pin 3 = emitter. J1 is the pair of battery input pads: pad 1 = VBAT positive and pad 2 = ground.

These are file dimensions. Physical fit with the purchased parts has not been tested. Print the copper PDF at actual size and check the parts before fabrication.

R3 uses a local 3296W footprint with 1.8 mm pads and 0.8 mm drills. It is rotated 90 degrees on the PCB. Terminal 1 is the upper hole, terminal 2 (wiper) the middle hole, and terminal 3 the lower hole, viewed from the component side as drawn. The three hole centres are unchanged. Terminal 1 connects to coil end A. Terminals 2 and 3 share the R2 input net and are joined by copper. Confirm the terminal numbering and body clearance against the actual part before soldering.
