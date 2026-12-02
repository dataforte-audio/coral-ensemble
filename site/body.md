A bucket-brigade chorus: a 48 Hz highpass and a third-order Sallen-Key
anti-aliasing filter in front of an MN3007, swept 3.7–6.2 ms by a TL022
triangle LFO measured on a real unit, then reconstructed and summed 50/50 with
the dry signal through the pedal's de-emphasis.

MODEL adds the 1987 CE-2B bass version — the wet path's highpass moves from
33n to 12n — and its E.LEVEL becomes MIX; at MIX maximum the two pedals are
identical. MODE adds the 2016 CE-2W's CE-1 Chorus and CE-1 Vibrato, which are a
different circuit: a 512-stage MN3002 clocked 60–200 kHz, a sine vibrato LFO up
to 11 Hz, and the CE-1's own pre-emphasis.

## Stereo

STEREO chooses how the two outputs are built from the same wet signal: MONO
(the stock pedal on both outputs), SPLIT (dry and wet, the CE-2W and CE-1
scheme), WIDE (dry+wet over dry−wet, which sums to dry in mono) and DUAL (a
second BBD on the opposite LFO phase, Dimension-style — an original addition,
not a traced DC-2).

## Deviations

The LFO rate law, the clock-to-delay mapping and the reconstruction filter are
fitted to measurements, the CE-1 wet low-pass is an approximation of its RC
ladder, and DUAL is not modelled on any specific pedal. See the README.
