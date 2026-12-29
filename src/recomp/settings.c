/*
 * settings.c - port options on the game's own menu.
 *
 * Escape during the park opens escape_menu (linear 0x0D1FE: Music, Sound FX, Animation, Music
 * Vol, Load, Save, Quit). This file does not build a second menu. It draws
 * a hamburger that opens that one, and three extra rows in the gap the
 * dialog leaves above its close button: enhancements, economy, widescreen.
 *
 * Music and effects start from work/port.cfg, then from DINO_MUSIC, DINO_SFX,
 * DINO_ENHANCE, DINO_ECONOMY, and DINO_WIDE when those are set for this launch.
 * A click on a row saves the file. Enhancements means a click on either
 * publisher card goes to the title, and Exit to DOS leaves at once.
 * Off, Exit plays those cards again.
 * Economy selects the rebalanced visitor and ticket table. Wide fills the
 * display and keeps the picture at 4:3.
 */
#include "settings.h"
#include "vga_size.h"
#include "gen/recomp_all.h"
#include "economy.h"
#include "video.h"
#include "music.h"
#include "digi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

/* The overlay and the title-screen probes address the VGA_W x VGA_H frame. */
#define W VGA_W
#define H VGA_H

/* 5-wide glyphs. Bit 4 is the left column. */
static const uint8_t GLYPH[26][7] = {
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* A */
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* B */
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* C */
    {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, /* D */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* E */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* F */
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* G */
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* H */
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* I */
    {0x01,0x01,0x01,0x01,0x11,0x11,0x0E}, /* J */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* K */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* L */
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* M */
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* N */
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* O */
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* P */
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* Q */
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* R */
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* S */
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* T */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* U */
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* V */
    {0x11,0x11,0x11,0x15,0x15,0x15,0x0A}, /* W */
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* X */
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* Y */
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* Z */
};

typedef struct { int x, y, w, h; } Box;

#define PORT_ROWS 4
static Box g_row[PORT_ROWS];

static int g_ready;
static int g_music = 1, g_sfx = 1, g_enh = 1, g_econ = 1, g_wide = 1, g_tut = 1;
static int g_title, g_park, g_menu, g_opening, g_open_req;
static int g_mx, g_my, g_mb, g_was_down;
static int g_cols;
static uint8_t c_hi, c_face, c_edge;
static int g_dx, g_dy, g_dw, g_band_y, g_band_h;

static void ensure(void)
{
    if (g_ready) return;
    g_ready = 1;
    FILE *f = fopen("work/port.cfg", "r");
    if (f) {
        char line[64];
        while (fgets(line, sizeof line, f)) {
            int v = 1;
            if (sscanf(line, "music %d", &v) == 1) g_music = v != 0;
            else if (sscanf(line, "sfx %d", &v) == 1) g_sfx = v != 0;
            else if (sscanf(line, "enhance %d", &v) == 1) g_enh = v != 0;
            else if (sscanf(line, "economy %d", &v) == 1) g_econ = v != 0;
            else if (sscanf(line, "wide %d", &v) == 1) g_wide = v != 0;
            else if (sscanf(line, "tutorial %d", &v) == 1) g_tut = v != 0;
        }
        fclose(f);
    }
    const char *e;
    if ((e = getenv("DINO_MUSIC")) && *e) g_music = atoi(e) != 0;
    if ((e = getenv("DINO_SFX")) && *e) g_sfx = atoi(e) != 0;
    if ((e = getenv("DINO_ENHANCE")) && *e) g_enh = atoi(e) != 0;
    if ((e = getenv("DINO_ECONOMY")) && *e) g_econ = atoi(e) != 0;
    if ((e = getenv("DINO_WIDE")) && *e) g_wide = atoi(e) != 0;
    if ((e = getenv("DINO_TUTORIAL")) && *e) g_tut = atoi(e) != 0;
}

static void save(void)
{
#ifdef _WIN32
    _mkdir("work");
#else
    mkdir("work", 0755);
#endif
    FILE *f = fopen("work/port.cfg", "w");
    if (!f) return;
    fprintf(f, "music %d\nsfx %d\nenhance %d\neconomy %d\nwide %d\ntutorial %d\n",
            g_music, g_sfx, g_enh, g_econ, g_wide, g_tut);
    fclose(f);
}

int settings_music(void) { ensure(); return g_music; }
int settings_sfx(void) { ensure(); return g_sfx; }
int settings_enhanced(void) { ensure(); return g_enh; }
int settings_economy(void) { ensure(); return g_econ; }
int settings_wide(void) { ensure(); return g_wide; }
int settings_tutorial(void) { ensure(); return g_tut; }

/* Set while the hamburger is going into the VGA buffer the cursor
 * blits. put() then uses vga_plot, because the park is Mode X and a
 * store at A0000 never reaches the planes the picture is built from. */
static struct CPU *g_vis;

static void put(uint8_t *fb, int x, int y, uint8_t c)
{
    if (g_vis) {
        vga_plot(g_vis, x, y, c);
        return;
    }
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H) return;
    fb[y * W + x] = c;
}

