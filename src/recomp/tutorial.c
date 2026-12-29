/*
 * tutorial.c - optional guided opening tutorial (port behavior).
 *
 * Guided opening choices are derived directly from VARS.DAT and DGROUP:
 *   - Land 0 (Desert): $500/acre (cheapest), 100% peak attendance in Q0
 *     (Jan-Mar, VARS[25]=100), and 0% spoilage for Grass & Flowers
 *     (VARS[53]=0).
 *   - Fence 0 (Wood): $1,000/pen (cheapest; Chain Link $2,500 and Cement
 *     Wall $5,000 leave too little cash for a dinosaur and food).
 *   - Staff 3 (Tour Guide): $900/mo (cheapest employee; having 0 staff
 *     yields 0 visitors, and having a Tour Guide avoids the -10% no-guide
 *     penalty in VARS[84]).
 *   - Species 12 (Ornithomimus): $1,250 (cheapest herbivore, diet=1 plants,
 *     leaving $2,250 for food and operating reserve).
 *   - Food page 1 (Plants), item 1 (Grass & Flowers): $18/unit, feeds
 *     herbivores and has 0% daily decay on Desert land.
 */
#include "tutorial.h"
#include "settings.h"
#include "cpu.h"
#include "gen/recomp_all.h"
#include <string.h>

/* DGROUP addresses (traced from cleaned screen handlers). */
enum {
    DG_STRING_BUF       = 0xA27A, /* far pointer: 256-byte string buffer */
    DG_REPORT_FLAGS     = 0xBFBA, /* byte: bit 0 office, bit 1 park, bit 2 bank */
    DG_OWNED_LAND       = 0x6FAE, /* int16: -1 none, 0 Desert, 1 Plains, 2 Marsh */
    DG_LAND_SEL         = 0xBA96, /* int16: selected land type */
    DG_PEN_FENCE        = 0x438E, /* pen[i] +0x0A, stride 0x14 (-2 unowned, -1 unfenced, 0..2 fenced) */
    DG_PEN_SPECIES      = 0x4392, /* pen[i] +0x0E, stride 0x14 (-1 empty) */
    DG_SAVED_PEN_FENCE  = 0xB926, /* saved pen[i] +0x0A, stride 0x14 */
    DG_SAVED_PEN_SPEC   = 0xB92A, /* saved pen[i] +0x0E, stride 0x14 */
    DG_STAFF_COUNTS     = 0x6F88, /* int16[6] committed staff counts */
    DG_SAVED_STAFF      = 0xB9F6, /* int16[6] working staff counts */
    DG_STAFF_TYPES      = 0x5E63, /* int16 number of staff types (6) */
    DG_FOOD_PLANTS      = 0x6F9A, /* int16[3] plant stock: 0 fungus, 1 grass & flowers, 2 bushes */
    DG_MALL_LOCK_BASE   = 0x5866, /* lock table word[i] at +i*0xA for shops 0..5 */
    DG_MALL_LOCK_COUNT  = 0x589A, /* int16 number of lock entries */
    DG_MALL_REPORT_TYPE = 0x584E, /* int16 speech-bubble target (0..6, or -1 none) */
    DG_STORE_SELL_MODE  = 0x685E, /* int16: DinoMart sell mode (!=0) / Store placing fences */
    DG_FOOD_PAGE        = 0x5EE1, /* int16: 0 meats, 1 plants, 2 seeds */
    DG_FOOD_ITEM        = 0x5EDF, /* int16: 0..2 item on current food page */

    GUIDED_LAND_ID      = 100,    /* Desert (land 0) */
    GUIDED_FENCE_ID     = 0xC9,   /* Wood fence (fence 0, $1000) */
    GUIDED_STAFF_IDX    = 3,      /* Tour Guide ($900) */
    GUIDED_STAFF_ID     = 0x6C,   /* 0x69 + 3 */
    GUIDED_SPECIES_ID   = 112,    /* 100 + 12 = Ornithomimus ($1250) */
    GUIDED_FOOD_PAGE    = 1,      /* Plants */
    GUIDED_FOOD_ITEM    = 1,      /* Grass & Flowers ($18) */

    PEN_COUNT           = 10,
    PEN_STRIDE          = 0x14,
    LOCK_STRIDE         = 0x0A,
    BOX_OK              = 2,
    BOX_CANCEL          = 4
};

