#include "multi_dino.h"
#include "settings.h"
#include "gen/recomp_all.h"

#include <string.h>

/*
 * Multi-dinosaur pen rendering (port enhancement, gated on settings_enhanced()).
 *
 * Original DOS caps the park dinosaur actor table at 10 entries (ds:0xA5FA,
 * 0x40 bytes each; draw-order pointer table at ds:0xA87A), spawning at most
 * one actor per pen in setup_park_screen (fn_17777) regardless of the pen's
 * dinosaur count at ds:0x4394 + pen * 0x14.
 *
 * When Enhancements are on, we maintain up to MULTI_DINO_MAX_EXTRA additional
 * 0x40-byte actor structs per pen in host memory and temporarily swap each
 * extra actor into the pen's primary DGROUP actor slot when invoking its
 * lifted 16-bit species behavior callback. That uses zero extra guest RAM or
 * hotspot slots, preserves back-to-front depth sorting within each pen along
 * its diagonal ground curve, and expands the pen's single hotspot rect to the
 * union of all dinosaurs in that pen.
 */

#define SEG_13C5            0x13C5
#define NUM_PENS            10
#define ACTOR_SIZE          0x40
#define MULTI_DINO_MAX_EXTRA 15

#define DG_SCROLL           0x3DEE
#define DG_PEN_BOUNDS       0x42E2  /* 10 x 0x10: x_left, y_left, x_right, y_right, hnd, ptr */
#define DG_PEN_BASE         0x4384  /* 10 x 0x14 */
#define DG_PEN_DEF_X        0x438A
#define DG_PEN5_GROUND_Y    0x438C
#define DG_PEN_DINO_COUNT   0x4394
#define DG_HOTSPOTS         0x95FD  /* 30 x 0x10 */
#define DG_STATIC_SPRITES   0xA4E0  /* 10 x 0x19 */
#define DG_ACT_HANDLES      0xA5DA  /* 10 x 0x02 */

typedef struct {
    uint8_t  bytes[ACTOR_SIZE];
    int16_t  home_x;
    int16_t  foot_y;
    uint8_t  drawn_before;
} ExtraDino;

typedef struct {
    int       valid;
    int       count;
    int16_t   species;
    ExtraDino dinos[MULTI_DINO_MAX_EXTRA];
    int       order[MULTI_DINO_MAX_EXTRA];
} PenExtras;

static PenExtras g_pens[NUM_PENS];

typedef struct {
    uint16_t ax, bx, cx, dx, si, di, es, flags;
} SavedRegs;

static SavedRegs save_regs(const CPU *cpu)
{
    SavedRegs r;
    r.ax = cpu->ax; r.bx = cpu->bx; r.cx = cpu->cx; r.dx = cpu->dx;
    r.si = cpu->si; r.di = cpu->di; r.es = cpu->es; r.flags = cpu->flags;
    return r;
}

static void restore_regs(CPU *cpu, SavedRegs r)
{
    cpu->ax = r.ax; cpu->bx = r.bx; cpu->cx = r.cx; cpu->dx = r.dx;
    cpu->si = r.si; cpu->di = r.di; cpu->es = r.es; cpu->flags = r.flags;
}

static uint16_t rd16(const uint8_t *buf, uint16_t off)
{
    return (uint16_t)((uint16_t)buf[off] | ((uint16_t)buf[off + 1] << 8));
}

static void wr16(uint8_t *buf, uint16_t off, uint16_t val)
{
    buf[off]     = (uint8_t)(val & 0xFF);
    buf[off + 1] = (uint8_t)(val >> 8);
}

static void read_guest_actor(CPU *cpu, uint16_t seg, uint16_t off, uint8_t out[ACTOR_SIZE])
{
    for (uint16_t i = 0; i < ACTOR_SIZE; i++)
        out[i] = mem_read8(cpu, seg, (uint16_t)(off + i));
}

static void write_guest_actor(CPU *cpu, uint16_t seg, uint16_t off, const uint8_t in[ACTOR_SIZE])
{
    for (uint16_t i = 0; i < ACTOR_SIZE; i++)
        mem_write8(cpu, seg, (uint16_t)(off + i), in[i]);
}

static void call_set_act(CPU *cpu, uint16_t act_handle)
{
    push16(cpu, act_handle);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn_0DBF1(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 2);
}

