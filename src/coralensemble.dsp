declare id "coralensemble";
declare name "Coral Ensemble";
declare category "Modulation";
declare author "Dataforte";
declare license "GPL-2.0-or-later";
declare description "Emulation of the 1979 BOSS CE-2 Chorus Ensemble and its 1987 CE-2B bass variant, with the 2016 CE-2W's Standard / CE-1 Chorus / CE-1 Vibrato modes and a stereo output. The CE-2 path is a BJT input buffer, inverting pre-emphasis shelving, 3rd-order Sallen-Key anti-aliasing filter, MN3007 bucket-brigade delay (1024 stages) clocked by an MN3101 whose oscillator is swept by a TL022 triangle LFO, reconstruction filter, de-emphasis and dry/wet summing. The CE-1 modes use the 1976 CE-1's 512-stage MN3002 clock range (60-200 kHz), its gentler pre-emphasis and its triangle (chorus) / sine (vibrato) LFO. STEREO selects mono, the CE-2W/CE-1 dry-wet split, the CE-3 dry+wet / dry-wet matrix, or a two-BBD antiphase Dimension-style output.";

import("stdfaust.lib");
tf = library("coralensemble_tf.lib");

// ====================================================================
//  Circuit constants
// ====================================================================

// Signal level: 1.0 full scale <-> 1 V at the pedal input and output
// (unity in/out, so the pedal's own gain structure is kept).
VIN = 1.0;

// --- CE-2 (Standard) -------------------------------------------------
// BBD: MN3007, 1024 stages, delay = 1024/(2*f_clock).
// Measured on a CE-2 at the MN3007 clock pins (Fender3D, diystompboxes
// forum, 2011): 110 kHz with DEPTH at 0 (the sweep centre) and
// 100..128 kHz with DEPTH at noon. The clock is modulated linearly by
// the LFO voltage (charge current through R38 150k into C22 47p), so
// the delay is D_C/(1 - gamma*d) with d the normalized triangle.
K_CLOCK2 = 110e3;                   // Hz, clock at the sweep centre
N_BBD2   = 1024.0;                  // MN3007 stages
D_C2     = N_BBD2/(2*K_CLOCK2);     // 4.65 ms
GAMMA2   = 0.246;                   // clock swing at full DEPTH (measured)

// LFO: TL022 Schmitt trigger + integrator (R30 47k, R29 33k, R32 1M,
// C19 0.1u). f = R30/(4*R29*R32*C19) = 3.5 Hz at RATE maximum (and
// measured 3.5 Hz with both pots up); the pots are 100kB linear.
// Measured range: 3.5 Hz at maximum, 0.3 Hz at minimum (anasounds
// scope measurements of a CE-2).
F_RATE2_MIN = 0.3;                  // Hz
F_RATE2_MAX = 3.5;                  // Hz

// BBD bucket swing limit. Estimate for a 9 V part: the MN3007 is
// specified for 0.5% THD at 0.78 Vrms in, and the buckets swing to
// roughly a third of the supply. Soft clip only; transparent at
// normal guitar levels even after the pre-emphasis treble boost.
VBBD2 = 2.5;                        // V (estimate)

// --- CE-1 (CE-2W's CE-1 Chorus / CE-1 Vibrato modes) -----------------
// The 1976 CE-1 service notes: MN3002, 512 stages; clock oscillator
// 60 kHz - 200 kHz; a triangular LFO of 2.4 s - 325 ms for chorus and
// a sine LFO of 325 ms - 90 ms for vibrato. delay = 512/(2*f).
N_BBD1   = 512.0;                   // MN3002 stages
K_CLOCK1_MIN = 60e3;                // Hz
K_CLOCK1_MAX = 200e3;               // Hz
D_C1     = 0.5*(N_BBD1/(2*K_CLOCK1_MIN) + N_BBD1/(2*K_CLOCK1_MAX));
DS1      = 0.5*(N_BBD1/(2*K_CLOCK1_MIN) - N_BBD1/(2*K_CLOCK1_MAX));
                                    // centre 2.773 ms, +/-1.493 ms at full depth
F_CH1_MIN = 1/2.4;                  // 0.417 Hz (chorus, triangle)
F_CH1_MAX = 1/0.325;                // 3.077 Hz
F_VIB1_MIN = 1/0.325;               // 3.077 Hz (vibrato, sine)
F_VIB1_MAX = 1/0.090;               // 11.111 Hz

// The CE-1 runs the MN3002 from a higher supply than the CE-2's 9 V
// part; the service notes' peak-level circuit trips at 3 Vp-p. Use a
// 3 V soft limit (estimate, documented in the README).
VBBD1 = 3.0;

