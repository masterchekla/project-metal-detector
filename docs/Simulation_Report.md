# Project Metal Detector

## Simulation report

Members: Pichawee Rungwiboonthikun and Sirawit Lila.

We simulated the two-transistor circuit with a coupled coil. The supply is 3.7 V. Each coil half is assumed to be 100 uH, with coupling 0.98 and resistance 0.5 ohm per half. RV1 is fixed at 100 kohm. We used a generic NPN model and a simple LED model. A 1 kohm resistor represents the buzzer load. It does not model the sound.

The transient run covers 0 to 2 ms, with a maximum step of 20 ns. KiCad exported 186,420 samples for v(coil_b). In the last 0.5 ms, the repeated signal is about 98.00 kHz. Its model voltage ranges from -7.12 to 15.29 V. Frequency is calculated from rising crossings of 4 V in the exported data.

The full plot shows startup and the later repeated signal. The zoomed plot shows individual cycles. Both images are direct KiCad exports.

The high and negative collector voltages are model results. This basic transistor model does not include every breakdown effect. These values are not component ratings.

Changing the assumed coil value changes the simulated frequency. This is useful for checking the model response, but it does not show the detection distance or the metal type. Hardware test results are not part of this report.

Model definitions are in simulation/kicad/nominal.inc. The full settings and separate engine cases are in simulation/README.md.