static void call_draw_anim_sprite(CPU *cpu, uint16_t frame_id, int16_t wx, int16_t wy, uint16_t flip)
{
    push16(cpu, flip);
    push16(cpu, (uint16_t)wy);
    push16(cpu, (uint16_t)wx);
    push16(cpu, 3);
    push16(cpu, frame_id);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn_0C392(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10);
}

static void call_draw_static_sprite(CPU *cpu, uint16_t pen_idx, int16_t wx, int16_t wy, uint16_t flip)
{
    uint16_t spr_off = (uint16_t)(DG_STATIC_SPRITES + pen_idx * 0x19);
    uint16_t scroll  = mem_read16(cpu, cpu->ds, DG_SCROLL);
    uint16_t spr_w   = mem_read16(cpu, cpu->ds, spr_off);
    uint16_t spr_h   = mem_read8(cpu, cpu->ds, (uint16_t)(spr_off + 2));

    push16(cpu, flip);
    push16(cpu, (uint16_t)wy);
    push16(cpu, (uint16_t)(wx - (int16_t)scroll));
    push16(cpu, 3);
    push16(cpu, cpu->ds);
    push16(cpu, spr_off);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn_10606(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 12);

    push16(cpu, spr_h);
    push16(cpu, spr_w);
    push16(cpu, (uint16_t)wy);
    push16(cpu, (uint16_t)wx);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn_0C434(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}

static void call_behavior_cb(CPU *cpu, uint16_t actor_seg, uint16_t actor_off,
                             uint16_t bounds_off)
{
    uint16_t cb_off = mem_read16(cpu, actor_seg, (uint16_t)(actor_off + 0x3C));
    uint16_t cb_seg = mem_read16(cpu, actor_seg, (uint16_t)(actor_off + 0x3E));
    if (cb_seg == 0 && cb_off == 0)
        return;
    push16(cpu, cpu->ds);
    push16(cpu, bounds_off);
    push16(cpu, actor_seg);
    push16(cpu, actor_off);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, cb_seg, cb_off);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}

static int16_t compute_actor_y(CPU *cpu, uint16_t pen_idx, int16_t x, int16_t height)
{
    if (pen_idx == 5) {
        int16_t gy = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_PEN5_GROUND_Y + pen_idx * 0x14));
        return (int16_t)(gy - height);
    }
    uint16_t b_off  = (uint16_t)(DG_PEN_BOUNDS + pen_idx * 0x10);
    int16_t  x_left = (int16_t)mem_read16(cpu, cpu->ds, b_off);
    int16_t  x_right = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(b_off + 4));
    uint16_t yt_off = mem_read16(cpu, cpu->ds, (uint16_t)(b_off + 0x0C));
    uint16_t yt_seg = mem_read16(cpu, cpu->ds, (uint16_t)(b_off + 0x0E));
    int16_t  cx = x;
    if (cx < x_left) cx = x_left;
    if (cx > x_right) cx = x_right;
    int16_t gy = (int16_t)mem_read16(cpu, yt_seg, (uint16_t)(yt_off + (uint16_t)(cx - x_left) * 2));
    return (int16_t)(gy - height);
}

