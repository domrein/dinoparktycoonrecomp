/*
 * settings.c - an Options plaque on the title screen.
 *
 * The title's NEW / OLD / EXIT buttons are stone: a light top and left, a
 * dark bottom and right, a gray face, and light letters with a dark outline.
 * This draws the same way, in the indices those buttons are already using,
 * and only while those three buttons are on screen.
 *
 * Music and effects start from work/port.cfg, then from DINO_MUSIC, DINO_SFX,
 * DINO_ENHANCE, DINO_ECONOMY, and DINO_WIDE when those are set for this launch.
 * A click in the menu saves the file. Enhancements currently means a click on
 * either publisher card goes to the title, and Exit to DOS leaves at once.
 * Economy selects the rebalanced visitor and ticket table. Wide fills the
 * display and keeps the picture at 4:3.
 */
#include "settings.h"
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

enum { W = 320, H = 200 };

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

static int g_ready;
static int g_music = 1, g_sfx = 1, g_enh = 1, g_econ = 1, g_wide = 1;
static int g_title, g_open;
static int g_mx, g_my, g_mb, g_was_down;
static int g_cols;
static uint8_t c_hi, c_mid, c_face, c_lo, c_edge;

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
        }
        fclose(f);
    }
    const char *e;
    if ((e = getenv("DINO_MUSIC")) && *e) g_music = atoi(e) != 0;
    if ((e = getenv("DINO_SFX")) && *e) g_sfx = atoi(e) != 0;
    if ((e = getenv("DINO_ENHANCE")) && *e) g_enh = atoi(e) != 0;
    if ((e = getenv("DINO_ECONOMY")) && *e) g_econ = atoi(e) != 0;
    if ((e = getenv("DINO_WIDE")) && *e) g_wide = atoi(e) != 0;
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
    fprintf(f, "music %d\nsfx %d\nenhance %d\neconomy %d\nwide %d\n",
            g_music, g_sfx, g_enh, g_econ, g_wide);
    fclose(f);
}

int settings_music(void) { ensure(); return g_music; }
int settings_sfx(void) { ensure(); return g_sfx; }
int settings_enhanced(void) { ensure(); return g_enh; }
int settings_economy(void) { ensure(); return g_econ; }
int settings_wide(void) { ensure(); return g_wide; }

static void put(uint8_t *fb, int x, int y, uint8_t c)
{
    if ((unsigned)x >= W || (unsigned)y >= H) return;
    fb[y * W + x] = c;
}

static void stamp(uint8_t *fb, int x, int y, const uint8_t *g, uint8_t c)
{
    for (int row = 0; row < 7; row++)
        for (int col = 0; col < 5; col++)
            if (g[row] & (0x10 >> col)) put(fb, x + col, y + row, c);
}

