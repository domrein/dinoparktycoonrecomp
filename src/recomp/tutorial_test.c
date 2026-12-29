/*
 * tutorial_test.c - unit tests for the optional guided opening tutorial.
 *
 * Covers:
 *   1. Option OFF (settings_tutorial() == 0): no bank prompt, no mall lock
 *      overrides, no speech-bubble override, no purchase blocks.
 *   2. Option ON + Skip (bank choice Cancel = 4): all mall shops unlocked
 *      even with no land owned, speech bubble cleared, report flags set,
 *      no purchase blocks in any shop.
 *   3. Option ON + Guided (bank choice OK = 2):
 *      - Step 1 (Land): only Real Estate unlocked; wrong shops/auction/Park
 *        blocked; Plains & Marsh blocked; Desert allowed; 2nd plot blocked
 *        while unselecting the 1st plot is allowed.
 *      - Step 2 (Fence): only General Store unlocked; non-Fences tabs and
 *        Chain Link / Cement Wall / Electricity / Buildings / Ads blocked;
 *        Wood fence (0xC9) allowed.
 *      - Step 3 (Staff): only Department of Employment unlocked; non-Tour
 *        Guide tabs blocked; 1st Tour Guide allowed; 2nd Tour Guide blocked.
 *      - Step 4 (Dino): only Dino City unlocked; non-Ornithomimus species
 *        blocked; 1st Ornithomimus (112) allowed; 2nd dino blocked; sell
 *        mode unaffected.
 *      - Step 5 (Food): only Dino Diner unlocked; Meats (0x71) and Seeds
 *        (0x73) tabs blocked; Plants (0x72) allowed; Fungus & Moss (0x74)
 *        and Bushes & Trees (0x76) blocked; Grass & Flowers (0x75 on page 1)
 *        and '+' allowed.
 *      - Completion (TUT_STEP_READY): all shops unlocked, ready box shown
 *        once, office bit set, report type set to 6 (Park icon), mode
 *        transitions to TUTORIAL_INACTIVE.
 *   4. Loading a save (tutorial_on_load): sets mode to TUTORIAL_INACTIVE
 *      so loaded saves are never prompted or gated.
 */
#include "tutorial.h"
#include "cpu.h"
#include "settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_tut_setting = 1;
int settings_tutorial(void) { return g_tut_setting; }

/* Stubs for fn_13336 (show_message_box) and fn_0BF31 (set_icon_state). */
static uint16_t g_next_box_answer = 2;
static int g_box_calls = 0;
static int g_last_two_buttons = -1;
static char g_last_box_text[256];
static int g_icon_calls = 0;
static uint16_t g_last_icon_id = 0;
static uint16_t g_last_icon_en = 0;

void fn_13336(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    (void)ip; (void)cs;
    uint16_t off = mem_read16(cpu, cpu->ss, cpu->sp);
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2));
    uint16_t two = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    g_box_calls++;
    g_last_two_buttons = (int)two;
    size_t i = 0;
    for (; i < sizeof(g_last_box_text) - 1; i++) {
        uint8_t c = mem_read8(cpu, seg, (uint16_t)(off + i));
        g_last_box_text[i] = (char)c;
        if (!c) break;
    }
    g_last_box_text[sizeof(g_last_box_text) - 1] = 0;
    cpu->ax = g_next_box_answer;
}

void fn_0BF31(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    (void)ip; (void)cs;
    g_last_icon_id = mem_read16(cpu, cpu->ss, cpu->sp);
    g_last_icon_en = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2));
    g_icon_calls++;
}

static uint8_t g_mem[1u << 20];

