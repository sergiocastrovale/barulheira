# Estopa

<img src="images/estopa.webp" alt="Estopa" height="360">

Amp in a pedal after the Boss FBM-1 Fender '59 Bassman. Origins are explained in the [index](../README.md).

## How to use it

It turns a clean amp into a tweed Bassman of 1959: warm and full with Gain low, a fat growl with Gain high.

- **Place:** last of the distortions, in front of an amp that stays clean. Overdrives and boosters go before it, like before a real amp.
- **Gain** is the volume knob of the Bassman. Clean up to about a third, then it breaks up gradually and follows the pick.
- **Level** is the loudness only. The sound stays the same.
- **Bass, Middle, Treble** are the tone knobs of the amp, and depend on each other like those.
- **Presence** is the treble of its power amp.
- **Cable in:** in the menu of the pedal. Input is the dark channel, fatter and good for solos. Bright In is the bright one, clearer and better for chords. At high Gain the two become alike.
- Straight into our cabinets it also works: switch the amp off, and choose the 4x10 Open P10R.

| To get | Cable in | Gain | Bass / Middle / Treble | Presence |
|---|---|---|---|---|
| Fender clean with some warmth | Bright In | 30 % | 35 / 50 / 60 % | 40 % |
| Chicago blues | Bright In | 60 % | 40 / 70 / 60 % | 35 % |
| Fat solo | Input | 80 % | 25 / 80 / 65 % | 50 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss, FBM-1 Fender '59 Bassman, of the "Fender Legend" series |
| Circuit we follow | None is public, and the inside is a computer: Boss calls the method COSM. We take the amp that it imitates, the Fender Bassman 5F6-A, from Fender's own drawing. That is our [Fenda Baixista](../amps/fenda_baixista.md) |
| Looks | Drawn after Boss's own photos of the FBM-1, from above and at an angle [1] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Level, Gain, Treble, Bass, Presence and Middle. Level and Gain, and Presence and Middle, are two knobs on one axis | [1] |
| Inputs | Input and Bright In | [1] |
| Nominal input and output level | -20 dBu | [1] |
| Input impedance | 1 MΩ | [1] |
| Recommended load | 10 kΩ or more | [1] |

## 3. Circuit

The amp is described part by part in [fenda_baixista.md](../amps/fenda_baixista.md): 12AY7, two 12AX7, tone controls, two 5881, output transformer with feedback, and its four speakers as the load. This pedal calculates all of it, also the power amp and how the supply gives way.

What Boss does inside is not known. A measurement of the pedal may well differ from the amp.

## 4. Controls

| Control | Range | Default | What it does |
|---|---|---|---|
| Level | 0 to 100 % | 50 % | Loudness. Half is 16.5 dB below full |
| Gain | 1 MΩ audio | 50 % | Volume of the channel in use. The other one is closed |
| Middle | 25 kΩ linear | 50 % | Tone control of the amp |
| Presence | 5 kΩ linear | 40 % | Less feedback of treble in the power amp |
| Bass | 1 MΩ audio | 40 % | Tone control of the amp |
| Treble | 250 kΩ linear | 60 % | Tone control of the amp |
| Cable in | Input, Bright In | Input | Which of the two jacks |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/estopa/EstopaCircuit.h` | The knobs, and which channel the guitar gets |
| `amps/fenda_baixista/FendaBaixistaCircuit.h` | The amp |
| `render/pedals/estopa.json` | The looks, measured on the photos |

The guitar goes into jack 1 of its channel. The output is the voltage at the speakers, made smaller. There is no cabinet in it, so its treble is that of the amp's output, not that of a loudspeaker.

### Differences in the looks

- Our name for the amp in our own hand on the red plate, our name for the maker on the rubber, and another word on the small plate below the knobs.
- The paint is smooth. The real one has a rough surface that reminds of tweed.
- The upper knob of each pair is Middle and Gain. The ring below it is Presence and Level.
- The second input on the right is drawn, but the cable is chosen in the menu.
- No words for the input and the output. The red plate fills their place.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Estopa", "Estopa circuit" and "Estopa cost".

| Check | Limit | Measured |
|---|---|---|
| Difference to Fenda Baixista with the same knobs, both inputs | 1 nV | 0 |
| The amp itself against ngspice | see [fenda_baixista.md](../amps/fenda_baixista.md) | |
| Aliasing with every knob at 100 %, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -52 / -33 / -24 dB | -55 / -35 / -27 dB |
| Bright In has more treble than Input at half Gain | 2 to 12 dB | passes |
| Processing cost, stereo 48 kHz | 15 % of a core | 9.4 % |

## 7. Caveats and open questions

- Boss does not say how its model works, so this is a Bassman in the box of an FBM-1. It is not a copy of Boss's algorithm.
- With every knob full up more harmonics fold back than from the amp, because no loudspeaker takes the highest ones away. The figures above are that extreme.
- It costs as much as an amp.
- Which knob of each pair is the inner one we read off the order of the labels.

## 8. Sources

1. [Boss, FBM-1 Fender '59 Bassman](https://www.boss.info/us/products/fbm-1/): photos, controls and specifications.
2. Those of the amp: [fenda_baixista.md](../amps/fenda_baixista.md).
