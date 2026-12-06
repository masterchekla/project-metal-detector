# Basic Calculations

## Values used

R1 = 220 ohm, R2 = 2.2 kohm, R3 = 100 ohm, RV1 = 100 kohm, C1 and C2 = 22 pF, C3 = 4.7 nF. The supply cases are 3.7 V and 4.2 V.

## LED branch estimate

For a simple hand calculation, assume an LED drop of 2.0 V.

`I_LED = (V_supply - V_LED) / 220`

| Supply | Estimated LED current | R1 power |
| --- | ---: | ---: |
| 3.7 V | 7.73 mA | 13.14 mW |
| 4.2 V | 10.00 mA | 22.00 mW |

These are estimates. The SPICE diode model gives a different LED voltage, so its current does not exactly match this calculation.

## RV1 supply load

`I_RV = V / R_RV` and `P_RV = V^2 / R_RV`.

At 100 kohm, the current is 0.037 mA at 3.7 V and 0.042 mA at 4.2 V. At 4.2 V, the power is about 0.176 mW. These small values apply only at 100 kohm. The current rises sharply if the resistance is reduced. The present layout must not be treated as safe at every VR setting.

## Coil estimate for simulation

Each half is assumed to be 100 uH with a coupling factor of 0.98. This value is not calculated from the wire diameter and is not a measured coil value.

For a series-aiding connection, the simple total estimate is:

`L_total = L_A + L_B + 2 k sqrt(L_A L_B) = 396 uH`

Using C3 = 4.7 nF gives:

`f_ideal = 1 / (2 pi sqrt(L_total C3)) = about 116.7 kHz`

This simple LC estimate is not the expected exact transistor oscillator frequency. The transistor model, loading, coil resistance and other capacitors also affect the simulated signal.
