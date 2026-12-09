* Standalone simulation study. Coil values and load are assumed.
* NPN_SIMPLE is a generic NPN model, not a fitted BC547 model.
* Rload replaces the active buzzer. It does not simulate sound.
Vbat /VBAT 0 PWL(0 0 1u 0 2u 3.7)
D1 /led_a 0 LED_SIMPLE
C1 /VBAT 0 22p
Q1 buzzer_minus drive 0 NPN_SIMPLE
Rload /VBAT buzzer_minus 1k
Q2 coil_b bias drive NPN_SIMPLE
.param RSET=50k
* RSET is the effective pin 1 to joined pins 2+3 resistance.
R3 coil_a bias_r {RSET}
R2 bias_r bias 2.2k
C2 bias coil_a 22p
C3 coil_b coil_a 4.7n
RwireA coil_a la_int 0.5
RwireB lb_int coil_b 0.5
La la_int /VBAT 100u
Lb /VBAT lb_int 100u
Kcoil La Lb 0.98
.model LED_SIMPLE D(Is=1e-20 N=2 Rs=5)
.model NPN_SIMPLE NPN(Is=1e-14 Bf=200 Vaf=100 Ikf=0.1 Cje=12p Cjc=4p Tf=0.5n Tr=50n)
.options reltol=1e-4 abstol=1e-10 vntol=1e-6 method=gear
