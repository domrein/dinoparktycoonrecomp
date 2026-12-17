/*
 * init_text_system.c - cleaned body of fn_10C86 (linear 0x10C86).
 *
 * Far, entry 10AE:01A6, no arguments, no frame. Far calls from
 * recomp_007.c:6017 and :6350 (inside fn_0F033 / fn_0F0C5, the video
 * setup) and the dispatch table; the test compares everything.
 *
 * Sets up text drawing:
 *   load_font(0); font 0 record +0x10 (ds:[0xA2FE]) = 8
 *   load_font(1); font 1 record +0x10 (ds:[0xA390]) = 6     (line heights?)
 *   handle ds:[0xA2E4]:[0xA2E6] = fn_2EF2B(0x7D4, 0, 0x20, 0, 0)
 *   pointer ds:[0xA2E8]:[0xA2EA] = fn_2F498(handle)
 *   ds:[0xA2E2] = 0xA, ds:[0xA2DE] = 0xC8
 *   fn_0ABE8(pointer, 0xC8, 0xA)   (a 200 x 10 bitmap in that buffer:
 *                                   0x7D4 = 200 * 10 + 4)
 *   ds:[0xA2EC] = 0; fn_10F17(0)   (select font 0)
 *
 * Widescreen: the 0xC8 here is the width of the text scratch bitmap (the
 * same 200 that wrap_text_lines uses as its default line width), not the
 * screen height. Named TEXT_BMP_W below so step 3 does not route it
 * through screen.h by mistake. Value unchanged.
 *
 * src/recomp/fn_10C86_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_10AE8, fn_2EF2B, fn_2F498, fn_0ABE8 and fn_10F17
 * stubbed.
 *
 * The name init_text_system is inferred from behavior. fn_10C86 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10C86(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10C86");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10C86_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10C86_00000B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10AE8(cpu);                           /* call 0xFE62 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA2FE, (uint16_t)(0x8)); /* mov word ds:[0xA2FE], 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10AE8(cpu);                           /* call 0xFE62 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA390, (uint16_t)(0x6)); /* mov word ds:[0xA390], 0x6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x7D4);             /* mov dx, 0x7D4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA2E6, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2E6], dx */
//     mem_write16(cpu, cpu->ds, 0xA2E4, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA2EA, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2EA], dx */
//     mem_write16(cpu, cpu->ds, 0xA2E8, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E8], ax */
//     mem_write16(cpu, cpu->ds, 0xA2E2, (uint16_t)(0xA)); /* mov word ds:[0xA2E2], 0xA */
//     mem_write16(cpu, cpu->ds, 0xA2DE, (uint16_t)(0xC8)); /* mov word ds:[0xA2DE], 0xC8 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2DE)); /* push word ds:[0xA2DE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0ABE8(cpu);                           /* call 091D:1A18 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xA2EC, (uint16_t)(0x0)); /* mov word ds:[0xA2EC], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F17(cpu);                           /* call 0x0291 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    TEXT_BMP_W = 0xC8,  /* 200: text scratch bitmap width (NOT the screen height) */
    TEXT_BMP_H = 0xA,   /* 10: text scratch bitmap height */
    TEXT_BMP_BYTES = 0x7D4,     /* 200 * 10 + 4-byte header */

    FONT0_HEIGHT = 0xA2FE, FONT1_HEIGHT = 0xA390,   /* record +0x10 */
    TXT_HANDLE = 0xA2E4, TXT_PTR = 0xA2E8,
    TXT_W = 0xA2DE, TXT_H = 0xA2E2, TXT_STATE = 0xA2EC,
    STACK_LIMIT = 0x3DE4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void zero_ax(CPU *cpu)
{
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void init_text_system(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("init_text_system");

    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    zero_ax(cpu);
    push16(cpu, cpu->ax);
    call(cpu, fn_10AE8, 2);                 /* load_font(0); push cs + near call */
    s(cpu, FONT0_HEIGHT, 0x8);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_10AE8, 2);                 /* load_font(1) */
    s(cpu, FONT1_HEIGHT, 0x6);

    zero_ax(cpu);
    flags_logic16(cpu, 0);                  /* xor dx, dx */
    cpu->dx = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = 0x20;
    push16(cpu, cpu->ax);
    zero_ax(cpu);
    cpu->dx = TEXT_BMP_BYTES;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    call(cpu, fn_2EF2B, 0xA);
    s(cpu, TXT_HANDLE + 2, cpu->dx);
    s(cpu, TXT_HANDLE, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    call(cpu, fn_2F498, 0x4);
    s(cpu, TXT_PTR + 2, cpu->dx);
    s(cpu, TXT_PTR, cpu->ax);

    s(cpu, TXT_H, TEXT_BMP_H);
    s(cpu, TXT_W, TEXT_BMP_W);              /* text bitmap width 200, not screen */
    push16(cpu, g(cpu, TXT_H));
    push16(cpu, g(cpu, TXT_W));
    push16(cpu, g(cpu, TXT_PTR + 2));
    push16(cpu, g(cpu, TXT_PTR));
    call(cpu, fn_0ABE8, 0x8);
    s(cpu, TXT_STATE, 0);

    zero_ax(cpu);
    push16(cpu, cpu->ax);
    call(cpu, fn_10F17, 0x2);               /* push cs + near call */
    retf_no_cs(cpu);
}

void fn_10C86(CPU *cpu) { init_text_system(cpu); }
