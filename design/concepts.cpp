/*
 * Coral Ensemble - faceplate concept studies.
 *
 * Four competing artworks for the chorus, drawn with the same cairo
 * vocabulary the plugin ships with (paths, gradients, no bitmaps) at the
 * pedal's real design size (285 x 440). The control layout is the proposed
 * one: the scene on top, the controls on a themed panel below.
 *
 *   build:  g++ -O2 -std=c++17 -o build/concepts design/concepts.cpp \
 *                $(pkg-config --cflags --libs cairo)
 *   render: build/concepts design/concepts
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "../plugins/CoralEnsemble/BrandPath.hpp"

#include <cairo.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

namespace ce_concept {

constexpr double W = 285.0, H = 440.0, SCENE = 230.0;
constexpr double M_PI_D = 3.14159265358979323846;

struct RGB { double r, g, b; };
inline void set(cairo_t* cr, const RGB& c, double a = 1.0)
{ cairo_set_source_rgba(cr, c.r, c.g, c.b, a); }

// ---- primitives -------------------------------------------------------
inline void rect(cairo_t* cr, double x, double y, double w, double h)
{ cairo_new_path(cr); cairo_rectangle(cr, x, y, w, h); }

inline void rrect(cairo_t* cr, double x, double y, double w, double h, double r)
{
    cairo_new_path(cr);
    cairo_arc(cr, x + w - r, y + r, r, -M_PI_D / 2, 0);
    cairo_arc(cr, x + w - r, y + h - r, r, 0, M_PI_D / 2);
    cairo_arc(cr, x + r, y + h - r, r, M_PI_D / 2, M_PI_D);
    cairo_arc(cr, x + r, y + r, r, M_PI_D, 3 * M_PI_D / 2);
    cairo_close_path(cr);
}

inline void ell(cairo_t* cr, double x, double y, double rx, double ry)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, rx, ry);
    cairo_arc(cr, 0, 0, 1, 0, 2 * M_PI_D);
    cairo_restore(cr);
}

inline void ellipse_fill(cairo_t* cr, double x, double y, double rx, double ry,
                         const RGB& c, double a = 1.0)
{ ell(cr, x, y, rx, ry); set(cr, c, a); cairo_fill(cr); }

enum Align { kLeft, kCenter, kRight };
inline void text(cairo_t* cr, const char* s, double x, double y, double size,
                 const RGB& c, Align al = kCenter, bool bold = true,
                 const char* fam = "DejaVu Sans", bool italic = false,
                 double maxw = 0.0)
{
    cairo_save(cr);
    cairo_select_font_face(cr, fam,
        italic ? CAIRO_FONT_SLANT_ITALIC : CAIRO_FONT_SLANT_NORMAL,
        bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    double sx = 1.0;
    if (maxw > 0.0 && e.x_advance > maxw) sx = maxw / e.x_advance;
    const double w = e.x_advance * sx;
    double x0 = x;
    if (al == kCenter) x0 = x - w / 2;
    else if (al == kRight) x0 = x - w;
    cairo_translate(cr, x0, y);
    cairo_scale(cr, sx, 1.0);
    cairo_move_to(cr, 0, 0);
    set(cr, c);
    cairo_show_text(cr, s);
    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void spaced(cairo_t* cr, const char* s, double x, double y, double size,
                   double tr, const RGB& c, bool bold = true)
{
    cairo_save(cr);
    cairo_select_font_face(cr, "DejaVu Sans", CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    const double total = e.x_advance + tr * (std::strlen(s) - 1);
    double cx = x - total / 2;
    set(cr, c);
    for (const char* p = s; *p; ++p) {
        char b[2] = { *p, 0 };
        cairo_text_extents(cr, b, &e);
        cairo_move_to(cr, cx, y);
        cairo_show_text(cr, b);
        cx += e.x_advance + tr;
    }
    cairo_restore(cr);
    cairo_new_path(cr);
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

inline void radial(cairo_t* cr, double x, double y, double r0, double r1,
                   const RGB& a, double a0, const RGB& b, double a1)
{
    cairo_pattern_t* g = cairo_pattern_create_radial(x, y, r0, x, y, r1);
    cairo_pattern_add_color_stop_rgba(g, 0, a.r, a.g, a.b, a0);
    cairo_pattern_add_color_stop_rgba(g, 1, b.r, b.g, b.b, a1);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

// ---- scene furniture --------------------------------------------------
inline void bubble(cairo_t* cr, double x, double y, double r, double a)
{
    ellipse_fill(cr, x, y, r, r, { 0.85, 0.95, 1.0 }, a * 0.35);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI_D);
    set(cr, { 0.9, 0.98, 1.0 }, a * 0.7);
    cairo_set_line_width(cr, 0.5);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, x - r * 0.35, y - r * 0.35, r * 0.28, 0, 2 * M_PI_D);
    set(cr, { 1, 1, 1 }, a * 0.9);
    cairo_fill(cr);
}

inline void note(cairo_t* cr, double x, double y, double s, int flags,
                 const RGB& c, double a)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_rotate(cr, -0.28);
    ell(cr, 0, 0, s * 0.62, s * 0.42);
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
    ell(cr, 0, 0, s * 1.5, s * 0.85);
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
    radial(cr, bx, by, r * 0.15, r * 1.02, c0, alpha, c1, alpha);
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
    cairo_arc(cr, x, ytop + w / 2, w / 2, M_PI_D, 0);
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

inline void star(cairo_t* cr, double x, double y, double r, const RGB& c, double a)
{
    cairo_new_path(cr);
    for (int i = 0; i < 10; ++i) {
        const double ang = -M_PI_D / 2 + i * M_PI_D / 5;
        const double rr = (i & 1) ? r * 0.42 : r;
        const double px = x + std::cos(ang) * rr, py = y + std::sin(ang) * rr;
        if (i == 0) cairo_move_to(cr, px, py); else cairo_line_to(cr, px, py);
    }
    cairo_close_path(cr);
    set(cr, c, a);
    cairo_fill(cr);
    cairo_new_path(cr);
}

inline void shell(cairo_t* cr, double cx, double cy, double r, double a,
                  const RGB& c0, const RGB& c1)
{
    // scallop: a fan of rounded ribs with a wavy outer edge
    cairo_new_path(cr);
    cairo_move_to(cr, cx, cy);
    const double a0 = -M_PI_D + 0.35, a1 = -0.35;
    for (int i = 0; i <= 40; ++i) {
        const double ang = a0 + (a1 - a0) * i / 40;
        const double rr = r * (1.0 + 0.06 * std::sin(i * 1.2));
        cairo_line_to(cr, cx + std::cos(ang) * rr, cy + std::sin(ang) * rr);
    }
    cairo_close_path(cr);
    radial(cr, cx, cy + r * 0.15, r * 0.1, r * 1.1, c0, a, c1, a);
    for (int i = 0; i < 9; ++i) {
        const double ang = a0 + (a1 - a0) * i / 8;
        cairo_new_path(cr);
        cairo_move_to(cr, cx, cy);
        cairo_line_to(cr, cx + std::cos(ang) * r * 1.02, cy + std::sin(ang) * r * 1.02);
        set(cr, c1, a * 0.5);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);
    }
    cairo_new_path(cr);
}

// ---- controls ---------------------------------------------------------
constexpr double KNOB_Y = 292.0, KNOB_R = 24.0;
constexpr double KX[2] = { 72.0, 213.0 };
constexpr double ROW_Y = 355.0;
constexpr double MIX_X = 57.0, MIX_R = 13.0;
constexpr double MODE_X = 112.0, STEREO_X = 167.0, SEL_R = 12.0;
constexpr double SW_X = 222.0;
constexpr double LED_X = 142.5, LED_Y = 30.0;
constexpr double FOOT_X = 142.5, FOOT_Y = 400.0;
constexpr double TITLE_Y = 248.0;

struct Style {
    RGB label;      // control labels and small text
    RGB panelTop, panelBottom;
    RGB knobTop, knobBottom, pointer;
    RGB footRing, footDome;
    RGB title;
};

inline void knob(cairo_t* cr, double x, double y, double r, double norm,
                 const RGB& pt, bool tick = true)
{
    // shadow
    radial(cr, x + 2, y + 3, r * 0.6, r * 1.35, { 0, 0, 0 }, 0.35, { 0, 0, 0 }, 0.0);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI_D);
    cairo_set_source_rgba(cr, 0.03, 0.03, 0.03, 0.9);
    cairo_fill(cr);
    // knurled skirt
    for (int i = 0; i < 28; ++i) {
        const double a = i * 2 * M_PI_D / 28;
        cairo_new_path(cr);
        cairo_move_to(cr, x + std::cos(a) * r * 0.82, y + std::sin(a) * r * 0.82);
        cairo_line_to(cr, x + std::cos(a) * r * 0.99, y + std::sin(a) * r * 0.99);
        cairo_set_line_width(cr, 0.7);
        cairo_set_source_rgba(cr, 0.32, 0.32, 0.30, 0.55);
        cairo_stroke(cr);
    }
    // face
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r * 0.80, 0, 2 * M_PI_D);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.3, y - r * 0.35,
                                                     r * 0.1, x, y, r * 0.85);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.24, 0.24, 0.22);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.045, 0.045, 0.04);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    // pointer
    const double a = (-150.0 + 300.0 * norm - 90.0) * M_PI_D / 180.0;
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, r * 0.13);
    set(cr, pt);
    cairo_new_path(cr);
    cairo_move_to(cr, x + std::cos(a) * r * 0.20, y + std::sin(a) * r * 0.20);
    cairo_line_to(cr, x + std::cos(a) * r * 0.62, y + std::sin(a) * r * 0.62);
    cairo_stroke(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    if (tick) {
        for (int i = 0; i <= 10; ++i) {
            const double aa = (-150.0 + 30.0 * i - 90.0) * M_PI_D / 180.0;
            cairo_new_path(cr);
            cairo_move_to(cr, x + std::cos(aa) * (r + 4), y + std::sin(aa) * (r + 4));
            cairo_line_to(cr, x + std::cos(aa) * (r + 7), y + std::sin(aa) * (r + 7));
            set(cr, pt, i == 5 ? 0.75 : 0.35);
            cairo_set_line_width(cr, 0.9);
            cairo_stroke(cr);
        }
    }
    cairo_new_path(cr);
}

inline void selector(cairo_t* cr, double x, double y, double r, int n, int sel,
                     const char* const* leg, const RGB& pt)
{
    knob(cr, x, y, r, n > 1 ? sel / double(n - 1) : 0.0, pt, false);
    for (int i = 0; i < n; ++i) {
        const double a = (-150.0 + 300.0 * (n > 1 ? i / double(n - 1) : 0.0) - 90.0)
                         * M_PI_D / 180.0;
        const double lx = x + std::cos(a) * (r + 7.0);
        const double ly = y + std::sin(a) * (r + 7.0) + 1.9;
        text(cr, leg[i], lx, ly, 5.4, i == sel ? pt : RGB{ 0.55, 0.55, 0.52 },
             kCenter, true);
    }
}

inline void slide(cairo_t* cr, double x, double y, int pos, const RGB& body,
                  const RGB& pt)
{
    rrect(cr, x - 17, y - 6, 34, 12, 6);
    cairo_set_source_rgba(cr, 0.03, 0.03, 0.03, 0.85);
    cairo_fill(cr);
    rrect(cr, x + (pos ? 5 : -13), y - 4.5, 11, 9, 3);
    set(cr, body);
    cairo_fill(cr);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_set_line_width(cr, 0.5);
    rrect(cr, x - 17, y - 6, 34, 12, 6);
    cairo_stroke(cr);
    text(cr, "G", x - 22, y + 2.4, 5.6, pt, kRight, true);
    text(cr, "B", x + 22, y + 2.4, 5.6, pt, kLeft, true);
}

inline void footswitch(cairo_t* cr, double x, double y, double r,
                       const RGB& ring, const RGB& dome)
{
    radial(cr, x, y, r * 0.8, r * 1.4, { 0, 0, 0 }, 0.45, { 0, 0, 0 }, 0.0);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI_D);
    set(cr, ring);
    cairo_fill(cr);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r * 0.86, 0, 2 * M_PI_D);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.3, y - r * 0.35,
                                                     r * 0.1, x, y, r * 0.9);
    cairo_pattern_add_color_stop_rgb(g, 0, dome.r * 1.5, dome.g * 1.5, dome.b * 1.5);
    cairo_pattern_add_color_stop_rgb(g, 0.55, dome.r, dome.g, dome.b);
    cairo_pattern_add_color_stop_rgb(g, 1, dome.r * 0.3, dome.g * 0.3, dome.b * 0.3);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    cairo_set_line_width(cr, 0.8);
    cairo_set_source_rgba(cr, 0.12, 0.12, 0.10, 0.5);
    cairo_new_path(cr);
    cairo_move_to(cr, x - r * 0.32, y);
    cairo_line_to(cr, x + r * 0.32, y);
    cairo_move_to(cr, x, y - r * 0.32);
    cairo_line_to(cr, x, y + r * 0.32);
    cairo_stroke(cr);
    cairo_new_path(cr);
}

inline void led(cairo_t* cr, double x, double y, const RGB& glow, bool on)
{
    ell(cr, x, y, 16, 16);
    radial(cr, x, y, 2, 16, glow, on ? 0.45 : 0.06, glow, 0.0);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, 7.2, 0, 2 * M_PI_D);
    cairo_pattern_t* b = cairo_pattern_create_radial(x - 2, y - 2, 0.5, x, y, 7.4);
    cairo_pattern_add_color_stop_rgb(b, 0, 0.85, 0.85, 0.80);
    cairo_pattern_add_color_stop_rgb(b, 1, 0.22, 0.22, 0.20);
    cairo_set_source(cr, b);
    cairo_fill(cr);
    cairo_pattern_destroy(b);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, 5.2, 0, 2 * M_PI_D);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - 1.5, y - 2, 0.5, x, y, 5.4);
    if (on) {
        cairo_pattern_add_color_stop_rgb(g, 0, 1.0, 0.98, 0.90);
        cairo_pattern_add_color_stop_rgb(g, 0.5, glow.r, glow.g, glow.b);
        cairo_pattern_add_color_stop_rgb(g, 1, glow.r * 0.35, glow.g * 0.35, glow.b * 0.35);
    } else {
        cairo_pattern_add_color_stop_rgb(g, 0, 0.18, 0.18, 0.17);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.05, 0.05, 0.05);
    }
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    cairo_new_path(cr);
}

inline void control_panel(cairo_t* cr, const Style& st)
{
    // panel slab
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    vgrad(cr, SCENE, H, { { 0, st.panelTop }, { 1, st.panelBottom } });
    // seam
    cairo_new_path(cr);
    cairo_move_to(cr, 0, SCENE + 0.5);
    cairo_line_to(cr, W, SCENE + 0.5);
    set(cr, st.label, 0.35);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);

    // title
    if (st.title.r >= 0) {
        text(cr, "Coral Ensemble", W / 2 + 1.2, TITLE_Y + 1.4, 17.5,
             { 0.02, 0.02, 0.03 }, kCenter, true, "DejaVu Serif", true, W - 30);
        text(cr, "Coral Ensemble", W / 2, TITLE_Y, 17.5, st.title, kCenter, true,
             "DejaVu Serif", true, W - 30);
    }

    // labels
    text(cr, "RATE",  KX[0], KNOB_Y - KNOB_R - 9, 7.5, st.label, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "DEPTH", KX[1], KNOB_Y - KNOB_R - 9, 7.5, st.label, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "MIX",    MIX_X, ROW_Y - MIX_R - 13, 6.2, st.label, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "MODE",   MODE_X, ROW_Y - SEL_R - 13, 6.2, st.label, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "STEREO", STEREO_X, ROW_Y - SEL_R - 13, 6.2, st.label, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "MODEL",  SW_X, ROW_Y - SEL_R - 13, 6.2, st.label, kCenter, true,
         "DejaVu Sans Condensed");

    knob(cr, KX[0], KNOB_Y, KNOB_R, 0.5, st.pointer);
    knob(cr, KX[1], KNOB_Y, KNOB_R, 0.35, st.pointer);
    knob(cr, MIX_X, ROW_Y, MIX_R, 0.8, st.pointer);
    static const char* mode_leg[3] = { "S", "C", "V" };
    static const char* stereo_leg[4] = { "M", "S", "W", "D" };
    selector(cr, MODE_X, ROW_Y, SEL_R, 3, 0, mode_leg, st.pointer);
    selector(cr, STEREO_X, ROW_Y, SEL_R, 4, 0, stereo_leg, st.pointer);
    slide(cr, SW_X, ROW_Y, 0, st.pointer, st.label);

    footswitch(cr, FOOT_X, FOOT_Y, 24.0, st.footRing, st.footDome);

    // maker line (the real baked dataforte wordmark)
    set(cr, st.label, 0.55);
    ce_brand::draw(cr, W / 2, 432.0, 9.0);
}

// ======================================================================
//  1. DAWN CHORUS - the reef choir
// ======================================================================
inline void dawn_scene(cairo_t* cr)
{
    cairo_save(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    cairo_clip(cr);

    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    vgrad(cr, 0, SCENE, {
        { 0.00, { 0.035, 0.145, 0.205 } },
        { 0.35, { 0.075, 0.320, 0.380 } },
        { 0.62, { 0.170, 0.520, 0.510 } },
        { 0.85, { 0.420, 0.720, 0.640 } },
        { 1.00, { 0.640, 0.790, 0.640 } },
    });

    // dawn glow behind the water
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    radial(cr, W / 2, 10, 8, 190, { 1.0, 0.82, 0.52 }, 0.38,
           { 1.0, 0.82, 0.52 }, 0.0);

    // god rays
    for (int i = 0; i < 7; ++i) {
        const double x = 20 + i * 42;
        cairo_new_path(cr);
        cairo_move_to(cr, W / 2, -6);
        cairo_line_to(cr, x - 12, SCENE);
        cairo_line_to(cr, x + 16, SCENE);
        cairo_close_path(cr);
        set(cr, { 1.0, 0.93, 0.72 }, 0.05 + 0.02 * (i % 3));
        cairo_fill(cr);
    }

    // distant reef line
    cairo_new_path(cr);
    cairo_move_to(cr, 0, 178);
    for (int i = 1; i <= 24; ++i) {
        const double x = W * i / 24;
        cairo_line_to(cr, x, 172 + 6 * std::sin(i * 0.9) + 3 * std::sin(i * 2.3));
    }
    cairo_line_to(cr, W, SCENE);
    cairo_line_to(cr, 0, SCENE);
    cairo_close_path(cr);
    set(cr, { 0.045, 0.190, 0.220 }, 0.85);
    cairo_fill(cr);

    // music staff across the water
    for (int s = 0; s < 5; ++s) {
        cairo_new_path(cr);
        for (int i = 0; i <= 40; ++i) {
            const double x = W * i / 40;
            const double y = 66 + s * 7 + 2.2 * std::sin(i * 0.55 + s * 0.4);
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.95, 0.98, 0.92 }, 0.16);
        cairo_set_line_width(cr, 0.7);
        cairo_stroke(cr);
    }
    note(cr, 42, 84, 4.2, 1, { 1.0, 0.95, 0.80 }, 0.55);
    note(cr, 96, 72, 4.6, 1, { 1.0, 0.95, 0.80 }, 0.55);
    note(cr, 196, 78, 4.2, 1, { 1.0, 0.95, 0.80 }, 0.55);
    note(cr, 244, 90, 4.6, 1, { 1.0, 0.95, 0.80 }, 0.55);
    note(cr, 126, 96, 3.6, 0, { 1.0, 0.95, 0.80 }, 0.45);
    note(cr, 166, 100, 3.6, 0, { 1.0, 0.95, 0.80 }, 0.45);

    // organ-pipe coral clusters
    const RGB pc { 0.88, 0.44, 0.34 }, pcd { 0.52, 0.16, 0.14 };
    const RGB pc2 { 0.72, 0.38, 0.44 }, pcd2 { 0.42, 0.16, 0.22 };
    struct T { double x, w, h; int back; };
    const T left[] = { { 18, 7, 74, 1 }, { 27, 8, 92, 0 }, { 37, 7, 70, 0 },
                       { 46, 9, 100, 0 }, { 57, 7, 78, 0 }, { 66, 8, 90, 0 },
                       { 76, 6, 64, 1 } };
    for (const T& t : left)
        tube_coral(cr, t.x, SCENE - 8 - t.h, t.w, t.h + 12,
                   t.back ? pc2 : pc, t.back ? pcd2 : pcd, t.back ? 0.75 : 1.0);
    for (const T& t : left)
        tube_coral(cr, W - t.x, SCENE - 8 - t.h, t.w, t.h + 12,
                   t.back ? pc2 : pc, t.back ? pcd2 : pcd, t.back ? 0.75 : 1.0);

    // fan corals as music stands
    fan_coral(cr, 64, 208, 46, -2.35, -0.85, 9, { 0.80, 0.42, 0.52 },
              { 0.98, 0.66, 0.66 }, 0.92);
    fan_coral(cr, 222, 208, 46, -2.30, -0.80, 9, { 0.72, 0.40, 0.56 },
              { 0.92, 0.66, 0.78 }, 0.92);
    fan_coral(cr, 142.5, 166, 40, -2.55, -0.60, 11, { 0.84, 0.46, 0.40 },
              { 1.0, 0.72, 0.56 }, 0.95);

    // conductor podium
    cairo_new_path(cr);
    cairo_move_to(cr, 106, 226);
    cairo_curve_to(cr, 110, 212, 122, 205, 142.5, 204);
    cairo_curve_to(cr, 163, 205, 175, 212, 179, 226);
    cairo_close_path(cr);
    set(cr, { 0.115, 0.255, 0.255 });
    cairo_fill(cr);
    cairo_new_path(cr);
    cairo_move_to(cr, 110, 214);
    cairo_curve_to(cr, 122, 208, 163, 208, 175, 214);
    cairo_set_line_width(cr, 1.0);
    set(cr, { 0.45, 0.72, 0.62 }, 0.55);
    cairo_stroke(cr);

    // conductor fish with baton
    fish(cr, 142.5, 195, 10.0, 1, { 1.0, 0.84, 0.48 }, { 0.92, 0.58, 0.26 }, 0.9);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_new_path(cr);
    cairo_move_to(cr, 149, 194);
    cairo_line_to(cr, 166, 176);
    set(cr, { 1.0, 0.95, 0.82 }, 0.95);
    cairo_set_line_width(cr, 1.4);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, 166, 176, 2.2, 0, 2 * M_PI_D);
    set(cr, { 1.0, 0.95, 0.82 }, 0.95);
    cairo_fill(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);

    // choir rows, facing the conductor
    struct C { double x, y, s; int dir; RGB b, f; };
    const C choir[] = {
        { 112, 205, 5.0,  1, { 0.98, 0.62, 0.50 }, { 0.88, 0.42, 0.34 } },
        {  96, 214, 4.4,  1, { 0.96, 0.78, 0.46 }, { 0.90, 0.58, 0.26 } },
        { 112, 221, 4.2,  1, { 0.62, 0.86, 0.80 }, { 0.36, 0.66, 0.64 } },
        { 173, 205, 5.0, -1, { 0.98, 0.62, 0.50 }, { 0.88, 0.42, 0.34 } },
        { 189, 214, 4.4, -1, { 0.96, 0.78, 0.46 }, { 0.90, 0.58, 0.26 } },
        { 173, 221, 4.2, -1, { 0.62, 0.86, 0.80 }, { 0.36, 0.66, 0.64 } },
    };
    for (const C& c : choir) {
        fish(cr, c.x, c.y, c.s, c.dir, c.b, c.f, 0.8);
        bubble(cr, c.x + (c.dir > 0 ? 6 : -6), c.y - 9, 1.6, 0.7);
        bubble(cr, c.x + (c.dir > 0 ? 9 : -9), c.y - 15, 1.1, 0.55);
    }

    // rising bubbles
    for (int i = 0; i < 14; ++i) {
        const double x = 12 + (i * 73) % 262;
        const double y = 30 + (i * 47) % 180;
        bubble(cr, x, y, 1.1 + (i % 3) * 0.7, 0.35 + 0.1 * (i % 3));
    }

    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void dawn(cairo_t* cr)
{
    dawn_scene(cr);
    Style st;
    st.label      = { 0.145, 0.130, 0.100 };
    st.panelTop   = { 0.840, 0.740, 0.590 };
    st.panelBottom= { 0.620, 0.500, 0.360 };
    st.knobTop    = { 0.20, 0.20, 0.18 };
    st.knobBottom = { 0.05, 0.05, 0.04 };
    st.pointer    = { 1.0, 0.90, 0.72 };
    st.footRing   = { 0.72, 0.64, 0.50 };
    st.footDome   = { 0.60, 0.61, 0.58 };
    st.title      = { 0.44, 0.13, 0.10 };
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    vgrad(cr, SCENE, H, { { 0, st.panelTop }, { 1, st.panelBottom } });
    // fossil imprints
    cairo_save(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    cairo_clip(cr);
    cairo_set_line_width(cr, 1.1);
    for (int i = 0; i < 3; ++i) {
        const double cx = 40 + i * 100, cy = 275 + (i % 2) * 120;
        cairo_new_path(cr);
        for (int k = 0; k < 36; ++k) {
            const double a = k * 0.32, rr = 2 + a * 1.5;
            const double x = cx + std::cos(a) * rr, y = cy + std::sin(a) * rr;
            if (k == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.40, 0.30, 0.18 }, 0.42);
        cairo_stroke(cr);
    }
    for (int i = 0; i < 2; ++i) {
        const double cx = 210 - i * 190, cy = 330 + i * 80;
        for (int k = 0; k < 7; ++k) {
            cairo_new_path(cr);
            cairo_move_to(cr, cx, cy + 8);
            cairo_line_to(cr, cx + std::cos(-2.6 + k * 0.32) * 16,
                          cy + 8 + std::sin(-2.6 + k * 0.32) * 16);
            set(cr, { 0.40, 0.30, 0.18 }, 0.36);
            cairo_stroke(cr);
        }
    }
    cairo_restore(cr);
    cairo_new_path(cr);

    control_panel(cr, st);
    led(cr, LED_X, LED_Y, { 1.0, 0.72, 0.36 }, true);
    cairo_new_path(cr);
}

// ======================================================================
//  2. HALLELUJAH REEF - the stained-glass window
// ======================================================================
inline void glass_petal(cairo_t* cr, double cx, double cy, double r0, double r1,
                        double a, double half, const RGB& c, double alpha)
{
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r0, a - half, a + half);
    cairo_arc_negative(cr, cx, cy, r1, a + half, a - half);
    cairo_close_path(cr);
    set(cr, c, alpha);
    cairo_fill(cr);
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r0, a - half, a + half);
    cairo_arc_negative(cr, cx, cy, r1, a + half, a - half);
    cairo_close_path(cr);
    set(cr, { 0.10, 0.09, 0.11 }, 0.95);
    cairo_set_line_width(cr, 1.4);
    cairo_stroke(cr);
    cairo_new_path(cr);
}

inline void glass_scene(cairo_t* cr)
{
    cairo_save(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    cairo_clip(cr);

    // stone wall
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    vgrad(cr, 0, SCENE, { { 0, { 0.115, 0.105, 0.125 } },
                          { 1, { 0.055, 0.050, 0.065 } } });
    // masonry joints
    cairo_set_line_width(cr, 0.8);
    for (int row = 0; row < 7; ++row) {
        const double y = 8 + row * 33;
        cairo_new_path(cr);
        cairo_move_to(cr, 0, y);
        cairo_line_to(cr, W, y);
        set(cr, { 0.30, 0.28, 0.33 }, 0.25);
        cairo_stroke(cr);
        for (int col = 0; col < 4; ++col) {
            const double x = 20 + col * 82 + (row % 2) * 40;
            cairo_new_path(cr);
            cairo_move_to(cr, x, y);
            cairo_line_to(cr, x, y + 33);
            cairo_stroke(cr);
        }
    }

    // gothic arch window with a deep reveal
    auto arch = [&](double inset) {
        cairo_new_path(cr);
        cairo_move_to(cr, 12 + inset, SCENE);
        cairo_line_to(cr, 12 + inset, 92);
        cairo_curve_to(cr, 12 + inset, 30, 60, 4 + inset, 142.5, 4 + inset);
        cairo_curve_to(cr, 225, 4 + inset, 273 - inset, 30, 273 - inset, 92);
        cairo_line_to(cr, 273 - inset, SCENE);
        cairo_close_path(cr);
    };
    arch(0);
    set(cr, { 0.24, 0.22, 0.26 });
    cairo_fill(cr);
    arch(5);
    set(cr, { 0.055, 0.050, 0.060 });
    cairo_fill(cr);

    // glass area
    cairo_save(cr);
    arch(9);
    cairo_clip(cr);
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    vgrad(cr, 0, SCENE, { { 0, { 0.10, 0.16, 0.30 } },
                          { 0.55, { 0.22, 0.14, 0.30 } },
                          { 1, { 0.30, 0.12, 0.18 } } });
    // glow behind the rose
    radial(cr, 142.5, 90, 10, 120, { 1.0, 0.85, 0.45 }, 0.30, { 1.0, 0.85, 0.45 }, 0.0);

    // rose window
    cairo_new_path(cr);
    cairo_arc(cr, 142.5, 90, 66, 0, 2 * M_PI_D);
    set(cr, { 0.07, 0.06, 0.08 });
    cairo_fill(cr);
    const RGB glass[] = {
        { 0.86, 0.30, 0.22 }, { 0.12, 0.45, 0.46 }, { 0.90, 0.66, 0.24 },
        { 0.42, 0.22, 0.50 }, { 0.16, 0.30, 0.56 }, { 0.74, 0.24, 0.38 },
    };
    for (int i = 0; i < 10; ++i) {
        const double a = -M_PI_D / 2 + i * 2 * M_PI_D / 10;
        glass_petal(cr, 142.5, 90, 16, 62, a, M_PI_D / 10 - 0.02,
                    glass[i % 6], 0.92);
        // inner small pane
        glass_petal(cr, 142.5, 90, 36, 58, a, M_PI_D / 10 - 0.10,
                    glass[(i + 2) % 6], 0.85);
        // fish or note in each petal
        const double rr = 47;
        const double x = 142.5 + std::cos(a) * rr, y = 90 + std::sin(a) * rr;
        if (i % 2 == 0)
            fish(cr, x, y, 4.4, (x < 142.5) ? 1 : -1, { 0.10, 0.09, 0.10 },
                 { 0.10, 0.09, 0.10 }, 0.7, 0.85);
        else
            note(cr, x, y + 4, 1.9, 1, { 0.10, 0.09, 0.10 }, 0.85);
    }
    // centre medallion: the crab conductor
    cairo_new_path(cr);
    cairo_arc(cr, 142.5, 90, 17, 0, 2 * M_PI_D);
    set(cr, { 0.95, 0.74, 0.32 }, 0.94);
    cairo_fill(cr);
    cairo_new_path(cr);
    cairo_arc(cr, 142.5, 90, 17, 0, 2 * M_PI_D);
    set(cr, { 0.10, 0.09, 0.11 });
    cairo_set_line_width(cr, 2.0);
    cairo_stroke(cr);
    {
        const RGB ink { 0.14, 0.09, 0.08 };
        // eye stalks
        cairo_set_line_width(cr, 1.2);
        set(cr, ink);
        for (int d = -1; d <= 1; d += 2) {
            cairo_new_path(cr);
            cairo_move_to(cr, 142.5 + d * 3.0, 87);
            cairo_line_to(cr, 142.5 + d * 4.2, 83.4);
            cairo_stroke(cr);
            ellipse_fill(cr, 142.5 + d * 4.4, 82.6, 1.4, 1.4, { 0.98, 0.96, 0.88 });
        }
        // shell body
        ell(cr, 142.5, 92, 8.4, 5.6);
        set(cr, ink);
        cairo_fill(cr);
        // claws (pincers)
        for (int d = -1; d <= 1; d += 2) {
            cairo_set_line_width(cr, 1.7);
            cairo_new_path(cr);
            cairo_move_to(cr, 142.5 + d * 6.4, 89.5);
            cairo_line_to(cr, 142.5 + d * 11.8, 84.6);
            cairo_stroke(cr);
            cairo_new_path(cr);
            cairo_move_to(cr, 142.5 + d * 11.8, 84.6);
            cairo_curve_to(cr, 142.5 + d * 15.4, 82.2, 142.5 + d * 15.8, 87.6,
                           142.5 + d * 12.4, 87.4);
            cairo_close_path(cr);
            set(cr, ink);
            cairo_fill(cr);
        }
        // six legs
        for (int d = -1; d <= 1; d += 2)
            for (int k = 0; k < 3; ++k) {
                cairo_new_path(cr);
                cairo_move_to(cr, 142.5 + d * 6.0, 92.5 + k * 1.8);
                cairo_line_to(cr, 142.5 + d * 13.4, 96.5 + k * 2.6);
                set(cr, ink);
                cairo_set_line_width(cr, 1.1);
                cairo_stroke(cr);
            }
    }

    // three lancets below the rose
    for (int i = 0; i < 3; ++i) {
        const double x = 58 + i * 58;
        cairo_new_path(cr);
        cairo_move_to(cr, x, SCENE);
        cairo_line_to(cr, x, 178);
        cairo_curve_to(cr, x, 167, x + 8, 157, x + 21, 151);
        cairo_curve_to(cr, x + 34, 157, x + 42, 167, x + 42, 178);
        cairo_line_to(cr, x + 42, SCENE);
        cairo_close_path(cr);
        set(cr, glass[(i + 1) % 6], 0.9);
        cairo_fill_preserve(cr);
        set(cr, { 0.10, 0.09, 0.11 });
        cairo_set_line_width(cr, 2.0);
        cairo_stroke(cr);
        // inner lead border
        cairo_new_path(cr);
        cairo_move_to(cr, x + 4, 226);
        cairo_line_to(cr, x + 4, 180);
        cairo_curve_to(cr, x + 4, 172, x + 10, 163, x + 21, 157);
        cairo_curve_to(cr, x + 32, 163, x + 38, 172, x + 38, 180);
        cairo_line_to(cr, x + 38, 226);
        set(cr, { 0.10, 0.09, 0.11 }, 0.8);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);
        fish(cr, x + 21, 196, 5.0, (i == 1) ? -1 : 1, { 0.12, 0.10, 0.10 },
             { 0.12, 0.10, 0.10 }, 0.8, 0.85);
        note(cr, x + 12, 214, 2.0, 1, { 0.12, 0.10, 0.10 }, 0.85);
        note(cr, x + 30, 210, 1.8, 1, { 0.12, 0.10, 0.10 }, 0.7);
    }
    cairo_restore(cr);

    // stone tracery highlights
    arch(5);
    set(cr, { 0.55, 0.52, 0.56 }, 0.7);
    cairo_set_line_width(cr, 1.2);
    cairo_stroke(cr);
    arch(0);
    set(cr, { 0.38, 0.36, 0.40 }, 0.9);
    cairo_set_line_width(cr, 1.6);
    cairo_stroke(cr);

    // the sanctuary lamp hangs from the arch
    cairo_set_line_width(cr, 0.9);
    set(cr, { 0.72, 0.64, 0.42 }, 0.8);
    cairo_new_path(cr);
    cairo_move_to(cr, 142.5, 6);
    cairo_line_to(cr, 142.5, 21);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, 142.5, LED_Y, 10.5, 0, 2 * M_PI_D);
    set(cr, { 0.42, 0.36, 0.24 });
    cairo_set_line_width(cr, 2.2);
    cairo_stroke(cr);
    cairo_new_path(cr);

    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void glass(cairo_t* cr)
{
    glass_scene(cr);
    Style st;
    st.label      = { 0.82, 0.79, 0.70 };
    st.panelTop   = { 0.185, 0.175, 0.205 };
    st.panelBottom= { 0.075, 0.072, 0.090 };
    st.pointer    = { 0.95, 0.76, 0.36 };
    st.footRing   = { 0.48, 0.46, 0.44 };
    st.footDome   = { 0.55, 0.55, 0.52 };
    st.title      = { 0.90, 0.82, 0.62 };
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    vgrad(cr, SCENE, H, { { 0, st.panelTop }, { 1, st.panelBottom } });
    // carved stone mouldings
    cairo_save(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    cairo_clip(cr);
    for (int i = 0; i < 2; ++i) {
        cairo_new_path(cr);
        cairo_rectangle(cr, 8 + i * 4, SCENE + 8 + i * 4, W - 16 - i * 8,
                        H - SCENE - 16 - i * 8);
        set(cr, { 0.62, 0.58, 0.62 }, i ? 0.30 : 0.55);
        cairo_set_line_width(cr, i ? 0.7 : 1.3);
        cairo_stroke(cr);
    }
    // gold inlay line under the title
    cairo_new_path(cr);
    cairo_move_to(cr, 26, 262);
    cairo_line_to(cr, W - 26, 262);
    set(cr, { 0.90, 0.72, 0.36 }, 0.5);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    for (int i = 0; i < 2; ++i) {
        cairo_new_path(cr);
        cairo_arc(cr, KX[i], KNOB_Y, KNOB_R + 9, 0, 2 * M_PI_D);
        set(cr, { 0.245, 0.230, 0.270 }, 1.0);
        cairo_fill(cr);
        cairo_new_path(cr);
        cairo_arc(cr, KX[i], KNOB_Y, KNOB_R + 9, 0, 2 * M_PI_D);
        set(cr, { 0.72, 0.66, 0.58 }, 0.35);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);
    }
    cairo_restore(cr);
    cairo_new_path(cr);
    control_panel(cr, st);
    led(cr, LED_X, LED_Y, { 1.0, 0.78, 0.40 }, true);
    cairo_new_path(cr);
}

// ======================================================================
//  3. THE CHORUS LINE - deco underwater revue
// ======================================================================
inline void showgirl(cairo_t* cr, double x, double base, double s, int kick,
                     const RGB& body, const RGB& shade, const RGB& coral)
{
    // body
    cairo_new_path(cr);
    cairo_move_to(cr, x - s * 0.26, base);
    cairo_curve_to(cr, x - s * 0.55, base - s * 1.1, x - s * 0.42, base - s * 2.1,
                   x - s * 0.18, base - s * 2.5);
    cairo_line_to(cr, x + s * 0.18, base - s * 2.5);
    cairo_curve_to(cr, x + s * 0.42, base - s * 2.1, x + s * 0.55, base - s * 1.1,
                   x + s * 0.26, base);
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(x - s * 0.5, 0, x + s * 0.5, 0);
    cairo_pattern_add_color_stop_rgb(g, 0, body.r, body.g, body.b);
    cairo_pattern_add_color_stop_rgb(g, 1, shade.r, shade.g, shade.b);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    // linked arms
    cairo_set_line_width(cr, s * 0.13);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    set(cr, body);
    cairo_new_path(cr);
    cairo_move_to(cr, x - s * 0.34, base - s * 2.0);
    cairo_curve_to(cr, x - s * 1.1, base - s * 2.35, x + s * 1.1, base - s * 2.35,
                   x + s * 0.34, base - s * 2.0);
    cairo_stroke(cr);
    // legs: one planted, one kicked
    cairo_new_path(cr);
    cairo_move_to(cr, x - s * 0.10, base);
    cairo_line_to(cr, x - s * 0.14, base + s * 0.65);
    cairo_stroke(cr);
    if (kick) {
        cairo_new_path(cr);
        cairo_move_to(cr, x + s * 0.10, base);
        cairo_curve_to(cr, x + s * 0.6, base + s * 0.1, x + s * 0.95, base - s * 0.7,
                       x + s * 1.05, base - s * 1.15);
        cairo_stroke(cr);
        // shoe
        ellipse_fill(cr, x + s * 1.08, base - s * 1.18, s * 0.16, s * 0.09, coral);
    } else {
        cairo_new_path(cr);
        cairo_move_to(cr, x + s * 0.10, base);
        cairo_line_to(cr, x + s * 0.14, base + s * 0.65);
        cairo_stroke(cr);
    }
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    // head
    ellipse_fill(cr, x, base - s * 2.72, s * 0.24, s * 0.27, { 0.98, 0.86, 0.70 });
    // coral headdress
    for (int i = -2; i <= 2; ++i) {
        const double a = -M_PI_D / 2 + i * 0.32;
        cairo_new_path(cr);
        cairo_move_to(cr, x, base - s * 2.92);
        cairo_line_to(cr, x + std::cos(a) * s * 0.62, base - s * 2.92 + std::sin(a) * s * 0.62);
        set(cr, coral, 0.95);
        cairo_set_line_width(cr, s * 0.10);
        cairo_stroke(cr);
        ellipse_fill(cr, x + std::cos(a) * s * 0.66, base - s * 2.92 + std::sin(a) * s * 0.66,
                     s * 0.06, s * 0.06, coral);
    }
    // eyes and a singing mouth
    ellipse_fill(cr, x - s * 0.08, base - s * 2.75, s * 0.03, s * 0.04, { 0.12, 0.10, 0.10 });
    ellipse_fill(cr, x + s * 0.08, base - s * 2.75, s * 0.03, s * 0.04, { 0.12, 0.10, 0.10 });
    ellipse_fill(cr, x, base - s * 2.62, s * 0.045, s * 0.065, { 0.30, 0.10, 0.10 });
    cairo_new_path(cr);
}

inline void deco_scene(cairo_t* cr)
{
    cairo_save(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    cairo_clip(cr);

    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    vgrad(cr, 0, SCENE, { { 0, { 0.045, 0.075, 0.155 } },
                          { 0.65, { 0.030, 0.105, 0.190 } },
                          { 1, { 0.020, 0.060, 0.120 } } });

    // gold sunburst
    for (int i = 0; i < 28; ++i) {
        const double a0 = -M_PI_D / 2 + (i - 0.5) * 2 * M_PI_D / 28;
        const double a1 = -M_PI_D / 2 + (i + 0.5) * 2 * M_PI_D / 28;
        cairo_new_path(cr);
        cairo_move_to(cr, 142.5, 34);
        cairo_line_to(cr, 142.5 + std::cos(a0) * 330, 34 + std::sin(a0) * 330);
        cairo_line_to(cr, 142.5 + std::cos(a1) * 330, 34 + std::sin(a1) * 330);
        cairo_close_path(cr);
        set(cr, { 0.95, 0.74, 0.34 }, 0.055 + 0.02 * (i % 3));
        cairo_fill(cr);
    }

    // deco border
    cairo_new_path(cr);
    cairo_rectangle(cr, 7, 7, W - 14, SCENE - 10);
    set(cr, { 0.93, 0.72, 0.33 }, 0.55);
    cairo_set_line_width(cr, 1.1);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_rectangle(cr, 11, 11, W - 22, SCENE - 18);
    set(cr, { 0.93, 0.72, 0.33 }, 0.30);
    cairo_set_line_width(cr, 0.6);
    cairo_stroke(cr);

    // stylised waves
    for (int k = 0; k < 3; ++k) {
        cairo_new_path(cr);
        cairo_move_to(cr, 0, 150 + k * 18);
        for (int i = 0; i <= 12; ++i) {
            const double x = W * i / 12;
            const double y = 150 + k * 18 - 5 * std::sin(i * 1.05 + k);
            cairo_line_to(cr, x, y);
        }
        set(cr, { 0.30, 0.62, 0.68 }, 0.22);
        cairo_set_line_width(cr, 1.2);
        cairo_stroke(cr);
    }

    // scallop stage
    shell(cr, 142.5, 240, 88, 1.0, { 0.98, 0.86, 0.72 }, { 0.86, 0.58, 0.48 });

    // the kick line
    const double base = 200;
    const double xs[5] = { 66, 104, 142, 180, 218 };
    for (int i = 0; i < 5; ++i) {
        const RGB body { 0.30, 0.78, 0.72 }, shade { 0.12, 0.42, 0.44 };
        showgirl(cr, xs[i], base, 17.0, i % 2, body, shade, { 0.95, 0.45, 0.38 });
    }

    // bubbles and stars
    for (int i = 0; i < 10; ++i) {
        const double x = 18 + (i * 67) % 250;
        const double y = 26 + (i * 41) % 90;
        star(cr, x, y, 2.6 + (i % 3), { 1.0, 0.85, 0.45 }, 0.7);
    }
    for (int i = 0; i < 9; ++i) {
        const double x = 20 + (i * 59) % 250;
        const double y = 40 + (i * 37) % 130;
        bubble(cr, x, y, 1.2 + (i % 3) * 0.6, 0.4);
    }

    // spotlight at the top centre (the LED lives here)
    radial(cr, 142.5, 30, 2, 46, { 1.0, 0.86, 0.48 }, 0.35, { 1.0, 0.86, 0.48 }, 0.0);

    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void deco(cairo_t* cr)
{
    deco_scene(cr);
    Style st;
    st.label      = { 0.98, 0.83, 0.48 };
    st.panelTop   = { 0.045, 0.075, 0.150 };
    st.panelBottom= { 0.018, 0.035, 0.080 };
    st.pointer    = { 1.0, 0.84, 0.42 };
    st.footRing   = { 0.90, 0.72, 0.36 };
    st.footDome   = { 0.66, 0.62, 0.50 };
    st.title      = { 0.98, 0.83, 0.48 };
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    vgrad(cr, SCENE, H, { { 0, st.panelTop }, { 1, st.panelBottom } });
    // marquee border + bulbs
    cairo_save(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    cairo_clip(cr);
    for (int i = 0; i < 2; ++i) {
        cairo_new_path(cr);
        cairo_rectangle(cr, 7 + i * 3, SCENE + 7 + i * 3, W - 14 - i * 6,
                        H - SCENE - 14 - i * 6);
        set(cr, { 0.93, 0.74, 0.34 }, i ? 0.30 : 0.60);
        cairo_set_line_width(cr, i ? 0.6 : 1.0);
        cairo_stroke(cr);
    }
    for (int i = 0; i < 13; ++i) {
        const double x = 18 + i * 20.7;
        cairo_new_path(cr);
        cairo_arc(cr, x, SCENE + 13, 1.8, 0, 2 * M_PI_D);
        radial(cr, x, SCENE + 13, 0.2, 4.0, { 1.0, 0.90, 0.60 }, 0.55,
               { 1.0, 0.90, 0.60 }, 0.0);
        set(cr, { 1.0, 0.90, 0.62 }, 0.95);
        cairo_fill(cr);
    }
    // title in deco caps
    spaced(cr, "CORAL ENSEMBLE", W / 2, TITLE_Y, 13.0, 2.4, st.title);
    cairo_restore(cr);
    cairo_new_path(cr);

    control_panel(cr, st);
    led(cr, LED_X, LED_Y, { 1.0, 0.86, 0.48 }, true);
    cairo_new_path(cr);
}

// ======================================================================
//  4. TWO VOICES - the moonlit duet
// ======================================================================
inline void duet_scene(cairo_t* cr)
{
    cairo_save(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    cairo_clip(cr);

    cairo_new_path(cr);
    cairo_rectangle(cr, 0, 0, W, SCENE);
    vgrad(cr, 0, SCENE, { { 0, { 0.030, 0.055, 0.125 } },
                          { 0.55, { 0.065, 0.145, 0.255 } },
                          { 0.72, { 0.105, 0.245, 0.300 } },
                          { 1, { 0.030, 0.085, 0.125 } } });

    // stars
    for (int i = 0; i < 26; ++i) {
        const double x = 8 + (i * 61) % 270;
        const double y = 8 + (i * 29) % 130;
        cairo_new_path(cr);
        cairo_arc(cr, x, y, 0.6 + (i % 3) * 0.35, 0, 2 * M_PI_D);
        set(cr, { 0.95, 0.95, 0.90 }, 0.35 + 0.15 * (i % 3));
        cairo_fill(cr);
    }

    // moon
    radial(cr, 142.5, 74, 20, 78, { 1.0, 0.95, 0.78 }, 0.26, { 1.0, 0.95, 0.78 }, 0.0);
    cairo_new_path(cr);
    cairo_arc(cr, 142.5, 74, 24, 0, 2 * M_PI_D);
    set(cr, { 0.97, 0.92, 0.76 });
    cairo_fill(cr);
    for (int i = 0; i < 7; ++i) {
        const double a = i * 1.7, rr = 4 + i * 2.6;
        cairo_new_path(cr);
        cairo_arc(cr, 142.5 + std::cos(a) * rr, 74 + std::sin(a) * rr,
                  1.8 + (i % 3) * 1.2, 0, 2 * M_PI_D);
        set(cr, { 0.85, 0.79, 0.63 }, 0.55);
        cairo_fill(cr);
    }

    // horizon and glitter path
    cairo_new_path(cr);
    cairo_move_to(cr, 0, 172);
    cairo_line_to(cr, W, 172);
    set(cr, { 0.60, 0.80, 0.82 }, 0.18);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    for (int i = 0; i < 16; ++i) {
        const double x = 142.5 + (i - 8) * 9;
        const double y = 178 + (i % 4) * 9 + (i / 4) * 6;
        cairo_new_path(cr);
        cairo_move_to(cr, x - 4 + (i % 3), y);
        cairo_line_to(cr, x + 4 - (i % 3), y);
        set(cr, { 0.98, 0.92, 0.72 }, 0.30);
        cairo_set_line_width(cr, 1.2);
        cairo_stroke(cr);
    }

    // the two voices: fan corals facing each other
    fan_coral(cr, 52, 228, 74, -2.55, -0.45, 12, { 0.64, 0.24, 0.36 },
              { 0.98, 0.55, 0.52 }, 0.97);
    fan_coral(cr, 233, 228, 74, -2.70, -0.60, 12, { 0.55, 0.44, 0.22 },
              { 0.98, 0.82, 0.48 }, 0.97);
    // a second, smaller pair behind
    fan_coral(cr, 74, 228, 54, -2.30, -0.60, 9, { 0.42, 0.20, 0.34 },
              { 0.78, 0.44, 0.56 }, 0.75);
    fan_coral(cr, 211, 228, 54, -2.55, -0.85, 9, { 0.40, 0.34, 0.22 },
              { 0.80, 0.68, 0.42 }, 0.75);

    // the two shoals, a yin-yang between the singers
    for (int i = 0; i < 11; ++i) {
        const double t = i / 10.0;
        const double x = 96 + t * 52;
        const double y = 214 - std::sin(t * M_PI) * 26;
        fish(cr, x, y, 3.0, 1, { 0.98, 0.90, 0.70 }, { 0.92, 0.74, 0.46 }, 0);
    }
    for (int i = 0; i < 7; ++i) {
        const double t = i / 6.0;
        const double x = 188 - t * 44;
        const double y = 196 + std::sin(t * M_PI) * 18;
        fish(cr, x, y, 2.8, -1, { 0.72, 0.88, 0.88 }, { 0.46, 0.70, 0.74 }, 0);
    }

    // a curling ribbon of music between them
    for (int s = 0; s < 3; ++s) {
        cairo_new_path(cr);
        for (int i = 0; i <= 40; ++i) {
            const double t = i / 40.0;
            const double x = 104 + t * 78;
            const double y = 148 + std::sin(t * 5.0 + s * 0.35) * 10 + s * 4;
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.95, 0.88, 0.70 }, 0.30);
        cairo_set_line_width(cr, 0.6);
        cairo_stroke(cr);
    }
    note(cr, 128, 146, 3.4, 1, { 1.0, 0.94, 0.76 }, 0.75);
    note(cr, 176, 154, 3.0, 1, { 1.0, 0.94, 0.76 }, 0.75);

    // a few rising bubbles
    for (int i = 0; i < 9; ++i)
        bubble(cr, 30 + (i * 71) % 230, 60 + (i * 43) % 150, 1.0 + (i % 3) * 0.5, 0.3);

    cairo_restore(cr);
    cairo_new_path(cr);
}

inline void duet(cairo_t* cr)
{
    duet_scene(cr);
    Style st;
    st.label      = { 0.80, 0.86, 0.88 };
    st.panelTop   = { 0.055, 0.115, 0.170 };
    st.panelBottom= { 0.018, 0.045, 0.075 };
    st.pointer    = { 0.98, 0.90, 0.70 };
    st.footRing   = { 0.62, 0.64, 0.60 };
    st.footDome   = { 0.58, 0.60, 0.58 };
    st.title      = { 0.96, 0.90, 0.74 };
    cairo_new_path(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    vgrad(cr, SCENE, H, { { 0, st.panelTop }, { 1, st.panelBottom } });
    // ripple lines
    cairo_save(cr);
    cairo_rectangle(cr, 0, SCENE, W, H - SCENE);
    cairo_clip(cr);
    for (int k = 0; k < 9; ++k) {
        cairo_new_path(cr);
        for (int i = 0; i <= 24; ++i) {
            const double x = W * i / 24;
            const double y = SCENE + 14 + k * 22 + 2.2 * std::sin(i * 0.6 + k * 0.7);
            if (i == 0) cairo_move_to(cr, x, y); else cairo_line_to(cr, x, y);
        }
        set(cr, { 0.55, 0.72, 0.76 }, 0.09);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);
    }
    // a coral sprig in each bottom corner
    cairo_new_path(cr);
    for (int d = -1; d <= 1; d += 2) {
        for (int i = 0; i < 5; ++i) {
            const double x = d < 0 ? 12 + i * 5 : W - 12 - i * 5;
            const double y = H - 8 - i * 7;
            cairo_new_path(cr);
            cairo_move_to(cr, x, y);
            cairo_line_to(cr, x + d * (4 + i), y - 12);
            set(cr, { 0.80, 0.45, 0.42 }, 0.35);
            cairo_set_line_width(cr, 1.4);
            cairo_stroke(cr);
        }
    }
    cairo_restore(cr);
    cairo_new_path(cr);
    control_panel(cr, st);
    led(cr, LED_X, LED_Y, { 1.0, 0.94, 0.72 }, true);
    cairo_new_path(cr);
}

// ======================================================================
//  renderer
// ======================================================================
static bool save(cairo_surface_t* s, const std::string& path)
{
    if (cairo_surface_write_to_png(s, path.c_str()) != CAIRO_STATUS_SUCCESS) {
        std::fprintf(stderr, "cannot write %s\n", path.c_str());
        return false;
    }
    std::printf("wrote %s (%dx%d)\n", path.c_str(),
                cairo_image_surface_get_width(s),
                cairo_image_surface_get_height(s));
    return true;
}

static void pedal(cairo_t* cr, double x, double y, double scale, void (*fn)(cairo_t*))
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, scale, scale);
    // enclosure clip
    rrect(cr, 0, 0, W, H, 14);
    cairo_clip(cr);
    fn(cr);
    cairo_restore(cr);
    cairo_new_path(cr);
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, scale, scale);
    rrect(cr, 0.6, 0.6, W - 1.2, H - 1.2, 14);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 1.2);
    cairo_stroke(cr);
    cairo_restore(cr);
}

static bool render_one(const std::string& path, void (*fn)(cairo_t*), double scale)
{
    cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
        (int)std::lround(W * scale), (int)std::lround(H * scale));
    cairo_t* cr = cairo_create(s);
    cairo_set_source_rgb(cr, 0.08, 0.08, 0.09);
    cairo_paint(cr);
    pedal(cr, 0, 0, scale, fn);
    cairo_destroy(cr);
    const bool ok = save(s, path);
    cairo_surface_destroy(s);
    return ok;
}

} // namespace ce_concept

int main(int argc, char** argv)
{
    using namespace ce_concept;
    const std::string dir = argc > 1 ? argv[1] : ".";
    bool ok = true;

    ok &= render_one(dir + "/concept-1-dawn-chorus.png", dawn, 2.4);
    ok &= render_one(dir + "/concept-2-hallelujah-reef.png", glass, 2.4);
    ok &= render_one(dir + "/concept-3-chorus-line.png", deco, 2.4);
    ok &= render_one(dir + "/concept-4-two-voices.png", duet, 2.4);

    // contact sheet: four pedals at 1.25x with captions
    const double sc = 1.25, gap = 22, cap = 26;
    const int cols = 2, rows = 2;
    const double cw = W * sc, ch = H * sc + cap;
    cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
        (int)std::lround(cols * cw + (cols + 1) * gap),
        (int)std::lround(rows * ch + (rows + 1) * gap));
    cairo_t* cr = cairo_create(s);
    cairo_set_source_rgb(cr, 0.09, 0.09, 0.10);
    cairo_paint(cr);
    struct Item { const char* name; const char* cap; void (*fn)(cairo_t*); };
    const Item items[] = {
        { "1", "DAWN CHORUS", dawn },
        { "2", "HALLELUJAH REEF", glass },
        { "3", "THE CHORUS LINE", deco },
        { "4", "TWO VOICES", duet },
    };
    for (int i = 0; i < 4; ++i) {
        const int cx = i % cols, cy = i / cols;
        const double x = gap + cx * (cw + gap);
        const double y = gap + cy * (ch + gap);
        pedal(cr, x, y, sc, items[i].fn);
        text(cr, items[i].cap, x + cw / 2, y + H * sc + 18, 12,
             { 0.85, 0.83, 0.76 }, kCenter, true);
    }
    cairo_destroy(cr);
    ok &= save(s, dir + "/concepts-sheet.png");
    cairo_surface_destroy(s);
    return ok ? 0 : 1;
}