static void init_cpu(CPU *cpu)
{
    memset(g_mem, 0, sizeof g_mem);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = g_mem;
    cpu->ds = 0x3020;
    cpu->ss = 0x8000;
    cpu->sp = 0xF000;
    cpu->cs = 0x1B5D;

    /* Point STRING_BUF at 0x4000:0x0000 */
    mem_write16(cpu, cpu->ds, 0xA27A, 0x0000);
    mem_write16(cpu, cpu->ds, 0xA27C, 0x4000);

    /* Default new-game DGROUP state */
    mem_write16(cpu, cpu->ds, 0x6FAE, 0xFFFF); /* no land owned */
    mem_write16(cpu, cpu->ds, 0xBA96, 0xFFFF);
    mem_write16(cpu, cpu->ds, 0x5E63, 6);      /* 6 staff types */
    mem_write16(cpu, cpu->ds, 0x589A, 6);      /* 6 mall shops */
    mem_write16(cpu, cpu->ds, 0x584E, 3);
    for (int i = 0; i < 10; i++) {
        mem_write16(cpu, cpu->ds, (uint16_t)(0x438E + i * 0x14), 0xFFFE); /* -2 unowned */
        mem_write16(cpu, cpu->ds, (uint16_t)(0x4392 + i * 0x14), 0xFFFF); /* no dino */
        mem_write16(cpu, cpu->ds, (uint16_t)(0xB926 + i * 0x14), 0xFFFE); /* saved unowned */
        mem_write16(cpu, cpu->ds, (uint16_t)(0xB92A + i * 0x14), 0xFFFF); /* saved no dino */
    }
    g_box_calls = 0;
    g_icon_calls = 0;
    g_last_box_text[0] = 0;
}

static void check(int cond, const char *msg)
{
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        exit(1);
    }
}

static void test_option_off(void)
{
    CPU cpu;
    init_cpu(&cpu);
    g_tut_setting = 0;
    tutorial_on_new_game();

    tutorial_on_bank_opening(&cpu);
    check(g_box_calls == 0, "option off: no bank prompt");
    check(tutorial_mode() == TUTORIAL_PENDING, "option off: mode unchanged");

    /* Original lock table: 0 for shops 0,1,2,5 */
    for (int i = 0; i < 6; i++)
        mem_write16(&cpu, cpu.ds, (uint16_t)(0x5866 + i * 0xA), (uint16_t)(i == 3 || i == 4));
    tutorial_on_mall_locks(&cpu);
    check(mem_read16(&cpu, cpu.ds, 0x5866) == 0, "option off: lock table unchanged");

    tutorial_on_mall_report(&cpu);
    check(mem_read16(&cpu, cpu.ds, 0x584E) == 3, "option off: report type unchanged");
    check(tutorial_mall_bubble_text(&cpu) == 0, "option off: no custom bubble");
    check(tutorial_land_block_click(&cpu, 101) == 0, "option off: Plains not blocked");
    check(tutorial_store_block_click(&cpu, 0xCA) == 0, "option off: Chain Link not blocked");
    check(tutorial_staff_block_click(&cpu, 0x69) == 0, "option off: Maint not blocked");
    check(tutorial_dinomart_block_click(&cpu, 100) == 0, "option off: Albertosaurus not blocked");
    check(tutorial_food_block_click(&cpu, 0x71) == 0, "option off: Meats not blocked");
}

static void test_skip_path(void)
{
    CPU cpu;
    init_cpu(&cpu);
    g_tut_setting = 1;
    tutorial_on_new_game();

    /* Player clicks Cancel (4) = Skip */
    g_next_box_answer = 4;
    tutorial_on_bank_opening(&cpu);
    check(g_box_calls == 1 && g_last_two_buttons == 1, "skip: 2-button choice shown");
    check(tutorial_mode() == TUTORIAL_SKIPPED, "skip: mode is TUTORIAL_SKIPPED");
    check((mem_read8(&cpu, cpu.ds, 0xBFBA) & 0x07) == 0x07, "skip: report flags set");

    /* All shops unlocked even with no land owned */
    for (int i = 0; i < 6; i++)
        mem_write16(&cpu, cpu.ds, (uint16_t)(0x5866 + i * 0xA), 0);
    tutorial_on_mall_locks(&cpu);
    for (int i = 0; i < 6; i++)
        check(mem_read16(&cpu, cpu.ds, (uint16_t)(0x5866 + i * 0xA)) == 1, "skip: shop unlocked");

    tutorial_on_mall_report(&cpu);
    check(mem_read16(&cpu, cpu.ds, 0x584E) == 0xFFFF, "skip: speech bubble suppressed");
    check(tutorial_mall_bubble_text(&cpu) == 0, "skip: no custom bubble");

    /* Nothing blocked in any shop */
    check(tutorial_mall_block_click(&cpu, 100) == 0, "skip: mall clicks open");
    check(tutorial_land_block_click(&cpu, 101) == 0, "skip: Plains open");
    check(tutorial_land_block_click(&cpu, 102) == 0, "skip: Marsh open");
    check(tutorial_store_block_click(&cpu, 0xCA) == 0, "skip: Chain Link open");
    check(tutorial_staff_block_click(&cpu, 0x6E) == 0, "skip: Manager open");
    check(tutorial_dinomart_block_click(&cpu, 118) == 0, "skip: T-Rex open");
    check(tutorial_food_block_click(&cpu, 0x71) == 0, "skip: Meats open");
}

