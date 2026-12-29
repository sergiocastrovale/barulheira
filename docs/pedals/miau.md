# Miau

<img src="images/miau.webp" alt="Miau" height="360">

Envelope filter after the Musitronics Mu-Tron III. Origins are explained in the [index](../README.md).

## How to use it

A wah that you play with your picking hand. How hard you pluck decides how far the filter opens, and while the note dies it closes again. The name is what a cat says, and so does the pedal.

- **Gain comes first.** It sets how far the filter opens, and also how loud the pedal is. Turn it up until a firm stroke says "wow" and a soft one hardly anything. Humbuckers need less than single coils.
- **Mode:** LP is round and suits bass. BP sounds most like a voice. HP keeps the bite and loses the body.
- **Peak:** how much the filter stresses one frequency. At 10 it whistles, at 0 it only shades.
- **Range:** LOW for bass and rhythm, HIGH for solos.
- **Drive:** UP opens with the stroke, "wow". DOWN starts open and closes with it, "yow". Down reacts to softer notes.
- **POWER and the foot switch** do the same here: they switch the pedal on and off.
- **Right-click, "The sweep reaches":** the maker chose one resistor of each pedal to match its photocells. Higher opens the filter further.
- **Right-click, "Plugged into it":** the more Gain, the more the pedal loads a passive pickup, down to 3.3 kΩ. Choose a pedal if one with a buffer stands before it.
- **Place:** first, so that it hears how you pluck. A compressor or distortion before it takes that away. The maker's own tip is an octave divider in front, "very effective" [2]: try Abismo.

The maker gives settings with the pedal [2]:

| To get | Mode | Peak | Gain | Range | Drive | Factory preset |
|---|---|---|---|---|---|---|
| To begin with | BP | 10 | to taste | LOW | UP | Prophet In Seven, with less Peak |
| Funky rhythm | BP | 9 | 1 to 4 | LOW | UP | Clavinet Hands, with more Gain, for pickups |
| Solo | HP | 10 | 1 to 4 | LOW | UP | |
| Solo | HP | 4 to 7 | 3 to 6 | HIGH | DOWN | |
| Distortion | HP | 10 | 10 | HIGH | DOWN | |

Star Shaped Bass is ours: LP, LOW and UP, for the funk of 1976.

## 1. Exact model

| | |
|---|---|
| Maker and model | Musitronics Mu-Tron III, designed by Mike Beigel, sold from 1972 on, US patent 3,911,776 |
| Circuit we follow | The maker's drawing of 13 November 1975, for serial numbers above 02050 [1] |
| Second source | The drawing and parts list of the version that ARP sold, in the same document [1] |
| Third and fourth source | Two copies for people who build pedals: R. G. Keen's Neutron [3] and Aion's Lumitron [4] |
| Photocells | Hamamatsu P873-13, named in the parts list [1], with the curves of its data sheet as others read them [5] |
| Looks | Drawn after a photo of an old one without a lamp [7] |

The four agree on the filter, the rectifier and the driver. Where they do not:

| Part | Drawing of 1975 | Others | Ours |
|---|---|---|---|
| R23, current of the LED | "value depends on characteristics of 0805" | ARP: 1.5 kΩ and a 10 kΩ trimmer. Neutron: 150 Ω to 4.7 kΩ, "start with about 560". Lumitron: 680 Ω and a 5 kΩ trimmer | 3.9 kΩ, see [below](#7-caveats-and-open-questions) |
| Supply | ±9 V | ARP: ±12 V | ±9 V |
| C1, C10 | 4.7 and 15 µF | Lumitron: 1 µF | 4.7 and 15 µF |
| Volume at the output | none | Lumitron: yes | none, like the real one |

## 2. Published specs

| | Theirs [2] | Ours |
|---|---|---|
| Gain | 0.1 to 40 | 0.17 to 39.9 at 60 Hz in LP, HIGH, Peak at 0. The first amplifier alone: 0.12 to 36.4 |
| Input impedance | 1 MΩ to 3.3 kΩ | 1 MΩ to 3.3 kΩ |
| Least input for the full effect, Gain at 10 | 1.5 mV | with 1.5 mV the filter goes from 411 Hz to 2.7 kHz, of 7.2 kHz at most |
| Output impedance | 600 Ω | 560 Ω, plus 100 Ω of the op amp |
| Loudest output without distortion | 3.6 V RMS | the op amps begin to bend at 7.8 V of peak, 5.5 V RMS |

None of these numbers was used to set the model.

## 3. Circuit

An amplifier, whose input resistor is the Gain knob, feeds two things: the filter, and the part that controls it. The filter is a loop of three op amps, two of them integrators, and gives highs, middles and lows at the same time. Mode picks one. Peak sets how much of the middles goes back to the start.

The resistors of both integrators are photocells beside an LED. A rectifier turns the amplified guitar into a voltage, a capacitor holds its peaks, and the last op amp sends a current through the LED that follows it. Going down, the same voltage is subtracted from a fixed one, so the light is brightest while nobody plays.

What makes it sound like a voice are the cells. In bright light they follow within milliseconds, in the dark they take a second. So the filter opens fast and closes ever slower.

### Parts

Numbers as in the maker's drawing [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| Gain, R1, R2 | 1 MΩ, 3.3 kΩ | How loud, and how far it opens | yes |
| C1, R4, C3, A1 | 4.7 µF, 120 kΩ, 10 pF | First amplifier | yes |
| Peak, R5, R9 | 150 kΩ, 4.7 kΩ, 12 kΩ | How much of the middles goes back | yes |
| R7, R8, A2 | 22 kΩ | Sum of the filter, gives the highs | yes |
| R10, R12, two cells | 220 kΩ, P873-13 | Set the frequency | yes |
| C5, C7, A3, A4 | 1.8 nF | Integrators, give middles and lows | yes |
| C4, C6 | 2.2 nF | Added by LOW | yes |
| C10, R25 | 15 µF, 560 Ω | Output | yes |
| C8, R14, R24 | 2.2 µF, 22 kΩ, 12 kΩ | Into the rectifier. R24 is added by DOWN | yes |
| D1, D2, R16, A5 | 1N914, 1 MΩ | Rectifier | yes |
| R17, C9, R18 | 330 Ω, 4.7 µF, 47 kΩ to -9 V | Holds the peaks | yes |
| R19, R20 | 180 kΩ, 120 kΩ | 3.6 V, from which DOWN subtracts | yes |
| R21, R22, A6, LED | 120 kΩ | Turns the voltage into light | yes |
| R23 | chosen for each pedal | How much light | 3.9 kΩ, two more in the menu |
| R15 | 1 MΩ | Keeps the output at zero while it is switched | left out |
| Batteries, foot switch | two of 9 V | | left out |

### What the stages compute to (derived)

| Gain knob | 0 | 2.5 | 5 | 7.5 | 10 |
|---|---|---|---|---|---|
| First amplifier | -18.4 dB | -10.6 dB | -2.1 dB | +8.0 dB | +31.2 dB |

| Peak knob | 0 | 2.5 | 5 | 7.5 | 10 |
|---|---|---|---|---|---|
| Q of the filter | 1.8 | 2.5 | 4.2 | 8.2 | 17.7 |

| A steady tone of 200 Hz, Gain at 5, HIGH | 1 mV | 10 mV | 30 mV | 0.1 V | 0.3 V |
|---|---|---|---|---|---|
| Filter with UP | 411 Hz | 439 Hz | 1.0 kHz | 3.6 kHz | 7.2 kHz |
| Filter with DOWN | 7.3 kHz | 7.2 kHz | 5.9 kHz | 720 Hz | 530 Hz |

| The sweep reaches | Lower | Typical | Higher |
|---|---|---|---|
| R23 | 6.8 kΩ | 3.9 kΩ | 2.2 kΩ |
| Top in HIGH | 4.4 kHz | 7.2 kHz | 11.4 kHz |
| Top in LOW | 2.0 kHz | 3.2 kHz | 5.1 kHz |

After a loud note of half a second, the filter is an octave lower after 90 ms, two after 170 ms and three after 430 ms.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Mode | switch | Band Pass | | [1] |
| Peak | 150 kΩ, audio | 90 % | | [1], taper [3][4] |
| Gain | 1 MΩ, reverse audio | 45 % | | [1], taper [3][4] |
| Range, Drive | switches | LOW, UP | | [1] |
| The sweep reaches | resistor inside | Typical | see above | steps are ours |
| Plugged into it | | Guitar | as in [Careta](careta.md) | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/miau/MiauCircuit.h` | The circuit, part by part |
| `core/dsp/Photocell.h` | The light and the photocells, shared with [Fenda 85](../amps/fenda_85.md) |
| `core/dsp/GuitarSource.h` | The pickup before it |
| `pedals/miau/Miau.cpp` | Knobs, defaults, menu, layout |
| `render/pedals/miau.json`, `render/envelope.py` | The looks, measured on the photo |

Three sections at 384 kHz, at 48 kHz: the first amplifier, the filter, and the rectifier with the LED. The cells are resistors in the filter that change with every step.

A cell in steady light has the resistance of the data sheet as [5] read it: 280 kΩ at 0.1 mA, 21 kΩ at 1 mA, 4.8 kΩ at 5 mA, 2 kΩ at 20 mA. We fitted a curve to nine such points. The LED current is 1.5 mA at most here. How fast a cell gets there follows the law of such cells, in which light frees charges and pairs of them recombine: dG/dt = k (G₁² - G²). One constant k covers all brightnesses, and it is set by the 4 ms of rise that the data sheet gives at 20 mA.

### Differences in the looks

- Another name and maker, in similar letters. The tuning fork of the logo holds a cat.
- The knobs are a little lower, so that the numbers behind them can be read. BP can be read too.
- Without dust and scratches.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Miau", "Miau circuit" and "Miau cost". References from `tests/spice/miau.py`. All inputs are plucked notes.

| Case | What it covers | Note, peak voltage | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| funk | BP, LOW, UP | 196 Hz, 0.29 V | 0.69 V | -43.7 dB | -42 dB |
| lead | HP, HIGH, DOWN | 440 Hz, 0.24 V | 0.20 V | -38.9 dB | -37 dB |
| bass | LP, LOW, UP | 55 Hz, 0.35 V | 0.61 V | -54.5 dB | -53 dB |
| dirt | HP, HIGH, DOWN, Gain and Peak at 10 | 146.8 Hz, 0.43 V | 3.9 V | -47.7 dB | -44 dB |
| soft | BP, HIGH, UP, a soft note | 329.6 Hz, 0.029 V | 0.45 V | -36.8 dB | -35 dB |
| short | LP, HIGH, UP, a short note and its end | 246.9 Hz, 0.34 V | 1.07 V | -41.4 dB | -39 dB |

What remains is the frequency of the filter. With a Q of 17.7, being off by 0.1 % already gives -35 dB. At twice the rate the difference in "lead" shrinks to -52 dB.

With complete models of the op amps and diodes, SPICE itself changes by -8 to -57 dB, because the slower op amps let the filter open 1 % less far. Two real cells differ by far more.

| Check | Limit | Measured |
|---|---|---|
| Gain at 10, and at 0 | 31 to 33 dB, -21 to -14 dB | 32.0 dB, -15.2 dB |
| At rest | peaks at 183 and 408 Hz | yes |
| Top of the sweep, HIGH and LOW | 7.0 to 7.3 kHz, 3.1 to 3.3 kHz | 7.2 and 3.2 kHz |
| 1.5 mV RMS with Gain at 10 | 2 to 7.2 kHz | 2.7 kHz |
| Tones that do not belong there, 440 Hz, Gain and Peak at 10 | -90 dB | -96.4 dB |
| Cost of one core, stereo, 48 kHz | 11 % | 5.8 % |

## 7. Caveats and open questions

- **Never compared with a real one by us.** No two sounded alike anyway, because their cells differ.
- **R23 is ours.** The drawing leaves it open. With 3.9 kΩ the cells reach about 13 kΩ in the brightest light, the figure that someone found written on an old P873-13, where others read 10 to 15 kΩ [6]. It is within the range of ARP's trimmer and of the Neutron. The menu covers what is above and below.
- **The data sheet of the cell** is secondhand: we could not open the original, only what others read from its curves [5]. The curve between their points and the law for its speed are ours. A real cell also remembers light it saw minutes ago, ours does not.
- **When it is off**, ours passes the guitar as it is. In the real one it still goes through the first amplifier, so Gain sets its loudness then too.
- **How loud it is** depends on Gain, as in the real one, which has no volume knob. Use the volume of the amp.

## 8. Sources

1. [Musitronics, Mu-Tron III owner's manual with drawings](https://el34world.com/charts/Schematics/Files/Effects/Mu_tron_iii_om_sch.pdf): the drawing of 1975 on page 14, that of ARP on page 12 and its parts list, a first one by hand on page 13.
2. The same document: brochure and manual, with specs, settings and tips.
3. [R. G. Keen, Neutron](http://www.geofex.com/PCB_layouts/Layouts/neutronpub.pdf): the circuit with the same part values, and how to choose R23.
4. [Aion FX, Lumitron](https://aionfx.com/app/files/docs/lumitron_documentation.pdf): a second copy, with its changes listed.
5. [Hamamatsu P873-13, read from its data sheet](https://github.com/Echolivity/analogue-filters-suite/pull/10): resistance against LED current, rise and fall.
6. [Whirl Asound, Mu-Tron III opto information](https://www.whirl-asound.com/blog/mu-tron-3-opto-information): pages of the catalogue of 1991, and what is written on old cells.
7. [Guitar Player, on the Mu-Tron III](https://www.guitarplayer.com/gear/favored-by-frank-zappa-and-jerry-garcia-the-musitronics-mu-tron-iii-combined-wild-sonics-and-creative-usability): the photo that the artwork follows.
