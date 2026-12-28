# Careta

<img src="images/careta.webp" alt="Careta" height="360">

Fuzz after the Dallas Arbiter Fuzz Face. Origins are explained in the [index](../README.md).

## How to use it

Known from Jimi Hendrix and early Pink Floyd. Two transistors, no tone control, and the guitar is a part of the circuit.

- **Place:** first of all pedals. Put nothing in front of it that is switched on.
- **Fuzz:** most players leave it at or near the top, and set the amount of fuzz with the volume of the guitar.
- **Amp:** one that is at the edge of breaking up. Into a very clean amp it sounds thin, into a very distorted one like mud.

Two choices are in the menu of the pedal, which a right click opens. The real pedal does not have them on its front either.

| Choice | Options | What it does |
|---|---|---|
| **Transistors** | Silicon (default), Germanium | Silicon is louder and bright. Germanium is dark and rounder |
| **Plugged into it** | Guitar (default) | The recorded guitar with a Stratocaster pickup behind it |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down. This cleans the sound up, more than playing softer does |
| | Another pedal | Brighter and harsher. This is why people say that no pedal should stand in front of a Fuzz Face |

| To get | Volume | Fuzz | Transistors | Plugged into it | Factory preset |
|---|---|---|---|---|---|
| Hendrix in 1970 | 88% | 100% | Silicon | Guitar | Band of Travellers |
| Hendrix's clean chords | 100% | 100% | Germanium | Guitar, volume at 6 | Tiny Wing |

## 1. Exact model

| | |
|---|---|
| Maker and model | Dallas Arbiter, Fuzz Face |
| Version | Silicon: about 1970, with BC108C. Germanium: 1966 to about 1968, with AC128 or NKT275 |
| Circuit we follow | Fuzz Central, one drawing for each version |
| Second source | General Guitar Gadgets and ElectroSmash for the germanium one. All agree on every value |
| Looks | Drawn after photos of a unit from about 1970 with BC108C [7] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Capacitor at the Fuzz knob | 20 µF [1], 22 µF [2, 3] | 20 µF, the value printed on the old parts |
| Germanium type | NKT275, AC128 and SFT363E are all found in old units. The engineer Dennis Cornell remembers AC128 [3] | AC128, the only one with a full data sheet |

A drawing titled "Jimi Hendrix Fuzz Face" is a later reissue by Dunlop with other values. We do not use it.

## 2. Published specs

No data by the maker is known. Measured by others:

| Item | Value | Source |
|---|---|---|
| Voltage at the collector of the second transistor | -5 V, on a unit from the first year. Builders aim for -4.5 V | Vero P2P [4] |
| Input impedance | 5 to 8 kΩ, depending on Fuzz | ElectroSmash [3] |
| Lows leave below | 14 Hz | ElectroSmash [3] |

## 3. Circuit

Signal path: input capacitor, first transistor, second transistor directly behind it, a tap in its load, Volume. A resistor from the second transistor back to the first sets the voltages of both.

### Parts (all values: Fuzz Central)

| Part | Silicon | Germanium | Function | In our model |
|---|---|---|---|---|
| C1 | 2.2 µF | 2.2 µF | Input | yes |
| Q1 | BC108C | AC128 | First transistor | yes |
| R1 | 33 kΩ | 33 kΩ | Its load | yes |
| Q2 | BC108C | AC128 | Second transistor | yes |
| R2 | 330 Ω | 470 Ω | Upper part of the load of Q2, the output is taken from here | yes |
| R3 | 8.2 kΩ | 8.2 kΩ | Lower part | yes |
| R4 | 100 kΩ | 100 kΩ | From Q2 back to Q1 | yes |
| FUZZ | 1 kΩ linear | 1 kΩ linear | How much of the signal is held back at Q2 | yes |
| C2 | 20 µF | 20 µF | At the wiper of FUZZ | yes |
| C3 | 10 nF | 10 nF | Output | yes |
| VOLUME | 500 kΩ log | 500 kΩ log | Volume | yes |
| Battery | +9 V | -9 V | | yes |

### The guitar

A Fuzz Face has such a low input impedance that the pickup, the volume knob and the cable change its sound. So they are part of the model:

