# Banco Duplo

<img src="images/banco_duplo.webp" alt="Banco Duplo" width="720">

Guitar amp after the Mesa/Boogie Dual Rectifier Solo Head with two channels, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

The heavy sound of the nineties: a lot of gain, big loose lows, scooped middle, biting treble. The red channel does that, the orange one does crunch and clean.

- **Place:** after overdrives, before delay and reverb. A screaming overdrive in front with its Level up and its Overdrive at zero ([Grito](../pedals/grito.md)) makes it tight.
- **Channel:** click the light at the end of a row of knobs. Upper row and orange light, or lower row and red light.
- **Clean:** click the green light. Takes the gain out of the orange channel.
- **Bass:** a lot comes out already at 30 %. High gain wants it low.
- **Presence:** the red one brightens before Master, the orange one in the power amp.
- **Right-click, Channel style:** Orange to Modern or Red to Vintage make both channels work like one of them. Modern takes the power amp's feedback away, which makes it louder and rougher.
- **Right-click, Rectifier:** Vacuum Tubes give in when you play hard, Silicon Diodes stay firm and are louder.

| To get | Channel | Gain | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Low tuned riffs | Red, diodes | 56 % | Bass 44, Mid 38, Treble 62, Presence 46 % | 42 % | Detuned In Denim |
| Tight modern metal | Red, diodes, Grito in front | 46 % | Bass 38, Mid 52, Treble 58, Presence 40 % | 42 % | Diamond Plate |
| Big crunch | Orange, tubes | 60 % | Bass 36, Mid 60, Treble 58, Presence 52 % | 46 % | Both Tubes Glowing |
| Clean | Orange, Clean | 45 % | Bass 45, Mid 50, Treble 55 % | 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Dual Rectifier Solo Head, two channels, "Rev F" |
| Circuit we follow | The maker's drawing of May 1993, preamp RF-1F [1] |
| Compared with | The maker's papers of the Trem-O-Verb [2] and of the later head with three channels [3], which share the power amp |
| Tubes | Five 12AX7, one of them for the effects loop; four 6L6; two 5U4 |
| Looks | Drawn after photos of a head of April 1993 [8] |
| Cabinet it is meant for | [4x12 Vintage 30](../cabs/v30_4x12.md), recorded from one of the same maker |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | its front plate and papers |
| Supply voltages | 460 V anodes, 454 V screens, 422, 406 and 402 V for the preamp | [1]. The Trem-O-Verb has the same but 380 V at the last [2] |
| Bias | -51 V for 6L6, -39 V for EL34 | [1]. We use 6L6 |
| Mains transformer | 2 x 350 V | [1]. A replacement is sold with 2 x 345 V [4] |
| Output transformer | about 2 kΩ from anode to anode | others: the maker of a replacement [5] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R211 | 1 MΩ | From the input to ground | no, a guitar does not notice |
| V1A, R221, R291, C31 | 12AX7, 220 kΩ, 1.8 kΩ, 1 µF | First tube, for both channels | yes |
| C21, R321, C9, R110, C10, R322 | 20 nF, 2.2 MΩ, 2 nF, 680 kΩ, 82 pF, 2.2 MΩ | To Gain. Little bass gets through | yes |
| Gain of each channel, with 1 nF across it | 250 kΩ | Distortion | yes. The drawing says 1 MΩ, see below |
| R241, C12 | 470 kΩ, 20 pF | To the second tube | yes |
| V2A, R201, R292, C32, C22, R242, R212 | 12AX7, 100 kΩ, 1.8 kΩ, 1 µF, 20 nF, 470 kΩ, 1 MΩ | Second tube | yes |
| V2B, R202, C6, R103 | 12AX7, 100 kΩ, 1 nF, 39 kΩ | Third tube. With so little current it cuts off one half of the wave early | yes |
| C27, R106, R225 | 20 nF, 330 kΩ, 220 kΩ | To the fourth tube | yes |
| V3A, R224, R293, C33 | 12AX7, 220 kΩ, 1.8 kΩ, 1 µF | Fourth tube | yes |
| R271, R272, R277, LDR3, LDR10 | 47 kΩ each | Clean takes the capacitors away from the first, second and fourth cathode: less gain | yes |
| V3B, R203 | 12AX7, 100 kΩ | Cathode follower for the tone controls | yes |
| C5, R274, C25, C26 | 500 pF, 47 kΩ, 20 nF twice | Tone controls of the orange channel | yes |
| C4, R273, C23, C24 | 680 pF, 47 kΩ, 20 nF twice | Tone controls of the red one | yes |
| Treble, Bass, Mid | 250 kΩ, 1 MΩ, 25 kΩ | Of each channel | yes |
| R215 | 1 MΩ | Joins the tone controls of both channels | yes, the channel that is off counts as a load |
| C7, R253, R354, LDR7 | 3 nF, 22 kΩ, 10 kΩ | Takes treble from the orange channel, more of it in its vintage style | yes |
| C8, R254, red Presence | 3 nF, 22 kΩ, 25 kΩ | The same for the red one, with a knob | yes |
| Master, R263, C10, LDR16 | 1 MΩ, 82 kΩ, 82 pF | Clean lets more through past Master | yes |
| V4 | 12AX7 | Effects loop | no, bypassed. It only draws its current |
| LDR1 to LDR20 | light dependent resistors | Switch channels and styles | yes, 250 Ω lit and 50 MΩ dark, within 10 ms |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C28, R214, V5 | 20 nF, 1 MΩ, 12AX7 | Phase inverter | yes |
| R281, R104, R341, R353, R372, R213, C40 | 82 kΩ, 90 kΩ, 470 Ω, 10 kΩ, 4.7 kΩ, 1 MΩ, 0.1 µF | Its resistors | yes |
| C1, C2, C3 | 120 pF twice, 75 pF | Keep it calm above the music | yes |
| C41, R275, R276, LDR19, LDR20 | 0.1 µF, 47 kΩ twice | Feedback from the 8 ohm winding: none in modern style, some in vintage style, twice as much in Clean | yes |
| C52, orange Presence | 0.1 µF, 25 kΩ | Presence of the power amp. It stays connected while the red channel plays | yes |
| C31, C32, R222, R223 | 47 nF, 220 kΩ, 1.5 kΩ for each tube | Coupling, bias, grid resistors | yes |
| V6 to V9 | four 6L6GC, 1 kΩ for each screen | Power tubes | yes |
| Mains transformer, two 5U4 or 1N4007 | 2 x 350 V | Voltage falls while the amp plays loud | yes, without hum |
| Two capacitors, two resistors | 220 µF twice in a row, 300 kΩ together | Anodes | yes |
| Choke, C64 | 30 µF | Screens | yes, 5 H and 360 Ω |
| R502, R261, R252, C61 to C63 | 2.7 kΩ, 15 kΩ, 22 kΩ, 30 µF each | Inverter and preamp | yes |
| "Bold" and "Spongy" | switch in the mains | Lower voltages | no, always Bold. Nobody published how much lower |