static TutorialMode g_mode = TUTORIAL_INACTIVE;
static int g_ready_bubble = 0;

void tutorial_on_new_game(void)
{
    g_mode = TUTORIAL_PENDING;
    g_ready_bubble = 0;
}

void tutorial_on_load(void)
{
    g_mode = TUTORIAL_INACTIVE;
    g_ready_bubble = 0;
}

TutorialMode tutorial_mode(void)
{
    return g_mode;
}

static int guided_active(void)
{
    return settings_tutorial() && g_mode == TUTORIAL_GUIDED;
}

static int count_owned_pens(CPU *cpu, uint16_t base)
{
    int n = 0;
    for (int i = 0; i < PEN_COUNT; i++) {
        int16_t st = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(base + i * PEN_STRIDE));
        if (st > -2) n++;
    }
    return n;
}

static int count_fenced_pens(CPU *cpu)
{
    int n = 0;
    for (int i = 0; i < PEN_COUNT; i++) {
        int16_t st = (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_PEN_FENCE + i * PEN_STRIDE));
        if (st > -1) n++;
    }
    return n;
}

static int count_dinos(CPU *cpu, uint16_t base)
{
    int n = 0;
    for (int i = 0; i < PEN_COUNT; i++) {
        uint16_t sp = mem_read16(cpu, cpu->ds, (uint16_t)(base + i * PEN_STRIDE));
        if (sp != 0xFFFF) n++;
    }
    return n;
}

static int count_staff(CPU *cpu)
{
    int types = (int)(int16_t)mem_read16(cpu, cpu->ds, DG_STAFF_TYPES);
    if (types <= 0 || types > 6) types = 6;
    int total = 0;
    for (int i = 0; i < types; i++)
        total += (int)(int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_STAFF_COUNTS + i * 2));
    return total;
}

TutorialStep tutorial_current_step(CPU *cpu)
{
    if (!cpu || !cpu->mem) return TUT_STEP_LAND;
    if (mem_read16(cpu, cpu->ds, DG_OWNED_LAND) == 0xFFFF ||
        count_owned_pens(cpu, DG_PEN_FENCE) == 0)
        return TUT_STEP_LAND;
    if (count_fenced_pens(cpu) == 0)
        return TUT_STEP_FENCE;
    if (count_staff(cpu) == 0)
        return TUT_STEP_STAFF;
    if (count_dinos(cpu, DG_PEN_SPECIES) == 0)
        return TUT_STEP_DINO;
    if ((int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(DG_FOOD_PLANTS + GUIDED_FOOD_ITEM * 2)) <= 0)
        return TUT_STEP_FOOD;
    return TUT_STEP_READY;
}

/* Copy a C string into the game's STRING_BUF far buffer (up to 255 bytes).
 * Returns 1 if written and outputs seg/off, or 0 if STRING_BUF is unset. */
static int write_string_buf(CPU *cpu, const char *text, uint16_t *out_seg, uint16_t *out_off)
{
    uint16_t off = mem_read16(cpu, cpu->ds, DG_STRING_BUF);
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_STRING_BUF + 2));
    if (!off && !seg) return 0;
    size_t n = strlen(text);
    if (n > 250) n = 250;
    for (size_t i = 0; i < n; i++)
        mem_write8(cpu, seg, (uint16_t)(off + i), (uint8_t)text[i]);
    mem_write8(cpu, seg, (uint16_t)(off + n), 0);
    if (out_seg) *out_seg = seg;
    if (out_off) *out_off = off;
    return 1;
}

/* Invoke show_message_box (fn_13336) with full register save/restore.
 * Returns AX (2 = OK / thumbs up, 4 = Cancel / no). */
static uint16_t show_box(CPU *cpu, const char *text, int two_buttons)
{
    uint16_t seg = 0, off = 0;
    if (!write_string_buf(cpu, text, &seg, &off))
        return BOX_OK;

    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, bp = cpu->bp, sp = cpu->sp;
    uint16_t cs = cpu->cs, ds = cpu->ds, es = cpu->es, ss = cpu->ss;
    uint16_t fs = cpu->fs, gs = cpu->gs, ip = cpu->ip, fl = cpu->flags;
    int dir = cpu->dir;

    push16(cpu, (uint16_t)(two_buttons ? 1 : 0));
    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, seg);
    push16(cpu, off);
    push16(cpu, cs);
    push16(cpu, 0xFFFF);
    fn_13336(cpu);
    uint16_t res = cpu->ax;

    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->bp = bp; cpu->sp = sp;
    cpu->cs = cs; cpu->ds = ds; cpu->es = es; cpu->ss = ss;
    cpu->fs = fs; cpu->gs = gs; cpu->ip = ip; cpu->flags = fl;
    cpu->dir = dir;
    return res;
}

