# Project Metal Detector

## 1. Project Summary & Requirements

**Group:** Project Metal Detector

**Project revision:** 04

**Team members:**

- Pichawee Rungwiboonthikun
- Sirawit Lila

This project studies a metal detector circuit with two BC547 transistors and a tapped search coil. The repository contains the design files, calculations and simulation results currently available. **Assembly: complete. Initial hardware tests show a limited response: large objects such as a solder roll were detected; scissors and a steel ruler were not detected.**

**Design requirements:**

- Use one 18650 cell: 3.7 V nominal and 4.2 V fully charged.
- Use a tapped coil made with 0.31 mm enamelled copper wire.
- Use a 3296W 100 kohm trimmer at R3 to adjust the feedback/bias path.
- Include an LED power indicator and an active buzzer driver.
- Keep the circuit near the centre of the PCB.
- Provide editable KiCad files, simulation plots, calculations and ERC/DRC reports.

The current simulation checks the oscillator. It does not directly model a metal object or establish a detection distance.

---

## 2. Safety & Risk Management

Disconnect the cell or bench supply before changing wiring, soldering or measuring R3 resistance. Check battery polarity and continuity before applying power.

Use a current-limited supply for the first power-on test. Stop and disconnect power if the supply current rises unexpectedly, the voltage becomes unstable or a component heats up. The team has tested the buzzer separately. Quantitative supply, current and heat measurements remain pending.

---

## 3. Power Supply Documentation

| Item | Specification or current status |
| --- | --- |
| Power source | One 18650 cell |
| Nominal voltage | 3.7 V |
| Fully charged voltage | 4.2 V |
| Battery input | J1 pad 1 = positive; pad 2 = ground |
| On-board charging or boost circuit | Not included |
| Total current and battery life | Pending - hardware measurements |

The cell supplies the oscillator, LED indicator and buzzer branch. There is no separate 5 V rail on this PCB.

---

## 4. Schematics & PCB Plan

### Schematic

![Project Metal Detector schematic](images/Schematic.png)

[Open full-size schematic](images/Schematic.png) | [Schematic PDF](docs/Schematic.pdf) | [KiCad schematic file](hardware/Project_Metal_Detector.kicad_sch)

### PCB layout

![PCB assembly guide - component-side view](images/PCB_Assembly_Guide.png)

This assembly guide is viewed from the side where the parts are fitted. It marks battery, light and buzzer polarity, coil connections, and the Collector / Base / Emitter pads of both BC547 transistors. Looking from the copper side reverses left and right. Use this image for assembly, not as an etching mask.

[Open full-size assembly guide](images/PCB_Assembly_Guide.png)

[Open full-size layout](images/PCB_Layout.png) | [PCB layout PDF](docs/PCB_Layout.pdf) | [KiCad PCB file](hardware/Project_Metal_Detector.kicad_pcb)

| Folder | Contents |
| --- | --- |
| hardware | KiCad schematic, PCB, required libraries, Gerber and drill files |
| simulation | KiCad simulation project, models and exported plots |
| docs | Schematic PDF, PCB layout, ERC, DRC, footprint details and simulation report with calculations |

Open `hardware/Project_Metal_Detector.kicad_pro` in KiCad 10. The physical board size has been revised; confirm the current outline before fabrication.

For simulation, open `simulation/kicad/project_metal_detector.kicad_sch`, then load `project_metal_detector.wbk` in the Simulator. See simulation/README.md for the model settings.

The PCB uses through-hole parts. It has 28 hole positions, 0.8 mm drills and 1.8 mm pads. The main copper routing is on B.Cu. **Physical part fit: checked by the team.**

**PCB fabrication and assembly: complete, as reported by the team.**

**Final copper-transfer print: Pending** - confirm the transfer method and print orientation before use.

**Enclosure plan: Pending.**

### Circuit operation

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

### R3 and battery connections

J1 is the battery input, not a variable resistor. Use pad 1 for battery positive and pad 2 for battery negative. R3 is a 3296W 100 kohm trimmer used as a rheostat in the feedback/bias path. Terminal 1 connects to coil end A; the wiper (2) is joined to terminal 3 and connects to R2. The trimmer is separate from J1. With power disconnected, measure and set about 50 kohm between terminal 1 and joined terminals 2/3 as a starting point. This is a model test setting, not a verified detection adjustment. Confirm pin numbering on the actual part. The effective end resistance and total tolerance must be measured; the model does not promise zero ohms or an exact 100 kohm range.

---

## 5. Bill of Materials (BOM)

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
| L1 | Tapped coil with 0.31 mm enamelled copper wire | 1 |
| Supply | One 18650 cell | 1 |

The [parts list](docs/BOM.csv) is included. The selected buzzer is the 5 V version.

| Missing information or check | Status |
| --- | --- |
| Buzzer operation | Separate test completed by the team; measured voltage and current pending |
| Coil | 25–middle–25 turns, about 6 cm diameter, 0.31 mm wire; inductance and resistance estimated, not measured |
| Confirmed component costs and total BOM cost | Pending |

Wire diameter alone does not determine inductance.

---

## 6. Engineering Calculations

Assuming a 2.0 V LED drop, `I_LED = (V_supply - 2.0) / 220`.

| Supply | Estimated LED current | Power in R1 |
| --- | ---: | ---: |
| 3.7 V | 7.73 mA | 13.14 mW |
| 4.2 V | 10.00 mA | 22.00 mW |

These estimates cover only the LED branch. They are not the total board current. **Battery-life calculation: Pending** - measure the total current and confirm the cell capacity first.