### Where the sources disagree

| What | They say | We use |
|---|---|---|
| Gain | 1 MΩ on the drawing of May 1993 [1]. 250 kΩ on a second drawing, by a list of its owners [6], and in the parts lists of both later amps [2][3]. Owners measured 190 and 228 kΩ in amps of Rev G and Rev E, with the rest of the circuit connected [7] | 250 kΩ, audio |
| Master | 1 MΩ [1][3], 150 kΩ on that second drawing [6]. The maker's service told an owner 1 MΩ [7] | 1 MΩ, audio |
| Red Presence | 25 kΩ [1], 100 kΩ on the second drawing [6] and in the Trem-O-Verb [2] | 25 kΩ |
| C10 at the Gain | 82 pF [1], 120 pF in the Trem-O-Verb [2] | 82 pF |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain, for each channel | 250 kΩ audio | 55, red 60 % | 15 % at half | see above; the taper is ours |
| Treble | 250 kΩ linear | 50, red 55 % | divider | schematic |
| Mid | 25 kΩ linear | 55, red 50 % | divider | schematic |
| Bass | 1 MΩ audio | 45, red 40 % | 15 % of the resistance at half | schematic; the taper is ours |
| Presence, orange | 25 kΩ linear | 50 % | resistance in series with C52 | schematic |
| Presence, red | 25 kΩ linear | 50 % | resistance in series with C8 | schematic |
| Master | 1 MΩ audio | 40, red 35 % | 15 % at half | schematic; the taper is ours |
| Channel | footswitch | Red | the orange and the red light | schematic |
| Clean | footswitch | off | the green light. Only for the orange channel | schematic |
| Channel style | switch on the back | Normal | in the right-click menu: Normal, Orange to Modern, Red to Vintage | schematic |
| Rectifier | switch on the back | Vacuum Tubes | in the right-click menu: Vacuum Tubes, Silicon Diodes | schematic |
| Power | switch with a blue light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of a head of April 1993 [8]: polished plate with raised diamonds, brushed vent with a black badge, two rows of chrome knobs whose screw hole tells where they stand, the round emblem, the order of lights, switches and jacks. The names are our own, in free fonts. The black panel is higher than on the real amp, so that the knobs are large enough for a mouse. The handle is left out. Standby, the knob "Loop Active Master", its light and both jacks are only painted. On the real amp the lights only tell which channel is on; here they switch it, because there is no footswitch.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, the Presence of the channel at 0 %, rectifier tubes.