static void init_pen_extras(CPU *cpu, uint16_t pen_idx, uint16_t primary_seg,
                            uint16_t primary_off, int desired, int16_t species)
{
    PenExtras *pe = &g_pens[pen_idx];
    uint8_t saved_primary[ACTOR_SIZE];
    read_guest_actor(cpu, primary_seg, primary_off, saved_primary);

    uint16_t b_off   = (uint16_t)(DG_PEN_BOUNDS + pen_idx * 0x10);
    int16_t  x_left  = (int16_t)mem_read16(cpu, cpu->ds, b_off);
    int16_t  x_right = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(b_off + 4));
    int16_t  primary_x = (int16_t)rd16(saved_primary, 0x08);
    int16_t  primary_w = (int16_t)rd16(saved_primary, 0x16);
    int16_t  primary_h = (int16_t)rd16(saved_primary, 0x18);

    int16_t x_min = x_left;
    int16_t x_max = x_right;
    /* Pen 5 extends past the 640px world right edge (592..690); keep placed
     * dinosaurs inside the visible world. */
    if (pen_idx == 5 && x_max > 630 && x_min < 630)
        x_max = 630;

    int total = desired + 1;
    int16_t slots[MULTI_DINO_MAX_EXTRA + 1];
    int skip_idx = 0;
    int best_dist = 0x7FFF;
    for (int i = 0; i < total; i++) {
        int32_t sx = (int32_t)x_min + ((int32_t)(x_max - x_min) * (2 * i + 1)) / (2 * total);
        slots[i] = (int16_t)sx;
        int dist = (int)slots[i] - (int)primary_x;
        if (dist < 0) dist = -dist;
        if (dist < best_dist) {
            best_dist = dist;
            skip_idx = i;
        }
    }

    pe->valid   = 1;
    pe->count   = desired;
    pe->species = species;

    for (int k = 0; k < desired; k++) {
        ExtraDino *ed = &pe->dinos[k];
        int slot_idx = (k < skip_idx) ? k : (k + 1);
        memcpy(ed->bytes, saved_primary, ACTOR_SIZE);

        /* Reset per-actor dynamic state to match fn_13F47 before callback init. */
        wr16(ed->bytes, 0x02, 0);      /* anim_frame_idx */
        wr16(ed->bytes, 0x04, 0);      /* aux_frame_idx */
        wr16(ed->bytes, 0x06, 1);      /* state = 1 */
        wr16(ed->bytes, 0x1C, 0xFFFF); /* behavior state = -1 (init) */
        wr16(ed->bytes, 0x28, 0);      /* idle_timer */

        write_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
        call_behavior_cb(cpu, primary_seg, primary_off, b_off);
        read_guest_actor(cpu, primary_seg, primary_off, ed->bytes);

        /* Preserve valid sprite dimensions if static sprite was already freed. */
        if (rd16(ed->bytes, 0x16) == 0 && primary_w > 0)
            wr16(ed->bytes, 0x16, (uint16_t)primary_w);
        if (rd16(ed->bytes, 0x18) == 0 && primary_h > 0)
            wr16(ed->bytes, 0x18, (uint16_t)primary_h);

        int16_t w  = (int16_t)rd16(ed->bytes, 0x16);
        int16_t h  = (int16_t)rd16(ed->bytes, 0x18);
        int16_t vx = (int16_t)rd16(ed->bytes, 0x10);
        int16_t hx = slots[slot_idx];

        if (vx != 0) {
            int16_t walk_max = (int16_t)(x_right - w);
            if (walk_max < x_left) walk_max = x_left;
            if (hx < x_left) hx = x_left;
            if (hx > walk_max) hx = walk_max;
        }
        ed->home_x = hx;
        wr16(ed->bytes, 0x08, (uint16_t)hx);

        /* Match fn_13F47 facing rule for pen 5; otherwise alternate facing on
         * stationary species so the herd looks natural rather than cloned. */
        if (pen_idx == 5 && rd16(ed->bytes, 0x06) == 1) {
            wr16(ed->bytes, 0x1A, 1);
            if (vx > 0)
                wr16(ed->bytes, 0x10, (uint16_t)(-vx));
        } else if (vx == 0) {
            wr16(ed->bytes, 0x1A, (uint16_t)((k & 1) ? 0 : 1));
        } else {
            wr16(ed->bytes, 0x1A, 0);
        }

        /* Stagger animation phase so dinosaurs in a pen don't move in lockstep. */
        wr16(ed->bytes, 0x28, (uint16_t)((k + 1) * 11));

        int16_t y = compute_actor_y(cpu, pen_idx, hx, h);
        wr16(ed->bytes, 0x0A, (uint16_t)y);
        ed->foot_y = (int16_t)(y + h);
        ed->drawn_before = 0;
        pe->order[k] = k;
    }

    write_guest_actor(cpu, primary_seg, primary_off, saved_primary);
}