// ====================================================================
//  Controls
// ====================================================================
// RATE and DEPTH are pot positions, 0..10 = fraction of travel
// clockwise, as on the pedal (7 o'clock .. 5 o'clock; noon = 5).
// Defaults: both at noon, the classic CE-2 setting, MIX at maximum
// (= the CE-2's fixed 50/50 mix).
//
// MODE: 0 = Standard (CE-2 / CE-2B), 1 = CE-1 Chorus, 2 = CE-1 Vibrato.
// STEREO: 0 = Mono, 1 = Split (CE-2W/CE-1 dry-wet), 2 = Wide
//         (CE-3 dry+wet / dry-wet), 3 = Dual (two-BBD antiphase).

rate  = hslider("rate[name:RATE]", 5.0, 0.0, 10.0, 0.1) : si.smooth(0.999);
depth = hslider("depth[name:DEPTH]", 5.0, 0.0, 10.0, 0.1) : si.smooth(0.999);

// MIX: the CE-2B's E.LEVEL (250kC wet-level divider). At 10 it is the
// stock CE-2 mix (equal dry and wet); linear in pot travel (the
// reverse-log taper is not reproduced, see README).
mix   = hslider("mix[name:MIX]", 10.0, 0.0, 10.0, 0.1) : si.smooth(0.999);

// MODEL: component set. 0 = CE-2 (guitar), 1 = CE-2B (bass): the only
// difference is the wet-path highpass cap C14, 33n vs 12n (14.6 Hz vs
// 40 Hz), which keeps the low end out of the modulated signal.
model = nentry("model[name:MODEL]", 0, 0, 1, 1);
mode  = nentry("mode[name:MODE]", 0, 0, 2, 1);
stereo = nentry("stereo[name:STEREO]", 0, 0, 3, 1);

im = int(mode + 0.5);               // 0 Standard, 1 CE-1 Chorus, 2 CE-1 Vibrato
is = int(stereo + 0.5);             // 0 Mono, 1 Split, 2 Wide, 3 Dual

// ====================================================================
//  LFO and clock
// ====================================================================
// One phase accumulator; the mode selects the CE-2 rate/waveform or the
// CE-1 chorus (triangle) / vibrato (sine) rate and waveform. The CE-2
// triangle passes through R34 220k / C20 10n (72 Hz) into the clock VCO;
// the CE-1's slower LFO has no equivalent pole in the model.
f_std = F_RATE2_MIN + (F_RATE2_MAX - F_RATE2_MIN)*rate/10;
f_ch  = F_CH1_MIN + (F_CH1_MAX - F_CH1_MIN)*rate/10;
f_vib = F_VIB1_MIN + (F_VIB1_MAX - F_VIB1_MIN)*rate/10;
f_lfo = ba.if(im == 0, f_std, ba.if(im == 1, f_ch, f_vib));

ph = phnode ~ _ with {
    phnode(p) = ma.decimal(p + f_lfo/ma.SR);
};

tri = 1 - abs(2*ph - 1);            // 0..1 triangle
sinl = sin(2*ma.PI*ph);            // -1..1 sine

lfo_std = (2*tri - 1) : fi.lowpass(1, 72);
lfo_ch  = (2*tri - 1);
lfo_vib = sinl;
lfo = ba.if(im == 0, lfo_std, ba.if(im == 1, lfo_ch, lfo_vib));

// Delay time. Standard uses the CE-2's measured reciprocal clock law;
// the CE-1's VCO law is not documented, so its delay sweeps linearly
// across the 512-stage 60-200 kHz range (documented approximation).
d_std   = D_C2/(1 - GAMMA2*(depth/10)*lfo);
d_ch    = D_C1 + DS1*(depth/10)*lfo;
d_std_r = D_C2/(1 + GAMMA2*(depth/10)*lfo);
d_ch_r  = D_C1 - DS1*(depth/10)*lfo;

d_s   = ba.if(im == 0, d_std, d_ch) * ma.SR;
d_s_r = ba.if(im == 0, d_std_r, d_ch_r) * ma.SR;

// ====================================================================
//  Bucket brigade delay
// ====================================================================
// Bucket swing limit (soft), then the variable delay. The BBD samples
// at its clock rate; since the anti-aliasing filter cuts well below the
// clock Nyquist, a fractional-delay model is faithful in the audio band.
// 4-point Hermite interpolation keeps the wet signal clean while the
// delay sweeps.
vbbd = ba.if(im == 0, VBBD2, VBBD1);
clip(x) = x / pow(1 + pow(abs(x)/vbbd, 4), 0.25);

DSIZE = int(0.008*ma.SR) + 8;       // 8 ms covers both BBD ranges