Red channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -4.6 | 26.2 | 30.8 | 24.0 | 23.6 | 25.5 | 22.9 | -1.9 |
| Gain 25 / 100 % | -15.2 / 12.0 | 15.6 / 42.8 | 20.2 / 47.5 | 13.4 / 40.5 | 13.4 / 38.6 | 15.9 / 37.3 | 14.1 / 31.5 | -10.0 / 5.0 |
| Treble 0 / 100 % | -3.7 / -5.4 | 27.5 / 24.9 | 33.1 / 28.5 | 27.8 / 21.2 | 26.7 / 23.0 | 26.9 / 26.8 | 23.7 / 27.5 | -1.2 / 6.7 |
| Mid 0 / 100 % | -4.9 / -4.3 | 25.9 / 26.6 | 30.3 / 31.5 | 21.4 / 25.8 | 19.5 / 25.4 | 23.1 / 26.7 | 21.1 / 23.8 | -3.6 / -1.0 |
| Bass 0 / 100 % | -13.4 / -2.1 | 20.0 / 27.2 | 27.5 / 30.8 | 24.5 / 23.3 | 24.8 / 23.4 | 25.9 / 25.5 | 23.0 / 22.9 | -1.9 / -1.9 |
| Presence 100 % | -4.6 | 26.1 | 30.7 | 23.8 | 23.9 | 27.2 | 26.1 | 2.0 |
| Red to Vintage | -5.3 | 20.1 | 24.5 | 19.4 | 18.9 | 19.7 | 14.8 | -11.9 |
| Silicon Diodes | -2.0 | 28.8 | 33.5 | 26.6 | 26.3 | 28.1 | 25.5 | 0.6 |

