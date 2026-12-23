# Pedal reference

One file per pedal: the exact model it follows, published specs, every part value, how each knob maps to a physical value, how the code does it, what was checked, and what is assumed. Change a value in the code and in its file here together.

| File | Pedal | Real pedal it follows | Quality of the evidence |
|---|---|---|---|
| [aperto.md](aperto.md) | Aperto | None. Our own compressor, boost and EQ | Not applicable: every value is our choice, and each one is measured by a test |
| [abismo.md](abismo.md) | Abismo | Boss OC-2 Octaver, 1982 | Very good. Boss's own service notes with the schematic and a table of measured levels, which our model meets within 1 dB in five of six cases |
| [crista.md](crista.md) | Crista | EarthQuaker Devices Plumes | Good. Hobbyist trace, published by two board makers whose drawings probably share one origin. One resistor and one pot taper corrected by people who own the original |
| [fado.md](fado.md) | Fado | Boss BD-2 Blues Driver | Very good. Boss's own factory drawing, with reader measurements confirming two capacitors that are hard to read |
| [ferrugem.md](ferrugem.md) | Ferrugem | ProCo RAT with the LM308 | Good for the parts: two independent drawings agree. Good for the slow op amp: read from its data sheet |
| [bruto.md](bruto.md) | Bruto | Friedman BE-OD | Good for resistors and capacitors. Medium for the clipping diodes and the internal trimmer, where the sources differ |
| [hairy.md](hairy.md) | Hairy | Electro-Harmonix Sovtek Deluxe Big Muff Pi | Good for the fuzz: a published trace of the circuit the maker names. Low for gate, mids, blend and Wicker wiring: manual only |
| [enxame.md](enxame.md) | Enxame | EarthQuaker Devices Data Corrupter | Good for the circuit: public schematic of a clone that has every control of the original's manual. The oscillator chip runs far outside its data sheet, so its curve is ours |
| [turbina.md](turbina.md) | Turbina | MXR M152 Micro Flanger, 1981-82 | Very good for the circuit: MXR's factory drawing. Medium for the sweep range, which depends on timing the drawing does not give |
| [espiral.md](espiral.md) | Espiral | Boss PH-3 Phase Shifter | Medium. Digital and closed. Modes and tempo from the manual; sweep, resonance and the endless rise measured in Boss's own demo recordings; 10 stages, 12 stages and STEP judged |
| [deriva.md](deriva.md) | Deriva | Fairfield Circuitry Shallow Water | Good for the circuit: public schematic of a clone that fits everything the maker says. The timing of the random steps is ours, because it sits in a processor |
| [eterno.md](eterno.md) | Eterno | Electro-Harmonix Freeze | Good for the behaviour (manual). The algorithm is secret, so ours is our own |
| [saudade.md](saudade.md) | Saudade | Electro-Harmonix Memory Toy | Medium. No Toy schematic is public. Built from the Deluxe Memory Man circuit the manual says it is based on, with the Toy's own delay range |
| [neblina.md](neblina.md) | Neblina | Strymon blueSky V2 | Low by nature. Digital and closed: the manual gives behaviour, not numbers. The algorithm is ours |
| [feitio.md](feitio.md) | Feitio | Chase Bliss MOOD MKII | Medium. Digital and closed, but clock steps, loop lengths and speeds are published. The algorithm is ours |

None of the pedals has been compared with a real unit.

## How to read the files

Every value carries its origin:

| Origin | Meaning |
|---|---|
| schematic | Read from a circuit drawing or its parts list |
| manual | Stated by the maker in a manual, data sheet or product page |
| recording | Measured by us in a recording the maker published (only Espiral) |
| others | Measured or reported by somebody else: repair logs, build documents, forum posts |
| derived | Calculated from values with one of the origins above |
| ours | Chosen by us, by judgement or by ear. Free to change |

## Shared by all circuit pedals

These apply to Abismo, Crista, Fado, Ferrugem, Bruto, Hairy, Enxame, Turbina, Deriva and Saudade, and are not repeated in full in their files.

| Item | Value | Origin | Where |
|---|---|---|---|
| Full scale | 0 dBFS = 1 V peak | ours | `core/CircuitPedal.h`, `pedals/hairy/Hairy.h` |
| Audio taper ("A" pots) | 15 % of the resistance at half a turn, exponential | ours, a common figure for guitar pots | `audioTaper()` in `core/dsp/Netlist.h` |
| Reverse audio ("C" pots) | the same curve, turned the other way | ours | the circuit headers |
| "W" pots | S-shaped, built from two audio tapers | ours | `sTaper()` in `core/dsp/Netlist.h` |
| Silicon diode (1N914, 1N4148, BAV99, 1SS133) | IS 2.52 nA, N 1.752 | the usual SPICE model of these parts. The file it came from was not recorded | `core/dsp/Section.h`, `core/dsp/Circuit.h` |
| Red LED | IS 3.4e-19 A, N 1.9: 1.52 V at 10 µA, 1.64 V at 0.1 mA, 1.75 V at 1 mA, 1.90 V at 20 mA | ours. No measured curve of a 3 mm red LED was found | `core/dsp/Section.h` |
| Germanium diode (1S-188FM) | IS 0.3 µA, N 1.5: 0.23 V at 0.1 mA, 0.31 V at 1 mA | ours, fitted to levels that Boss measured in an OC-2 | `core/dsp/Section.h` |
| Temperature | 27 °C (thermal voltage 25.852 mV) | ours | `core/dsp/Junction.h` |
| Op amp | one dominant pole at the given bandwidth, 100 Ω output, soft limit near the supply. No slew rate in the plugin, except in Ferrugem and in the first amplifier of Abismo; the SPICE reference has it | ours | `core/dsp/Netlist.h`, `core/dsp/Section.h` |

The audio taper in numbers: 0 / 4.4 / 15 / 40 / 100 % of the resistance at 0 / 25 / 50 / 75 / 100 % of the turn.

The SPICE references are made by `tests/spice/*.py` with ngspice and stored as 192 kHz WAV files (channel 1 input, channel 2 output, 1.0 = 1 V). "Difference to SPICE" always means the energy of the error relative to the energy of the reference output, in dB.
