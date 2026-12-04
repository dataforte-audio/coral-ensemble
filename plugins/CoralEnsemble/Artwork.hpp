/*
 * Coral Ensemble - pedal artwork, drawn with cairo.
 *
 * Shared by the scalable plugin UI (UICoralEnsemble.cpp) and by the
 * modgui renderer (tools/render_modgui.cpp), so the desktop GUI and the
 * modgui look the same. Everything is drawn in a fixed design space of
 * W x H units; callers scale the cairo context.
 *
 * "Dawn Chorus": the reef scene covers the whole face. A dawn sky fades
 * into teal water over a sand bed; a baton-fish conducts six singing fish
 * between two fan corals, organ-pipe corals stand on the sand at both
 * edges, and a five-line staff of bubble notes runs across the water.
 * The controls live in designed clearings: RATE and DEPTH are mounted on
 * two sand-dollar plates in the water, MIX/MODE/STEREO/MODEL sit on the
 * sand shelf, the footswitch is set in a ring of pebbles and the CHECK
 * lamp is the rising sun. Names and branding are our own.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <cairo.h>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <utility>

#include "BrandPath.hpp"

namespace ce_art {

constexpr double W = 285.0;
constexpr double H = 440.0;

// ---- palette ---------------------------------------------------------
struct RGB { double r, g, b; };
constexpr RGB kInk       { 0.235, 0.150, 0.075 };   // sand print
constexpr RGB kInkSoft   { 0.460, 0.340, 0.200 };
constexpr RGB kCream     { 1.000, 0.950, 0.840 };
constexpr RGB kSandTick  { 0.300, 0.200, 0.120 };
constexpr RGB kPlateTop  { 0.950, 0.880, 0.730 };
constexpr RGB kPlateBot  { 0.730, 0.620, 0.450 };

// ---- control layout --------------------------------------------------
enum Kind { kKnob, kSelector, kToggle, kFootswitch };

struct Control {
    int    param;      // DPF parameter index
    Kind   kind;
    double x, y;       // centre
    double r;          // hit radius (knobs, selectors, footswitch)
    double w, h;       // hit box (toggles), centred on x, y
    double min, max;
};

// parameter indices (mirrors DistrhoPluginInfo.h)
enum { P_RATE, P_DEPTH, P_MIX, P_MODEL, P_MODE, P_STEREO, P_BYPASS, P_COUNT };

// Positions are snapped so that every modgui element (centre minus half
// its film box) lands on a whole CSS pixel (1.25 design units): browsers
// place backgrounds at fractional offsets with sub-pixel blur otherwise.
// tools/render_modgui.cpp refuses to generate fractional positions.
constexpr double KNOB_Y = 160.0, KNOB_R = 24.0;
constexpr double KX[2] = { 62.5, 222.5 };
// sand row: MIX, MODE (S/C/V), STEREO (M/S/W/D), MODEL slide
constexpr double MIX_X = 55.0, MIX_Y = 316.25, MIX_R = 13.0;
constexpr double MODE_X = 107.5, SEL_Y = 316.25, SEL_R = 12.0;
constexpr double STEREO_X = 165.0;
constexpr double SW_X = 227.5, SW_Y = 316.25;
constexpr double LED_X = 142.5, LED_Y = 22.5;
constexpr double FOOT_X = 142.5, FOOT_Y = 392.5;
constexpr double PLATE_R = 34.0;

constexpr Control kControls[] = {
    { P_RATE,   kKnob,       KX[0],  KNOB_Y, KNOB_R, 0,    0,  0, 10 },
    { P_DEPTH,  kKnob,       KX[1],  KNOB_Y, KNOB_R, 0,    0,  0, 10 },
    { P_MIX,    kKnob,       MIX_X,  MIX_Y,  MIX_R,  0,    0,  0, 10 },
    { P_MODE,   kSelector,   MODE_X, SEL_Y,  SEL_R,  0,    0,  0, 2 },
    { P_STEREO, kSelector,   STEREO_X, SEL_Y, SEL_R, 0,    0,  0, 3 },
    { P_MODEL,  kToggle,     SW_X,   SW_Y,   0,      34,   14, 0, 1 },
    { P_BYPASS, kFootswitch, FOOT_X, FOOT_Y, 19.0,   0,    0,  0, 1 },
};
constexpr int kNumControls = sizeof(kControls) / sizeof(kControls[0]);

struct State {
    float value[P_COUNT] = { 5.0f, 5.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f };
};

// ---- helpers ---------------------------------------------------------
inline void set(cairo_t* cr, const RGB& c, double a = 1.0)
{
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

inline void rounded_rect(cairo_t* cr, double x, double y, double w, double h,
                         double rtl, double rtr, double rbr, double rbl)
{
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - rtr, y + rtr, rtr, -M_PI / 2, 0);
    cairo_arc(cr, x + w - rbr, y + h - rbr, rbr, 0, M_PI / 2);
    cairo_arc(cr, x + rbl, y + h - rbl, rbl, M_PI / 2, M_PI);
    cairo_arc(cr, x + rtl, y + rtl, rtl, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
}

inline void ellipse(cairo_t* cr, double x, double y, double rx, double ry)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, rx, ry);
    cairo_arc(cr, 0, 0, 1, 0, 2 * M_PI);
    cairo_restore(cr);
}

inline void ellipse_fill(cairo_t* cr, double x, double y, double rx, double ry,
                         const RGB& c, double a = 1.0)
{
    ellipse(cr, x, y, rx, ry);
    set(cr, c, a);
    cairo_fill(cr);
}

enum Align { kLeft, kCenter, kRight };

// Draw text with its baseline at y. If maxw > 0 the text is squeezed
// horizontally to fit; if fitw > 0 it is stretched/squeezed to exactly fitw.
inline void text(cairo_t* cr, const char* s, double x, double y, double size,
                 const RGB& c, Align align = kCenter, bool bold = true,
                 const char* family = "DejaVu Sans Condensed",
                 double maxw = 0.0, double fitw = 0.0,
                 cairo_font_slant_t slant = CAIRO_FONT_SLANT_NORMAL)
{
    cairo_save(cr);
    cairo_select_font_face(cr, family, slant,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    double sx = 1.0;
    if (fitw > 0.0 && e.x_advance > 0.0)
        sx = fitw / e.x_advance;
    else if (maxw > 0.0 && e.x_advance > maxw)
        sx = maxw / e.x_advance;
    const double w = e.x_advance * sx;
    double x0 = x;
    if (align == kCenter) x0 = x - w / 2;
    else if (align == kRight) x0 = x - w;
    cairo_translate(cr, x0, y);
    cairo_scale(cr, sx, 1.0);
    cairo_move_to(cr, 0, 0);
    set(cr, c);
    cairo_show_text(cr, s);
    cairo_restore(cr);
    cairo_new_path(cr);
}

// Silkscreen lettering that survives a busy background: a thin dark edge
// around the fill.
inline void text_outlined(cairo_t* cr, const char* s, double x, double y,
                          double size, const RGB& fill, const RGB& edge,
                          const char* family = "DejaVu Sans Condensed",
                          cairo_font_slant_t slant = CAIRO_FONT_SLANT_NORMAL,
                          double maxw = 0.0)
{
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx)
            if (dx || dy)
                text(cr, s, x + dx * 0.6, y + dy * 0.6, size, edge, kCenter, true,
                     family, maxw, 0.0, slant);
    text(cr, s, x, y, size, fill, kCenter, true, family, maxw, 0.0, slant);
}

// 0..1 -> angle (radians, cairo convention), 7 o'clock .. 5 o'clock
inline double knob_angle(double norm)
{
    const double deg = -150.0 + 300.0 * norm;      // 0 = 12 o'clock
    return (deg - 90.0) * M_PI / 180.0;
}

inline void vgrad(cairo_t* cr, double y0, double y1,
                  std::initializer_list<std::pair<double, RGB>> stops)
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, y0, 0, y1);
    for (const auto& s : stops)
        cairo_pattern_add_color_stop_rgb(g, s.first, s.second.r, s.second.g, s.second.b);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

inline void radial_fill(cairo_t* cr, double x, double y, double r0, double r1,
                        const RGB& a, double a0, const RGB& b, double a1)
{
    cairo_pattern_t* g = cairo_pattern_create_radial(x, y, r0, x, y, r1);
    cairo_pattern_add_color_stop_rgba(g, 0, a.r, a.g, a.b, a0);
    cairo_pattern_add_color_stop_rgba(g, 1, b.r, b.g, b.b, a1);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

// ---- reef furniture ---------------------------------------------------
inline void bubble(cairo_t* cr, double x, double y, double r, double a)
{
    ellipse_fill(cr, x, y, r, r, { 0.85, 0.95, 1.0 }, a * 0.35);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI);
    set(cr, { 0.90, 0.98, 1.0 }, a * 0.7);
    cairo_set_line_width(cr, 0.5);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, x - r * 0.35, y - r * 0.35, r * 0.28, 0, 2 * M_PI);
    set(cr, { 1, 1, 1 }, a * 0.9);
    cairo_fill(cr);
}

inline void note(cairo_t* cr, double x, double y, double s, int flags,
                 const RGB& c, double a)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_rotate(cr, -0.28);
    ellipse(cr, 0, 0, s * 0.62, s * 0.42);
    set(cr, c, a);
    cairo_fill(cr);
    cairo_restore(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, s * 0.16);
    cairo_new_path(cr);
    cairo_move_to(cr, x + s * 0.45, y - s * 0.10);
    cairo_line_to(cr, x + s * 0.45, y - s * 2.6);
    cairo_stroke(cr);
    for (int f = 0; f < flags; ++f) {
        cairo_new_path(cr);
        cairo_move_to(cr, x + s * 0.45, y - s * (2.6 - f * 0.55));
        cairo_curve_to(cr, x + s * 1.35, y - s * (2.15 - f * 0.55),
                       x + s * 1.15, y - s * (1.45 - f * 0.55),
                       x + s * 0.55, y - s * (1.55 - f * 0.55));
        cairo_set_line_width(cr, s * 0.22);
        cairo_stroke(cr);
    }
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    cairo_new_path(cr);
}

inline void fish(cairo_t* cr, double x, double y, double s, int dir,
                 const RGB& body, const RGB& fin, double mouth, double a = 1.0)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, dir, 1.0);
    // tail
    cairo_new_path(cr);
    cairo_move_to(cr, -s * 1.35, 0);
    cairo_line_to(cr, -s * 2.15, -s * 0.72);
    cairo_line_to(cr, -s * 1.95, 0);
    cairo_line_to(cr, -s * 2.15, s * 0.72);
    cairo_close_path(cr);
    set(cr, fin, a);
    cairo_fill(cr);
    // body
    ellipse(cr, 0, 0, s * 1.5, s * 0.85);
    set(cr, body, a);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.28 * a);
    cairo_set_line_width(cr, s * 0.10);
    cairo_stroke(cr);
    // dorsal
    cairo_new_path(cr);
    cairo_move_to(cr, -s * 0.5, -s * 0.75);
    cairo_curve_to(cr, -s * 0.05, -s * 1.5, s * 0.55, -s * 1.35, s * 0.62, -s * 0.72);
    cairo_close_path(cr);
    set(cr, fin, a);
    cairo_fill(cr);
    // eye
    ellipse_fill(cr, s * 0.80, -s * 0.16, s * 0.15, s * 0.15, { 0.08, 0.06, 0.05 }, a);
    ellipse_fill(cr, s * 0.85, -s * 0.21, s * 0.05, s * 0.05, { 1, 1, 1 }, a * 0.9);
    // open mouth
    if (mouth > 0.01) {
        cairo_new_path(cr);
        cairo_move_to(cr, s * 1.48, -s * 0.08);
        cairo_line_to(cr, s * (1.55 + 0.55 * mouth), -s * (0.28 + 0.35 * mouth));
        cairo_line_to(cr, s * (1.55 + 0.55 * mouth), s * (0.28 + 0.35 * mouth));
        cairo_close_path(cr);
        set(cr, { 0.22, 0.09, 0.08 }, a);
        cairo_fill(cr);
    }
    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void fan_coral(cairo_t* cr, double bx, double by, double r, double a0,
                      double a1, int ribs, const RGB& c0, const RGB& c1,
                      double alpha = 1.0)
{
    cairo_new_path(cr);
    cairo_move_to(cr, bx, by);
    const int N = 26;
    for (int i = 0; i <= N; ++i) {
        const double a = a0 + (a1 - a0) * i / N;
        const double rr = r * (0.95 + 0.05 * std::sin(i * 1.9));
        cairo_line_to(cr, bx + std::cos(a) * rr, by + std::sin(a) * rr);
    }
    cairo_close_path(cr);
    radial_fill(cr, bx, by, r * 0.15, r * 1.02, c0, alpha, c1, alpha);
    cairo_set_line_width(cr, 0.7);
    for (int i = 0; i < ribs; ++i) {
        const double a = a0 + (a1 - a0) * i / (ribs - 1);
        cairo_new_path(cr);
        cairo_move_to(cr, bx, by);
        cairo_line_to(cr, bx + std::cos(a) * r * 0.96, by + std::sin(a) * r * 0.96);
        set(cr, c1, alpha * 0.55);
        cairo_stroke(cr);
    }
    cairo_new_path(cr);
    cairo_move_to(cr, bx, by);
    cairo_line_to(cr, bx + std::cos(a0) * r * 0.96, by + std::sin(a0) * r * 0.96);
    cairo_line_to(cr, bx + std::cos(a1) * r * 0.96, by + std::sin(a1) * r * 0.96);
    cairo_close_path(cr);
    set(cr, c1, alpha * 0.6);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
    ellipse_fill(cr, bx, by, 3.4, 3.4, c1, alpha);
    cairo_new_path(cr);
}

inline void tube_coral(cairo_t* cr, double x, double ytop, double w, double h,
                       const RGB& c, const RGB& dark, double a = 1.0)
{
    cairo_new_path(cr);
    cairo_move_to(cr, x - w / 2, ytop + h);
    cairo_line_to(cr, x - w / 2, ytop + w / 2);
    cairo_arc(cr, x, ytop + w / 2, w / 2, M_PI, 0);
    cairo_line_to(cr, x + w / 2, ytop + h);
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(x - w / 2, 0, x + w / 2, 0);
    cairo_pattern_add_color_stop_rgba(g, 0, c.r, c.g, c.b, a);
    cairo_pattern_add_color_stop_rgba(g, 0.55, c.r, c.g, c.b, a);
    cairo_pattern_add_color_stop_rgba(g, 1, dark.r, dark.g, dark.b, a);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    ellipse_fill(cr, x, ytop + w / 2, w * 0.42, w * 0.24, dark, a);
    ellipse_fill(cr, x, ytop + w * 0.42, w * 0.30, w * 0.15, { 0.16, 0.05, 0.05 }, a);
    cairo_new_path(cr);
}

// The pale sand-dollar plate the two big knobs are mounted on.
inline void dollar(cairo_t* cr, double x, double y, double r)
{
    cairo_new_path(cr);
    const int N = 72;
    for (int i = 0; i <= N; ++i) {
        const double a = 2 * M_PI * i / N;
        const double rr = r * (1.0 + 0.016 * std::sin(a * 10));
        const double px = x + std::cos(a) * rr, py = y + std::sin(a) * rr;
        if (i == 0) cairo_move_to(cr, px, py); else cairo_line_to(cr, px, py);
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.3, y - r * 0.4,
                                                     r * 0.2, x, y, r * 1.1);
    cairo_pattern_add_color_stop_rgb(g, 0, kPlateTop.r, kPlateTop.g, kPlateTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kPlateBot.r, kPlateBot.g, kPlateBot.b);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    for (int i = 0; i < 24; ++i) {
        const double a = 2 * M_PI * i / 24;
        cairo_new_path(cr);
        cairo_move_to(cr, x + std::cos(a) * (r * 0.86), y + std::sin(a) * (r * 0.86));
        cairo_line_to(cr, x + std::cos(a) * (r * 0.965), y + std::sin(a) * (r * 0.965));
        set(cr, { 0.45, 0.34, 0.22 }, 0.22);
        cairo_set_line_width(cr, 0.8);
        cairo_stroke(cr);
    }
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r * 0.985, 0, 2 * M_PI);
    set(cr, { 0.40, 0.30, 0.20 }, 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
    for (int i = 0; i < 5; ++i) {
        const double a = -M_PI / 2 + i * 2 * M_PI / 5;
        cairo_save(cr);
        cairo_translate(cr, x + std::cos(a) * r * 0.87, y + std::sin(a) * r * 0.87);
        cairo_rotate(cr, a + M_PI / 2);
        ellipse(cr, 0, 0, r * 0.075, r * 0.13);
        set(cr, { 0.40, 0.30, 0.20 }, 0.35);
        cairo_fill(cr);
        cairo_restore(cr);
    }
    cairo_new_path(cr);
}

// ---- the scene --------------------------------------------------------
inline void scene(cairo_t* cr)
{
    // dawn water
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, 292);
    vgrad(cr, 0, 292, {
        { 0.00, { 0.985, 0.815, 0.600 } },
        { 0.10, { 0.965, 0.730, 0.490 } },
        { 0.22, { 0.900, 0.590, 0.400 } },
        { 0.34, { 0.300, 0.565, 0.560 } },
        { 0.55, { 0.090, 0.400, 0.470 } },
        { 0.80, { 0.045, 0.270, 0.340 } },
        { 1.00, { 0.030, 0.190, 0.250 } },
    });
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, 292);
    radial_fill(cr, LED_X, LED_Y, 8, 160, { 1.0, 0.90, 0.66 }, 0.40,
                { 1.0, 0.90, 0.66 }, 0.0);

    // god rays
    for (int i = 0; i < 7; ++i) {
        const double x = 8 + i * 45;
        cairo_new_path(cr);
        cairo_move_to(cr, LED_X, 10);
        cairo_line_to(cr, x - 14, 292);
        cairo_line_to(cr, x + 20, 292);
        cairo_close_path(cr);
        set(cr, { 1.0, 0.94, 0.74 }, 0.045 + 0.015 * (i % 3));
        cairo_fill(cr);
    }

    // distant reef ridge
    cairo_new_path(cr);
    cairo_move_to(cr, 0, 200);
    for (int i = 1; i <= 24; ++i) {
        const double x = W * i / 24;
        cairo_line_to(cr, x, 196 + 7 * std::sin(i * 1.1) + 3 * std::sin(i * 2.7));
    }
    cairo_line_to(cr, W, 292);
    cairo_line_to(cr, 0, 292);
    cairo_close_path(cr);
    set(cr, { 0.035, 0.200, 0.240 }, 0.55);
    cairo_fill(cr);

    // staff lines high over the water
    for (int s = 0; s < 5; ++s) {
        cairo_new_path(cr);
        for (int i = 0; i <= 40; ++i) {
            const double x = W * i / 40;
            const double y = 86 + s * 6.4 + 2.0 * std::sin(i * 0.55 + s * 0.4);
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.98, 0.99, 0.94 }, 0.16);
        cairo_set_line_width(cr, 0.6);
        cairo_stroke(cr);
    }
    note(cr, 40, 102, 4.0, 1, { 1.0, 0.96, 0.82 }, 0.6);
    note(cr, 92, 92, 4.2, 1, { 1.0, 0.96, 0.82 }, 0.6);
    note(cr, 198, 96, 4.0, 1, { 1.0, 0.96, 0.82 }, 0.6);
    note(cr, 246, 106, 4.2, 1, { 1.0, 0.96, 0.82 }, 0.6);
    note(cr, 122, 112, 3.4, 0, { 1.0, 0.96, 0.82 }, 0.45);
    note(cr, 168, 114, 3.4, 0, { 1.0, 0.96, 0.82 }, 0.45);

    // central fan coral between the two plates
    fan_coral(cr, 142.5, 208, 40, -2.52, -0.62, 11, { 0.82, 0.42, 0.40 },
              { 1.0, 0.70, 0.56 }, 0.95);
    // side fans (music stands) beside the choir
    fan_coral(cr, 82, 262, 28, -2.35, -0.80, 8, { 0.66, 0.34, 0.48 },
              { 0.92, 0.60, 0.70 }, 0.9);
    fan_coral(cr, 203, 262, 28, -2.35, -0.80, 8, { 0.60, 0.36, 0.52 },
              { 0.88, 0.62, 0.76 }, 0.9);

    // organ-pipe corals along the sides, standing on the sand
    const RGB pc { 0.88, 0.44, 0.34 }, pcd { 0.50, 0.15, 0.13 };
    const RGB pc2 { 0.70, 0.36, 0.42 }, pcd2 { 0.40, 0.15, 0.20 };
    struct T { double x, w, h; int back; };
    const T left[] = { { 14, 6, 62, 1 }, { 22, 7, 84, 0 }, { 31, 6, 60, 0 },
                       { 39, 8, 92, 0 }, { 48, 6, 70, 0 } };
    for (const T& t : left) {
        tube_coral(cr, t.x, 292 - t.h, t.w, t.h + 6, t.back ? pc2 : pc,
                   t.back ? pcd2 : pcd, t.back ? 0.7 : 1.0);
        tube_coral(cr, W - t.x, 292 - t.h, t.w, t.h + 6, t.back ? pc2 : pc,
                   t.back ? pcd2 : pcd, t.back ? 0.7 : 1.0);
    }

    // conductor and choir
    fish(cr, 142.5, 220, 9.0, 1, { 1.0, 0.84, 0.48 }, { 0.92, 0.58, 0.26 }, 0.9);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_new_path(cr);
    cairo_move_to(cr, 149, 218);
    cairo_line_to(cr, 164, 202);
    set(cr, { 1.0, 0.95, 0.82 }, 0.95);
    cairo_set_line_width(cr, 1.3);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, 164, 202, 2.0, 0, 2 * M_PI);
    set(cr, { 1.0, 0.95, 0.82 }, 0.95);
    cairo_fill(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);

    struct C { double x, y, s; int dir; RGB b, f; };
    const C choir[] = {
        { 121, 230, 5.2,  1, { 0.98, 0.62, 0.50 }, { 0.88, 0.42, 0.34 } },
        { 106, 242, 4.6,  1, { 0.96, 0.78, 0.46 }, { 0.90, 0.58, 0.26 } },
        { 122, 248, 4.2,  1, { 0.62, 0.86, 0.80 }, { 0.36, 0.66, 0.64 } },
        { 164, 230, 5.2, -1, { 0.98, 0.62, 0.50 }, { 0.88, 0.42, 0.34 } },
        { 179, 242, 4.6, -1, { 0.96, 0.78, 0.46 }, { 0.90, 0.58, 0.26 } },
        { 163, 248, 4.2, -1, { 0.62, 0.86, 0.80 }, { 0.36, 0.66, 0.64 } },
    };
    for (const C& c : choir) {
        fish(cr, c.x, c.y, c.s, c.dir, c.b, c.f, 0.8);
        bubble(cr, c.x + (c.dir > 0 ? 6 : -6), c.y - 9, 1.5, 0.7);
        bubble(cr, c.x + (c.dir > 0 ? 9 : -9), c.y - 14, 1.0, 0.55);
    }

    // rising bubbles
    for (int i = 0; i < 16; ++i) {
        const double x = 10 + (i * 71) % 264;
        const double y = 24 + (i * 43) % 250;
        bubble(cr, x, y, 1.0 + (i % 3) * 0.7, 0.3 + 0.08 * (i % 3));
    }

    // sand
    cairo_new_path(cr);
    cairo_move_to(cr, 0, 298);
    for (int i = 0; i <= 20; ++i) {
        const double x = W * i / 20;
        cairo_line_to(cr, x, 292 + 5 * std::sin(i * 1.3));
    }
    cairo_line_to(cr, W, H);
    cairo_line_to(cr, 0, H);
    cairo_close_path(cr);
    vgrad(cr, 290, H, { { 0, { 0.875, 0.765, 0.585 } },
                        { 0.45, { 0.790, 0.650, 0.460 } },
                        { 1, { 0.590, 0.460, 0.300 } } });
    cairo_new_path(cr);
    cairo_move_to(cr, 0, 298);
    for (int i = 0; i <= 20; ++i) {
        const double x = W * i / 20;
        cairo_line_to(cr, x, 295 + 5 * std::sin(i * 1.3));
    }
    set(cr, { 0.97, 0.91, 0.76 }, 0.55);
    cairo_set_line_width(cr, 2.0);
    cairo_stroke(cr);

    // ripples, clear of the control row and its labels
    for (int k = 0; k < 5; ++k) {
        cairo_new_path(cr);
        for (int i = 0; i <= 24; ++i) {
            const double x = W * i / 24;
            const double y = 310 + k * 20 + 2.2 * std::sin(i * 0.75 + k * 0.6);
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.55, 0.42, 0.26 }, 0.12);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);
    }
    for (int k = 0; k < 4; ++k) {
        cairo_new_path(cr);
        for (int i = 0; i <= 24; ++i) {
            const double x = W * i / 24;
            const double y = 382 + k * 16 + 2.0 * std::sin(i * 0.8 + k * 0.5);
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.55, 0.42, 0.26 }, 0.12);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);
    }
    // fossils
    for (int i = 0; i < 2; ++i) {
        const double cx = i ? 252 : 28, cy = i ? 360 : 366;
        cairo_new_path(cr);
        for (int k = 0; k < 34; ++k) {
            const double a = k * 0.34, rr = 2 + a * 1.6;
            const double x = cx + std::cos(a) * rr, y = cy + std::sin(a) * rr;
            if (k == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.48, 0.36, 0.22 }, 0.4);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);
    }
    // starfish
    {
        const double cx = 44, cy = 414;
        cairo_save(cr);
        cairo_translate(cr, cx, cy);
        for (int i = 0; i < 5; ++i) {
            cairo_save(cr);
            cairo_rotate(cr, i * 2 * M_PI / 5);
            cairo_new_path(cr);
            cairo_move_to(cr, 0, 0);
            cairo_curve_to(cr, -3.2, -6, -2.4, -12, 0, -14);
            cairo_curve_to(cr, 2.4, -12, 3.2, -6, 0, 0);
            set(cr, { 0.80, 0.36, 0.24 }, 0.85);
            cairo_fill(cr);
            cairo_restore(cr);
        }
        cairo_restore(cr);
    }
    // pebble ring around the footswitch, open at the bottom
    for (int i = 0; i < 13; ++i) {
        const double a = -M_PI * 0.92 + i * (M_PI * 1.84 / 12);
        const double px = FOOT_X + std::cos(a) * 29, py = FOOT_Y + std::sin(a) * 29;
        ellipse_fill(cr, px, py, 3.2 + (i % 3) * 0.9, 2.2 + (i % 2) * 0.8,
                     { 0.52, 0.42, 0.30 }, 0.75);
    }
    // coral sprigs in the sand corners
    for (int d = -1; d <= 1; d += 2) {
        for (int i = 0; i < 4; ++i) {
            const double x = d < 0 ? 10 + i * 5 : W - 10 - i * 5;
            const double y = H - 6 - i * 6;
            cairo_new_path(cr);
            cairo_move_to(cr, x, y);
            cairo_line_to(cr, x + d * (4 + i), y - 11);
            set(cr, { 0.80, 0.45, 0.42 }, 0.4);
            cairo_set_line_width(cr, 1.3);
            cairo_stroke(cr);
        }
    }
}

// ---- parts -----------------------------------------------------------
// Smooth black "boss" knob: conical skirt, glossy top face and a cream
// pointer line, lit from the top left (the lighting does not rotate).
inline void boss_knob(cairo_t* cr, double cx, double cy, double r, double norm)
{
    const double a = knob_angle(norm);
    cairo_new_path(cr);

    // cast shadow
    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + r * 0.14, cy + r * 0.20, r * 0.75,
                                                      cx + r * 0.14, cy + r * 0.20, r * 1.3);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.42);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + r * 0.14, cy + r * 0.20, r * 1.3, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    // skirt (smooth, slightly conical)
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
    cairo_pattern_t* sk = cairo_pattern_create_linear(cx - r * 0.8, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(sk, 0, 0.24, 0.24, 0.24);
    cairo_pattern_add_color_stop_rgb(sk, 0.45, 0.10, 0.10, 0.10);
    cairo_pattern_add_color_stop_rgb(sk, 1, 0.03, 0.03, 0.03);
    cairo_set_source(cr, sk);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(sk);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.85);
    cairo_set_line_width(cr, r * 0.05);
    cairo_stroke(cr);

    // top face
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r * 0.84, 0, 2 * M_PI);
    cairo_pattern_t* f = cairo_pattern_create_radial(cx - r * 0.32, cy - r * 0.38, r * 0.05,
                                                     cx, cy, r * 0.85);
    cairo_pattern_add_color_stop_rgb(f, 0, 0.34, 0.34, 0.34);
    cairo_pattern_add_color_stop_rgb(f, 0.55, 0.12, 0.12, 0.12);
    cairo_pattern_add_color_stop_rgb(f, 1, 0.05, 0.05, 0.05);
    cairo_set_source(cr, f);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(f);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
    cairo_set_line_width(cr, r * 0.03);
    cairo_stroke(cr);

    // cream pointer line, from the centre to the skirt edge
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, r * 0.11);
    set(cr, kCream);
    cairo_move_to(cr, cx + r * 0.18 * cos(a), cy + r * 0.18 * sin(a));
    cairo_line_to(cr, cx + r * 0.97 * cos(a), cy + r * 0.97 * sin(a));
    cairo_stroke(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
}

// Tick ring for a continuous knob (11 marks, 7 o'clock to 5 o'clock).
inline void ticks(cairo_t* cr, double cx, double cy, double r, const RGB& c)
{
    for (int i = 0; i <= 10; ++i) {
        const double a = knob_angle(i / 10.0);
        cairo_set_line_width(cr, 0.9);
        set(cr, c, i == 5 ? 0.80 : 0.45);
        cairo_new_path(cr);
        cairo_move_to(cr, cx + (r + 4.0) * cos(a), cy + (r + 4.0) * sin(a));
        cairo_line_to(cr, cx + (r + 6.5) * cos(a), cy + (r + 6.5) * sin(a));
        cairo_stroke(cr);
    }
    cairo_new_path(cr);
}

// Miniature slide switch, thumb left (0) or right (1).
inline void slide_switch(cairo_t* cr, double cx, double cy, int pos)
{
    const double w = 28, h = 11;
    cairo_new_path(cr);
    rounded_rect(cr, cx - w / 2, cy - h / 2, w, h, 3, 3, 3, 3);
    cairo_set_source_rgb(cr, 0.12, 0.12, 0.12);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.35);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    const double tw = 12, th = 9;
    const double tx = pos ? cx + w / 2 - tw - 1 : cx - w / 2 + 1;
    cairo_pattern_t* g = cairo_pattern_create_linear(tx, cy - th / 2, tx, cy + th / 2);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.95, 0.95, 0.93);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.55, 0.55, 0.53);
    rounded_rect(cr, tx, cy - th / 2, tw, th, 2, 2, 2, 2);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.45);
    cairo_set_line_width(cr, 0.8);
    for (int i = 0; i < 3; ++i) {
        const double lx = tx + 3.5 + i * 2.5;
        cairo_move_to(cr, lx, cy - th / 2 + 2);
        cairo_line_to(cr, lx, cy + th / 2 - 2);
    }
    cairo_stroke(cr);
}

inline void footswitch(cairo_t* cr, double cx, double cy)
{
    // hex nut
    const double rn = 19;
    cairo_new_path(cr);
    for (int i = 0; i < 6; ++i) {
        const double t = M_PI / 6 + i * M_PI / 3;
        if (i == 0) cairo_move_to(cr, cx + rn * cos(t), cy + rn * sin(t));
        else        cairo_line_to(cr, cx + rn * cos(t), cy + rn * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - rn, cy - rn, cx + rn, cy + rn);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.92, 0.92, 0.90);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.38, 0.38, 0.37);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    // threaded collar
    cairo_arc(cr, cx, cy, 13.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.55, 0.55, 0.54);
    cairo_fill(cr);
    // plunger
    cairo_pattern_t* p = cairo_pattern_create_radial(cx - 3, cy - 4, 1, cx, cy, 10);
    cairo_pattern_add_color_stop_rgb(p, 0, 1.0, 1.0, 1.0);
    cairo_pattern_add_color_stop_rgb(p, 0.5, 0.80, 0.80, 0.79);
    cairo_pattern_add_color_stop_rgb(p, 1, 0.45, 0.45, 0.44);
    cairo_arc(cr, cx, cy, 9.5, 0, 2 * M_PI);
    cairo_set_source(cr, p);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(p);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

inline void led(cairo_t* cr, double cx, double cy, bool lit)
{
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, 7.2, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.25, 0.25, 0.25);
    cairo_fill(cr);
    if (lit) {
        cairo_pattern_t* glow = cairo_pattern_create_radial(cx, cy, 2, cx, cy, 15);
        cairo_pattern_add_color_stop_rgba(glow, 0, 1.0, 0.82, 0.45, 0.60);
        cairo_pattern_add_color_stop_rgba(glow, 1, 1.0, 0.82, 0.45, 0.0);
        cairo_arc(cr, cx, cy, 15, 0, 2 * M_PI);
        cairo_set_source(cr, glow);
        cairo_fill(cr);
    }
    cairo_pattern_t* g = cairo_pattern_create_radial(cx - 1.2, cy - 1.4, 0.5, cx, cy, 5.4);
    if (lit) {
        cairo_pattern_add_color_stop_rgb(g, 0, 1.0, 0.98, 0.86);
        cairo_pattern_add_color_stop_rgb(g, 0.45, 1.0, 0.72, 0.28);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.62, 0.24, 0.03);
    } else {
        cairo_pattern_add_color_stop_rgb(g, 0, 0.50, 0.36, 0.20);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.20, 0.12, 0.04);
    }
    cairo_arc(cr, cx, cy, 5.4, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

// ---- layers ----------------------------------------------------------
enum Layer {
    kLayerBody      = 1 << 0,   // scene, plates, print, footswitch
    kLayerKnobs     = 1 << 1,   // RATE / DEPTH
    kLayerMix       = 1 << 2,
    kLayerSelectors = 1 << 3,   // MODE / STEREO
    kLayerSwitch    = 1 << 4,   // GUITAR / BASS slide switch
    kLayerLed       = 1 << 5,
    kLayerAll       = 0xff
};

inline double norm(const State& s, int p)
{
    for (const Control& c : kControls)
        if (c.param == p)
            return (s.value[p] - c.min) / (c.max - c.min);
    return 0.0;
}

// Tick marks and small position legends around a discrete selector.
inline void selector_marks(cairo_t* cr, double cx, double cy, double r,
                           int n, const char* const* labels)
{
    for (int i = 0; i < n; ++i) {
        const double a = knob_angle(i / double(n - 1));
        set(cr, kInk, 0.55);
        cairo_set_line_width(cr, 0.9);
        cairo_new_path(cr);
        cairo_move_to(cr, cx + (r + 2.0) * cos(a), cy + (r + 2.0) * sin(a));
        cairo_line_to(cr, cx + (r + 4.5) * cos(a), cy + (r + 4.5) * sin(a));
        cairo_stroke(cr);
    }
    for (int i = 0; i < n; ++i) {
        const double a = knob_angle(i / double(n - 1));
        text(cr, labels[i], cx + (r + 8.0) * cos(a),
             cy + (r + 8.0) * sin(a) + 2.2, 5.8, kInk, kCenter, true,
             "DejaVu Sans");
    }
}

inline void draw(cairo_t* cr, const State& s, unsigned layers = kLayerAll)
{
    if (layers & kLayerBody) {
        // the scene is the face: clip it to the enclosure
        cairo_new_path(cr);
        rounded_rect(cr, 0, 0, W, H, 10, 10, 10, 10);
        set(cr, { 0.10, 0.12, 0.13 });
        cairo_fill(cr);
        cairo_save(cr);
        rounded_rect(cr, 1.5, 1.5, W - 3, H - 3, 9, 9, 9, 9);
        cairo_clip(cr);
        scene(cr);
        cairo_restore(cr);
        cairo_new_path(cr);
        rounded_rect(cr, 1.5, 1.5, W - 3, H - 3, 9, 9, 9, 9);
        set(cr, kCream, 0.30);
        cairo_set_line_width(cr, 0.8);
        cairo_stroke(cr);

        // title in the dawn sky
        text_outlined(cr, "Coral Ensemble", W / 2, 62.0, 17.5, kCream,
                      { 0.10, 0.10, 0.10 }, "DejaVu Serif",
                      CAIRO_FONT_SLANT_ITALIC, W - 26);

        // RATE / DEPTH on their sand-dollar plates
        dollar(cr, KX[0], KNOB_Y, PLATE_R);
        dollar(cr, KX[1], KNOB_Y, PLATE_R);
        ticks(cr, KX[0], KNOB_Y, KNOB_R, kSandTick);
        ticks(cr, KX[1], KNOB_Y, KNOB_R, kSandTick);
        text_outlined(cr, "RATE", KX[0], 122.0, 8.0, kCream, { 0.08, 0.20, 0.22 });
        text_outlined(cr, "DEPTH", KX[1], 122.0, 8.0, kCream, { 0.08, 0.20, 0.22 });

        // small row on the sand
        ticks(cr, MIX_X, MIX_Y, MIX_R, kSandTick);
        static const char* const mode_leg[3] = { "S", "C", "V" };
        static const char* const stereo_leg[4] = { "M", "S", "W", "D" };
        selector_marks(cr, MODE_X, SEL_Y, SEL_R, 3, mode_leg);
        selector_marks(cr, STEREO_X, SEL_Y, SEL_R, 4, stereo_leg);
        text(cr, "G", SW_X - 20, SW_Y + 2.5, 6.5, kInkSoft, kRight, false,
             "DejaVu Sans Condensed");
        text(cr, "B", SW_X + 20, SW_Y + 2.5, 6.5, kInkSoft, kLeft, false,
             "DejaVu Sans Condensed");

        text(cr, "MIX", MIX_X, 352.0, 7.0, kInk, kCenter, true,
             "DejaVu Sans Condensed");
        text(cr, "MODE", MODE_X, 352.0, 7.0, kInk, kCenter, true,
             "DejaVu Sans Condensed");
        text(cr, "STEREO", STEREO_X, 352.0, 7.0, kInk, kCenter, true,
             "DejaVu Sans Condensed");
        text(cr, "MODEL", SW_X, 352.0, 7.0, kInk, kCenter, true,
             "DejaVu Sans Condensed");

        // footswitch and the maker line (baked dataforte wordmark)
        footswitch(cr, FOOT_X, FOOT_Y);
        set(cr, kInk, 0.78);
        ce_brand::draw(cr, W / 2, 431.0, 11.5);
    }

    if (layers & kLayerKnobs)
        for (int i = 0; i < 2; ++i)
            boss_knob(cr, KX[i], KNOB_Y, KNOB_R, norm(s, P_RATE + i));

    if (layers & kLayerMix)
        boss_knob(cr, MIX_X, MIX_Y, MIX_R, norm(s, P_MIX));

    if (layers & kLayerSelectors) {
        boss_knob(cr, MODE_X, SEL_Y, SEL_R, norm(s, P_MODE));
        boss_knob(cr, STEREO_X, SEL_Y, SEL_R, norm(s, P_STEREO));
    }

    if (layers & kLayerSwitch)
        slide_switch(cr, SW_X, SW_Y, s.value[P_MODEL] > 0.5f ? 1 : 0);

    if (layers & kLayerLed)
        led(cr, LED_X, LED_Y, s.value[P_BYPASS] < 0.5f);
}

} // namespace ce_art