Orange channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -5.3 | 20.2 | 24.0 | 18.5 | 16.8 | 17.6 | 13.3 | -13.0 |
| Gain 25 / 100 % | -15.8 / 11.3 | 9.6 / 36.8 | 13.4 / 40.7 | 7.9 / 34.9 | 6.5 / 31.8 | 8.0 / 29.4 | 4.6 / 22.0 | -21.1 / -6.1 |
| Treble 0 / 100 % | -4.4 / -6.1 | 21.4 / 18.9 | 26.2 / 21.7 | 22.6 / 15.1 | 21.2 / 15.4 | 20.2 / 18.0 | 14.8 / 16.5 | -12.1 / -6.2 |
| Mid 0 / 100 % | -5.6 / -4.9 | 19.9 / 20.5 | 23.6 / 24.7 | 16.2 / 20.3 | 11.3 / 19.0 | 14.8 / 19.0 | 11.4 / 14.3 | -14.7 / -12.1 |
| Bass 0 / 100 % | -14.3 / -2.7 | 13.6 / 21.3 | 20.3 / 24.0 | 18.5 / 17.8 | 18.1 / 16.5 | 18.1 / 17.5 | 13.4 / 13.3 | -13.0 / -13.0 |
| Presence 100 % | -5.6 | 19.1 | 24.4 | 20.1 | 20.1 | 23.2 | 22.2 | -1.1 |
| Orange to Modern | -4.6 | 26.1 | 30.6 | 23.3 | 21.9 | 24.6 | 23.6 | -0.3 |
| Clean | -6.7 | 10.4 | 8.8 | 0.3 | -2.5 | -0.7 | -1.1 | -22.9 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_duplo/BancoDuploCircuit.*` | The circuit |
| `amps/banco_duplo/BancoDuplo.cpp` | Knobs, lights, layout |
| `render/amps/banco_duplo.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. Every part includes the grid of the next tube.
- Both channels go through the same tubes, so only the one in use is calculated. The knobs glide over in 10 ms, as the light dependent resistors do.
- The channel that is off is a load for the one that is on: 1 MΩ at the tone controls. It is audible in the peaks only, while they cut the cathode follower off.
- The rectifier is calculated without its hum, as in [Fenda Baixista](fenda_baixista.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 (12AX7) | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| 5U4GB, two side by side | 75 V at one ampere together | manual: General Electric gives 44 V at 225 mA for each half [9] |
| Silicon diodes | 2.5 V at one ampere | ours, usual for two 1N4007 in a row |
| Winding in front of them | 350 V, 40 Ω | schematic; the resistance is ours and makes the 460 V of the drawing with diodes |
| Output transformer | 2000 Ω from anode to anode | others [5] |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Choke | 360 Ω, 5 H | the resistance follows from the voltages of the drawing, the coil is ours, usual for this part |
| Current for the effects loop | as 136 kΩ | ours, two tubes of its kind |

At rest the model has 461, 454, 423, 404 and 403 V at the five supplies with diodes, within 1 % of the drawing, and 26 mA in each power tube. With rectifier tubes it has 432, 427, 397, 379 and 379 V and 18 mA, for which the drawing gives nothing. The drawing also has the voltages at every tube:

| Tube | Anode, drawing | Anode, model | Cathode, drawing | Cathode, model |
|---|---|---|---|---|
| V1A | 200 V | 209 V | 1.6 V | 1.6 V |
| V2A | 280 V | 285 V | 2 V | 2.1 V |
| V2B | 384 V | 393 V | 6 V | 4.0 V |
| V3A | 213 V | 221 V | 1.6 V | 1.7 V |
| V3B | 415 V | 423 V | 216 V | 222 V |
| V5B, V5A | 280 V twice | 289 and 285 V | 48 V | 48 V |

Only the third tube differs more than 5 %. It rests almost cut off, where two tubes of the same kind differ most.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoDuplo", "BancoDuplo circuit" and "BancoDuplo cost". References from `tests/spice/banco_duplo.py`, where ngspice solves the whole amp at once with both channels, every light dependent resistor, real windings and the rectifier, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Orange, Clean, tubes: Gain 60, Master 40 | -42.9 dB | -44 dB | -42 |
| vintage | 110 Hz, 0.2 V | Orange, tubes: Gain 70, Treble 60, Mid 70, Bass 40, Presence 80, Master 60 | -33.3 dB | -40 dB | -30 |
| modern | 82.4 Hz, 0.1 V | Red, diodes: Gain 60, Mid 30, Master 40 | -39.4 dB | -40 dB | -37 |
| full | 110 Hz, 0.3 V | Red to Vintage, tubes: Gain 100, Treble 70, Mid 80, Bass 60, Presence 90, Master 100 | -28.0 dB | -33 dB | -25 |

Knobs that are not named are at 50 %. In a nearly square wave a shift of one microsecond already makes a difference of -20 dB, so the loud cases look worse than they are.

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion, diodes | 90 to 125 W | 102 W |
| The same with rectifier tubes | 65 to 100 W | 69 W |
| Power at most, diodes and tubes | below 150 and 120 W | 119 and 82 W |
| At rest | the five supplies within 3 %, the current within 8 % | passes |
| Unwanted sound, red Gain 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -34.5 / -28.5 / -29 dB | -37 / -33 / -41 dB |
| Click of Channel, Clean, Channel style, Rectifier | -60 dB | -73 dB and lower |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 11 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- **The value of the Gain pots is disputed**, see section 3. With 1 MΩ the amp would have a little more gain, and more treble while Gain is low.
- There are at least four revisions of this amp with two channels, which players tell apart by sound. This is the one of the drawing, and we have no papers of the others.
- The Spongy switch and the effects loop are left out. On the real amp the loop can also be active, and then its two tubes and its Master are in the way of the sound.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 38 dB below a loud 1318.5 Hz tone and 45 dB below 2637 Hz.
- The data of the transformers, their losses and the choke are estimates. They decide how firm the lowest notes are.

## 8. Sources

1. Mesa/Boogie, drawing of the Dual Rectifier with two channels, May 1993: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_dualrectifier.pdf
2. Mesa/Boogie, papers of the Trem-O-Verb: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_tremoverb.pdf
3. Mesa/Boogie, papers of the Dual Rectifier with three channels: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_3ch_dual_rectifier.pdf
4. TAD, mains transformer to replace that of the Dual Rectifier: https://www.tubeampdoctor.com/en/mains-transf.-for-mesa-boogie-dual-rectifier-mk3-mk4-etc.
5. TAD, output transformer to replace that of the Dual Rectifier: https://www.tubeampdoctor.com/en/output-transf.-for-mesa-boogie-dual-rectifier-heartbreaker-dc-10-2-ninety-2-100?c=105. We only saw the summary of it that a search engine shows
6. The Boogie Board, values of the pots on two drawings: https://boogieforum.com/threads/different-potentiometer-values-in-schematics-2-channel-dual-rectifier.85008/
7. The Gear Forum, pots measured in amps of several revisions: https://thegearforum.com/threads/adventures-in-fractals-dual-rectifiers.3949/page-15
8. Photos of a head of April 1993, front and back: https://www.gbase.com/gear/mesa-boogie-dual-rectifier-rev-f-solo-head-2-channel-100-watt-guitar-amp-head-1993-various
9. General Electric, 5U4GB data sheet: https://frank.pocnet.net/sheets/093/5/5U4GB.pdf