static void stamp(uint8_t *fb, int x, int y, const uint8_t *g, uint8_t c)
{
    for (int row = 0; row < 7; row++)
        for (int col = 0; col < 5; col++)
            if (g[row] & (0x10 >> col)) put(fb, x + col, y + row, c);
}

static void text(uint8_t *fb, int x, int y, const char *s, uint8_t fill, uint8_t edge)
{
    static const int d[8][2] = {
        {-1,0},{1,0},{0,-1},{0,1},{-1,-1},{1,-1},{-1,1},{1,1}
    };
    for (const char *p = s; *p; p++) {
        if (*p < 'A' || *p > 'Z') { x += 7; continue; }
        const uint8_t *g = GLYPH[*p - 'A'];
        for (int k = 0; k < 8; k++) stamp(fb, x + d[k][0], y + d[k][1], g, edge);
        stamp(fb, x, y, g, fill);
        x += 7;
    }
}

static void hline(uint8_t *fb, int x, int y, int w, uint8_t c)
{
    for (int i = 0; i < w; i++) put(fb, x + i, y, c);
}

static int inside(Box b, int x, int y)
{
    return x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h;
}

/* Top-right corner, clear of the title plaques. */
static Box ham_btn(void) { return (Box){W - 26, 3, 20, 16}; }

static void place_rows(void)
{
    if (g_band_h < 32 || g_dw < 40) {
        for (int i = 0; i < PORT_ROWS; i++) g_row[i] = (Box){0, 0, 0, 0};
        return;
    }
    int rh = g_band_h / PORT_ROWS;
    if (rh > 12) rh = 12;
    if (rh < 8) rh = 8;
    int y = g_band_y + (g_band_h - rh * PORT_ROWS) / 2;
    if (y < g_band_y) y = g_band_y;
    for (int i = 0; i < PORT_ROWS; i++)
        g_row[i] = (Box){g_dx + 6, y + i * rh, g_dw - 12, rh};
}

/* The three title plaques: a light bar across each top, gray face below. */
static int title_up(const uint8_t *fb)
{
    static const int span[3][2] = {{50, 101}, {136, 187}, {219, 270}};
    uint8_t hi = fb[142 * W + 70];
    uint8_t face = fb[178 * W + 160];
    uint8_t lo = fb[181 * W + 250];
    if (hi == face || face == lo || hi == lo) return 0;
    for (int s = 0; s < 3; s++) {
        for (int x = span[s][0]; x <= span[s][1]; x++)
            if (fb[142 * W + x] != hi) return 0;
        int mid = (span[s][0] + span[s][1]) / 2;
        if (fb[178 * W + mid] != face) return 0;
    }
    return 1;
}

static void grab(const uint8_t *fb)
{
    uint8_t hi = fb[142 * W + 70];
    uint8_t face = fb[178 * W + 160];
    uint8_t lo = fb[181 * W + 250];
    uint8_t edge = fb[149 * W + 234];
    if (hi == face || face == lo || edge == face || edge == hi) return;
    c_hi = hi; c_face = face; c_edge = edge;
    g_cols = 1;
}

/* Raised plaque, then the three bars. down swaps the bevel so the
 * press reads the way the game's own buttons do. */
static void hamburger(uint8_t *fb, Box b, int down)
{
    uint8_t hi = g_cols ? c_hi : 15;
    uint8_t face = g_cols ? c_face : 7;
    uint8_t edge = g_cols ? c_edge : 0;
    uint8_t ink = edge;
    if (ink == face) ink = face < 8 ? 15 : 0;
    uint8_t top = down ? edge : hi;
    uint8_t bot = down ? hi : edge;
    for (int y = 0; y < b.h; y++)
        for (int x = 0; x < b.w; x++) {
            int edge_px = x == 0 || y == 0 || x == b.w - 1 || y == b.h - 1;
            uint8_t c = face;
            if (edge_px)
                c = (x == 0 || y == 0) ? top : bot;
            put(fb, b.x + x, b.y + y, c);
        }
    int x = b.x + 3;
    int y = b.y + (down ? 4 : 3);
    for (int i = 0; i < 3; i++) {
        hline(fb, x + 1, y + i * 4 + 1, 12, hi);
        hline(fb, x, y + i * 4, 12, ink);
    }
}

