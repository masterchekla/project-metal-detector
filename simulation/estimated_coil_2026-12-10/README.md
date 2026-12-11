# Estimated-coil simulation — 10 December 2026

This study checks whether the circuit model produces a repeating electrical signal. It does not simulate a metal target or predict a detection distance. The results below are computer results, not measurements of the assembled board.

## Circuit and settings

The transient analysis used the ngspice shared library supplied with KiCad 10. The standalone `.cir` files are the actual circuit decks used in the runs. They use a generic NPN model, rather than a manufacturer-specific BC547 model.

| Setting | Value |
| --- | --- |
| Supply, nominal run | 3.7 V, ramped on between 1 and 2 microseconds |
| Adjustable resistor | 100 kohm part; effective simulated resistance 100 kohm |
| Capacitors | C1 = 22 pF; C2 = 22 pF; C3 = 4.7 nF |
| Coil | Two coupled 80 microhenry sections |
| Coil wire resistance | 1.1 ohm per section |
| Coupling coefficient | 0.98, assumed |
| Buzzer substitute, nominal run | 1 kohm resistor |
| Transient run | 0–5 ms; maximum step 20 ns |
| Result window | Final 1 ms, from 4–5 ms |

The real adjustable resistor is rated 100 kohm. The simulated resistance is a chosen setting; it is not a confirmed best adjustment for detecting metal.

## Where the coil values came from

The team specified 25 turns, a middle connection, and another 25 turns: 50 turns in total. The loop diameter is about 6 cm and the enamelled wire diameter is 0.31 mm.

A Wheeler multilayer estimate was used:

`L (microhenries) = 0.8 r^2 N^2 / (6r + 9w + 10t)`

Here, r is the mean radius, N is the total turn count, and w and t describe the winding bundle dimensions. All lengths in this formula are in inches. With r about 3 cm, N = 50 and an assumed 2.2 mm by 2.2 mm bundle, the whole coil is roughly 319 microhenries. The bundle size was assumed, not measured.

For the two equal coupled sections, the model uses 80 microhenries each and k = 0.98. The series-aiding value is `80 + 80 + 2 × 0.98 × sqrt(80 × 80) = 316.8 microhenries`. Each section is approximately one quarter of the whole-coil inductance, because inductance depends approximately on turns squared.

Wire length, excluding the leads, is approximately `pi × 0.06 × 50 = 9.42 m`. Using copper resistivity 0.0172 ohm mm²/m and cross-sectional area `pi × (0.31/2)^2 = 0.0755 mm²`, the estimated resistance is about 2.15 ohms for the whole coil, rounded to 1.1 ohm per half in the model.

These are starting estimates. Winding shape, lead length and real coupling can change the values. Measure the completed coil before treating them as actual hardware values.

The Wheeler estimate follows the [Wheeler coil formula reference](https://gbppr.net/mil/emp/jimlux/hv/wheeler.htm).

## Nominal result

![Estimated-coil waveform](nominal/estimated_coil_waveform.png)

| Quantity | Model result |
| --- | ---: |
| Frequency | 132.502 kHz |
| Mean total supply current | 9.559 mA |
| Coil-end voltage, minimum | -2.128 V |
| Coil-end voltage, maximum | 9.448 V |
| Mean voltage across the load resistor | 1.509 V |
| Maximum voltage across the load resistor | 3.694 V |

The model produces a repeating signal. The coil-end voltage is measured relative to ground. Its peaks are not supply rails, safe component ratings or verified real-board voltages. The simplified transistor model does not include all real-device limitations.

[Actual circuit deck](nominal/coil80_R100000.cir) · [Numerical results](nominal/results.json) · [Run log](nominal/run.log) · [All 395,501 nominal waveform samples, compressed CSV](nominal/waveform_R100000.zip)

## Heavier load comparison

The actual part is an active 12095 buzzer marked 5 V. A resistor cannot reproduce its internal oscillator, starting threshold or sound. The 167 and 200 ohm loads are rough electrical comparisons, corresponding to about 30 and 25 mA at a steady 5 V.

| Supply | Load | Frequency | Mean supply current | Mean load voltage | Peak load voltage |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 3.7 V | 167 ohm | 132.494 kHz | 17.131 mA | 1.527 V | 3.669 V |
| 3.7 V | 200 ohm | 132.495 kHz | 15.534 mA | 1.503 V | 3.672 V |
| 5.0 V | 167 ohm | 132.714 kHz | 26.724 mA | 2.068 V | 4.968 V |
| 5.0 V | 200 ohm | 132.715 kHz | 24.824 mA | 2.098 V | 4.972 V |

The output is pulsed. A peak near the supply voltage does not mean the buzzer receives that voltage continuously. The 5 V cases are simulation comparisons; the board uses one 18650 cell and has no built-in boost circuit. These runs do not prove that the actual buzzer will start or sound at a particular loudness.

[Load-comparison decks, results and log](load_comparison/)

## What we can say

- A repeating signal appears in this assumed-coil circuit model.
- The predicted current and waveform depend on the model and load.
- No metal object is included in these runs. They do not establish sensitivity, which metals will be detected, or detection distance.
- The older 118.41 kHz result used different assumed coil and resistor settings. It remains an earlier study, not a conflicting measurement of this run.

## Actual hardware status, reported 11 December 2026

Assembly is complete. The team reports that the device currently detects only large objects, such as a roll of solder. Scissors and a steel ruler were not detected in their tests. This is a qualitative observation; object dimensions, distance, adjustment position and repeatability have not been recorded.

The reason for the limited response is not yet confirmed. Next steps are to measure the coil, record the resistor setting, and repeat the tests with each object at the same distance and orientation. The simulation alone cannot explain or resolve this hardware limitation.


## Proposed improvement and budget

The available budget limited the current coil size. The team plans to try a larger coil, readjust the circuit and compare results. This has not been tested yet, so no improvement in detection distance is claimed.

The team also reports a response at very close range and detection of a large steel object with wood between it and the coil. These are qualitative observations; dimensions and distances were not recorded. The nature of physical contact in the close-range test has not been clarified.