/* Call fn_0BF31(icon_id, enabled) with full register save/restore. */
static void set_icon_enabled(CPU *cpu, uint16_t icon_id, uint16_t enabled)
{
    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, bp = cpu->bp, sp = cpu->sp;
    uint16_t cs = cpu->cs, ds = cpu->ds, es = cpu->es, ss = cpu->ss;
    uint16_t fs = cpu->fs, gs = cpu->gs, ip = cpu->ip, fl = cpu->flags;
    int dir = cpu->dir;

    push16(cpu, enabled);
    push16(cpu, icon_id);
    push16(cpu, cs);
    push16(cpu, 0xFFFF);
    fn_0BF31(cpu);

    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->bp = bp; cpu->sp = sp;
    cpu->cs = cs; cpu->ds = ds; cpu->es = es; cpu->ss = ss;
    cpu->fs = fs; cpu->gs = gs; cpu->ip = ip; cpu->flags = fl;
    cpu->dir = dir;
}

static uint16_t step_to_shop_index(TutorialStep step)
{
    switch (step) {
    case TUT_STEP_LAND:  return 3; /* Real Estate (id 103) */
    case TUT_STEP_FENCE: return 5; /* General Store (id 105) */
    case TUT_STEP_STAFF: return 2; /* Department of Employment (id 102) */
    case TUT_STEP_DINO:  return 1; /* Dino City (id 101) */
    case TUT_STEP_FOOD:  return 0; /* Dino Diner (id 100) */
    default:             return 0xFFFF;
    }
}

static const char *step_mall_prompt(TutorialStep step)
{
    switch (step) {
    case TUT_STEP_LAND:
        return "Step 1: Go to Real Estate (bottom left) and buy 1 plot of Desert ($500).";
    case TUT_STEP_FENCE:
        return "Step 2: Go to General Store (bottom right) and put a Wood fence ($1,000) on your plot.";
    case TUT_STEP_STAFF:
        return "Step 3: Go to Department of Employment (top right) and hire 1 Tour Guide ($900).";
    case TUT_STEP_DINO:
        return "Step 4: Go to Dino City (top middle) and buy 1 Ornithomimus ($1,250).";
    case TUT_STEP_FOOD:
        return "Step 5: Go to Dino Diner (top left), open Plants, and buy Grass & Flowers ($18).";
    default:
        return "Your park is ready! Click the Park icon at the bottom to open.";
    }
}

static const char *step_bubble_text(TutorialStep step)
{
    switch (step) {
    case TUT_STEP_LAND:  return "Step 1: Buy 1 plot of Desert here.";
    case TUT_STEP_FENCE: return "Step 2: Buy a Wood fence here.";
    case TUT_STEP_STAFF: return "Step 3: Hire 1 Tour Guide here.";
    case TUT_STEP_DINO:  return "Step 4: Buy an Ornithomimus here.";
    case TUT_STEP_FOOD:  return "Step 5: Buy Grass & Flowers here.";
    default:             return NULL;
    }
}

static void set_all_locks(CPU *cpu, uint16_t val)
{
    int count = (int)(int16_t)mem_read16(cpu, cpu->ds, DG_MALL_LOCK_COUNT);
    if (count <= 0 || count > 6) count = 6;
    for (int i = 0; i < count; i++)
        mem_write16(cpu, cpu->ds, (uint16_t)(DG_MALL_LOCK_BASE + i * LOCK_STRIDE), val);
}

void tutorial_on_bank_opening(CPU *cpu)
{
    if (!settings_tutorial() || g_mode != TUTORIAL_PENDING)
        return;

    uint16_t ans = show_box(
        cpu,
        "Take the guided opening tutorial?  OK walks you through Desert land, Wood fence, a Tour Guide, an Ornithomimus, and Grass & Flowers.  Cancel skips it and opens all shops.",
        1);

    if (ans == BOX_OK) {
        g_mode = TUTORIAL_GUIDED;
    } else {
        g_mode = TUTORIAL_SKIPPED;
        uint8_t flags = mem_read8(cpu, cpu->ds, DG_REPORT_FLAGS);
        mem_write8(cpu, cpu->ds, DG_REPORT_FLAGS, (uint8_t)(flags | 0x07));
    }
}

