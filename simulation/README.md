# Project Metal Detector: Simulation

This study checks the circuit response in a simulator. It is separate from the hardware test.

## Model settings

- Engine: ngspice 46, supplied with KiCad 10.
- Generic NPN model: `NPN_SIMPLE`. It is not a fitted model of a specific BC547 part.
- LED: a simple diode model with Is = 1e-20 A, N = 2 and Rs = 5 ohm.
- Active buzzer: replaced by a 1 kohm resistor. This model does not produce sound.
- Coil: 100 uH per half, coupling 0.98 and 0.5 ohm resistance per half in the nominal case.
- RV1: fixed at 100 kohm during these runs.
- Supply: a short ramp from 0 V to the selected voltage between 1 and 2 us.
- Transient: 0 to 2 ms, with a maximum time step of 20 ns.
- Report interval: the last 0.5 ms.

## Results from the engine runs

| Case | Supply (V) | Each coil half (uH) | Repeated signal (kHz) | Mean source current (mA) |
| --- | ---: | ---: | ---: | ---: |
| nominal | 3.7 | 100 | 97.99 | 31.11 |
| coil_minus_5pct | 3.7 | 95 | 101.21 | 30.74 |
| coil_plus_5pct | 3.7 | 105 | 95.63 | 31.64 |
| supply_4p2 | 4.2 | 100 | 98.36 | 36.86 |
| coil_polarity_reversed | 3.7 | 100 | No sustained signal | 107.77 |

The nominal model gives a repeated signal near 98 kHz. Reducing the assumed coil inductance by 5% increases the frequency. Increasing it by 5% reduces the frequency. Reversing one half of the coil stops the repeated signal in this model.

The collector voltage can go above the supply and below ground in this model. The inductors store energy. The simple transistor model does not include every breakdown effect, so the peak voltages should not be used as part ratings.

These results show how the selected model behaves. They do not prove a detection distance, identify a metal type, or predict the actual buzzer sound.

## KiCad plots

Use the KiCad Simulator to run the saved projects. Add `V(coil_b)`, `V(drive)` and `V(buzzer_minus)` for the transient view. Use `V(led_a)` and the source current for the LED DC test. Graph files in `graphs` must come from KiCad.

## Saved KiCad results

`graphs/KiCad_transient.png` and `graphs/KiCad_transient_zoom.png` were exported directly from the KiCad Simulator. Both show v(coil_b) from the same 3.7 V run. The second image is a zoomed view, not a second test.

`results/KiCad_transient.csv` is the complete plot data exported by KiCad. Its `user0` column is v(coil_b). The case table is from separate ngspice engine runs with the same stated assumptions. The LED DC table is also an engine result; no separate KiCad LED plot is claimed.
