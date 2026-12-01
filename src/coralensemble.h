#pragma once

#ifndef CE_CORALENSEMBLE_H
#define CE_CORALENSEMBLE_H


#define CEPLUGIN_URI "http://dataforte.net/plugins/coralensemble"

// Control ports in the order of the faust sliders in
// src/coralensemble.dsp (dsp2cc binds them by this enum) and of the
// DPF Parameters enum in plugins/CoralEnsemble/DistrhoPluginInfo.h.
// The audio ports are listed after the controls; they are not passed
// through connect_ports(), but keeping them named documents the DSP's
// 2-in / 2-out shape.
typedef enum
{
  RATE,
  DEPTH,
  MIX,
  MODEL,
  MODE,
  STEREO,
  EFFECTS_OUTPUT_L,
  EFFECTS_OUTPUT_R,
  EFFECTS_INPUT,
} PortIndex;

#endif // CE_CORALENSEMBLE_H
