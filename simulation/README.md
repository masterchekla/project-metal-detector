# Project Metal Detector: Simulation

Open `kicad/project_metal_detector.kicad_sch` in KiCad 10. Select Inspect > Simulator, open `project_metal_detector.wbk`, and run the analysis.

## Latest study — 10 December 2026

[Estimated-coil study: calculation, circuit decks, waveform and load comparisons](estimated_coil_2026-12-10/README.md). This newer run uses 80 microhenries and 1.1 ohm per coil half, coupling 0.98 and a 100 kohm setting. Its nominal result is 132.502 kHz at 3.7 V.

The instructions and settings below describe the **earlier 118.41 kHz KiCad study**. They are kept as an earlier result.

## Earlier settings and models

- R3: 3296W 100 kohm used as a rheostat. Pins 2 and 3 are joined. `.param RSET=50k` sets the effective pin 1 to joined pins 2/3 resistance for the nominal run. Change RSET in nominal.inc, reload the circuit and rerun for each setting. Real endpoint resistance and tolerance are not modeled.
- Supply: 3.7 V, rising from 0 V between 1 and 2 us.
- Coil: 100 uH per half, 0.5 ohm per half, coupling 0.98. These are assumed values.
- Transient: 0 to 2 ms, maximum time step 20 ns.
- NPN: generic NPN_SIMPLE model. It is not a fitted model of a specific BC547.
- LED: simple diode model.
- Buzzer: represented by a 1 kohm resistor. The model does not produce sound.

R1 is exported from the schematic. The other symbols are a connection guide; their device definitions are in nominal.inc. This avoids duplicate devices.

The two PNG graphs are direct KiCad exports of v(coil_b). One shows the full run and one shows a zoomed part of the same run. The model definitions are saved in nominal.inc. Calculations and results are in docs/Simulation_Report.pdf in the repository, or Simulation_Report.pdf in the submission package.

This simulation study is separate from hardware testing. It does not establish a detection distance.

The battery connects at J1 in the design. There is no variable resistor across the supply in this model.

Revision 04 nominal run: 151,358 samples, 118.41 kHz over 1.5-2.0 ms (median rising 4 V crossings). Two current plots are KiCad_transient_04.png and KiCad_transient_zoom_04.png. Both are direct PNG exports from the same KiCad Simulator run. A separate ngspice batch check tests multiple RSET values and supplies; its results are model estimates and are documented in the report.