static void check(uint8_t *fb, int x, int y, int on, uint8_t ink, uint8_t face)
{
    for (int yy = 0; yy < 9; yy++)
        for (int xx = 0; xx < 9; xx++) {
            int edge = xx == 0 || yy == 0 || xx == 8 || yy == 8;
            put(fb, x + xx, y + yy, edge ? ink : face);
        }
    if (!on) return;
    for (int i = 2; i <= 6; i++) {
        put(fb, x + i, y + i, ink);
        put(fb, x + 8 - i, y + i, ink);
    }
}

static void rows(uint8_t *fb)
{
    static const char *name[PORT_ROWS] = {"ENHANCEMENTS", "ECONOMY", "WIDESCREEN", "TUTORIAL"};
    if (!g_menu || g_band_h < 32 || g_dw < 40) return;
    place_rows();
    int on[PORT_ROWS] = {g_enh, g_econ, g_wide, g_tut};
    int sy = g_dy + 8;
    int sx = g_dx + 8;
    if (sy < 0 || sy >= H || sx < 0 || sx >= W) return;
    uint8_t face = fb[sy * W + sx];
    uint8_t ink = face;
    for (int yy = g_dy + 4; yy < g_dy + 36 && yy < H; yy++) {
        if (yy < 0) continue;
        for (int xx = g_dx + 4; xx < g_dx + g_dw - 4 && xx < W; xx++) {
            if (xx < 0) continue;
            uint8_t p = fb[yy * W + xx];
            if (p != face) { ink = p; goto inked; }
        }
    }
    ink = face < 8 ? 15 : 0;
inked:
    for (int i = 0; i < PORT_ROWS; i++) {
        Box r = g_row[i];
        text(fb, r.x + 2, r.y + (r.h - 7) / 2, name[i], ink, face);
        /* The row is the whole dialog width, so the box used to sit on the
         * far edge, past the frame's right rule. It belongs next to the word. */
        int label = 7 * (int)strlen(name[i]);
        check(fb, r.x + 2 + label + 4, r.y + (r.h - 9) / 2, on[i], ink, face);
    }
}

static int ham_up(void)
{
    return (g_title || g_park) && !g_menu;
}

static void paint_ham(uint8_t *fb)
{
    if (!ham_up()) return;
    Box h = ham_btn();
    hamburger(fb, h, (g_mb & 1) && inside(h, g_mx, g_my));
}

void settings_paint(uint8_t *fb)
{
    ensure();
    g_title = title_up(fb);
    if (g_title) grab(fb);
    /* The bars are already in the VGA buffer, under the game cursor.
     * Painting them again here would cover that cursor. */
    rows(fb);
}

/* fn_072B0 is about to draw the game cursor. Put the button in the
 * buffer that blit writes, so the sprite lands on top of it. */
void settings_paint_under_cursor(struct CPU *cpu)
{
    ensure();
    if (!cpu || !cpu->mem) return;
    uint8_t *fb = cpu->mem + 0xA0000u;
    g_title = title_up(fb);
    if (g_title) grab(fb);
    g_vis = cpu;
    paint_ham(fb);
    g_vis = NULL;
}

/* Park hover uses cursor id 0 (hotspot 5,0). Id 1, hotspot 0,0, is the
 * arrow on empty ground. The hamburger is not a game hit, so park_frame
 * would leave the arrow; this asks for the same id as a real control. */
int settings_over_hamburger(void)
{
    ensure();
    if (!ham_up()) return 0;
    return inside(ham_btn(), g_mx, g_my);
}

void settings_note_music(int on)
{
    ensure();
    g_music = on != 0;
    save();
    music_sync();
}

void settings_note_sfx(int on)
{
    ensure();
    g_sfx = on != 0;
    save();
    if (!g_sfx) digi_stop();
}

/* Far-call a lifted function and put the caller's registers back.
 * The menu is already on this stack; these calls are the game's own
 * music start and stop, which the checkbox path makes too. */
static void call_game(CPU *cpu, void (*fn)(CPU *))
{
    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, bp = cpu->bp, sp = cpu->sp;
    uint16_t cs = cpu->cs, ds = cpu->ds, es = cpu->es, ss = cpu->ss;
    uint16_t fs = cpu->fs, gs = cpu->gs, ip = cpu->ip, fl = cpu->flags;
    int dir = cpu->dir;
    push16(cpu, cs);
    push16(cpu, 0xFFFF);
    fn(cpu);
    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->bp = bp; cpu->sp = sp;
    cpu->cs = cs; cpu->ds = ds; cpu->es = es; cpu->ss = ss;
    cpu->fs = fs; cpu->gs = gs; cpu->ip = ip; cpu->flags = fl;
    cpu->dir = dir;
}