void tutorial_on_mall_locks(CPU *cpu)
{
    if (!settings_tutorial() || g_mode == TUTORIAL_INACTIVE || g_mode == TUTORIAL_PENDING)
        return;

    if (g_mode == TUTORIAL_SKIPPED) {
        set_all_locks(cpu, 1);
        return;
    }

    if (g_mode == TUTORIAL_GUIDED) {
        TutorialStep step = tutorial_current_step(cpu);
        if (step == TUT_STEP_READY) {
            set_all_locks(cpu, 1);
            return;
        }
        uint16_t target = step_to_shop_index(step);
        int count = (int)(int16_t)mem_read16(cpu, cpu->ds, DG_MALL_LOCK_COUNT);
        if (count <= 0 || count > 6) count = 6;
        for (int i = 0; i < count; i++)
            mem_write16(cpu, cpu->ds, (uint16_t)(DG_MALL_LOCK_BASE + i * LOCK_STRIDE),
                        (uint16_t)((uint16_t)i == target ? 1 : 0));
    }
}

void tutorial_on_mall_report(CPU *cpu)
{
    if (!settings_tutorial() || g_mode == TUTORIAL_INACTIVE || g_mode == TUTORIAL_PENDING)
        return;

    if (g_mode == TUTORIAL_SKIPPED) {
        mem_write16(cpu, cpu->ds, DG_MALL_REPORT_TYPE, 0xFFFF);
        return;
    }

    if (g_mode == TUTORIAL_GUIDED) {
        TutorialStep step = tutorial_current_step(cpu);
        if (step == TUT_STEP_READY) {
            set_all_locks(cpu, 1);
            /* Mark office hint seen so the bubble points straight to Park. */
            uint8_t flags = mem_read8(cpu, cpu->ds, DG_REPORT_FLAGS);
            mem_write8(cpu, cpu->ds, DG_REPORT_FLAGS, (uint8_t)(flags | 0x01));
            mem_write16(cpu, cpu->ds, DG_MALL_REPORT_TYPE, 6);
            g_mode = TUTORIAL_INACTIVE;
            g_ready_bubble = 1;
            return;
        }
        set_icon_enabled(cpu, 0x0B, 0);
        mem_write16(cpu, cpu->ds, DG_MALL_REPORT_TYPE, step_to_shop_index(step));
    }
}

int tutorial_mall_bubble_text(CPU *cpu)
{
    const char *msg = NULL;
    if (g_ready_bubble) {
        g_ready_bubble = 0;
        msg = "Park ready! Click PARK to open.";
    } else if (guided_active()) {
        msg = step_bubble_text(tutorial_current_step(cpu));
    }
    if (!msg)
        return 0;
    uint16_t seg = 0, off = 0;
    if (!write_string_buf(cpu, msg, &seg, &off))
        return 0;
    cpu->dx = seg;
    cpu->ax = off;
    return 1;
}

int tutorial_mall_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    TutorialStep step = tutorial_current_step(cpu);
    if (step == TUT_STEP_READY)
        return 0;

    uint16_t target_id = (uint16_t)(100 + step_to_shop_index(step));
    if (id == target_id)
        return 0;

    /* Allow help (1) and restart/exit (3); block wrong shops, auction (106), and Park (11). */
    if ((id >= 100 && id <= 106) || id == 11) {
        show_box(cpu, step_mall_prompt(step), 0);
        return 1;
    }
    return 0;
}

int tutorial_land_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    if (id == 101 || id == 102) {
        show_box(
            cpu,
            "For the guided opening, choose Desert ($500/acre). It has peak Jan-Mar attendance and keeps Grass & Flowers fresh.",
            0);
        return 1;
    }

    if (id >= 5000 && id <= 5009) {
        int pen = (int)(id - 5000);
        int16_t st = (int16_t)mem_read16(cpu, cpu->ds,
            (uint16_t)(DG_SAVED_PEN_FENCE + pen * PEN_STRIDE));
        /* Allow unselecting an already-chosen plot; block adding a second plot. */
        if (st <= -2 && count_owned_pens(cpu, DG_SAVED_PEN_FENCE) >= 1) {
            show_box(
                cpu,
                "Buy just one plot of Desert for now so you keep enough cash for fencing, a dinosaur, and food.",
                0);
            return 1;
        }
    }
    return 0;
}

