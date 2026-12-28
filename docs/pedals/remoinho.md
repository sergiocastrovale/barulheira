# Remoinho

<img src="images/remoinho.webp" alt="Remoinho" height="360">

Phaser and vibrato after the Shin-ei Uni-Vibe. Origins are explained in the [index](../README.md).

## How to use it

A slow throb that seems to turn around the player. It was meant to imitate a rotating speaker and became a sound of its own. The name is Portuguese for a whirl.

- **Speed** is the foot pedal. Drag it up to bring the toe down, which is faster. With an expression pedal: right-click it, choose "Assign MIDI", and rock your pedal. See [foot switches](../live.md#foot-switches-and-expression-pedals).
- **Cancel:** heel fully down, 0 %. The lamp goes out and the throb stops, but the sound still goes through the circuit. The switch "On" takes the whole pedal out.
- **Chorus** mixes the turned sound with the clean one. This is what everybody plays. **Vibrato** is the turned sound alone, which only wavers in pitch.
- **Place:** behind the fuzz and in front of the amp, as on the records.
- **Volume** is the real one's, so there is no more than what the preamp gives. At 75 %, the default, it is about as loud as the guitar alone.

One choice is in the menu of the pedal, which a right click opens.

| Choice | Options | What it does |
|---|---|---|
| **Plugged into it** | Another pedal (default) | Nothing is lost at the input |
| | Guitar | The real input takes 69 kΩ, which is little for a pickup: darker and softer |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down |

| To get | Speed | Intensity | Mode | Factory preset |
|---|---|---|---|---|
| The solo of 1970 | 62 % | 85 % | Chorus | Automatic Rifle |
| Slow clean chords of 1973 | 35 % | 65 % | Chorus | Breathe Out |
| A wavering organ | 90 % | 45 % | Vibrato | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Shin-ei Uni-Vibe, sold by Unicord as Univox U-915 |
| Version | Around 1970, with two inputs and the foot pedal that has "Cancel" at its heel |
| Circuit we follow | Unicord, drawing of the U-915 [1] |
| Second to fourth source | R.G. Keen, "The Technology of the Univibe" [2], General Guitar Gadgets [3], Aion FX Straylight [4] |
| Measured on a real one | Darabundit, Wedelich and Bischoff, DAFx-19 [5]: photocells, gains, supply, notches |
| Looks | Drawn after a photo from above of one from 1970 with its pedal [6], details from another one [7] |

The signal path is the same in all four drawings, part by part.

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Resistor in front of the lamp transistor | 47 kΩ [1], 4.7 kΩ in most units [2, 3, 4] | 4.7 kΩ. It also fits the measured cells better |
| Speed pots in the foot pedal | 250 kΩ [1], 100 kΩ log [2, 3, 4] | 100 kΩ log |
| Volume pot | 100 kΩ linear [1], log [3] | linear |
| Supply | 15 V in copies [3], 16 and 22 V [4], 17 and 21 V measured on a real one [5] | 17 V for the sound, 21 V for the lamp |
| Fastest speed | 7.6 per second, measured [5] | 4.3, which is what the drawn parts give |

## 2. Published specs

Unicord published none that we could find. Measured by others:

| | Theirs | Ours |
|---|---|---|
| First photocell at 4 Hz, all Intensity | 15 to 21 kΩ at its brightest, 1.19 MΩ at its darkest [5] | 10 kΩ, 1.23 MΩ |
| The same with Intensity in the middle | 24 kΩ, 0.90 MΩ [5] | 31 kΩ, 1.05 MΩ |
| The same without Intensity | 280 kΩ [5] | 258 kΩ |
| Darkest over all speeds, cells 1 to 4 | 2.8, 2.6, 3.3, 4.2 MΩ [5] | 3.2, 2.6, 3.3, 4.2 MΩ |
| Main notch at 2 Hz, Intensity 7 | up to 6 or 7 kHz, down to 150 to 190 Hz, up in 0.13 s, down in 0.25 s, read from their figure 9 [5] | up to 6.4 kHz, down to 115 Hz, up in 0.16 s, down in 0.27 s |
| Gain of the stages, turned over and not | 1.09 to 1.11, and 0.95 to 1.01 [5] | 1.12 and 0.98 |
| Voltages at 15 V: base and emitter of the last transistor | 6.1 and 5.4 V [3] | 6.0 and 5.4 V |
| Collector and emitter of the first pair at 15 V | 10.9 and 4.1 V [3] | 11.3 and 3.7 V |

The notch was not used to fit anything, so that row is a real test.

## 3. Circuit

A preamp of three transistors makes the signal 2.5 times as large and gives it twice: as it is, and upside down. One goes through a capacitor and the other through a photocell to the same point. There the phase is turned by an amount that depends on the light. Three pairs of transistors do the same again, so there are four stages. In front of an ordinary phaser this one has two peculiar things:

1. **The four capacitors are very different:** 15 nF, 220 nF, 470 pF and 4.7 nF. The stages turn in different places, so there is one deep notch that moves through five octaves, and a shallow one below it.
2. **The light is slow.** The filament glows and cools, and the cells remember the light. The sweep rushes up and sinks slowly. That is the throb.

### Parts

Numbers as in the drawing of General Guitar Gadgets [3].

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2, R3 | 22 kΩ each, 47 kΩ | Two inputs. We use one, the other stays open | yes |
| C1, R4 to R11, C2 to C4, Q1 to Q3 | 1 µF, 1.2 MΩ, 100 kΩ, 6.8 kΩ, 1.2 MΩ, 1.2 kΩ, 3.3 kΩ, 47 kΩ, 4.7 kΩ, 1 µF, 1 µF, 330 pF | Preamp with feedback | yes |
| C5, C9, C12, C15 | 15 nF, 220 nF, 470 pF, 4.7 nF | One way into each stage | yes |
| C6, C8, C11, C14 and the cells | 1 µF each, four CdS cells, 4.7 kΩ in series | The other way | yes |
| Q4 to Q9 with their resistors | 4.7 kΩ at collector and emitter, 100 kΩ, 47 kΩ, 100 kΩ, 1 µF | Three pairs, each gives the signal both ways | yes |
| Q10, R30 to R34 | 68 kΩ, 47 kΩ, 100 kΩ, 22 kΩ | Last follower | yes |
| C17, C18, R35 to R38 | 1 µF each, 100 kΩ, 100 kΩ, 47 kΩ, 220 kΩ | Mixer for Chorus, divider for Vibrato | yes |
| Volume | 100 kΩ | Output | yes |
| Q11, Q12, C19 to C21, R39 to R46, D1, D2 | three times 1 µF, 3.3 kΩ, 4.7 kΩ, 2.2 MΩ, 220 kΩ and 4.7 kΩ twice | Oscillator, a sine with round tops | yes |
| Intensity, C22, C23, R47 to R50, Q13 | 50 kΩ, 10 µF each, 100 kΩ, 47 kΩ, 4.7 kΩ, 150 Ω and a trimmer | Drives the lamp | yes |
| Lamp | 28 V, 40 mA | Shines on the four cells | yes, see below |
| Power supply | | | as perfect 17 V and 21 V |

**The filament** is a piece of wire that is heated by the current and cooled by its own glow:

    C × dT/dt = V² / R(T) - A × (T⁴ - T₀⁴)        R(T) = 70.9 Ω × (T / 300 K)^1.2

**A photocell** gets charges from the light and loses them the slower the fewer are left:

    dn/dt = a × light - b × n^1.7        ohms = 1 / (n + dark) + floor

Light grows with the temperature as Planck's law says for one colour. The numbers were fitted to figure 8 of [5]: the first cell over a whole turn at 4 Hz, for ten settings of Intensity. The model misses those curves by 14 % on average, while they span 1 : 60. For that the lamp transistor needs a gain of 200, because its base current sets the light at rest. The other three cells keep the same law. Their three numbers follow from the lowest and the highest value that [5] lists for them.

### What it computes to (derived)

| Speed | Sweeps per second | First cell, Intensity 70 % | First cell, Intensity 100 % |
|---|---|---|---|
| heel, 0 % | none | dark | dark |
| 1 % | 0.86 | 111 to 685 kΩ | 81 kΩ to 1.0 MΩ |
| 25 % | 1.2 | 63 kΩ to 1.4 MΩ | 35 kΩ to 2.6 MΩ |
| 50 % | 1.8 | 32 kΩ to 2.3 MΩ | 15 kΩ to 3.1 MΩ |
| 75 % | 2.7 | 20 kΩ to 1.8 MΩ | 11 kΩ to 2.1 MΩ |
| 100 % | 4.3 | 19 kΩ to 1.1 MΩ | 10 kΩ to 1.2 MΩ |

Slow sweeps are shallower. That is in the circuit: the oscillator swings less when it is slow. The widest sweep is in the middle of the pedal.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 100 kΩ, linear | 75 % | the output between all and nothing | [1] |
| Chorus, Vibrato | switch | Chorus | which side of the mixer comes out | [1] |
| Intensity | 50 kΩ, linear | 70 % | how much of the oscillator reaches the lamp | [1] |
| Speed | 2 × 100 kΩ, log, in the foot pedal | 50 % | 104.7 kΩ to 4.7 kΩ, each beside 220 kΩ | [2, 4], its curve as that of a usual log pot |
| Cancel | switch under the heel | | Speed at 0 % turns the lamp transistor off | [1] |
| Plugged into it | in the menu | Another pedal | what stands before the input | ours |

Compared with the guitar alone, Volume at 50 % is 3.3 dB quieter, 75 % 0.2 dB louder and 100 % 2.7 dB louder.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/remoinho/RemoinhoCircuit.h` | The circuit, part by part, with filament and cells |
| `core/dsp/GuitarSource.h` | The pickup, if a guitar is plugged in |
| `pedals/remoinho/Remoinho.cpp` | Knobs, foot pedal, choice, defaults, layout |
| `render/pedals/remoinho.json`, `render/vibe.py` | The looks, measured on the photo |

Four sections: the preamp with the first cell, two pairs with one cell each, and the last pair with its cell, follower and mixer. Each pair is wired straight to the next one. What it takes from the stage before depends on the voltage at its own emitter, and that comes back one step late, continued in a straight line. The same goes for the mixer, whose clean side loads the preamp. Oscillator, lamp and cells are calculated for every 64th sample, about 3000 times per second, and the cells move in straight lines between. 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 2SC828, 2SC539 | gain 250 and 400, saturation 20 fA, Early voltage 100 V | typical values of their data sheets, the last two usual for the kind |
| Lamp transistor | gain 200, saturation 30 fA | as it was when lamp and cells were fitted |
| Resistor below the lamp transistor | 208 Ω, of which 58 Ω are the trimmer | the light at rest in [5]. Keen says "about 200 ohms" [2] |
| Diodes | as 1N4148 | SM-150 has no data sheet that we could find |
| Filament | 70.9 Ω cold, 8.25 µJ/K, 5.85 × 10⁻¹⁴ W/K⁴ | fitted to [5]. Keen measured "just over 100 ohms" cold [2] |
| Dark resistance | 8.3 MΩ | fitted to the darkest values in [5] |
| What comes next | 1 MΩ | ours |

When the pedal is loaded, the oscillator is in full swing and at the start of a preset it always begins at the same place. It goes on while the pedal is off.

Left out: hum from the mains, noise, the lamp's own ageing, and the loss that the real one has while its effect is off.

### Differences in the looks

- Another name, in one word and in upright letters that are easier to read than the script of the original.
- No cable from the foot pedal, and both are closer together.
- The chips in the paint are in other places.
- The camera stands straight above each part. In the photo it stands above the middle, so there the foot pedal leans to the left.
- The word "ON" is 2 mm higher, because the lever would cover it.
- The second input, the fuse and the socket for the foot pedal are only painted. They do nothing here.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Remoinho", "Remoinho circuit" and "Remoinho cost". References from `tests/spice/remoinho.py`. All inputs are plucked notes, and the cells stand still, except in the case "cell".

| Case | Mode | Note, peak voltage | Cells 1 to 4 | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| bright | Chorus | 196 Hz, 0.25 V | 15, 8, 9, 7 kΩ | 0.41 V | -72.3 dB | -69 dB | -59.2 dB |
| middle | Chorus | 110 Hz, 0.25 V | 200, 90, 110, 80 kΩ | 0.72 V | -77.1 dB | -73 dB | -64.3 dB |
| dark | Chorus | 329.6 Hz, 0.25 V | 2, 1.5, 2, 2.5 MΩ | 0.87 V | -59.8 dB | -56 dB | -47.0 dB |
| vibrato | Vibrato, Volume 60 % | 196 Hz, 0.25 V | 60, 25, 30, 20 kΩ | 0.48 V | -66.2 dB | -63 dB | -59.3 dB |
| quiet | Chorus | 246.9 Hz, 2 mV | 60, 25, 30, 20 kΩ | 6 mV | -71.8 dB | -66 dB | -61.3 dB |
| loud | Chorus | 146.8 Hz, 1.5 V | 40, 20, 20, 15 kΩ | 2.24 V | -73.7 dB | -69 dB | -61.3 dB |
| guitar | Chorus, behind a pickup | 659.3 Hz, 0.25 V | 40, 20, 20, 15 kΩ | 0.56 V | -62.3 dB | -59 dB | -55.1 dB |
| cell | Speed 70 %, Intensity 80 % | none | the first one moves | | -55.8 dB | -30 dB | -16.8 dB |

The last row compares the logarithm of the first cell. Finer models change it that much because they give the lamp transistor more gain, see "The light at rest" below.

| Check | Limit | Measured |
|---|---|---|
| Darkest and brightest first cell at 4 Hz, four settings of Intensity, against [5] | 25 %, 35 % at the brightest in the middle | at most 28 % off |
| Darkest of all four cells, against [5] | 25 % | at most 14 % off |
| Brightest of all four cells, against [5] | 40 % | at most 25 % off |
| Sweeps per second, slowest and fastest | 0.83 to 0.89, 4.17 to 4.33 | 0.86, 4.26 |
| Volume from half to full | 5.8 to 6.3 dB | 6.0 dB |
| Intensity with the heel down | 0.05 dB | no change |
| Cells after Intensity was turned, against cells that had it from the start | 1 % | below 1 % |
| Folded tones, cells held, bias settled | -90 dB | -134 dB |
| Cost of one core, stereo, 48 kHz | 9 % | 6.7 % |

## 7. Caveats and open questions

- **Never compared with a real one by us.** Everything about the light comes from one unit that was measured by others [5]. Old lamps and cells differ a lot from unit to unit.
- **The fastest speed.** The unit in [5] reaches 7.6 sweeps per second. With the parts of the drawing it is 4.3. Old electrolytic capacitors lose capacitance, which would make it faster.
- **At its brightest** our first cell is at 10 kΩ. The table in [5] has 12.7 kΩ, its figure 8 between 15 and 21 kΩ. There the resistor of 4.7 kΩ in series counts as well, so the difference in the notch is small.
- **The light at rest** depends on the gain of one transistor, which is why the real one has a trimmer. With 250 instead of 200 the cells at rest have 120 instead of 258 kΩ.
- **Clicks:** [5] heard the oscillator in the sound of the real one. Ours is silent.

## 8. Sources

1. [Unicord, Uni-Vibe U-915](https://schematicheaven.net/effects/univibe_915.pdf): the maker's drawing.
2. R.G. Keen, [The Technology of the Univibe](http://www.geofex.com/Article_Folders/univibe/univtech.htm), and [an update on the lamp](http://www.geofex.com/Article_Folders/univibe/vibeupdate.pdf): how it works, values, lamp and trimmer.
3. [General Guitar Gadgets, Uni-Vibe](https://generalguitargadgets.com/pdf/univibeschm.pdf): drawing with voltages.
4. [Aion FX, Straylight](https://aionfx.com/app/files/docs/straylight_documentation.pdf): drawing of a faithful copy, with notes on the originals.
5. [C. Darabundit, R. Wedelich, P. Bischoff, "Digital Grey Box Model of the Uni-Vibe Effects Pedal", DAFx-19](https://ccrma.stanford.edu/~champ/files/DAFx2019_paper_31.pdf): cells, gains, supply and notches, measured on an original.
6. [Carter Vintage Guitars, Shin-ei Uni-Vibe, 1970](https://cartervintage.com/shop/shin-ei-uni-vibe-1970-gray/2kzFvz2vFpe0Mx0rD93GBcsIUla): photo from above, box and foot pedal. The model for the artwork.
7. [Soundgas, Univox Uni-Vibe](https://soundgas.com/products/univox-uni-vibe-shin-ei): photos of the box from all sides.
