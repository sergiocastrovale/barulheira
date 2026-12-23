# Amp reference

One file per amp that is built:

| File | Amp | Real amp it follows | Quality of the evidence |
|---|---|---|---|
| [trovoada.md](trovoada.md) | Trovoada | Marshall JCM800 2203, 100 W | Very good for the circuit: Marshall's own drawings. Medium for transformers and voltages, which the drawings do not give |

None of them has been compared with a real unit.

Below is the list of real amps found while looking at what the [Neural DSP plugins](../neural-dsp.md) follow, each one listed once, sorted by how well we could reproduce it. The file of an amp is written when the amp is built.

The aim is the hardware, not the plugin. A complete circuit drawing matters more than anything else, so it decides the order.

## Complete drawing found and opened

These have the preamp, the power amp and the values. We can start from them.

| Amp | In plugin | Link to the plugin | Drawing |
|---|---|---|---|
| Marshall JCM800 2203, 100 W | Nolly X, Tim Henson X | Community | [Marshall factory drawing](https://schematicheaven.net/marshallamps/jcm800_lead_mstvol_100w_2203.pdf), 1988 |
| Marshall JCM800 2205, 50 W | Tom Morello | Press | [Marshall factory drawing](https://schematicheaven.net/marshallamps/jcm800_splitch_50w_2205.pdf), 1988. Early versions may differ |
| Fender Vibroverb, 1964 | John Mayer X | Official | [Fender factory drawing](https://schematicheaven.net/fenderamps/vibroverb_aa763_schem.pdf), AA763. An AB763 version exists too |
| Fender Twin Reverb | Rabea X | Community | [Fender factory drawing](https://schematicheaven.net/fenderamps/twin_reverb_ab763_schem.pdf), AB763 |
| Matchless DC-30 | Mateus Asato | Artist | [Drawn by hand](https://schematicheaven.net/newamps/matchless_dc30_old.pdf), with measured voltages |
| Mesa/Boogie Mark IIC+ | Mesa Boogie Mark IIC+ Suite X | Official | [Mesa factory drawing](https://schematicheaven.net/boogieamps/boogie_mkiic_plus.pdf), small print. The IIC++ change is not in it |
| Mesa/Boogie Lone Star | Mateus Asato, Misha Mansoor X | Artist, Community | [Mesa factory drawing](https://schematicheaven.net/boogieamps/boogie_lonestar.pdf), 2003, six pages |
| Soldano SLO-100 | Soldano SLO-100 X | Official | [Traced drawing](https://schematicheaven.net/newamps/soldano_slo100.pdf), 1996. [Annotated version](https://robrobinette.com) |
| Peavey 5150 | Nolly X, Misha Mansoor X | Community, Press | [Redrawn schematic](https://schematicheaven.net/newamps/peavey_evh5150.pdf), five pages |
| Vox AC30 | Morgan Suite X, as the ancestor of the AC20 | Added by us | Several drawings exist. Which one to follow is not decided |
| Fender Princeton Reverb | Morgan Suite X, as the ancestor of the PR12 | Added by us | [Fender factory drawing](https://schematicheaven.net/fenderamps/princeton_reverb_aa1164_schem.pdf), AA1164 |
| EVH 5150 III, 100 W | Gojira X | Community | [Fender service drawing](https://el34world.com/charts/Schematics/files/Fender/Fender_evh_5150iii_amphead_schematics.pdf), 2006, four pages, with voltages at 66 test points and the test conditions |

## Drawing exists, not checked yet

| Amp | In plugin | Link to the plugin | What there is |
|---|---|---|---|
| Dumble Steel String Singer #002 | John Mayer X | Official | [Layout and reference drawings by a builder](https://github.com/colganr/steel-string-singer-sn-002), without a licence. Forum members report errors in older drawings |
| Bogner Shiva | Nolly X, Mateus Asato | Community, Artist | A drawing by hand, listed at [Elektrotanya](https://elektrotanya.com/bogner_shiva._hand_drawn_sch.pdf/download.html). Not of the 20th Anniversary version |
| Friedman BE-100 | Misha Mansoor X, Plini X | Community | "V2 rev 1.5", listed at [Elektrotanya](https://elektrotanya.com/freidman_be100_-v2_rev1.5_amplifier_sch.pdf/download.html) |
| Roland JC-120 | Cory Wong X, Plini X | Community | Service pages listed at ManualsLib. Transistors, no tubes |
| Darkglass B7K Ultra and Vintage Ultra | Darkglass Ultimate | Official | An unconfirmed drawing of the older B7K. These are pedals, so they would join the pedals |

## No drawing found: skipped

An honest copy is not possible without a drawing or a real unit to measure, so these are not built. The Vox AC30 and the Fender Princeton Reverb stand in for the two Morgans. The second column names the closest circuit with a drawing.

| Amp | Closest circuit with a drawing |
|---|---|
| Morgan AC20 | Vox AC30, its declared ancestor. Several drawings exist |
| Morgan PR12 | Fender Princeton Reverb, its declared ancestor. [Drawing](https://schematicheaven.net/fenderamps/princeton_reverb_aa1164_schem.pdf) opened |
| Morgan SW50R | Dumble Steel String Singer, if its drawing holds up |
| Tone King Imperial MKII | Fender Deluxe Reverb for the rhythm channel only |
| Two-Rock Signature #83 | None. A prototype |
| Fortin Nameless | Marshall 2203, only a distant relative |
| Fortin NTS | None |
| Fortin Cali | A drawing of a Fortin modification circulates. Its accuracy is doubted |
| Omega Ampworks Granophyre | None |
| Victory VX The Kraken | None. The designer calls the circuit original |
| Victory V30 The Countess | None |
| Mesa/Boogie JP-2C | Mark IIC+, on which it is based |

## Rules

- Our own names and our own artwork, as with the pedals. Real names only say what an amp is based on.
- The drawings are linked, never copied into this repository. They belong to their makers.
- An amp counts as checked when it matches a SPICE simulation of the same circuit. That proves the circuit, not the sound of one particular old amp: tubes, transformers and pots differ from unit to unit.