static void match_audio(CPU *cpu)
{
    int mus = mem_read8(cpu, cpu->ds, DG_MUSIC) != 0;
    int sfx = mem_read8(cpu, cpu->ds, DG_SFX) != 0;
    int hw_m = mem_read8(cpu, cpu->ds, DG_MUSIC_HW) != 0;
    int hw_s = mem_read8(cpu, cpu->ds, DG_SFX_HW) != 0;
    if (mus != g_music && (g_music == 0 || hw_m)) {
        mem_write8(cpu, cpu->ds, DG_MUSIC, (uint8_t)g_music);
        if (g_music) call_game(cpu, fn_0B666);
        else call_game(cpu, fn_08A72);
    }
    if (sfx != g_sfx && (g_sfx == 0 || hw_s)) {
        mem_write8(cpu, cpu->ds, DG_SFX, (uint8_t)g_sfx);
        if (!g_sfx) call_game(cpu, fn_08C17);
    }
    music_sync();
}

static int s16(uint16_t v) { return (int16_t)v; }

void settings_menu_begin(CPU *cpu)
{
    g_menu = 1;
    uint16_t bp = cpu->bp, ss = cpu->ss;
    g_dx = s16(mem_read16(cpu, ss, (uint16_t)(bp - 0x1D6)));
    g_dy = s16(mem_read16(cpu, ss, (uint16_t)(bp - 0x1D4)));
    g_dw = s16(mem_read16(cpu, ss, (uint16_t)(bp - 0x1D2)));
    int n = s16(mem_read16(cpu, ss, (uint16_t)(bp - 0x1DC)));
    if (n < 1) n = 1;
    if (n > 12) n = 12;
    uint16_t base = (uint16_t)(bp - 0x1CE);
    int close_i = 0, close_y = -32768;
    for (int i = 0; i < n; i++) {
        int wy = s16(mem_read16(cpu, ss, (uint16_t)(base + i * 0x16 + 6)));
        if (wy > close_y) { close_y = wy; close_i = i; }
    }
    int content = g_dy;
    for (int i = 0; i < n; i++) {
        if (i == close_i) continue;
        int bot = s16(mem_read16(cpu, ss, (uint16_t)(base + i * 0x16 + 6)))
                + s16(mem_read16(cpu, ss, (uint16_t)(base + i * 0x16 + 0xA)));
        if (bot > content) content = bot;
    }
    g_band_y = content + 3;
    g_band_h = close_y - g_band_y - 2;
    place_rows();
    match_audio(cpu);
}

void settings_menu_end(void)
{
    g_menu = 0;
    g_band_h = 0;
}

void settings_seen_park(void) { g_park = 1; }

int settings_menu_requested(void)
{
    return g_open_req && !g_title && !g_menu;
}

void settings_menu_taken(void)
{
    if (!g_title) g_open_req = 0;
}

void settings_open_game_menu(CPU *cpu)
{
    if (g_opening || g_menu || !g_open_req || !g_title) return;
    g_opening = 1;
    g_open_req = 0;
    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, bp = cpu->bp, sp = cpu->sp;
    uint16_t cs = cpu->cs, ds = cpu->ds, es = cpu->es, ss = cpu->ss;
    uint16_t fs = cpu->fs, gs = cpu->gs, ip = cpu->ip, fl = cpu->flags;
    int dir = cpu->dir, halted = cpu->halted;
    push16(cpu, cs);
    push16(cpu, 0xFFFF);
    escape_menu(cpu);
    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->bp = bp; cpu->sp = sp;
    cpu->cs = cs; cpu->ds = ds; cpu->es = es; cpu->ss = ss;
    cpu->fs = fs; cpu->gs = gs; cpu->ip = ip; cpu->flags = fl;
    cpu->dir = dir; cpu->halted = halted;
    g_opening = 0;
    g_menu = 0;
}

int settings_mouse(int x, int y, int buttons)
{
    ensure();
    g_mx = x; g_my = y; g_mb = buttons;
    int down = buttons & 1;
    int pressed = down && !g_was_down;
    g_was_down = down;

    if (g_menu && pressed) {
        if (inside(g_row[0], x, y)) { g_enh = !g_enh; save(); }
        else if (inside(g_row[1], x, y)) {
            g_econ = !g_econ; save(); economy_refresh();
        } else if (inside(g_row[2], x, y)) {
            g_wide = !g_wide; save(); vga_apply_layout();
        } else if (inside(g_row[3], x, y)) {
            g_tut = !g_tut; save();
        } else return buttons;
        return buttons & ~1;
    }

    if ((g_title || g_park) && !g_menu && pressed && inside(ham_btn(), x, y)) {
        g_open_req = 1;
        return buttons & ~1;
    }
    return buttons;
}

int settings_key(int scancode)
{
    (void)scancode;
    return 0;
}