static void tick_extra_dino(CPU *cpu, uint16_t pen_idx, uint16_t primary_seg,
                            uint16_t primary_off, ExtraDino *ed, uint16_t act_handle)
{
    uint16_t b_off   = (uint16_t)(DG_PEN_BOUNDS + pen_idx * 0x10);
    int16_t  x_left  = (int16_t)mem_read16(cpu, cpu->ds, b_off);
    int16_t  x_right = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(b_off + 4));
    int16_t  def_x   = (pen_idx == 5)
        ? x_left
        : (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_PEN_DEF_X + pen_idx * 0x14));

    if (act_handle == 0) {
        int16_t x = (int16_t)rd16(ed->bytes, 0x08);
        int16_t h = (int16_t)rd16(ed->bytes, 0x18);
        int16_t y = compute_actor_y(cpu, pen_idx, x, h);
        wr16(ed->bytes, 0x0A, (uint16_t)y);
        ed->foot_y = (int16_t)(y + h);
        return;
    }

    int16_t prev_x = (int16_t)rd16(ed->bytes, 0x08);
    write_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
    call_behavior_cb(cpu, primary_seg, primary_off, b_off);
    read_guest_actor(cpu, primary_seg, primary_off, ed->bytes);

    /* If a species callback called fn_170D0 mid-animation to reset X to def_x,
     * keep this extra dinosaur in its own home_x slot instead. */
    int16_t cur_x = (int16_t)rd16(ed->bytes, 0x08);
    if (cur_x == def_x && prev_x != def_x)
        wr16(ed->bytes, 0x08, (uint16_t)ed->home_x);

    uint16_t idle = rd16(ed->bytes, 0x28);
    if (idle == 0) {
        int16_t vx    = (int16_t)rd16(ed->bytes, 0x10);
        uint16_t st   = rd16(ed->bytes, 0x06);
        uint16_t ftim = rd16(ed->bytes, 0x22);
        if (pen_idx != 5 || (vx == 0 && st == 1)) {
            ftim = (uint16_t)(ftim - 1);
            wr16(ed->bytes, 0x22, ftim);
        }
        if (ftim == 0) {
            wr16(ed->bytes, 0x22, rd16(ed->bytes, 0x20)); /* reload frame_delay */
            uint16_t fidx = (uint16_t)(rd16(ed->bytes, 0x02) + 1);
            uint16_t mcnt = (uint16_t)(rd16(ed->bytes, 0x26) + 1);
            wr16(ed->bytes, 0x02, fidx);
            wr16(ed->bytes, 0x26, mcnt);

            uint16_t fl_off = rd16(ed->bytes, 0x34);
            uint16_t fl_seg = rd16(ed->bytes, 0x36);
            if ((int16_t)mem_read16(cpu, fl_seg, (uint16_t)(fl_off + fidx * 2)) == -1) {
                int16_t px2 = (int16_t)rd16(ed->bytes, 0x08);
                write_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
                call_behavior_cb(cpu, primary_seg, primary_off, b_off);
                read_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
                if ((int16_t)rd16(ed->bytes, 0x08) == def_x && px2 != def_x)
                    wr16(ed->bytes, 0x08, (uint16_t)ed->home_x);
                wr16(ed->bytes, 0x02, 0);
            }

            if ((int16_t)rd16(ed->bytes, 0x24) <= (int16_t)rd16(ed->bytes, 0x26)) {
                vx = (int16_t)rd16(ed->bytes, 0x10);
                if (vx != 0) {
                    int16_t x = (int16_t)((int16_t)rd16(ed->bytes, 0x08) + vx);
                    int16_t w = (int16_t)rd16(ed->bytes, 0x16);
                    wr16(ed->bytes, 0x08, (uint16_t)x);
                    if (x_left < x) {
                        if (x_right < x + w) {
                            int16_t clamped = (int16_t)(x_right - w);
                            if (clamped < x_left) clamped = x_left;
                            wr16(ed->bytes, 0x08, (uint16_t)clamped);
                            uint16_t fl2_off = rd16(ed->bytes, 0x34);
                            uint16_t fl2_seg = rd16(ed->bytes, 0x36);
                            uint16_t fi2 = rd16(ed->bytes, 0x02);
                            while ((int16_t)mem_read16(cpu, fl2_seg, (uint16_t)(fl2_off + fi2 * 2)) != -1)
                                fi2++;
                            wr16(ed->bytes, 0x02, fi2);
                            write_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
                            call_behavior_cb(cpu, primary_seg, primary_off, b_off);
                            read_guest_actor(cpu, primary_seg, primary_off, ed->bytes);
                            wr16(ed->bytes, 0x02, 0);
                        } else {
                            int16_t aux_dx = (int16_t)((int16_t)rd16(ed->bytes, 0x0C) + vx);
                            wr16(ed->bytes, 0x0C, (uint16_t)aux_dx);
                        }
                    } else {
                        wr16(ed->bytes, 0x08, (uint16_t)x_left);
                    }
                }
                wr16(ed->bytes, 0x26, 0);
            }
        }
    } else {
        wr16(ed->bytes, 0x28, (uint16_t)(idle - 1));
    }

    int16_t x = (int16_t)rd16(ed->bytes, 0x08);
    int16_t h = (int16_t)rd16(ed->bytes, 0x18);
    int16_t y = compute_actor_y(cpu, pen_idx, x, h);
    wr16(ed->bytes, 0x0A, (uint16_t)y);
    ed->foot_y = (int16_t)(y + h);
}