- What you record already sounds like your pickup, cable and knobs, but without the load of the pedal. The model takes your signal as that voltage, and puts the impedance of a guitar behind it.
- Pickup: 5.8 kΩ and 2.2 H, Fender's data for the Stratocaster pickup of 1969 [6]. Cable and winding: 470 pF. Pots: 250 kΩ each.
- "Another pedal" is 1 kΩ without a pickup.

### What the stages compute to (derived)

Resting voltages, second collector: 3.6 V for silicon and -5.2 V for germanium. First collector: 1.23 V and -0.51 V.

Gain for very small signals, Volume at 100 %, in dB:

| | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|
| Silicon, Fuzz 0 % | 11.9 | 13.9 | 14.0 | 12.3 | 6.8 | 0.5 | -4.4 | -10.5 | -2.2 |
| Silicon, Fuzz 100 % | 27.9 | 35.7 | 41.3 | 44.6 | 46.0 | 45.4 | 43.7 | 40.6 | 47.5 |
| the same, another pedal | 38.2 | 48.3 | 53.9 | 56.2 | 57.0 | 57.1 | 57.1 | 56.9 | 56.2 |
| the same, guitar at 6 | -2.6 | 5.3 | 11.9 | 18.0 | 25.6 | 30.0 | 31.2 | 30.3 | 32.3 |
| Germanium, Fuzz 0 % | 14.2 | 16.1 | 16.2 | 14.5 | 9.0 | 2.3 | -3.1 | -10.6 | -6.0 |
| Germanium, Fuzz 100 % | 30.1 | 37.1 | 41.2 | 42.4 | 38.8 | 29.0 | 21.0 | 10.6 | 12.5 |
| the same, another pedal | 41.0 | 48.3 | 49.8 | 49.9 | 48.8 | 46.2 | 43.7 | 39.9 | 34.0 |
| the same, guitar at 6 | -0.4 | 7.3 | 13.3 | 17.1 | 16.5 | 12.0 | 8.1 | 1.4 | -1.8 |

- The highs that leave in the germanium one do so inside the transistors. An AC128 has 100 pF between collector and base, a BC108 about 4 pF, and the gain multiplies them.
- We checked how much that matters: without this charge the output would differ by only -5 to -9 dB from the real circuit, so most simple models of this pedal sound wrong.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 500 kΩ log | 90 % | `audioTaper()` | schematic, ours for the exact curve |
| Fuzz | 1 kΩ linear | 80 % | linear | schematic |
| Transistors | in the menu | Silicon | the version in the photos | ours |
| Plugged into it | in the menu | Guitar | | ours |