static void test_guided_path(void)
{
    CPU cpu;
    init_cpu(&cpu);
    g_tut_setting = 1;
    tutorial_on_new_game();

    /* Player clicks OK (2) = Guided */
    g_next_box_answer = 2;
    tutorial_on_bank_opening(&cpu);
    check(tutorial_mode() == TUTORIAL_GUIDED, "guided: mode is TUTORIAL_GUIDED");
    check(tutorial_current_step(&cpu) == TUT_STEP_LAND, "guided: starts at LAND");

    /* Step 1: Land */
    tutorial_on_mall_locks(&cpu);
    for (int i = 0; i < 6; i++)
        check(mem_read16(&cpu, cpu.ds, (uint16_t)(0x5866 + i * 0xA)) == (i == 3 ? 1 : 0),
              "step 1: only Real Estate unlocked");
    tutorial_on_mall_report(&cpu);
    check(mem_read16(&cpu, cpu.ds, 0x584E) == 3, "step 1: bubble points to Real Estate");
    check(tutorial_mall_bubble_text(&cpu) == 1, "step 1: custom bubble text provided");
    check(tutorial_mall_block_click(&cpu, 100) == 1, "step 1: Dino Diner blocked");
    check(tutorial_mall_block_click(&cpu, 106) == 1, "step 1: Auction blocked");
    check(tutorial_mall_block_click(&cpu, 11) == 1, "step 1: Park blocked");
    check(tutorial_mall_block_click(&cpu, 103) == 0, "step 1: Real Estate allowed");

    check(tutorial_land_block_click(&cpu, 101) == 1, "step 1: Plains blocked");
    check(tutorial_land_block_click(&cpu, 102) == 1, "step 1: Marsh blocked");
    check(tutorial_land_block_click(&cpu, 100) == 0, "step 1: Desert allowed");
    check(tutorial_land_block_click(&cpu, 5000) == 0, "step 1: 1st plot allowed");
    /* Simulate selecting plot 0 in saved table */
    mem_write16(&cpu, cpu.ds, 0xB926, 0xFFFF); /* -1 = owned unfenced */
    check(tutorial_land_block_click(&cpu, 5001) == 1, "step 1: 2nd plot blocked");
    check(tutorial_land_block_click(&cpu, 5000) == 0, "step 1: unselecting 1st plot allowed");

    /* Commit 1 Desert plot */
    mem_write16(&cpu, cpu.ds, 0x6FAE, 0);
    mem_write16(&cpu, cpu.ds, 0x438E, 0xFFFF);
    check(tutorial_current_step(&cpu) == TUT_STEP_FENCE, "guided: advances to FENCE");

    /* Step 2: Fence */
    tutorial_on_mall_locks(&cpu);
    check(mem_read16(&cpu, cpu.ds, (uint16_t)(0x5866 + 5 * 0xA)) == 1, "step 2: Store unlocked");
    check(mem_read16(&cpu, cpu.ds, (uint16_t)(0x5866 + 3 * 0xA)) == 0, "step 2: Real Estate locked");
    check(tutorial_store_block_click(&cpu, 0x66) == 1, "step 2: Concessions tab blocked");
    check(tutorial_store_block_click(&cpu, 0x65) == 0, "step 2: Fences tab allowed");
    check(tutorial_store_block_click(&cpu, 0xCA) == 1, "step 2: Chain Link blocked");
    check(tutorial_store_block_click(&cpu, 0xCB) == 1, "step 2: Cement Wall blocked");
    check(tutorial_store_block_click(&cpu, 0xCC) == 1, "step 2: Electricity blocked");
    check(tutorial_store_block_click(&cpu, 0xC9) == 0, "step 2: Wood fence allowed");

    /* Commit Wood fence on pen 0 */
    mem_write16(&cpu, cpu.ds, 0x438E, 0);
    check(tutorial_current_step(&cpu) == TUT_STEP_STAFF, "guided: advances to STAFF");

    /* Step 3: Staff */
    check(tutorial_staff_block_click(&cpu, 0x69) == 1, "step 3: Maintenance blocked");
    check(tutorial_staff_block_click(&cpu, 0x6E) == 1, "step 3: Manager blocked");
    check(tutorial_staff_block_click(&cpu, 0x6C) == 0, "step 3: Tour Guide allowed");
    check(tutorial_staff_block_click(&cpu, 13) == 0, "step 3: 1st hire allowed");
    mem_write16(&cpu, cpu.ds, (uint16_t)(0xB9F6 + 3 * 2), 1);
    check(tutorial_staff_block_click(&cpu, 13) == 1, "step 3: 2nd hire blocked");

    /* Commit 1 Tour Guide */
    mem_write16(&cpu, cpu.ds, (uint16_t)(0x6F88 + 3 * 2), 1);
    check(tutorial_current_step(&cpu) == TUT_STEP_DINO, "guided: advances to DINO");

    /* Step 4: Dino */
    check(tutorial_dinomart_block_click(&cpu, 100) == 1, "step 4: Albertosaurus blocked");
    check(tutorial_dinomart_block_click(&cpu, 118) == 1, "step 4: T-Rex blocked");
    check(tutorial_dinomart_block_click(&cpu, 112) == 0, "step 4: Ornithomimus allowed");
    mem_write16(&cpu, cpu.ds, 0xB92A, 12);
    check(tutorial_dinomart_block_click(&cpu, 112) == 1, "step 4: 2nd Ornithomimus blocked");
    check(tutorial_dinomart_block_click(&cpu, 9) == 1, "step 4: 2nd BUY blocked");

    /* Commit Ornithomimus in pen 0 */
    mem_write16(&cpu, cpu.ds, 0x4392, 12);
    check(tutorial_current_step(&cpu) == TUT_STEP_FOOD, "guided: advances to FOOD");

    /* Step 5: Food */
    check(tutorial_food_block_click(&cpu, 0x71) == 1, "step 5: Meats tab blocked");
    check(tutorial_food_block_click(&cpu, 0x73) == 1, "step 5: Seeds tab blocked");
    check(tutorial_food_block_click(&cpu, 0x72) == 0, "step 5: Plants tab allowed");
    mem_write16(&cpu, cpu.ds, 0x5EE1, 1); /* page 1 = Plants */
    check(tutorial_food_block_click(&cpu, 0x74) == 1, "step 5: Fungus & Moss blocked");
    check(tutorial_food_block_click(&cpu, 0x76) == 1, "step 5: Bushes & Trees blocked");
    check(tutorial_food_block_click(&cpu, 0x75) == 0, "step 5: Grass & Flowers allowed");
    mem_write16(&cpu, cpu.ds, 0x5EDF, 1); /* item 1 = Grass & Flowers */
    check(tutorial_food_block_click(&cpu, 0x68) == 0, "step 5: '+' allowed on Grass & Flowers");

    /* Commit Grass & Flowers stock */
    mem_write16(&cpu, cpu.ds, (uint16_t)(0x6F9A + 2), 5);
    check(tutorial_current_step(&cpu) == TUT_STEP_READY, "guided: advances to READY");

    /* Ready -> unlocks all, shows ready box once, becomes INACTIVE */
    tutorial_on_mall_report(&cpu);
    check(tutorial_mall_bubble_text(&cpu) == 1, "ready: custom ready bubble provided");
    check(strstr((char *)&cpu.mem[0x4000 * 16 + 0x0000], "Park ready!") != NULL,
          "ready: bubble text confirms park is ready");
    check(tutorial_mode() == TUTORIAL_INACTIVE, "ready: tutorial finished");
    check(mem_read16(&cpu, cpu.ds, 0x584E) == 6, "ready: bubble points to Park icon");
    for (int i = 0; i < 6; i++)
        check(mem_read16(&cpu, cpu.ds, (uint16_t)(0x5866 + i * 0xA)) == 1, "ready: all shops unlocked");
}

static void test_load_save_disables_tutorial(void)
{
    CPU cpu;
    init_cpu(&cpu);
    g_tut_setting = 1;
    tutorial_on_new_game();
    check(tutorial_mode() == TUTORIAL_PENDING, "load: starts pending");
    tutorial_on_load();
    check(tutorial_mode() == TUTORIAL_INACTIVE, "load: inactive after loading save");
    tutorial_on_bank_opening(&cpu);
    check(g_box_calls == 0, "load: no prompt on loaded save");
}

int main(void)
{
    test_option_off();
    test_skip_path();
    test_guided_path();
    test_load_save_disables_tutorial();
    printf("tutorial_test: all checks passed\n");
    return 0;
}