For the earlier simulation, each coil half was assumed to be 100 uH with coupling 0.98. The series-aiding estimate is 396 uH. With C3 = 4.7 nF, a simple LC calculation gives about 116.7 kHz. This estimate leaves out transistor behaviour and loading, so it differs from the simulation result.

---

## 7. Construction Photographs

Assembly is complete. These photographs show the actual search coil, circuit enclosure, external battery holder and PVC handle.

![Completed metal detector](images/construction/assembled_device_overview.jpg)

[Full-length view of the completed device](images/construction/assembled_device_portrait.jpg)

The current coil size was limited by the available budget. A larger coil is a proposed improvement to test, not a verified solution. Changing the coil will require checking its inductance and readjusting the circuit.

---

## 8. Test Evidence & Measurements

### Latest simulation: estimated coil, 10 December 2026

The latest standalone ngspice study uses two estimated 80 microhenry coil sections, 1.1 ohm resistance per section, assumed coupling 0.98, and a 100 kohm adjustment setting. At 3.7 V with a 1 kohm substitute load, the model gives **132.502 kHz** and **9.559 mA mean supply current**. The load is a resistor, not a model of buzzer sound.

![Latest estimated-coil waveform](simulation/estimated_coil_2026-12-10/nominal/estimated_coil_waveform.png)

[Read the explanation, coil calculation, load comparisons and limitations](simulation/estimated_coil_2026-12-10/README.md). The circuit decks, numerical results, run logs and full nominal waveform data are included there. These results do not demonstrate metal detection or predict its distance.

### Earlier simulation evidence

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

### File checks

| Check | Recorded result |
| --- | --- |
| ERC | 0 violations |
| DRC | 0 violations |
| Unconnected items | 0 |
| Schematic-to-PCB parity issues | 0 |

The [ERC](docs/ERC_report.txt) and [DRC](docs/DRC_report.txt) reports list the configured exclusions. The [schematic](docs/Schematic.pdf), [PCB layout](docs/PCB_Layout.pdf) and [footprint dimensions](docs/Footprint_Check.md) are included. Gerber and drill files are in `hardware/fabrication` for design review.

### Current hardware observations

The board and coil have been assembled. The team reports detection of large objects such as a solder roll, while scissors and a steel ruler were not detected. Distance and repeatability have not yet been measured. The team also reports detection at very close range and detection of a large steel object with wood between it and the coil. The wood thickness, object size and distance were not measured. Whether bare wire touched the target in the contact test has not yet been clarified. The cause of the limited response is not confirmed.

### Remaining hardware measurements

**Status: assembly complete; initial detection tests completed with limited response. Quantitative measurements remain pending.**

| Test | Procedure and evidence to record | Status |
| --- | --- | --- |
| Part fit and pin order | Part sizes checked by the team; verify actual transistor pin order | Part fit checked |
| Coil | 25–middle–25 turns; about 6 cm diameter; 0.31 mm wire. Measure inductance and resistance | Built; electrical values estimated |
| Initial power-on | Use current limiting; record supply voltage, total current and component heating | Pending |
| Oscillator and R3 | Measure the coil waveform at recorded R3 settings | Pending |
| Buzzer | Separate buzzer test completed; record supply and current | Qualitative test completed |
| Metal detection | Large objects detected; scissors and steel ruler not detected. Record distance and repeatability | Limited response |

The design files pass the recorded check settings, and the simulation produces a repeated signal. Part fit and buzzer operation have been checked qualitatively by the team. Current consumption, battery life and detection distance remain unmeasured. Simulation results are separate from hardware measurements.

---

## 9. Fault Log & Diagnostics

The current hardware limitation is detection of large objects only. Scissors and a steel ruler were not detected. The cause remains unconfirmed; coil measurements and controlled tests are the next steps. The available budget limited the present coil size. A larger coil is planned for comparison, followed by circuit readjustment and new distance tests. The following entry records an earlier design-file correction.

| Issue | Evidence | Correction | Check result |
| --- | --- | --- | --- |
| R3 part mismatch | The selected part is a 3296W 100 kohm trimmer; the earlier files used a fixed 100 ohm resistor | Updated the schematic, footprint, model and related documents in revision 04; joined R3 terminals 2 and 3 | ERC/DRC and schematic-to-PCB checks report 0 under the recorded settings; nominal simulation rerun at RSET = 50 kohm |

Assembly and part fit are complete. Initial hardware tests show a limited response; further measurements are needed.

---

## 10. Operating Instructions & Maintenance

**Hardware-verified operating instructions: Pending.** The steps below are the initial test plan.

1. Disconnect power. Check component polarity, BC547 pin order and the three coil connections.
2. Check the actual 3296W terminal numbering. Measure about 50 kohm between terminal 1 and joined terminals 2/3 as an initial test setting. This is a model setting; the detection adjustment has not been verified.
3. Check J1: pad 1 is positive and pad 2 is ground. Check for a short circuit before power-on.
4. Start with a current-limited supply and record voltage, total current and the coil waveform.
5. Check the buzzer and test metal objects only after the initial electrical checks. Record each R3 setting and test condition.

### Shutdown and storage

Disconnect the supply before touching or changing the circuit. Inspect solder joints, coil leads and battery wires before the next test. Store the cell so its terminals cannot touch loose metal objects.

**Final operating behaviour and maintenance checks: Pending** - update after hardware testing.

---

## 11. Member Contributions

Pichawee Rungwiboonthikun and Sirawit Lila worked together on all parts of the project. Both members shared the work and helped each other throughout the project.