bbd(x)   = de.fdelay4(DSIZE, d_s,   clip(x));
bbd_r(x) = de.fdelay4(DSIZE, d_s_r, clip(x));

// ====================================================================
//  Signal path
// ====================================================================
// Q1 input buffer: C1 47n into R1 1k + R2 470k (7.2 Hz), C2 470n into
// R4 47k (7.2 Hz). The pedal is mono in; the host's two input channels
// are summed here (the DSP is compiled as a stereo class so the DPF
// wrapper can drive it from the mono input port).
inbuf = fi.highpass(1, 1/(2*ma.PI*471e3*47e-9))
      : fi.highpass(1, 1/(2*ma.PI*47e3*470e-9));

// CE-2 wet path: C8 33n + R13 100k (48 Hz) -> anti-aliasing filter ->
// BBD -> C14 33n (12n) + R15 330k (14.6 / 40 Hz) -> reconstruction.
// The two Sallen-Key filters share the same value set (mirrored).
HP_AA  = 1/(2*ma.PI*100e3*33e-9);                              // 48.2 Hz
HP_REC = 1/(2*ma.PI*330e3*select2(int(model + 0.5), 33e-9, 12e-9)); // 14.6 / 40.2 Hz

// CE-1 wet path: the service notes' one-transistor low-pass after the
// BBD is a 4th-order RC ladder (R41 22k/C26 4.7n, R42 6.8k/C28 1n,
// R43 15k/C29 1n, R44 15k/C27 470p) with a ~5 kHz corner; a 4th-order
// Butterworth at 5 kHz is used here as a documented approximation. The
// CE-1's input network is the pre-emphasis high-pass (the series C08/
// C12 and shunt R15/R18); its ~20 Hz coupling is the only extra pole
// before the BBD (the input low-pass is above the audio band).
ce1_pre_wet(x) = x : fi.highpass(1, 20);
ce1_post_wet(x) = x : fi.lowpass(4, 5000);

std_pre_wet(x) = x : fi.highpass(1, HP_AA) : tf.sk;
std_post_wet(x) = x : fi.highpass(1, HP_REC) : tf.sk;

// Pre-emphasis: the CE-2's strong inverting shelf, or the CE-1's gentle
// non-inverting +5.9 dB shelf (both from the service schematics).
//
// The whole per-sample path is a function of the buffered mono input so
// that the two output channels share one pre-emphasis, one BBD pair and
// one LFO phase; only DUAL instantiates the second BBD.
make(x) = l, r with {
    x_std = x : tf.pre;
    x_ce1 = x : tf.ce1pre;
    x_pre = ba.if(im == 0, x_std, x_ce1);

    // Dry path (the pre/de-emphasis product is flat). In CE-1 Vibrato
    // the dry is removed from the effect output (the CE-1's vibrato is
    // pure pitch modulation); SPLIT still sends the dry on the right.
    D_std = x_std : tf.deemph;
    D_ce1 = x_ce1 : tf.ce1de;
    D = ba.if(im == 0, D_std, D_ce1);
    dgain = ba.if(im == 2, 0.0, 1.0);

    pre_wet = ba.if(im == 0, std_pre_wet(x_pre), ce1_pre_wet(x_pre));
    post_wet(y) = ba.if(im == 0, y : std_post_wet : tf.deemph,
                                  y : ce1_post_wet : tf.ce1de);

    wet   = post_wet(bbd(pre_wet));
    wet_r = post_wet(bbd_r(pre_wet));   // second BBD, opposite LFO (DUAL)

    // Output matrix. m = MIX/10. The dry used by MONO/WIDE/DUAL is
    // D*dgain (removed in CE-1 Vibrato); SPLIT always sends the dry on
    // the right, which is the CE-1's stereo vibrato.
    m = mix/10;
    dry = dgain*D;

    mono_l = dry + m*wet;
    mono_r = mono_l;

    split_l = m*wet;
    split_r = D;

    wide_l = dry + m*wet;
    wide_r = dry - m*wet;

    dual_l = dry + m*wet;
    dual_r = dry + m*wet_r;

    out_l = ba.if(is == 0, mono_l,
            ba.if(is == 1, split_l,
            ba.if(is == 2, wide_l, dual_l)));
    out_r = ba.if(is == 0, mono_r,
            ba.if(is == 1, split_r,
            ba.if(is == 2, wide_r, dual_r)));

    // Output: C7 1uF + R12 100k (1.6 Hz), on both outputs.
    outbuf = fi.highpass(1, 1/(2*ma.PI*100e3*1e-6));

    l = out_l : outbuf : /(VIN);
    r = out_r : outbuf : /(VIN);
};

sum2(x, y) = 0.5*(x + y);
process = sum2 : inbuf : make;