static void draw_extra_dino(CPU *cpu, uint16_t pen_idx, ExtraDino *ed, uint16_t act_handle)
{
    int16_t  x     = (int16_t)rd16(ed->bytes, 0x08);
    int16_t  y     = (int16_t)rd16(ed->bytes, 0x0A);
    int16_t  x_off = (int16_t)rd16(ed->bytes, 0x12);
    int16_t  y_off = (int16_t)rd16(ed->bytes, 0x14);
    uint16_t flip  = rd16(ed->bytes, 0x1A);

    if (act_handle == 0) {
        call_draw_static_sprite(cpu, pen_idx, (int16_t)(x + x_off), (int16_t)(y + y_off), flip);
        return;
    }

    uint16_t fl_off = rd16(ed->bytes, 0x34);
    uint16_t fl_seg = rd16(ed->bytes, 0x36);
    uint16_t fidx   = rd16(ed->bytes, 0x02);
    uint16_t frame  = mem_read16(cpu, fl_seg, (uint16_t)(fl_off + fidx * 2));
    if ((int16_t)frame != -1) {
        call_draw_anim_sprite(cpu, frame, (int16_t)(x + x_off), (int16_t)(y + y_off), flip);
    }

    int16_t state = (int16_t)rd16(ed->bytes, 0x06);
    if (state > 1) {
        int16_t  aux_dx = (int16_t)rd16(ed->bytes, 0x0C);
        int16_t  aux_dy = (int16_t)rd16(ed->bytes, 0x0E);
        uint16_t al_off = rd16(ed->bytes, 0x38);
        uint16_t al_seg = rd16(ed->bytes, 0x3A);
        uint16_t aidx   = rd16(ed->bytes, 0x04);
        uint16_t aframe = mem_read16(cpu, al_seg, (uint16_t)(al_off + aidx * 2));
        if ((int16_t)aframe != -1) {
            call_draw_anim_sprite(cpu, aframe,
                                  (int16_t)(x + aux_dx + x_off),
                                  (int16_t)(y + aux_dy + y_off), flip);
        }
        uint16_t atim = rd16(ed->bytes, 0x2A);
        if (atim == 0)
            wr16(ed->bytes, 0x04, (uint16_t)(aidx + 1));
        else
            wr16(ed->bytes, 0x2A, (uint16_t)(atim - 1));

        if (state == 3) {
            call_draw_anim_sprite(cpu, 0,
                                  (int16_t)(x + x_off + 0x43),
                                  (int16_t)(y + y_off + 0x1B), flip);
        }
    }
}

void multi_dino_reset(void)
{
    memset(g_pens, 0, sizeof(g_pens));
}

void multi_dino_pen_before(CPU *cpu, uint16_t primary_seg, uint16_t primary_off)
{
    if (!settings_enhanced())
        return;

    uint16_t pen_idx = mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x2C));
    if (pen_idx >= NUM_PENS)
        return;

    int16_t dino_count = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_PEN_DINO_COUNT + pen_idx * 0x14));
    if (dino_count <= 1) {
        g_pens[pen_idx].valid = 0;
        g_pens[pen_idx].count = 0;
        return;
    }

    int desired = dino_count - 1;
    if (desired > MULTI_DINO_MAX_EXTRA)
        desired = MULTI_DINO_MAX_EXTRA;

    int16_t species = (int16_t)mem_read16(cpu, primary_seg, primary_off);
    SavedRegs saved = save_regs(cpu);

    PenExtras *pe = &g_pens[pen_idx];
    if (!pe->valid || pe->count != desired || pe->species != species)
        init_pen_extras(cpu, pen_idx, primary_seg, primary_off, desired, species);

    uint16_t act_handle = mem_read16(cpu, cpu->ds, (uint16_t)(DG_ACT_HANDLES + pen_idx * 2));
    if (act_handle != 0)
        call_set_act(cpu, act_handle);

    uint8_t saved_primary[ACTOR_SIZE];
    read_guest_actor(cpu, primary_seg, primary_off, saved_primary);

    for (int k = 0; k < pe->count; k++) {
        tick_extra_dino(cpu, pen_idx, primary_seg, primary_off, &pe->dinos[k], act_handle);
        pe->dinos[k].drawn_before = 0;
        pe->order[k] = k;
    }

    write_guest_actor(cpu, primary_seg, primary_off, saved_primary);

    /* Insertion sort extra dinos back-to-front by foot_y. */
    for (int i = 1; i < pe->count; i++) {
        int idx = pe->order[i];
        int16_t fy = pe->dinos[idx].foot_y;
        int j = i - 1;
        while (j >= 0 && pe->dinos[pe->order[j]].foot_y > fy) {
            pe->order[j + 1] = pe->order[j];
            j--;
        }
        pe->order[j + 1] = idx;
    }

    int16_t primary_y = (int16_t)rd16(saved_primary, 0x0A);
    int16_t primary_h = (int16_t)rd16(saved_primary, 0x18);
    int16_t primary_foot_y = (int16_t)(primary_y + primary_h);

    for (int i = 0; i < pe->count; i++) {
        ExtraDino *ed = &pe->dinos[pe->order[i]];
        if (ed->foot_y < primary_foot_y) {
            draw_extra_dino(cpu, pen_idx, ed, act_handle);
            ed->drawn_before = 1;
        }
    }

    restore_regs(cpu, saved);
}

