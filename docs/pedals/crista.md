# Crista

<img src="images/crista.webp" alt="Crista" height="360">

Overdrive after the EarthQuaker Devices Plumes. Origins are explained in the [index](../README.md).

## How to use it

Use it as an always-on overdrive, as a push for a distortion behind it, or as a loud boost.

- **Place:** after compressor and octave, before Bruto or another distortion.
- **Clipping:** LED is the everyday setting. Open has no diodes, so it is much louder and more open: turn Level down first. Silicon clips earlier and is quieter.
- **As a push:** Gain low, Level high. The pedal behind it then distorts more.

| To get | Gain | Tone | Level | Clipping | Factory preset |
|---|---|---|---|---|---|
| Light overdrive | 35% | 50% | 12% | LED | first pedal in Barber Pole |
| Loud and open | 65% | 55% | 10% | Open | Open Crest |
| Push into Bruto | 25% | 50% | 55% | Silicon | Stacked Lead |

## 1. Exact model

| | |
|---|---|
| Maker and model | EarthQuaker Devices, Plumes ("Small Signal Shredder") |
| Version | The original of 2019. EarthQuaker's manual is marked "EQDPLUMV1USA-R0", © 2019 (others: seen in a search result, the file itself could not be opened) |
| Circuit we follow | PedalPCB "Greengage Overdrive", revision 10.18.19, a trace of the Plumes. Part numbers below are PedalPCB's, not EarthQuaker's |
| Why this one | It is the only open document with the corrected gain resistor (R6 = 4.7 kΩ), and its numbering is used by most builders |
| Looks | Drawn after EarthQuaker's own photos of the Plumes in its usual green and yellow [8] |

EarthQuaker has not published a schematic. The Plumes descends from the Ibanez Tube Screamer: the same clipping amplifier and tone stage, with op amp buffers instead of transistors and a supply of about ±9 V.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Input impedance | "nearly 10 megaohms" | EarthQuaker's product text, as quoted by Guitar FX Layouts [3] |
| Op amps | JFET type | the same text |
| Supply | 9 V in, turned into ±9 V inside | the same text |
| Clipping switch | symmetrical LEDs / none, op amp only / asymmetrical silicon | search result quoting the product text; PedalPCB product page [2] |
| Controls | Level, Tone, Gain | the same |

The traced circuit has R1 = 1 MΩ from input to ground, so a clone built from it shows about 0.9 MΩ (derived), not 10 MΩ. See section 7.

## 3. Circuit

Signal path: input buffer, clipping amplifier, tone, level, output buffer.

