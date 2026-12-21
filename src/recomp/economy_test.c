/*
 * economy_test.c - unit test for the rebalanced VARS.DAT table in economy.c.
 *
 * Covers the contract without opening the game or touching VARS.DAT:
 *   - Economy on writes admission (slot 1) = 500 and the three off-season 33s
 *     (slots 27, 31, 35) = 50.
 *   - Economy off restores the snapshotted original table (350 and 33s).
 *   - Starting cash (slot 0), loan ceiling (slot 83), and every other slot
 *     stay unchanged across on/off toggles.
 */
#include "cpu.h"
#include "economy.h"
#include "settings.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    VARS_N = 91,
    DS_SEG = 0x1000,
    TBL_SEG = 0x2000,
    TBL_OFF = 0x0100,
    DS_VARS_OFF = 0xBFC7,
    DS_VARS_SEG = 0xBFC9
};

static int g_econ_on = 1;

int settings_economy(void) { return g_econ_on; }

static int32_t read_slot(CPU *cpu, int idx)
{
    return (int32_t)mem_read32(cpu, TBL_SEG, (uint16_t)(TBL_OFF + (uint16_t)(idx * 4)));
}

static void write_slot(CPU *cpu, int idx, int32_t val)
{
    mem_write32(cpu, TBL_SEG, (uint16_t)(TBL_OFF + (uint16_t)(idx * 4)), (uint32_t)val);
}

static void expect_eq(const char *label, int idx, int32_t got, int32_t want)
{
    if (got != want) {
        fprintf(stderr, "FAIL %s slot %d: got %d, want %d\n",
                label, idx, (int)got, (int)want);
        exit(1);
    }
}

static void check_table(CPU *cpu, const char *phase, const int32_t stock[VARS_N], int on)
{
    for (int i = 0; i < VARS_N; i++) {
        int32_t want = stock[i];
        if (on) {
            if (i == 1) want = 500;
            else if (i == 27 || i == 31 || i == 35) want = 50;
        }
        expect_eq(phase, i, read_slot(cpu, i), want);
    }
}

int main(void)
{
    uint8_t *mem = calloc(1, 0x40000);
    if (!mem) {
        fprintf(stderr, "economy_test: out of memory\n");
        return 1;
    }

    CPU cpu;
    memset(&cpu, 0, sizeof cpu);
    cpu.mem = mem;
    cpu.ds = DS_SEG;

    /* Pre-load refresh and null guest far pointer must be safe no-ops. */
    economy_refresh();
    mem_write16(&cpu, DS_SEG, DS_VARS_OFF, 0);
    mem_write16(&cpu, DS_SEG, DS_VARS_SEG, 0);
    economy_loaded(&cpu);

    /* Populate a realistic 91-slot stock VARS.DAT image in guest memory. */
    int32_t stock[VARS_N];
    for (int i = 0; i < VARS_N; i++)
        stock[i] = 1000 + i * 7;

    stock[0]  = 5000; /* starting cash */
    stock[1]  = 350;  /* opening admission, cents */
    /* Vars 25..36: seasonal attendance percents across 4 quarters x 3 lands. */
    static const int32_t seasons[12] = {
        100, 66, 33,  /* Q0: lands 0, 1, 2 (slot 27 = 33) */
         66, 100, 66, /* Q1: lands 0, 1, 2 */
         33, 66, 100, /* Q2: lands 0, 1, 2 (slot 31 = 33) */
         66, 33, 66   /* Q3: lands 0, 1, 2 (slot 35 = 33) */
    };
    for (int i = 0; i < 12; i++)
        stock[25 + i] = seasons[i];
    stock[83] = 5000; /* loan ceiling */

    for (int i = 0; i < VARS_N; i++)
        write_slot(&cpu, i, stock[i]);

    mem_write16(&cpu, DS_SEG, DS_VARS_OFF, TBL_OFF);
    mem_write16(&cpu, DS_SEG, DS_VARS_SEG, TBL_SEG);

    /* 1. Initial load with economy ON: writes 500 and three 50s, keeps rest. */
    g_econ_on = 1;
    economy_loaded(&cpu);
    check_table(&cpu, "load-on", stock, 1);
    expect_eq("load-on starting cash", 0, read_slot(&cpu, 0), 5000);
    expect_eq("load-on loan ceiling", 83, read_slot(&cpu, 83), 5000);

    /* 2. Switch economy OFF: restores the exact snapshotted table. */
    g_econ_on = 0;
    economy_refresh();
    check_table(&cpu, "refresh-off", stock, 0);
    expect_eq("refresh-off starting cash", 0, read_slot(&cpu, 0), 5000);
    expect_eq("refresh-off loan ceiling", 83, read_slot(&cpu, 83), 5000);

    /* 3. Switch economy ON again: re-applies 500 and three 50s. */
    g_econ_on = 1;
    economy_refresh();
    check_table(&cpu, "refresh-on-again", stock, 1);

    /* 4. Switch economy OFF again: restores snapshot cleanly. */
    g_econ_on = 0;
    economy_refresh();
    check_table(&cpu, "refresh-off-again", stock, 0);

    free(mem);
    printf("economy_test: ok, %d slots verified across on/off/on/off toggles\n", VARS_N);
    return 0;
}