int tutorial_store_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    /* Block non-Fences catalog tabs (0x66..0xC8; 0x65 is the Fences tab). */
    if (id >= 0x66 && id <= 0xC8) {
        show_box(
            cpu,
            "For the guided opening, stay on the Fences tab and pick the Wood fence ($1,000) for your plot.",
            0);
        return 1;
    }

    /* Block pricier fences, electricity, buildings, and advertising. */
    if ((id >= 0xCA && id <= 0xD4)) {
        show_box(
            cpu,
            "Choose the Wood fence ($1,000) for your plot so you keep enough cash for your dinosaur and food.",
            0);
        return 1;
    }
    return 0;
}

int tutorial_staff_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    /* Block employee tabs other than Tour Guide (0x6C). */
    if (id >= 0x69 && id <= 0x6E && id != GUIDED_STAFF_ID) {
        show_box(
            cpu,
            "For the guided opening, hire 1 Tour Guide ($900). Tour Guides are the most affordable staff and boost visitor satisfaction.",
            0);
        return 1;
    }

    /* Block hiring a second Tour Guide. */
    if (id == 13) {
        int16_t guides = (int16_t)mem_read16(cpu, cpu->ds,
            (uint16_t)(DG_SAVED_STAFF + GUIDED_STAFF_IDX * 2));
        if (guides >= 1) {
            show_box(
                cpu,
                "One Tour Guide is enough to start. Click OK to confirm and return to the mall.",
                0);
            return 1;
        }
    }
    return 0;
}

int tutorial_dinomart_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    /* Only restrict buy mode (sell mode has DG_STORE_SELL_MODE != 0). */
    if (mem_read16(cpu, cpu->ds, DG_STORE_SELL_MODE) != 0)
        return 0;

    if (id >= 100 && id <= 119) {
        if (id != GUIDED_SPECIES_ID) {
            show_box(
                cpu,
                "For the guided opening, buy an Ornithomimus ($1,250). It is an affordable plant-eater that matches Desert Grass & Flowers.",
                0);
            return 1;
        }
        if (count_dinos(cpu, DG_PEN_SPECIES) >= 1 || count_dinos(cpu, DG_SAVED_PEN_SPEC) >= 1) {
            show_box(
                cpu,
                "One Ornithomimus is plenty to start! Click OK to return to the mall and buy food.",
                0);
            return 1;
        }
    }

    if (id == 9 && (count_dinos(cpu, DG_PEN_SPECIES) >= 1 || count_dinos(cpu, DG_SAVED_PEN_SPEC) >= 1)) {
        show_box(
            cpu,
            "One Ornithomimus is plenty to start! Click OK to return to the mall and buy food.",
            0);
        return 1;
    }
    return 0;
}

int tutorial_food_block_click(CPU *cpu, uint16_t id)
{
    if (!guided_active())
        return 0;

    /* Block Meats (0x71) and Seeds (0x73) tabs; allow Plants (0x72). */
    if (id == 0x71 || id == 0x73) {
        show_box(
            cpu,
            "Your Ornithomimus eats plants! Open the Plants tab and buy Grass & Flowers ($18), which will not spoil in the Desert.",
            0);
        return 1;
    }

    /* Block wrong food items (only Grass & Flowers, 0x75 on page 1, is allowed). */
    if (id >= 0x74 && id <= 0x76) {
        uint16_t page = mem_read16(cpu, cpu->ds, DG_FOOD_PAGE);
        if (page != GUIDED_FOOD_PAGE || id != 0x75) {
            show_box(
                cpu,
                "Choose Grass & Flowers ($18) on the Plants tab - it has 0% spoilage in the Desert.",
                0);
            return 1;
        }
    }

    /* Block '+' if wrong page/item is somehow active. */
    if (id == 0x68) {
        uint16_t page = mem_read16(cpu, cpu->ds, DG_FOOD_PAGE);
        uint16_t item = mem_read16(cpu, cpu->ds, DG_FOOD_ITEM);
        if (page != GUIDED_FOOD_PAGE || item != GUIDED_FOOD_ITEM) {
            show_box(
                cpu,
                "Open the Plants tab and select Grass & Flowers ($18) before adding units.",
                0);
            return 1;
        }
    }
    return 0;
}
