/* wide_wings.c - see wide_wings.h. */
#include "wide_wings.h"
#include "cpu.h"
#include "vga_size.h"
#include "video.h"
#include "settings.h"
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "wings/wing_title.h"
#include "wings/wing_mall.h"
#include "wings/wing_office.h"
#include "wings/wing_bank.h"
#include "wings/wing_store.h"
#include "wings/wing_diner.h"
#include "wings/wing_realest.h"
#include "wings/wing_empoff0.h"
#include "wings/wing_empoff1.h"
#include "wings/wing_ledger1.h"
#include "wings/wing_ledger2.h"
#include "wings/wing_ledger3.h"
#include "wings/wing_ledger4.h"
#include "wings/wing_ledger5.h"
#include "wings/wing_ledger6.h"
#include "wings/wing_ledger7.h"
#include "wings/wing_ledger8.h"
#include "wings/wing_blueprnt.h"
#include "wings/wing_topten.h"
#include "wings/wing_nicetry.h"
#include "wings/wing_bapa.h"
#include "wings/wing_winshop.h"
#include "wings/wing_auction.h"
#include "wings/wing_guide.h"

typedef struct {
    const char    *pic_name;
    uint16_t       index_min;
    uint16_t       index_max;
    const uint8_t *left_rle;
    size_t         left_len;
    const uint8_t *right_rle;
    size_t         right_len;
} WideWingEntry;

#define WING_SINGLE(pic, idx, l, r) \
    { (pic), (idx), (idx), (l), sizeof(l), (r), sizeof(r) }
#define WING_RANGE(pic, lo, hi, l, r) \
    { (pic), (lo), (hi), (l), sizeof(l), (r), sizeof(r) }

static const WideWingEntry k_wings[] = {
    WING_SINGLE("CREDITS.PIC",  2, k_wing_title_left_rle,    k_wing_title_right_rle),
    WING_SINGLE("MALL.PIC",     0, k_wing_mall_left_rle,     k_wing_mall_right_rle),
    WING_SINGLE("OFFICE.PIC",   0, k_wing_office_left_rle,   k_wing_office_right_rle),
    WING_SINGLE("OFFICE.PIC",   1, k_wing_ledger1_left_rle,  k_wing_ledger1_right_rle),
    WING_SINGLE("OFFICE.PIC",   2, k_wing_ledger2_left_rle,  k_wing_ledger2_right_rle),
    WING_SINGLE("OFFICE.PIC",   3, k_wing_ledger3_left_rle,  k_wing_ledger3_right_rle),
    WING_SINGLE("OFFICE.PIC",   4, k_wing_ledger4_left_rle,  k_wing_ledger4_right_rle),
    WING_SINGLE("OFFICE.PIC",   5, k_wing_ledger5_left_rle,  k_wing_ledger5_right_rle),
    WING_SINGLE("OFFICE.PIC",   6, k_wing_ledger6_left_rle,  k_wing_ledger6_right_rle),
    WING_SINGLE("OFFICE.PIC",   7, k_wing_ledger7_left_rle,  k_wing_ledger7_right_rle),
    WING_SINGLE("OFFICE.PIC",   8, k_wing_ledger8_left_rle,  k_wing_ledger8_right_rle),
    WING_SINGLE("OFFICE.PIC",   9, k_wing_guide_menu_rle,    k_wing_guide_menu_rle),
    WING_SINGLE("OFFICE.PIC",  10, k_wing_bank_left_rle,     k_wing_bank_right_rle),
    WING_SINGLE("STORE.PIC",    0, k_wing_store_left_rle,    k_wing_store_right_rle),
    WING_SINGLE("DINER.PIC",    0, k_wing_diner_left_rle,    k_wing_diner_right_rle),
    WING_SINGLE("REALEST.PIC",  0, k_wing_realest_left_rle,  k_wing_realest_right_rle),
    WING_SINGLE("EMPOFF.PIC",   0, k_wing_empoff0_left_rle,  k_wing_empoff0_right_rle),
    WING_SINGLE("EMPOFF.PIC",   1, k_wing_empoff1_left_rle,  k_wing_empoff1_right_rle),
    WING_SINGLE("BLUEPRNT.PIC", 0, k_wing_blueprnt_left_rle, k_wing_blueprnt_right_rle),
    WING_SINGLE("TOPTEN.PIC",   0, k_wing_topten_left_rle,   k_wing_topten_right_rle),
    WING_SINGLE("NICETRY.PIC",  0, k_wing_nicetry_left_rle,  k_wing_nicetry_right_rle),
    WING_SINGLE("BAPA.PIC",     0, k_wing_bapa_left_rle,     k_wing_bapa_right_rle),
    WING_SINGLE("WINSHOP.PIC",  0, k_wing_winshop_left_rle,  k_wing_winshop_right_rle),
    WING_SINGLE("AUCTION.PIC",  0, k_wing_auction_left_rle,  k_wing_auction_right_rle),
    WING_SINGLE("THEORIES.PIC", 0, k_wing_guide_theories_rle, k_wing_guide_theories_rle),
    WING_SINGLE("RECONS.PIC",   0, k_wing_guide_recons_rle,  k_wing_guide_recons_rle),
    WING_SINGLE("ABOUT.PIC",    0, k_wing_guide_about0_rle,  k_wing_guide_about0_rle),
    WING_RANGE ("ABOUT.PIC", 1, 20, k_wing_guide_dark_rle,   k_wing_guide_dark_rle),
    WING_RANGE ("TYPES.PIC", 0,  6, k_wing_guide_dark_rle,   k_wing_guide_dark_rle),
    WING_RANGE ("EVOL.PIC",  0,  1, k_wing_guide_dark_rle,   k_wing_guide_dark_rle),
};