Measured with a real guitar recording: with Fuzz at 80 % the pedal is as loud as the guitar alone when Volume is at 90 %.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/careta/CaretaCircuit.h` | The circuit, part by part, once for each version |
| `core/dsp/GuitarSource.h` | The guitar behind the input. Shared with other pedals that load it |
| `core/dsp/SlowTransistor.h` | A transistor with the charge that it stores |
| `pedals/careta/Careta.cpp` | Knobs, choices, defaults, layout |
| `render/pedals/careta.json`, `render/dome.py` | The looks, measured on the photos |

- One section with eleven memories, solved in one go, because everything in it depends on everything.
- It uses `FineSection` (`core/dsp/Section.h`), which divides the steps where edges are steep. 8× oversampling at 44.1 and 48 kHz.
- Both versions exist all the time, but only the chosen one is calculated.

| Constant | Value | Origin |
|---|---|---|
| AC128, saturation | 19 µA | Mullard's curve of base voltage and current [5], fits it at all four points we read |
| AC128, speed | 1.5 MHz | Mullard, typical |
| AC128, collector capacitance | 390 pF at 0 V, 100 pF at 5 V | Mullard gives the second one |
| AC128, gain | 50 and 100 | ours: Mullard's curve at such small currents, and what builders look for |
| AC128, leakage | 1.3 µA | ours: a good one. Mullard: 4 µA typical, 10 µA at most |
| AC128, voltage that the junction has built in | 0.35 V | usual for germanium |
| BC108C | gain 420, 7 pF at 0 V, 5e-14 A | typical for the type |
| What comes next | 1 MΩ | ours |

Left out: resistances inside the transistors, the battery running down, temperature, noise.

### Differences in the looks

- Another name, in similar letters. The strip with the maker in the rubber is left out.
- The knobs of the real one have a white dot on their foot only. From the player's side one cannot see it when it is on top, so ours have a second one on their rim.
- The camera leans 12 degrees towards the player.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Careta", "Careta circuit" and "Careta cost". References from `tests/spice/careta.py`. All inputs are plucked notes.

| Case | Version, source | Note, peak voltage | Volume / Fuzz | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| silicon | Silicon, guitar | 196 Hz, 0.25 V | 100 / 100 % | 0.27 V | -44.1 dB | -41 dB | -30.4 dB |
| pedal | Silicon, another pedal | 329.6 Hz, 0.1 V | 70 / 30 % | 0.077 V | -63.1 dB | -58 dB | -24.9 dB |
| germanium | Germanium, guitar | 196 Hz, 0.25 V | 100 / 100 % | 0.34 V | -58.8 dB | -55 dB | -40.0 dB |
| half | Germanium, guitar | 110 Hz, 0.2 V | 60 / 50 % | 0.069 V | -73.8 dB | -68 dB | -53.1 dB |
| clean | Germanium, guitar at 6 | 196 Hz, 0.25 V | 100 / 100 % | 0.34 V | -56.1 dB | -53 dB | -57.5 dB |
| quiet | Germanium, guitar | 82.4 Hz, 2 mV | 80 / 90 % | 0.071 V | -68.1 dB | -64 dB | -57.0 dB |

With silicon the edges are so steep that one millionth of a second more or less makes -25 dB. That is not audible.

| Check | Limit | Measured |
|---|---|---|
| Another pedal in front, germanium, 3 kHz | 18 to 27 dB more | passes |
| Volume of the guitar from 10 to 6, germanium, 400 Hz | 20 to 30 dB less | passes |
| Silicon against germanium at 3 kHz | 18 to 27 dB more | passes |
| Folded tones at everything full, 48 kHz, silicon: 440 / 1318.5 / 2637 Hz | -78 / -70 / -62 dB | -84 / -74.5 / -68.4 dB |
| The same, germanium | -90 / -95 / -90 dB | -113.7 / -106.0 / -99.6 dB |
| Cost of one core, stereo, 48 kHz | 11 % | 7 % |

## 7. Caveats and open questions

- **Never compared with a real Fuzz Face.**
- **No two old ones sound alike,** above all with germanium: gain and leakage differ by a factor of ten between parts of the same type, and with the temperature. Ours rests at the voltage of a unit that was praised.
- **BC108C:** values are typical ones, not from a data sheet of the time.
- **Your guitar:** the model has the impedance of a Stratocaster, whatever you play. Humbuckers would be darker.

## 8. Sources

1. [Fuzz Central, Arbiter Fuzz Face](http://fuzzcentral.ssguitar.com/fuzzface.php): drawings of both versions, photos of old boards. All part values.
2. [General Guitar Gadgets, Fuzz Face](https://schematicheaven.net/effects/ggg_dallas_fuzzface_pnp.pdf): second drawing of the germanium version.
3. [ElectroSmash, Fuzz Face analysis](https://web.archive.org/web/2023/https://www.electrosmash.com/fuzz-face): voltages, impedance, history.
4. [Vero P2P, Fuzz Face schematic and component table](https://vero-p2p.blogspot.com/2022/05/fuzz-face-schematic-and-component-table.html): the measured unit from the first year.
5. [Mullard Technical Handbook, book 1 part 1, 1974](https://worldradiohistory.com/Archive-Catalogs/Suppliers/MNO/Mullard-Technical-Handbook-Book1-Part1-1974-695-pages.pdf): data sheet of the AC128.
6. [Fender, Custom '69 Stratocaster pickups](https://www.fender.com/products/custom-shop-custom-69-strat-pickup-set): 5.8 kΩ and 2.2 H.
7. [Soundgas, Dallas Arbiter Fuzz Face, c. 1970, BC108C](https://soundgas.com/products/dallas-arbiter-fuzz-face-2): photos, the model for the artwork.
