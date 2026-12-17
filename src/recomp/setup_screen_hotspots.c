/*
 * setup_screen_hotspots.c - cleaned body of fn_20A85 (linear 0x20A85).
 *
 * Far, entry 202C:07C5, no arguments, no frame. Called from fn_2220C
 * (recomp_012.c:4688) and fn_228FB (recomp_012.c:4735), both push cs +
 * near, and the dispatch table; the test compares everything.
 *
 *   fn_0BB0B(); fn_0B354(1); fn_20A2A(ds:0x617E, 0xB) (push cs + near);
 *   layout_bottom_icon_bar fn_0BCB4(1, 0xA, 2, -1);
 *   set_cursor_rect fn_0765B(0, 0, SCREEN_W, SCREEN_H).
 *
 * Widescreen: the cursor is limited to the full 320x200 screen with the
 * literals 0x140 and 0xC8, named SCREEN_W / SCREEN_H below, values
 * unchanged.
 *
 * src/recomp/fn_20A85_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed.
 *
 * The name setup_screen_hotspots is inferred from behavior. fn_20A85 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_20A85(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_20A85");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20A85_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20A85_00000B:;
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x617E);            /* mov ax, 0x617E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20A2A(cpu);                           /* call 0xFFA5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0765B(cpu);                           /* call 0693:0D2B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    SCREEN_W = 0x140,       /* 320 = screen width: cursor rect width (step 3: screen.h) */
    SCREEN_H = 0xC8,        /* 200 = screen height: cursor rect height (step 3: screen.h) */

    HOT_TABLE = 0x617E, HOT_COUNT = 0xB, STACK_LIMIT = 0x3DE4
};

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_202C);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_imm(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void setup_screen_hotspots(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("setup_screen_hotspots");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    call(cpu, fn_0BB0B, 0);
    push_imm(cpu, 0x1);
    call(cpu, fn_0B354, 0x2);
    push_imm(cpu, HOT_COUNT);
    push16(cpu, cpu->ds);
    push_imm(cpu, HOT_TABLE);
    call(cpu, fn_20A2A, 0x6);                   /* push cs + near call */
    push_imm(cpu, 0xFFFF);
    push_imm(cpu, 0x2);
    push_imm(cpu, 0xA);
    push_imm(cpu, 0x1);
    call(cpu, fn_0BCB4, 0x8);                   /* layout_bottom_icon_bar(1, 10, 2, -1) */
    push_imm(cpu, SCREEN_H);                    /* full screen height */
    push_imm(cpu, SCREEN_W);                    /* full screen width */
    flags_logic16(cpu, 0);                      /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    call(cpu, fn_0765B, 0x8);                   /* set_cursor_rect(0, 0, 320, 200) */
    retf_no_cs(cpu);
}

void fn_20A85(CPU *cpu) { setup_screen_hotspots(cpu); }