static const WideWingEntry *g_active_entry;
static const WideWingEntry *g_decoded_entry;
static const WideWingEntry *g_slot_entry[2];
static int g_load_slot = -1;
static int g_cur_slot = 0;
static uint8_t g_left_wing[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_right_wing[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_page_left[2][WIDE_WING_W * WIDE_WING_H];
static uint8_t g_page_right[2][WIDE_WING_W * WIDE_WING_H];
static uint8_t g_cursor_left[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_cursor_right[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_cursor_mask_left[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_cursor_mask_right[WIDE_WING_W * WIDE_WING_H];
static int g_drawing_cursor;

static void decode_packbits(uint8_t *dst, size_t dst_len,
                            const uint8_t *src, size_t src_len)
{
    size_t si = 0, di = 0;
    while (si < src_len && di < dst_len) {
        uint8_t b = src[si++];
        if (b & 0x80u) {
            size_t cnt = (size_t)((uint8_t)(256u - b)) + 1u;
            if (si >= src_len) break;
            uint8_t val = src[si++];
            if (cnt > dst_len - di) cnt = dst_len - di;
            memset(dst + di, val, cnt);
            di += cnt;
        } else {
            size_t cnt = (size_t)b + 1u;
            if (cnt > src_len - si) cnt = src_len - si;
            if (cnt > dst_len - di) cnt = dst_len - di;
            memcpy(dst + di, src + si, cnt);
            si += cnt;
            di += cnt;
        }
    }
    if (di < dst_len)
        memset(dst + di, 0, dst_len - di);
}

static const char *base_name(const char *path)
{
    const char *p = path;
    for (const char *s = path; *s; s++) {
        if (*s == '/' || *s == '\\') p = s + 1;
    }
    return p;
}

static int eq_ci(const char *a, const char *b)
{
    while (*a && *b) {
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

void wide_wings_reset_page(int page)
{
    if ((unsigned)page > 1u || !g_active_entry) return;
    memcpy(g_page_left[page],  g_left_wing,  sizeof(g_left_wing));
    memcpy(g_page_right[page], g_right_wing, sizeof(g_right_wing));
}

static void activate_entry(const WideWingEntry *found,
                           const char *path, uint16_t index)
{
    if (found && found != g_decoded_entry) {
        decode_packbits(g_left_wing,  sizeof(g_left_wing),
                        found->left_rle,  found->left_len);
        decode_packbits(g_right_wing, sizeof(g_right_wing),
                        found->right_rle, found->right_len);
        g_decoded_entry = found;
    }
    if (found != g_active_entry) {
        g_active_entry = found;
        if (found) {
            wide_wings_reset_page(0);
            wide_wings_reset_page(1);
            fprintf(stderr, "[wings] active: %s[%u]\n",
                    found->pic_name, (unsigned)(path ? index : found->index_min));
        } else {
            fprintf(stderr, "[wings] cleared (%s[%u])\n",
                    path ? base_name(path) : "", (unsigned)index);
        }
        vga_refresh_viewport();
    } else if (found) {
        /* Same winged picture reloaded: start with fresh wing backdrops. */
        wide_wings_reset_page(0);
        wide_wings_reset_page(1);
    }
}

void wide_wings_set_load_slot(int slot)
{
    g_load_slot = (slot == 0 || slot == 1) ? slot : -1;
}

void wide_wings_on_picture(const char *path, uint16_t index)
{
    const WideWingEntry *found = NULL;
    if (path && *path) {
        const char *bn = base_name(path);
        for (size_t i = 0; i < sizeof(k_wings) / sizeof(k_wings[0]); i++) {
            if (index >= k_wings[i].index_min && index <= k_wings[i].index_max && eq_ci(bn, k_wings[i].pic_name)) {
                found = &k_wings[i];
                break;
            }
        }
    }
    if (g_load_slot == 0 || g_load_slot == 1) {
        g_slot_entry[g_load_slot] = found;
        if (g_load_slot == g_cur_slot)
            activate_entry(found, path, index);
    } else {
        g_slot_entry[0] = found;
        g_slot_entry[1] = found;
        g_cur_slot = 0;
        activate_entry(found, path, index);
    }
}

void wide_wings_sync_scroll(int scroll_x)
{
    if (vga_is_wide_screen()) return;
    int slot = (scroll_x >= VGA_MIN_W) ? 1 : 0;
    g_cur_slot = slot;
    const WideWingEntry *target = g_slot_entry[slot];
    if (target != g_active_entry)
        activate_entry(target, NULL, 0);
}

void wide_wings_clear(void)
{
    g_slot_entry[0] = NULL;
    g_slot_entry[1] = NULL;
    g_cur_slot = 0;
    g_load_slot = -1;
    if (g_active_entry != NULL) {
        g_active_entry = NULL;
        vga_refresh_viewport();
    }
}

int wide_wings_active(void)
{
    return g_active_entry != NULL && settings_wide() && !vga_is_wide_screen();
}

int wide_wings_margin(void)
{
    if (!wide_wings_active()) return 0;
    int pw = vga_present_width();
    if (pw <= VGA_MIN_W) return 0;
    if (pw > VGA_MAX_W) pw = VGA_MAX_W;
    int m = (pw - VGA_MIN_W) / 2;
    if (m > WIDE_WING_W) m = WIDE_WING_W;
    return m;
}

int wide_wings_clip_guest_rect(uint16_t *x, uint16_t *w)
{
    if (!x || !w || !wide_wings_active()) return 1;
    int sx = (int16_t)*x;
    int sw = (int16_t)*w;
    if (sx < 0) {
        sw += sx;
        sx = 0;
    }
    if (sx >= VGA_MIN_W || sw <= 0) return 0;
    if (sx + sw > VGA_MIN_W) sw = VGA_MIN_W - sx;
    if (sw <= 0) return 0;
    *x = (uint16_t)sx;
    *w = (uint16_t)sw;
    return 1;
}

void wide_wings_clear_cursor_overlay(void)
{
    memset(g_cursor_mask_left, 0, sizeof g_cursor_mask_left);
    memset(g_cursor_mask_right, 0, sizeof g_cursor_mask_right);
}

void wide_wings_begin_cursor_draw(void)
{
    wide_wings_clear_cursor_overlay();
    g_drawing_cursor = 1;
}

void wide_wings_end_cursor_draw(void)
{
    g_drawing_cursor = 0;
}

int wide_wings_drawing_cursor(void)
{
    return g_drawing_cursor;
}

void wide_wings_draw_rle_sprite(const CPU *cpu, int page,
                                uint16_t width,
                                uint16_t cmd_seg, uint16_t cmd_off,
                                uint16_t pix_seg, uint16_t pix_off,
                                int16_t x, int16_t y, int mirror,
                                int16_t clip_left, int16_t clip_right,
                                int16_t clip_top, int16_t clip_bottom)
{
    if (!cpu || !cpu->mem || (unsigned)page > 1u || !g_active_entry) return;

    int allow_left  = (clip_left <= 0);
    int allow_right = (clip_right >= VGA_MIN_W - 1);
    if (!allow_left && !allow_right) return;

    int min_row = clip_top > 0 ? (int)clip_top : 0;
    int max_row = clip_bottom < (VGA_H - 1) ? (int)clip_bottom : (VGA_H - 1);
    if (min_row > max_row) return;

    uint8_t *left_buf  = g_drawing_cursor ? g_cursor_left  : g_page_left[page];
    uint8_t *right_buf = g_drawing_cursor ? g_cursor_right : g_page_right[page];
    uint8_t *left_mask  = g_drawing_cursor ? g_cursor_mask_left  : NULL;
    uint8_t *right_mask = g_drawing_cursor ? g_cursor_mask_right : NULL;
    int row = (int)y;
    int col = 0;
    int x_base = mirror ? ((int)x + (int)width - 1) : (int)x;

    uint32_t cmd_lin = ((uint32_t)cmd_seg << 4) + (uint32_t)cmd_off;
    uint32_t pix_lin = ((uint32_t)pix_seg << 4) + (uint32_t)pix_off;

    for (unsigned guard = 0; guard < 0x10000u; guard++) {
        uint8_t cmd = cpu->mem[(cmd_lin++) & 0xFFFFFu];
        if (cmd == 0) break;
        if (cmd & 0x80u) {
            row++;
            col = 0;
            if (row > max_row) break;
        }
        int cnt = (int)(cmd & 0x3Fu);
        if (!(cmd & 0x40u)) {
            col += cnt;
            continue;
        }
        if (row < min_row) {
            pix_lin += (uint32_t)cnt;
            col += cnt;
            continue;
        }
        uint8_t *lrow = left_buf  + (size_t)row * WIDE_WING_W;
        uint8_t *rrow = right_buf + (size_t)row * WIDE_WING_W;
        for (int i = 0; i < cnt; i++, col++) {
            uint8_t px = cpu->mem[(pix_lin++) & 0xFFFFFu];
            int sx = mirror ? (x_base - col) : (x_base + col);
            if (sx < 0) {
                if (allow_left) {
                    int lx = WIDE_WING_W + sx;
                    if (lx >= 0 && lx < WIDE_WING_W) {
                        lrow[lx] = px;
                        if (left_mask)
                            left_mask[(size_t)row * WIDE_WING_W + (size_t)lx] = 1;
                    }
                }
            } else if (sx >= VGA_MIN_W) {
                if (allow_right) {
                    int rx = sx - VGA_MIN_W;
                    if (rx >= 0 && rx < WIDE_WING_W) {
                        rrow[rx] = px;
                        if (right_mask)
                            right_mask[(size_t)row * WIDE_WING_W + (size_t)rx] = 1;
                    }
                }
            }
        }
    }
}

void wide_wings_compose(uint8_t *dst, int dst_w, const uint8_t *src320,
                        int active_page)
{
    if (!dst || !src320) return;
    if (dst_w <= VGA_MIN_W || !g_active_entry) {
        memcpy(dst, src320, (size_t)VGA_MIN_W * VGA_H);
        return;
    }
    if (dst_w > VGA_MAX_W) dst_w = VGA_MAX_W;
    int p = (active_page & 1);
    const uint8_t *left_src  = g_page_left[p];
    const uint8_t *right_src = g_page_right[p];

    int x_off = (dst_w - VGA_MIN_W) / 2;
    int right_w = dst_w - x_off - VGA_MIN_W;
    if (x_off > WIDE_WING_W) x_off = WIDE_WING_W;
    if (right_w > WIDE_WING_W) right_w = WIDE_WING_W;
    int left_src_x = WIDE_WING_W - x_off;

    for (int y = 0; y < VGA_H; y++) {
        uint8_t *row = dst + (size_t)y * (size_t)dst_w;
        if (x_off > 0) {
            memcpy(row,
                   left_src + (size_t)y * WIDE_WING_W + (size_t)left_src_x,
                   (size_t)x_off);
        }
        memcpy(row + x_off,
               src320 + (size_t)y * VGA_MIN_W,
               (size_t)VGA_MIN_W);
        if (right_w > 0) {
            memcpy(row + x_off + VGA_MIN_W,
                   right_src + (size_t)y * WIDE_WING_W,
                   (size_t)right_w);
        }
        if (x_off > 0) {
            const uint8_t *mask = g_cursor_mask_left + (size_t)y * WIDE_WING_W + (size_t)left_src_x;
            const uint8_t *pix  = g_cursor_left + (size_t)y * WIDE_WING_W + (size_t)left_src_x;
            for (int x = 0; x < x_off; x++)
                if (mask[x]) row[x] = pix[x];
        }
        if (right_w > 0) {
            const uint8_t *mask = g_cursor_mask_right + (size_t)y * WIDE_WING_W;
            const uint8_t *pix  = g_cursor_right + (size_t)y * WIDE_WING_W;
            uint8_t *dst_right = row + x_off + VGA_MIN_W;
            for (int x = 0; x < right_w; x++)
                if (mask[x]) dst_right[x] = pix[x];
        }
    }
}

/* Off-screen left threshold: stationary edge-mounted sprites (e.g. Title dinos
 * at x = -18..-9) sit partially on-screen, whereas parked off-screen actors
 * (e.g. Mall vehicles at x = -70) sit completely off the left 4:3 edge. */
#define WIDE_ACT_OFFSCREEN_LEFT (-40)

int16_t wide_wings_act_set_x(int16_t x)
{
    int m = wide_wings_margin();
    if (m <= 0) return x;
    if (x >= VGA_MIN_W) return (int16_t)(x + m);
    if (x <= WIDE_ACT_OFFSCREEN_LEFT) return (int16_t)(x - m);
    return x;
}

int16_t wide_wings_act_on_set_vx(int8_t old_vx, int8_t new_vx, int16_t cur_x)
{
    int m = wide_wings_margin();
    if (m <= 0 || old_vx != 0 || new_vx == 0) return cur_x;
    if (new_vx > 0 && cur_x <= 0 && cur_x > WIDE_ACT_OFFSCREEN_LEFT)
        return (int16_t)(cur_x - m);
    if (new_vx < 0 && cur_x >= VGA_MIN_W - 1 && cur_x < VGA_MIN_W)
        return (int16_t)(cur_x + m);
    return cur_x;
}

int16_t wide_wings_act_target_x(uint8_t wait_op, int16_t tx)
{
    int m = wide_wings_margin();
    if (m <= 0) return tx;
    switch (wait_op) {
    case 0x4A: /* x < tx */
    case 0xB4: /* x < tx || y < ty */
    case 0xB5: /* x < tx && y < ty */
        if (tx <= 0) return (int16_t)(tx - m);
        break;
    case 0x4B: /* x > tx */
    case 0xB6: /* x > tx || y > ty */
    case 0xB7: /* x > tx && y > ty */
        if (tx >= VGA_MIN_W - 1) return (int16_t)(tx + m);
        break;
    case 0xB1: /* x == tx || y == ty */
    case 0xB2: /* x == tx && y == ty */
        if (tx <= 0) return (int16_t)(tx - m);
        if (tx >= VGA_MIN_W - 1) return (int16_t)(tx + m);
        break;
    default:
        break;
    }
    return tx;
}