### Parts (all values: schematic, PedalPCB)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1 | 1 MΩ | Input to ground | no, our source has no impedance |
| R2 | 1 kΩ | Input series | yes |
| C1 | 33 nF | Input coupling | yes |
| R3 | 10 MΩ | Bias of the input buffer | yes |
| IC1.1 | ½ TL072 | Input buffer | yes |
| C2 | 1 µF | Coupling | yes |
| R4 | 10 kΩ | Bias of the clipping amplifier | yes |
| IC2.1 | ½ TL072 | Clipping amplifier, non-inverting | yes |
| C3 | 56 pF | Treble cut across the feedback | yes, plus the diodes' own capacitance |
| C4 | 100 nF | Gain leg | yes |
| R6 | 4.7 kΩ | Gain leg | yes |
| R5 | 47 kΩ | Smallest feedback resistance | yes |
| GAIN | 1 MΩ, printed "B" (linear) | Feedback rheostat | yes, but audio taper, see below |
| D1, D2 | 3 mm red LEDs, one each way | Clipping, switch position LED | yes |
| D4 against D3 + D5 | 1N4148, one against two in series | Clipping, switch position Silicon | yes |
| MODE | SPDT on/off/on | Selects the diodes, centre = none | yes |
| R7 | 1 kΩ | Tone input | yes |
| C5 | 47 nF | Fixed treble cut | yes |
| R8 | 10 kΩ | Bias | yes |
| TONE | 20 kΩ, "W" taper | Tone | yes |
| C6 | 470 nF | Tone leg | yes |
| R9 | 330 Ω | Tone leg | yes |
| IC2.2 | ½ TL072 | Tone amplifier | yes |
| R10 | 1 kΩ | Tone feedback | yes |
| C7 | 56 pF | Stability | yes |
| R11 | 1 kΩ | Series | yes |
| C8 | 1 µF | Coupling | yes |
| LEVEL | 100 kΩ linear | Level | yes |
| C9 | 1 µF | Coupling | yes |
| R12 | 1 MΩ | Bias of the output buffer | yes |
| IC1.2 | ½ TL072 | Output buffer | no, passes the signal unchanged |
| C10, R13, R14 | 10 µF, 100 Ω, 100 kΩ | Output coupling (0.16 Hz) | no |
| D100 | 1N5817 | Reverse polarity protection | only as a voltage drop |
| IC100 | TC1044SCPA | Makes the negative supply | only as a voltage |
| C100, C101, C102 | 10 µF, 100 µF, 100 µF | Supply | no |
| R100, LED | 4.7 kΩ, red | Status light | no |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input high-pass C1, R3 | 0.48 Hz |
| C2, R4 | 15.9 Hz |
| Gain leg C4, R6 | 339 Hz. Below it the gain falls towards 1, which keeps the lows clean, as in a Tube Screamer (720 Hz) but lower |
| Gain above the leg | 1 + (47 kΩ + pot) / 4.7 kΩ = 11 (20.8 dB) to 224 (47.0 dB) |
| Gain at the default knob, 45 % | 36.7 (31.3 dB) |
| Treble cut of C3 at full gain | 2.7 kHz (1.8 kHz with the LEDs' 30 pF) |
| Treble cut of C3 at lowest gain | 60 kHz |
| Fixed treble cut R7, R8, C5 | 3.7 kHz, with 0.8 dB loss |
| Tone leg C6, R9 | 1.03 kHz |
| Supply | +8.75 V and -8.4 V |

### Values that were in doubt

| Value | Conflict | Decision |
|---|---|---|
| R6 | PCB Guitar Mania "Pluma Drive" v1.1 (25 March 2020) draws 1 kΩ (as its R5). Older versions of the PedalPCB drawing had 1 kΩ too. The current PedalPCB document has 4.7 kΩ | 4.7 kΩ. A builder who owns a real Plumes found 1 kΩ far too bright and 4.7 kΩ identical to the original [3]. A second layout author corrected it the same way [4]. With 1 kΩ the corner would be 1.6 kHz and the highest gain 1048 |
| GAIN taper | Both drawings print "B1M" (linear) | Audio taper. One person who traced a Plumes read "A1M" on the pot [3], and a third layout page marks the taper as corrected to audio [5] |
| C3 | One tracer reports 56 pF "in parallel with the 1M input resistor" [3] | Ignored. It does not match either drawing and could be a different capacitor at the input. See section 7 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 100 kΩ linear | 12 % | linear divider | schematic |
| Tone | 20 kΩ W | 50 % | S-shaped, `sTaper()` | schematic for the type, ours for the exact curve |
| Gain | 1 MΩ audio | 45 % | 47 kΩ + 1 MΩ × `audioTaper()` | others for the taper, ours for the exact curve |
| Clipping | LED / Open / Silicon | LED | which diodes sit across the feedback | schematic |

Defaults are ours. Level starts at 12 % because the pedal is then about as loud as the clean signal; a real one at noon is far louder than its bypass.

| Gain knob | Feedback resistance | Gain above 339 Hz |
|---|---|---|
| 0 % | 47 kΩ | 11 (20.8 dB) |
| 50 % | 197 kΩ | 43 (32.7 dB) |
| 100 % | 1047 kΩ | 224 (47.0 dB) |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/crista/CristaCircuit.h` | The circuit, part by part |
| `pedals/crista/Crista.cpp` | Knobs, defaults, layout |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `core/dsp/Netlist.h`, `core/dsp/Section.h` | Turn the parts into equations and solve them |
| `render/pedals/crista.json` | The looks, measured on the photos |

- Four sections solved one after another: buffer, clipper, tone, level. They are cut where an op amp output drives the next part, so nothing flows back.
- Runs at 8× below 60 kHz, 4× below 120 kHz, 2× above: about 353 to 384 kHz. Capacitors use the trapezoidal rule.
- Knobs glide over 30 ms and are applied every 128 oversampled samples.

| Constant | Value | Origin |
|---|---|---|
| TL072 bandwidth | 3 MHz | typical data sheet figure, source not recorded |
| Output limits | -8.4 V and +8.75 V, bending 1.66 V before them | ours: 9 V less a Schottky diode, and an estimate of what the TC1044 delivers |
| Extra capacitance across the feedback | 30 pF with LEDs, 6 pF with silicon | ours: 15 pF per LED; 4 pF for the single diode plus 2 pF for the two in series |

Simplifications: the diodes' capacitance is constant, and the op amp has no slew rate limit (the SPICE reference has 13 V/µs). Left out: R1, the output buffer, everything in the supply, noise, charge pump whine.

### Differences in the looks

- Other names, in similar letters. The waves are our own drawing in the manner of the original.
- The light stands above the footswitch and not beside it.
- 1, 2 and 3 at the switch are LED, Open and Silicon.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Crista", "Crista circuit" and "Crista cost". References from `tests/spice/crista.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Tone / Level, clipping | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| led | 196 Hz, 0.25 V | 70 / 50 / 50, LED | 0.943 V | -62.3 dB | -57 | -43.4 dB |
| opamp | 82.4 Hz, 0.5 V | 100 / 80 / 100, Open | 7.293 V | -37.3 dB | -34 | none (no diodes) |
| silicon | 329.6 Hz, 0.15 V | 50 / 20 / 70, Silicon | 0.432 V | -64.3 dB | -59 | -84.0 dB |
| quiet | 110 Hz, 4 mV | 0 / 100 / 50, Silicon | 0.028 V | -91.7 dB | -80 | -114.9 dB |
| bass | 41.2 Hz, 1.0 V | 90 / 0 / 60, LED | 1.612 V | -65.4 dB | -60 | -51.0 dB |

The "opamp" case is the worst because the op amp hits the supply, and the edges land a fraction of a sample apart.

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -80 / -66 / -60 dB | about -84 to -86 / -71 to -72 / -65 to -67 dB |
| Gain knob range at 700 Hz | 20 to 27.5 dB | passes |
| No diodes louder than LEDs | by 3 to 20 dB | passes |
| LEDs louder than silicon | by 1 to 12 dB | passes |
| Processing cost, stereo 48 kHz | 8 % of a core | 2.3 % typical, 3.2 % at its loudest, with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real Plumes.** The checks prove that the code solves this drawing, not that the drawing is right.
- **The two drawings are not independent.** PCB Guitar Mania numbers its parts almost exactly like PedalPCB and repeats the same early R6 mistake, so it was probably redrawn from an earlier PedalPCB version. Two drawings that agree are therefore weaker evidence than they look.
- **Input impedance.** The maker says nearly 10 MΩ, the drawing has a 1 MΩ resistor (R1) in front. Inaudible in the plugin, because an audio interface already sets the load on the guitar.
- **Possible 56 pF at the input.** One tracer mentions it. At the input it would only cut far above hearing. Not modelled.
- **LED model.** The knee voltage is our estimate, not a measurement. It sets how loud the LED mode is: 0.1 V more makes it about 0.5 dB louder.
- **Taper curves.** "Audio" and "W" describe a family. The exact shape is ours, so knob positions can differ from an original while the range is right.
- **Which way the silicon diodes point.** Taken from the drawing: one diode conducts when the output is negative against the inverting input, two when it is positive. It only decides which half of the wave is flattened more.
- **Supply voltage.** A charge pump sags under load. -8.4 V is an estimate and only matters in the Open position.

## 8. Sources

1. [PedalPCB, Greengage Overdrive build document](https://docs.pedalpcb.com/project/Greengage.pdf), revision 10.18.19: parts list and schematic. All part values.
2. [PedalPCB, Greengage product page](https://www.pedalpcb.com/product/greengage/): clipping modes.
3. [Guitar FX Layouts, EarthQuaker Devices Plumes](https://tagboardeffects.blogspot.com/2020/08/earthquaker-devices-plumes.html): the maker's text, and comments on R6, the pot marked A1M and the 56 pF capacitor.
4. [Perf and PCB Effects Layouts, EarthQuaker Devices Plumes](http://effectslayouts.blogspot.com/2019/10/earthquaker-devices-plumes.html): the R6 correction, the 338 Hz corner.
5. [Dirtbox Layouts, EarthQuaker Devices Blumes](https://dirtboxlayouts.blogspot.com/2024/02/earthquaker-devices-blumes.html): the gain taper correction, on the bass version of the pedal.
6. [PCB Guitar Mania, Pluma Drive](https://pcbguitarmania.com/wp-content/uploads/2020/03/Pluma-Building-Docs.pdf), v1.1, 25 March 2020: second drawing.
7. [Vero P2P, Plumes](https://vero-p2p.blogspot.com/2020/08/earthquaker-devices-plumes-vero-layout.html) and [Stomp Box Schematics, Greengage](https://stompboxschematics.com/circuits/greengage-overdrive-by-pedalpcb/): read for further comments, no values used.
8. [EarthQuaker Devices, Plumes](https://www.earthquakerdevices.com/plumes): photos from above and from the side, for the artwork.
