/* wide_wings.c - see wide_wings.h. */
#include "wide_wings.h"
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

typedef struct {
    const char    *pic_name;
    uint16_t       index;
    const uint8_t *left_rle;
    size_t         left_len;
    const uint8_t *right_rle;
    size_t         right_len;
} WideWingEntry;

static const WideWingEntry k_wings[] = {
    {
        "CREDITS.PIC", 2,
        k_wing_title_left_rle,  sizeof(k_wing_title_left_rle),
        k_wing_title_right_rle, sizeof(k_wing_title_right_rle),
    },
    {
        "MALL.PIC", 0,
        k_wing_mall_left_rle,  sizeof(k_wing_mall_left_rle),
        k_wing_mall_right_rle, sizeof(k_wing_mall_right_rle),
    },
    {
        "OFFICE.PIC", 0,
        k_wing_office_left_rle,  sizeof(k_wing_office_left_rle),
        k_wing_office_right_rle, sizeof(k_wing_office_right_rle),
    },
    {
        "OFFICE.PIC", 10,
        k_wing_bank_left_rle,  sizeof(k_wing_bank_left_rle),
        k_wing_bank_right_rle, sizeof(k_wing_bank_right_rle),
    },
    {
        "STORE.PIC", 0,
        k_wing_store_left_rle,  sizeof(k_wing_store_left_rle),
        k_wing_store_right_rle, sizeof(k_wing_store_right_rle),
    },
    {
        "DINER.PIC", 0,
        k_wing_diner_left_rle,  sizeof(k_wing_diner_left_rle),
        k_wing_diner_right_rle, sizeof(k_wing_diner_right_rle),
    },
    {
        "REALEST.PIC", 0,
        k_wing_realest_left_rle,  sizeof(k_wing_realest_left_rle),
        k_wing_realest_right_rle, sizeof(k_wing_realest_right_rle),
    },
    {
        "EMPOFF.PIC", 0,
        k_wing_empoff0_left_rle,  sizeof(k_wing_empoff0_left_rle),
        k_wing_empoff0_right_rle, sizeof(k_wing_empoff0_right_rle),
    },
    {
        "EMPOFF.PIC", 1,
        k_wing_empoff1_left_rle,  sizeof(k_wing_empoff1_left_rle),
        k_wing_empoff1_right_rle, sizeof(k_wing_empoff1_right_rle),
    },
};

static const WideWingEntry *g_active_entry;
static const WideWingEntry *g_decoded_entry;
static uint8_t g_left_wing[WIDE_WING_W * WIDE_WING_H];
static uint8_t g_right_wing[WIDE_WING_W * WIDE_WING_H];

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

void wide_wings_on_picture(const char *path, uint16_t index)
{
    const WideWingEntry *found = NULL;
    if (path && *path) {
        const char *bn = base_name(path);
        for (size_t i = 0; i < sizeof(k_wings) / sizeof(k_wings[0]); i++) {
            if (k_wings[i].index == index && eq_ci(bn, k_wings[i].pic_name)) {
                found = &k_wings[i];
                break;
            }
        }
    }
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
            fprintf(stderr, "[wings] active: %s[%u]\n", found->pic_name, (unsigned)found->index);
        } else {
            fprintf(stderr, "[wings] cleared (%s[%u])\n", path ? base_name(path) : "", (unsigned)index);
        }
        vga_refresh_viewport();
    }
}

void wide_wings_clear(void)
{
    if (g_active_entry != NULL) {
        g_active_entry = NULL;
        vga_refresh_viewport();
    }
}

int wide_wings_active(void)
{
    return g_active_entry != NULL && settings_wide() && !vga_is_wide_screen();
}

void wide_wings_compose(uint8_t *dst, int dst_w, const uint8_t *src320)
{
    if (!dst || !src320) return;
    if (dst_w <= VGA_MIN_W || !g_active_entry) {
        memcpy(dst, src320, (size_t)VGA_MIN_W * VGA_H);
        return;
    }
    if (dst_w > VGA_MAX_W) dst_w = VGA_MAX_W;
    int x_off = (dst_w - VGA_MIN_W) / 2;
    int right_w = dst_w - x_off - VGA_MIN_W;
    if (x_off > WIDE_WING_W) x_off = WIDE_WING_W;
    if (right_w > WIDE_WING_W) right_w = WIDE_WING_W;
    int left_src_x = WIDE_WING_W - x_off;

    for (int y = 0; y < VGA_H; y++) {
        uint8_t *row = dst + (size_t)y * (size_t)dst_w;
        if (x_off > 0) {
            memcpy(row,
                   g_left_wing + (size_t)y * WIDE_WING_W + (size_t)left_src_x,
                   (size_t)x_off);
        }
        memcpy(row + x_off,
               src320 + (size_t)y * VGA_MIN_W,
               (size_t)VGA_MIN_W);
        if (right_w > 0) {
            memcpy(row + x_off + VGA_MIN_W,
                   g_right_wing + (size_t)y * WIDE_WING_W,
                   (size_t)right_w);
        }
    }
}