static int text_w(const char *s)
{
    int n = 0;
    for (const char *p = s; *p; p++) if (*p >= 'A' && *p <= 'Z') n++;
    return n ? n * 7 - 2 : 0;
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

static void vline(uint8_t *fb, int x, int y, int h, uint8_t c)
{
    for (int i = 0; i < h; i++) put(fb, x, y + i, c);
}

/* Raised stone, the same arrangement as NEW / OLD / EXIT. */
static void stone(uint8_t *fb, Box b, int down)
{
    uint8_t top = down ? c_lo : c_hi;
    uint8_t side = down ? c_hi : c_lo;
    uint8_t tl = down ? c_lo : c_mid;
    uint8_t br = down ? c_mid : c_lo;
    for (int yy = 0; yy < b.h; yy++)
        for (int xx = 0; xx < b.w; xx++)
            put(fb, b.x + xx, b.y + yy, c_face);
    hline(fb, b.x, b.y, b.w, top);
    hline(fb, b.x, b.y + b.h - 1, b.w, top);
    vline(fb, b.x, b.y, b.h, top);
    vline(fb, b.x + b.w - 1, b.y, b.h, side);
    if (b.w < 6 || b.h < 6) return;
    hline(fb, b.x + 1, b.y + 1, b.w - 3, tl);
    vline(fb, b.x + 1, b.y + 1, b.h - 3, tl);
    hline(fb, b.x + 2, b.y + b.h - 2, b.w - 3, br);
    vline(fb, b.x + b.w - 2, b.y + 2, b.h - 3, br);
    if (b.h < 28 || b.w < 48) return;
    hline(fb, b.x + 2, b.y + 2, b.w - 5, tl);
    vline(fb, b.x + 2, b.y + 2, b.h - 5, tl);
    hline(fb, b.x + 3, b.y + b.h - 3, b.w - 5, br);
    vline(fb, b.x + b.w - 3, b.y + 3, b.h - 5, br);
}

static void label(uint8_t *fb, Box b, const char *s)
{
    int tw = text_w(s);
    text(fb, b.x + (b.w - tw) / 2, b.y + (b.h - 7) / 2, s, c_hi, c_edge);
}

static int inside(Box b, int x, int y)
{
    return x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h;
}

static Box opt_btn(void) { return (Box){232, 4, 84, 30}; }

static void layout(Box *panel, Box *music, Box *sfx, Box *enh, Box *econ,
                    Box *wide, Box *done)
{
    *panel = (Box){36, 24, 248, 112};
    int bx = panel->x + panel->w - 54;
    int y0 = panel->y + 16;
    int step = 13, bh = 12;
    *music = (Box){bx, y0, 44, bh};
    *sfx   = (Box){bx, y0 + step, 44, bh};
    *enh   = (Box){bx, y0 + step * 2, 44, bh};
    *econ  = (Box){bx, y0 + step * 3, 44, bh};
    *wide  = (Box){bx, y0 + step * 4, 44, bh};
    *done  = (Box){panel->x + (panel->w - 56) / 2, panel->y + panel->h - 16, 56, 14};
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
    uint8_t mid = fb[143 * W + 70];
    uint8_t face = fb[178 * W + 160];
    uint8_t lo = fb[181 * W + 250];
    uint8_t edge = fb[149 * W + 234];
    if (hi == face || face == lo || edge == face || edge == hi) return;
    c_hi = hi; c_mid = mid; c_face = face; c_lo = lo; c_edge = edge;
    g_cols = 1;
}

void settings_paint(uint8_t *fb)
{
    ensure();
    g_title = title_up(fb);
    if (!g_title) { g_open = 0; return; }
    grab(fb);
    if (!g_cols) return;

    Box opt = opt_btn();
    int down = (g_mb & 1) && inside(opt, g_mx, g_my) && !g_open;
    stone(fb, opt, down);
    label(fb, opt, "OPTIONS");
    if (!g_open) return;

    Box panel, music, sfx, enh, econ, wide, done;
    layout(&panel, &music, &sfx, &enh, &econ, &wide, &done);
    stone(fb, panel, 0);
    text(fb, panel.x + (panel.w - text_w("OPTIONS")) / 2, panel.y + 4,
         "OPTIONS", c_hi, c_edge);

    struct { Box *b; const char *name; int on; } row[5] = {
        {&music, "MUSIC", g_music},
        {&sfx, "EFFECTS", g_sfx},
        {&enh, "ENHANCEMENTS", g_enh},
        {&econ, "ECONOMY", g_econ},
        {&wide, "WIDESCREEN", g_wide},
    };
    for (int i = 0; i < 5; i++) {
        text(fb, panel.x + 8, row[i].b->y + 2, row[i].name, c_hi, c_edge);
        int pressed = (g_mb & 1) && inside(*row[i].b, g_mx, g_my);
        stone(fb, *row[i].b, pressed);
        label(fb, *row[i].b, row[i].on ? "ON" : "OFF");
    }
    int done_down = (g_mb & 1) && inside(done, g_mx, g_my);
    stone(fb, done, done_down);
    label(fb, done, "DONE");
}

static void apply_music(void)
{
    music_sync();
}

int settings_mouse(int x, int y, int buttons)
{
    ensure();
    g_mx = x; g_my = y; g_mb = buttons;
    int down = buttons & 1;
    int pressed = down && !g_was_down;
    g_was_down = down;
    if (!g_title) return buttons;

    if (!g_open) {
        if (pressed && inside(opt_btn(), x, y)) {
            g_open = 1;
            return buttons & ~1;
        }
        return buttons;
    }

    if (pressed) {
        Box panel, music, sfx, enh, econ, wide, done;
        layout(&panel, &music, &sfx, &enh, &econ, &wide, &done);
        if (inside(music, x, y)) {
            g_music = !g_music;
            save();
            apply_music();
        } else if (inside(sfx, x, y)) {
            g_sfx = !g_sfx;
            save();
            if (!g_sfx) digi_stop();
        } else if (inside(enh, x, y)) {
            g_enh = !g_enh;
            save();
        } else if (inside(econ, x, y)) {
            g_econ = !g_econ;
            save();
            economy_refresh();
        } else if (inside(wide, x, y)) {
            g_wide = !g_wide;
            save();
            vga_apply_layout();
        } else if (inside(done, x, y)) {
            g_open = 0;
        }
    }
    return 0;
}

int settings_key(int scancode)
{
    if (!g_open) return 0;
    if (!(scancode & 0x80) && (scancode & 0x7F) == 0x01) g_open = 0;
    return 1;
}
