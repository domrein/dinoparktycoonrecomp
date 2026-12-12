/*
 * economy.c - a softer copy of the 91 VARS.DAT integers.
 *
 * fn_28FF0 reads the file into the far buffer at ds:0xBFC7 before the title.
 * fn_290BC later copies var 1 into the four quarter ticket prices, so the
 * first quarter is stuck on whatever that integer is: the office only edits
 * future quarters. Stock var 1 is 350, which is $3.50. The guides open at
 * $5.00, so the rebalance uses 500.
 *
 * Vars 25..36 are attendance percents. fn_2B10F indexes them as
 * 25 + quarter * 3 + land, with the quarter in ds:0xCCFA (0..3, reset when
 * the month counter hits 12) and the land in ds:0x6FAE. Read as groups of
 * three, each land is 100, 66, 33, 66 across the year: one peak, two
 * shoulders, one quarter at a third. In year 0 (ds:0xCCFC == 0) a factor of
 * 80 or less is bumped by 20, so the trough is 53 the first year and 33
 * after that. The rebalance lifts each 33 to 50. Year 0 then plays at 70,
 * and later years keep half of peak instead of a third. The 100 and the 66s
 * stay, so the year still has a season.
 *
 * Starting cash (var 0) and the loan ceiling (var 83) are left alone. The
 * bank offer in fn_25852 is derived from both, and moving one without the
 * other changes how much the bank will lend.
 */
#include "economy.h"
#include "cpu.h"
#include "settings.h"
#include <stdio.h>

enum { VARS_N = 91 };

static const struct {
    int index;
    int32_t stock;
    int32_t soft;
} k_fix[] = {
    {1, 350, 500},   /* opening admission, cents */
    {27, 33, 50},    /* land 2, quarter 0 */
    {31, 33, 50},    /* land 0, quarter 2 */
    {35, 33, 50},    /* land 1, quarter 3 */
};

static CPU *g_cpu;
static int g_have;
static uint16_t g_seg, g_off;
static int32_t g_orig[VARS_N];

static int32_t slot(int index)
{
    return (int32_t)mem_read32(g_cpu, g_seg, (uint16_t)(g_off + (uint16_t)(index * 4)));
}

static void put_slot(int index, int32_t v)
{
    mem_write32(g_cpu, g_seg, (uint16_t)(g_off + (uint16_t)(index * 4)), (uint32_t)v);
}

static void apply(void)
{
    int on = settings_economy();
    for (unsigned i = 0; i < sizeof k_fix / sizeof k_fix[0]; i++) {
        int ix = k_fix[i].index;
        int32_t want = on ? k_fix[i].soft : g_orig[ix];
        if (on && g_orig[ix] != k_fix[i].stock) continue;
        put_slot(ix, want);
    }
    if (on)
        fprintf(stderr, "[economy] admission %d, off-season %d\n",
                (int)slot(1), (int)slot(27));
    else
        fprintf(stderr, "[economy] original table\n");
}

void economy_loaded(struct CPU *cpu)
{
    g_cpu = cpu;
    g_off = mem_read16(cpu, cpu->ds, 0xBFC7);
    g_seg = mem_read16(cpu, cpu->ds, 0xBFC9);
    if (!g_off && !g_seg) return;
    if (!g_have) {
        for (int i = 0; i < VARS_N; i++)
            g_orig[i] = (int32_t)mem_read32(cpu, g_seg,
                (uint16_t)(g_off + (uint16_t)(i * 4)));
        g_have = 1;
    }
    apply();
}

void economy_refresh(void)
{
    if (!g_have || !g_cpu) return;
    apply();
}

void economy_note_ticket(unsigned cents)
{
    fprintf(stderr, "[economy] new game admission %u\n", cents);
}