void multi_dino_pen_after(CPU *cpu, uint16_t primary_seg, uint16_t primary_off)
{
    if (!settings_enhanced())
        return;

    uint16_t pen_idx = mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x2C));
    if (pen_idx >= NUM_PENS)
        return;

    PenExtras *pe = &g_pens[pen_idx];
    if (!pe->valid || pe->count <= 0)
        return;

    SavedRegs saved = save_regs(cpu);

    uint16_t act_handle = mem_read16(cpu, cpu->ds, (uint16_t)(DG_ACT_HANDLES + pen_idx * 2));
    if (act_handle != 0)
        call_set_act(cpu, act_handle);

    for (int i = 0; i < pe->count; i++) {
        ExtraDino *ed = &pe->dinos[pe->order[i]];
        if (!ed->drawn_before)
            draw_extra_dino(cpu, pen_idx, ed, act_handle);
    }

    /* Expand the pen's single hotspot rect to the union of all dinosaurs in
     * this pen so clicking any dinosaur opens the pen's info screen. */
    uint16_t h_idx = mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x32));
    if (h_idx < 30) {
        int16_t px  = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x08));
        int16_t py  = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x0A));
        int16_t pxo = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x12));
        int16_t pyo = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x14));
        int16_t pw  = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x16));
        int16_t ph  = (int16_t)mem_read16(cpu, primary_seg, (uint16_t)(primary_off + 0x18));

        int16_t x1 = (int16_t)(px + pxo);
        int16_t y1 = (int16_t)(py + pyo);
        int16_t x2 = (int16_t)(x1 + pw);
        int16_t y2 = (int16_t)(y1 + ph);

        for (int k = 0; k < pe->count; k++) {
            ExtraDino *ed = &pe->dinos[k];
            int16_t ex1 = (int16_t)((int16_t)rd16(ed->bytes, 0x08) + (int16_t)rd16(ed->bytes, 0x12));
            int16_t ey1 = (int16_t)((int16_t)rd16(ed->bytes, 0x0A) + (int16_t)rd16(ed->bytes, 0x14));
            int16_t ex2 = (int16_t)(ex1 + (int16_t)rd16(ed->bytes, 0x16));
            int16_t ey2 = (int16_t)(ey1 + (int16_t)rd16(ed->bytes, 0x18));
            if (ex1 < x1) x1 = ex1;
            if (ey1 < y1) y1 = ey1;
            if (ex2 > x2) x2 = ex2;
            if (ey2 > y2) y2 = ey2;
        }

        uint16_t h_off = (uint16_t)(DG_HOTSPOTS + h_idx * 0x10);
        mem_write16(cpu, cpu->ds, h_off, (uint16_t)x1);
        mem_write16(cpu, cpu->ds, (uint16_t)(h_off + 2), (uint16_t)y1);
        mem_write16(cpu, cpu->ds, (uint16_t)(h_off + 4), (uint16_t)x2);
        mem_write16(cpu, cpu->ds, (uint16_t)(h_off + 6), (uint16_t)y2);
    }

    restore_regs(cpu, saved);
}
