/*
 * Coral Ensemble - Dawn Chorus, full-bleed study.
 *
 * The winning concept carried over the whole face: the reef scene fills
 * the enclosure and the controls sit in designed clearings (two sand-dollar
 * plates for RATE/DEPTH, a sand shelf for the small row, a pebble ring for
 * the footswitch, the sun as the LED). Same cairo vocabulary as the plugin
 * (paths, gradients, no bitmaps) at the real design size (285 x 440).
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

inline void knob(cairo_t* cr, double x, double y, double r, double norm,
                 const RGB& pt, bool tick = true, const RGB* tickCol = nullptr)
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
            set(cr, tickCol ? *tickCol : pt, i == 5 ? 0.75 : 0.35);
            cairo_set_line_width(cr, 0.9);
            cairo_stroke(cr);
        }
    }
    cairo_new_path(cr);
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

// ---- sand-dollar control plates ---------------------------------------
inline void dollar(cairo_t* cr, double x, double y, double r)
{
    // scalloped rim
    cairo_new_path(cr);
    const int N = 72;
    for (int i = 0; i <= N; ++i) {
        const double a = 2 * M_PI_D * i / N;
        const double rr = r * (1.0 + 0.016 * std::sin(a * 10));
        const double px = x + std::cos(a) * rr, py = y + std::sin(a) * rr;
        if (i == 0) cairo_move_to(cr, px, py); else cairo_line_to(cr, px, py);
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.3, y - r * 0.4,
                                                     r * 0.2, x, y, r * 1.1);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.95, 0.88, 0.73);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.73, 0.62, 0.45);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
    // rib ring
    for (int i = 0; i < 24; ++i) {
        const double a = 2 * M_PI_D * i / 24;
        cairo_new_path(cr);
        cairo_move_to(cr, x + std::cos(a) * (r * 0.86), y + std::sin(a) * (r * 0.86));
        cairo_line_to(cr, x + std::cos(a) * (r * 0.965), y + std::sin(a) * (r * 0.965));
        set(cr, { 0.45, 0.34, 0.22 }, 0.22);
        cairo_set_line_width(cr, 0.8);
        cairo_stroke(cr);
    }
    // rim + five petal slots near the rim
    cairo_new_path(cr);
    cairo_arc(cr, x, y, r * 0.985, 0, 2 * M_PI_D);
    set(cr, { 0.40, 0.30, 0.20 }, 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
    for (int i = 0; i < 5; ++i) {
        const double a = -M_PI_D / 2 + i * 2 * M_PI_D / 5;
        cairo_save(cr);
        cairo_translate(cr, x + std::cos(a) * r * 0.86, y + std::sin(a) * r * 0.86);
        cairo_rotate(cr, a + M_PI_D / 2);
        ell(cr, 0, 0, r * 0.075, r * 0.13);
        set(cr, { 0.40, 0.30, 0.20 }, 0.35);
        cairo_fill(cr);
        cairo_restore(cr);
    }
    cairo_new_path(cr);
}

inline void text_out(cairo_t* cr, const char* s, double x, double y, double size,
                     const RGB& fill, const RGB& edge, bool italic = false,
                     const char* fam = "DejaVu Sans Condensed", double maxw = 0.0)
{
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx)
            if (dx || dy)
                text(cr, s, x + dx * 0.6, y + dy * 0.6, size, edge, kCenter, true,
                     fam, italic, maxw);
    text(cr, s, x, y, size, fill, kCenter, true, fam, italic, maxw);
}

// ---- full-face layout -------------------------------------------------
constexpr double FB_KX[2] = { 62.0, 223.0 };
constexpr double FB_KNOB_Y = 160.0, FB_KNOB_R = 24.0;
constexpr double FB_ROW_Y = 316.0;
constexpr double FB_MIX_X = 55.0, FB_MODE_X = 108.0, FB_STEREO_X = 165.0,
                 FB_MODEL_X = 228.0;
constexpr double FB_FOOT_Y = 392.0;
constexpr double FB_LED_Y = 22.0;

constexpr RGB kSandInk { 0.235, 0.150, 0.075 };
constexpr RGB kSandTick { 0.30, 0.20, 0.12 };

inline void selector_dark(cairo_t* cr, double x, double y, double r, int n, int sel,
                          const char* const* leg)
{
    knob(cr, x, y, r, n > 1 ? sel / double(n - 1) : 0.0, { 1.0, 0.94, 0.80 }, false);
    for (int i = 0; i < n; ++i) {
        const double a = (-150.0 + 300.0 * (n > 1 ? i / double(n - 1) : 0.0) - 90.0)
                         * M_PI_D / 180.0;
        const double lx = x + std::cos(a) * (r + 7.0);
        const double ly = y + std::sin(a) * (r + 7.0) + 1.9;
        text(cr, leg[i], lx, ly, 5.4, i == sel ? kSandTick : RGB{ 0.46, 0.34, 0.20 },
             kCenter, true);
    }
}

inline void fb_scene(cairo_t* cr)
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
    radial(cr, 142.5, 22, 8, 160, { 1.0, 0.90, 0.66 }, 0.40, { 1.0, 0.90, 0.66 }, 0.0);

    // god rays
    for (int i = 0; i < 7; ++i) {
        const double x = 8 + i * 45;
        cairo_new_path(cr);
        cairo_move_to(cr, 142.5, 10);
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
    cairo_arc(cr, 164, 202, 2.0, 0, 2 * M_PI_D);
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
            cairo_rotate(cr, i * 2 * M_PI_D / 5);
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
        const double a = -M_PI_D * 0.92 + i * (M_PI_D * 1.84 / 12);
        const double px = 142.5 + std::cos(a) * 29, py = FB_FOOT_Y + std::sin(a) * 29;
        ellipse_fill(cr, px, py, 3.2 + (i % 3) * 0.9, 2.2 + (i % 2) * 0.8,
                     { 0.52, 0.42, 0.30 }, 0.75);
    }
    // small coral sprigs in the sand corners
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

inline void fb_controls(cairo_t* cr)
{
    // the two shell plates and their knobs
    dollar(cr, FB_KX[0], FB_KNOB_Y, 34);
    dollar(cr, FB_KX[1], FB_KNOB_Y, 34);
    knob(cr, FB_KX[0], FB_KNOB_Y, FB_KNOB_R, 0.5, { 1.0, 0.94, 0.80 }, true, &kSandTick);
    knob(cr, FB_KX[1], FB_KNOB_Y, FB_KNOB_R, 0.35, { 1.0, 0.94, 0.80 }, true, &kSandTick);
    text_out(cr, "RATE", FB_KX[0], 122.0, 8.0, { 1.0, 0.95, 0.84 },
             { 0.08, 0.20, 0.22 });
    text_out(cr, "DEPTH", FB_KX[1], 122.0, 8.0, { 1.0, 0.95, 0.84 },
             { 0.08, 0.20, 0.22 });

    // small row on the sand
    knob(cr, FB_MIX_X, FB_ROW_Y, 13.0, 0.8, { 1.0, 0.94, 0.80 }, true, &kSandTick);
    static const char* mode_leg[3] = { "S", "C", "V" };
    static const char* stereo_leg[4] = { "M", "S", "W", "D" };
    selector_dark(cr, FB_MODE_X, FB_ROW_Y, 12.0, 3, 0, mode_leg);
    selector_dark(cr, FB_STEREO_X, FB_ROW_Y, 12.0, 4, 0, stereo_leg);
    slide(cr, FB_MODEL_X, FB_ROW_Y, 0, { 1.0, 0.94, 0.80 }, kSandInk);

    text(cr, "MIX", FB_MIX_X, 352.0, 7.0, kSandInk, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "MODE", FB_MODE_X, 352.0, 7.0, kSandInk, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "STEREO", FB_STEREO_X, 352.0, 7.0, kSandInk, kCenter, true,
         "DejaVu Sans Condensed");
    text(cr, "MODEL", FB_MODEL_X, 352.0, 7.0, kSandInk, kCenter, true,
         "DejaVu Sans Condensed");

    footswitch(cr, 142.5, FB_FOOT_Y, 23.0, { 0.74, 0.66, 0.52 },
               { 0.62, 0.63, 0.60 });

    set(cr, kSandInk, 0.78);
    ce_brand::draw(cr, W / 2, 431.0, 9.0);

    led(cr, 142.5, FB_LED_Y, { 1.0, 0.86, 0.52 }, true);
}

inline void dawn_full(cairo_t* cr)
{
    fb_scene(cr);
    // the title lives in the dawn water
    text_out(cr, "Coral Ensemble", W / 2, 62.0, 17.5, { 1.0, 0.96, 0.86 },
             { 0.10, 0.10, 0.10 }, true, "DejaVu Serif", W - 26);
    fb_controls(cr);
}

} // namespace ce_concept

int main(int argc, char** argv)
{
    using namespace ce_concept;
    const std::string dir = argc > 1 ? argv[1] : "design/concepts";
    cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
                                                   (int)(W * 2.6), (int)(H * 2.6));
    cairo_t* cr = cairo_create(s);
    cairo_set_source_rgb(cr, 0.08, 0.08, 0.09);
    cairo_paint(cr);
    cairo_save(cr);
    cairo_scale(cr, 2.6, 2.6);
    rrect(cr, 0, 0, W, H, 14);
    cairo_clip(cr);
    dawn_full(cr);
    cairo_restore(cr);
    cairo_new_path(cr);
    cairo_save(cr);
    cairo_scale(cr, 2.6, 2.6);
    rrect(cr, 0.6, 0.6, W - 1.2, H - 1.2, 14);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 1.2);
    cairo_stroke(cr);
    cairo_restore(cr);
    const std::string path = dir + "/dawn-fullbleed.png";
    if (cairo_surface_write_to_png(s, path.c_str()) != CAIRO_STATUS_SUCCESS) {
        std::fprintf(stderr, "cannot write %s\n", path.c_str());
        return 1;
    }
    std::printf("wrote %s (%dx%d)\n", path.c_str(),
                cairo_image_surface_get_width(s), cairo_image_surface_get_height(s));
    cairo_destroy(cr);
    cairo_surface_destroy(s);
    return 0;
}
