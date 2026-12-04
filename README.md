# Coral Ensemble

<p align="center">
  <img src="screenshot.png" alt="Coral Ensemble GUI" width="285">
</p>

Faust-based emulation of the **BOSS CE-2 Chorus Ensemble** (1979) as an
LV2 (with a modgui), VST3 and CLAP plugin and a standalone
JACK app, with our own scalable GUI (a dawn reef choir drawn with cairo). The 1987
**CE-2B** bass version's component set and its E.LEVEL control are
included as a model; at MIX maximum the two are identical. The plugin
also has the 2016 **CE-2W**'s Standard / CE-1 Chorus / CE-1 Vibrato
modes and a stereo output with the CE-2W/CE-1/CE-3/DC-2 output schemes.

The CE-2 is the compact two-knob chorus that defined the lush, warm
chorus sound of the 1980s: a bucket-brigade delay clocked by an
oscillator that a triangle LFO sweeps, mixed with the dry signal and
sandwiched between pre/de-emphasis shelving and steep Sallen-Key
anti-aliasing filters. It is the chorus on countless records — The
Smiths, The Cure, TSOL and the Southern California death-rock scene, and
"pretty much everyone who used chorus during the '80s" (Guitar World).

## Signal path

Modelled on the Boss CE-2 service schematic (Feb 1987) and on the
[Aion FX "Azure" trace](https://aionfx.com/project/azure-analog-chorus/)
of a real CE-2, cross-checked stage by stage against
[ElectroSmash's CE-2 analysis](https://electrosmash.com/boss-ce-2-analysis):

```
in ──► Q1 buffer ──► pre-emphasis ──┬──────────────────────────────┐ (dry)
        (7.2 Hz HP)   (shelf)       │                              │
                                    └► HP 48 Hz ─► AA filter ─► BBD ─► HP 14.6 Hz
                                                  (3rd order)   (4.65 ms, swept)
                                                                    │
                                     ┌──────────────────────────────┘
                                     └► reconstruction ──► de-emphasis + mix ──► HP 1.6 Hz ──► out
                                        (3rd order)        (R21/R22 47k, shelf)
```

- **Input buffer (Q1)**: emitter follower, 1k + 470k bias through C1 47n
  (7.2 Hz highpass), 407k input impedance (ElectroSmash). C2 470n into
  the next stage (another 7.2 Hz corner).
- **Pre-emphasis (IC1B)**: inverting shelving — R4 47k in parallel with
  C3 6n8 + R5 10k into the virtual ground, R6 47k || C4 100p in the
  feedback. Gain −1 below 410 Hz rising to about **+14.5 dB at 10 kHz**
  (the 100p cap rolls it back above ~10 kHz). It improves the BBD's
  signal-to-noise ratio; the de-emphasis undoes it.
- **Anti-aliasing filter**: C8 33n + R13 100k (48 Hz highpass) into a
  3rd-order Sallen-Key low-pass with a Q2 emitter follower as the buffer
  (R14/R15/R16 10k, C9 3n3, C10 8n2 bootstrapped to the emitter,
  C11 470p). −6 dB at 6.6 kHz, steeper above; this keeps the clocked
  bucket brigade from aliasing.
- **BBD**: MN3007, 1024 stages, clocked by an MN3101. Delay = 1024/(2·f).
  Measured on a real CE-2 at the MN3007 clock pins: **110 kHz with DEPTH
  at 0** (the sweep centre) and **100–128 kHz with DEPTH at noon**, i.e.
  a centre delay of **4.65 ms** and a sweep of about ±24.6 % at full
  depth (3.7–6.2 ms). A soft bucket-swing limit is modelled at the BBD
  input.
- **Reconstruction filter**: the mirror of the anti-aliasing stage
  (same 10k/3n3/8n2/470p values, Q3 follower), preceded by the wet-path
  highpass — C14 33n with R15 330k = **14.6 Hz**, or **12n = 40 Hz** in
  the CE-2B (Aion: "the only component difference … C17 33n → 12n").
- **De-emphasis and mix (IC1A)**: inverting summing amp with R21 47k
  (dry) and R22 47k (wet) into the virtual ground and R24 47k ||
  (R23 10k + C15 6n8) || C16 100p in the feedback: gain −1 per input at
  low frequencies, **−15 dB above 2.34 kHz**. Because the dry path also
  runs through the pre-emphasis, the dry response stays flat (the
  measured pre·de-emphasis product is within 0.1 dB up to 6.6 kHz); the
  shelf mostly shapes the BBD's noise.
- **Output**: C7 1uF + R12 100k (1.6 Hz highpass).
- **LFO**: TL022 Schmitt trigger (R30 47k hysteresis, R29 33k from the
  integrator output) and integrator (R32 1M, C19 0.1u) — the Mancini
  triangle oscillator. RATE (100kB) is a divider on the square wave
  driving the integrator, so the frequency is linear in pot travel;
  DEPTH (100kB) divides the triangle; R34 220k + C20 10n is a 72 Hz
  lowpass into the Q5 buffer. **Measured: 3.5 Hz at maximum, 0.3 Hz at
  minimum** (anasounds oscilloscope measurements of a CE-2); the circuit
  formula R30/(4·R29·R32·C19) gives 3.5 Hz for the maximum, confirming
  the component values.
- **Clock VCO**: the LFO voltage sets the charging current of C18 47pF
  through R29 150k (Q4/Q5, D2/D3), so the clock — and therefore the
  delay — follows the triangle.

### CE-1 Chorus / CE-1 Vibrato (the CE-2W's CE-1 modes)

The CE-1 modes replace the CE-2's BBD, clock and LFO with the 1976 CE-1
service-notes values:

- **BBD**: 512-stage MN3002, clock 60–200 kHz, i.e. 1.28–4.27 ms of
  delay at full sweep. The 60–200 kHz clock range and the 512 stages
  are from the CE-1 service notes; the delay is computed as
  `512/(2 f)`.
- **Chorus LFO**: triangle, 2.4 s–325 ms (0.417–3.08 Hz).
- **Vibrato LFO**: sine, 325 ms–90 ms (3.08–11.1 Hz), with the dry
  signal removed from the effect output.
- **Pre-emphasis**: the CE-1's IC1 non-inverting shelf — R11 470k with
  R8 10k || (R12 10k + C07 47n) — normalized to unity at DC: a gentle
  +5.9 dB above 339 Hz. The CE-2's shelf is much stronger (+14.5 dB at
  10 kHz); that difference is a large part of the CE-1's rounder tone.
- **Wet filtering**: the CE-1's reconstruction network is a 4th-order
  RC ladder around 5 kHz (R41 22k/C26 4.7n, R42 6.8k/C28 1n,
  R43 15k/C29 1n, R44 15k/C27 470p); the model uses a 4th-order
  Butterworth at 5 kHz as a documented approximation.
- **Delay law**: the CE-1's VCO law is not documented; the model sweeps
  the 1.28–4.27 ms range linearly with the LFO. This is an
  approximation, not a measured curve.
- **Headroom**: the CE-1's peak circuit trips at 3 Vp-p; the model uses
  a 3 V BBD soft limit (an estimate).

The CE-1's own stereo is the dry/wet split: one output is the wet
(chorus or vibrato) signal, the other the dry signal, and the mono
switch sums them. That is the SPLIT mode below.

## Stereo output

The plugin is mono in and stereo out (ports `in`, `out_l`, `out_r`).
The CE-2 itself is mono; the stereo schemes are the ones Boss used in
the CE-2W and its relatives:

| STEREO | L | R | Mono sum | Source |
|---|---|---|---|---|
| MONO | dry + wet | dry + wet | dry + wet | the original CE-2 |
| SPLIT | wet | dry | dry + wet | CE-2W with OUTPUT B in use, CE-1, CE-5, CH-1, CE-3 Mode II |
| WIDE | dry + wet | dry − wet | dry (the chorus cancels) | CE-3 Mode I; the same matrix as the TC SCF |
| DUAL | dry + wet L | dry + wet R | dry + average wet | two BBDs on opposite LFO phases, in the spirit of the DC-2 Dimension C |

- **MONO** is the default and is bit-identical on both outputs; old
  presets keep their sound. The old single `out` port is now `out_l`,
  so existing pedalboards need that cable reconnected.
- **SPLIT** is the CE-2W/CE-1 scheme: each output carries one component,
  the chorus forms in the air, and the mono sum is the normal chorus.
- **WIDE** is the CE-3 Mode I "spacey" matrix: either output alone is a
  chorus, but summing to mono returns the dry signal and removes the
  effect. Use it only when the chain stays stereo. In CE-1 Vibrato the
  dry is muted, so WIDE becomes a phase-flipped wet pair; use SPLIT for
  the CE-1's own stereo vibrato.
- **DUAL** is the only mode with two independently modulated
  (antiphase) outputs. It runs a second BBD with the opposite LFO
  phase; the delays are
  `D_C/(1 − γ·lfo)` and `D_C/(1 + γ·lfo)` (CE-2) or the linear CE-1
  range with the opposite sign. It is a Dimension-style extension, not
  a traced CE-2 variant.
- **CE-1 Vibrato + SPLIT** is the CE-1's stereo vibrato: wet vibrato on
  the left, dry on the right. In MONO the vibrato is wet-only (the dry
  is removed, as on the CE-1's vibrato output).
- **Level**: in SPLIT each side is one component (about 6 dB down if
  used alone); in WIDE each side is a full dry+wet pair; in DUAL both
  sides carry dry+wet. The host/amp levels handle the difference.

## Controls

All controls are pot positions, **0–10 = fraction of travel clockwise**,
as on the pedal (7 o'clock … 5 o'clock, noon = 5), so published
clock-face settings map directly.

| Port | Symbol | Range | Default | Meaning |
|---|---|---|---|---|
| RATE  | `rate`  | 0–10 | 5 | LFO speed; Standard 0.3–3.5 Hz, CE-1 Chorus 0.42–3.08 Hz, CE-1 Vibrato 3.08–11.1 Hz |
| DEPTH | `depth` | 0–10 | 5 | sweep depth; Standard 0 = static 4.65 ms / 10 = 3.7–6.2 ms, CE-1 0 = static 2.77 ms / 10 = 1.28–4.27 ms |
| MIX   | `mix`   | 0–10 | 10 | wet level: 10 = the stock CE-2 mix (dry and wet at unity) |
| MODEL | `model` | Guitar / Bass | Guitar | CE-2 (wet highpass 14.6 Hz) or CE-2B (40 Hz); Standard mode |
| MODE  | `mode`  | Standard / CE-1 Chorus / CE-1 Vibrato | Standard | CE-2/CE-2B voicing or the CE-2W's CE-1 modes |
| STEREO | `stereo` | Mono / Split / Wide / Dual | Mono | output matrix (see above) |
| —     | `lv2_enabled` | 0/1 | — | bypass (10 ms click-free crossfade to exact dry on both outputs) |

Audio ports: `in` (mono, group `dpf_mono`), `out_l` and `out_r` (group
`dpf_stereo`). The pedal is mono in; the DSP is compiled as a 2-in/2-out
class (so the same code can be reused for a stereo-input build), and the
wrapper feeds the mono input to both DSP channels, which are averaged.

Modelling notes and deliberate deviations:

- **Rate law**: the oscillator's frequency is proportional to the RATE
  pot position; the model maps 0–10 onto the measured 0.3–3.5 Hz range
  (linear in travel, matching the 100kB pot). Fully counter-clockwise a
  real unit is at the very edge of its range; the measured minimum is
  used instead of a frozen LFO. The CE-1 modes use their own linear
  maps (0.42–3.08 Hz chorus, 3.08–11.1 Hz vibrato) from the service
  notes; the CE-1's reverse-log rate taper and the chorus-intensity /
  vibrato-depth pot tapers are not reproduced.
- **Full-depth clock swing**: derived from the measured mid-depth sweep
  (100–128 kHz, i.e. ±12.3 % at DEPTH 5) and the linear depth divider —
  an extrapolation, not a direct measurement. It puts the maximum sweep
  at 3.7–6.2 ms, consistent with the MN3007's 1024 stages and the
  measured centre.
- **BBD**: modelled as a fractional delay (4-point Hermite interpolation)
  with a soft input limit. The clocked sample-and-hold is not
  reproduced: the anti-aliasing filter cuts at 6.6 kHz, far below the
  clock Nyquist, so this is inaudible in the band. The bucket-swing limit
  (±2.5 V) is an estimate (the MN3007 is specified for 0.5 % THD at
  0.78 Vrms; the buckets swing to roughly a third of the 9 V supply).
  BBD hiss is not modelled.
- **MIX taper**: the CE-2B's E.LEVEL is a 250kC (reverse-log) pot; the
  model uses a linear wet level so automation is predictable. MIX at 10
  is exactly the stock CE-2 mix.
- **Level**: the circuit sums dry and wet at unity each (three equal 47k
  resistors), so the engaged pedal is a few dB louder on average and its
  low end is combed — the first notch sits at about 123 Hz (4.65 ms plus
  the +27° the wet-path highpasses add), which is what the model does.
- **Bypass**: the original JFET switch is replaced by the host bypass
  (exact dry on both outputs while bypassed, 10 ms crossfade).
- **CE-1 delay law (estimate)**: the CE-1's VCO control law is not in
  the service notes; the model sweeps the 512-stage 1.28–4.27 ms delay
  range linearly with the LFO. The measured CE-1 delay endpoints and
  the VCO transfer curve would be needed for a better fit.
- **CE-1 wet filter (estimate)**: the CE-1's reconstruction ladder is
  a 4th-order RC network with loading by the bias resistors; a
  4th-order Butterworth at 5 kHz is used instead. The pre-emphasis and
  de-emphasis are solved from the IC1 network values.
- **CE-1 headroom (estimate)**: the service notes say the peak circuit
  trips at 3 Vp-p; the model uses a 3 V soft limit at the BBD input.
- **CE-1 modes and MODEL**: MODEL (the CE-2B's 40 Hz wet highpass) is a
  CE-2/CE-2B control; the CE-1 modes use their own 20 Hz coupling
  highpass. The CE-1 has no bass variant.
- **Stereo level**: see the table above; in particular, WIDE sums to
  dry in mono, and SPLIT gives each side one component.
- **DUAL**: the second BBD is a model, not a traced two-BBD pedal. It
  uses the selected mode's BBD/filter constants and the opposite LFO
  phase. The DC-2's companders and mode presets are not modelled.

## Presets

| Preset | RATE | DEPTH | MIX | MODEL | MODE | STEREO | Source |
|---|---|---|---|---|---|---|---|
| CE-2 noon — classic 80s clean chorus | 5 | 5 | 10 | Guitar | Standard | Mono | plugin default (the classic setting) |
| Smiths clean shimmer (Marr-style) | 3.5 | 6.5 | 10 | Guitar | Standard | Mono | fan recreations of the Smiths chorus: "Rate 10–11 o'clock, Depth 1–2 o'clock" (guitargangsters) and "rate ~10 o'clock, depth ~2 o'clock" (community). A recreation, **not** Johnny Marr's published settings |
| TSOL / SoCal death rock | 2.0 | 4.8 | 10 | Guitar | Standard | Mono | BOSS article: "Rate set to a crawl at 9 o'clock and the Depth just shy of noon" |
| Max warp (both knobs full) | 10 | 10 | 10 | Guitar | Standard | Mono | Guitar World: "even with the Rate and Depth knobs fully maxed, it produces a gently warbling vibrato" |
| Bass: low end preserved (CE-2B) | 3 | 5 | 6.5 | Bass | Standard | Mono | illustrative setting for the CE-2B, whose mix control Aion describes as "especially useful for bass guitar so the low-end is preserved" |
| CE-2W stereo — dry/wet split | 5 | 5 | 10 | Guitar | Standard | Split | CE-2W owner's manual: with OUTPUT B in use, OUTPUT A carries the chorus only and OUTPUT B the direct sound |
| CE-3 wide — dry+wet / dry−wet | 5 | 5 | 10 | Guitar | Standard | Wide | CE-3 Mode I as described by ElectroSmash: one output adds the wet signal to the dry, the other subtracts it |
| Dimension dual — antiphase BBDs | 2 | 4 | 10 | Guitar | Standard | Dual | house setting: two CE-2 BBDs on opposite LFO phases, in the spirit of the DC-2 (not a traced DC-2 preset) |
| CE-1 chorus — split outputs | 5 | 5 | 10 | Guitar | CE-1 Chorus | Split | CE-1 service notes: 512-stage MN3002, 60–200 kHz clock, triangle chorus LFO; the two outputs are wet and dry |
| CE-1 vibrato — wet/dry | 5 | 5 | 10 | Guitar | CE-1 Vibrato | Split | CE-1 service notes: sine vibrato LFO, 3.1–11.1 Hz; SPLIT sends the wet vibrato left and the dry right |

No artist or song is credited with settings that its source does not
state; the Smiths preset is the recreation's numbers, not the artist's.

The preset list is data: `presets/coralensemble.json` is the source of
truth (names, values, source metadata). `make presets` regenerates the
checked-in `plugins/CoralEnsemble/Presets.hpp`; the DPF wrapper exposes
those entries as programs, which DPF exports to LV2 `manifest.ttl`/
`presets.ttl` and to VST3/CLAP. Adding or editing a preset means editing
the JSON and running `make presets` -- no C++ changes.

## GUI

The face is **Dawn Chorus**, a full-bleed cairo drawing of an underwater
dawn reef choir. A dawn sky fades through teal water to a sand bed; a
baton-fish conducts six singing fish between two fan corals, organ-pipe
corals stand on the sand at both edges, and a five-line staff of bubble
notes crosses the water. The controls live in designed clearings:

| Control | Home in the scene |
|---|---|
| RATE, DEPTH | Two big sand-dollar plates in the water, ticks engraved on the shell |
| MIX, MODE, STEREO, MODEL | A row on the sand shelf, labels below them |
| CHECK lamp | The rising sun at the top |
| Footswitch | A chrome switch set in a ring of pebbles |

The pedal is drawn in a fixed design space (285 × 440) and scaled to the
window with the aspect ratio kept, from 0.5× up, HiDPI aware. Knobs drag
(Shift: fine), respond to the wheel and reset on double-click; the two
selectors cycle on click (MODE: S/C/V, STEREO: M/S/W/D) and respond to the
wheel; the MODEL switch and the footswitch click. The **dataforte** wordmark is set in
[Bitcount Grid Double](https://fonts.google.com/specimen/Bitcount+Grid+Double)
(SIL Open Font License 1.1); its outline is baked into
`plugins/CoralEnsemble/BrandPath.hpp` by `tools/gen_brand.py`, so the UI
and the modgui render it identically without the font installed.

The modgui is generated from the same artwork
(`tools/render_modgui.cpp`): film strips for the knobs (61 frames), the
MODE (3) and STEREO (4) selectors, the switch and LED, plus `icon.html`,
`stylesheet.css` and `modgui.ttl`, with every control snapped to whole
CSS pixels.

The Linux UI is `ui:X11UI`; on Wayland it runs through XWayland (LV2 has
no Wayland UI type).

House rule: **pedal-face UIs use cairo** (CPU raster, no OpenGL), so the desktop UI, the modgui and the screenshots come from the same drawing code.

## Building

```sh
git submodule update --init --recursive   # DPF
make                                      # LV2 + VST3 + CLAP + JACK into bin/
make NOUI=true                            # DSP only (build hosts)
make install INSTALL_DIR=~/.lv2
make install-all INSTALL_DIR=~/.lv2 VST3_DIR=~/.vst3 CLAP_DIR=~/.clap BIN_DIR=~/.local/bin
```

The DSP is Faust (`src/coralensemble.dsp`); the linear stages come from
`src/coralensemble_tf.lib`, generated by symbolic nodal analysis
(`tools/gen_tf.py`, needs sympy). `src/coralensemble.cc` is the
dsp2cc-generated C++ (needs faust and the Guitarix `dsp2cc` tool,
`make dsp`), and `plugins/CoralEnsemble/BrandPath.hpp` is the baked
wordmark outline (`make brand`, needs fontTools). All generated files are
checked in, so a normal build needs none of those tools.

Tests: `make test` (DSP behaviour: comb and delay laws, depth, rate,
model, mix, bypass, silence, random-control stress, 44.1–192 kHz; the
four stereo matrices; the CE-1 chorus delay/rate and vibrato
dry-mute/split cases), `make test-clap`, `make test-ui` (real UI under
Xvfb/XTest, including the MODE/STEREO selectors), `make test-modgui`
(headless Chrome against the cairo artwork); `make test-all` runs
everything.

Measurements on this machine (x86-64, 48 kHz, 512-sample blocks): about
0.2 % of one core for the DSP (Standard/Mono 0.20 %, CE-1 Chorus/Split
0.13 %, Standard/Dual 0.16 %; the Faust graph always evaluates both the
CE-2 and CE-1 pre/de-emphasis and filter chains, plus the second BBD
used by DUAL), in the same class as the other Dataforte modulation
plugins.

## Layout

```
src/coralensemble.dsp        Faust DSP (authoritative)
src/coralensemble_tf.lib     generated CE-2 and CE-1 linear stages (tools/gen_tf.py)
src/coralensemble.cc/.h      dsp2cc-generated class + port enum
src/ce_glue.h                Guitarix-style PluginLV2 glue
plugins/CoralEnsemble/       DPF plugin, UI and Artwork.hpp (shared cairo art)
plugins/CoralEnsemble/BrandPath.hpp   baked "dataforte" wordmark outline
plugins/CoralEnsemble/fonts/  Bitcount Grid Double + its OFL license
tools/render_modgui.cpp      modgui + screenshot renderer
tools/gen_brand.py           bakes the wordmark from the font
modgui/                      generated modgui (checked in)
tests/                       DSP, CLAP, UI and modgui harnesses
```

Identifiers: LV2 `http://dataforte.net/plugins/coralensemble`, CLAP
`net.dataforte.coralensemble`, bundle `coralensemble.lv2`, brand
Dataforte.

## Sources

- Boss **CE-2 / CE-2B service manual** (Feb 1987) and CE-2 owner's
  manual — schematic, parts and specifications (synthxl.com archive).
- Boss **CE-1 service notes** (December 1976) — MN3002 (512 stages),
  60–200 kHz clock, triangle chorus LFO (2.4 s–325 ms), sine vibrato
  LFO (325 ms–90 ms), and the IC1 pre-emphasis network (R11 470k, R8
  10k || (R12 10k + C07 47n)).
- Boss **CE-2W owner's manual** — the Standard / CE-1 Chorus / CE-1
  Vibrato modes and the stereo output behaviour (A = chorus only and
  B = direct when B is in use).
- Boss **CE-3 service notes** (1982) — single MN3207/MN3102, the mode
  switch and the stereo output stage; ElectroSmash's CE-2 article for
  the dry+wet / dry−wet matrix.
- Boss **CE-5** (analog, 1991) notes and the **CH-1** product page —
  the switching-jack dry/wet split and "discrete wet and dry signals".
- Aion FX **Blueshift** (DC-2 Dimension C) documentation — two
  BBD+clock pairs driven by the inverted/non-inverted LFO; the
  Dimension-style DUAL mode is an extension, not a traced DC-2.
- JOSGuitar, "Bucket-Brigade Choruses — Three Vintage Units, One Core"
  — the JC-120/CE-2/TC SCF comparison and the TC SCF's
  left = dry+wet / right = dry−wet mixer (the same matrix as CE-3
  Mode I).
- **Aion FX "Azure Analog Chorus"** project and build documentation
  (rev 1.1.3) — trace of a real CE-2 with the complete component set,
  the CE-2B difference and the bass mod notes:
  <https://aionfx.com/project/azure-analog-chorus/>.
- **ElectroSmash, "Boss CE-2 Analysis"** — stage-by-stage circuit
  analysis (input impedance, shelving and Sallen-Key formulas, LFO
  topology and the 3.5 Hz formula).
- **anasounds, "the analog chorus … working and study of the boss ce-2"**
  — oscilloscope measurements of the LFO (3.5 Hz both pots up, depth
  changes amplitude only, rate down to ~0.3 Hz).
- **diystompboxes.com**, "BOSS CE-2: clock frequencies (and maybe more)"
  — measured MN3007 clock: 110 kHz at DEPTH 0, 100–128 kHz at mid depth.
- **BOSS articles, "A Chorus of Tones: CE-2W Studio Applications"** — the
  9 o'clock / near-noon setting, and the pedal's blue look.
- **Guitar World**, "How a little dual-knob blue chorus pedal from Boss
  took over the world" — the fully-maxed description.
- Version history (black label MIJ 1979–84, green label MIJ 1984–88,
  Taiwan 1988–91): ElectroSmash and community reports agree that the
  three are circuit-identical apart from labels and the power-supply
  revision, so no variant selector is offered for them.

## License

GPL-2.0-or-later. BOSS and CE-2 are trademarks of Roland Corporation;
this is an independent emulation, not endorsed by or affiliated with
Roland.
