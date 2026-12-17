/*
 * start_park_view.c - cleaned body of fn_18D26 (linear 0x18D26).
 *
 * Far, entry 17E5:0ED6, no arguments, no frame. Far calls from
 * recomp_007.c:1571 and :1794 (fn_0CCD7, fn_0CDDB) and the dispatch
 * table; the test compares everything.
 *
 * Switches the game into the park view:
 *   ds:[0x3C69] = 2; fn_0D885(ds:0x5751); fn_071EF(AL=1, AL=0)
 *   fn_0C2C3(map) and fn_0C2C3(!map) for the dirty-map byte ds:[0x4292]
 *   fn_0BB0B()
 *   five far callbacks: ds:[0x97DF] = 1B5D:0C0C, [0x97E3] = 17E5:0E46,
 *     [0x97E7] = 1B5D:0CD6, [0x97EB] = 17E5:0E13, [0x97EF] = 17E5:0DDB,
 *     [0x97F3] = 0:0
 *   fn_0F033(ds:0x575D, 0, 0)        (video/screen setup)
 *   fn_0C2EF()
 *   ds:[0xBA98]:[0xBA9A] = fn_08DB7(ds:0x5769)
 *   DG_SCROLL = 0                    (scroll to the world's left edge)
 *   fn_0B354(0); fn_0B73A(1, ds:[0x3F60] - 1); fn_0B354(1)
 *   fn_08F75(); fn_0E659(ds:[0x3F60] - 1)
 * The two byte arguments of fn_071EF are pushed with mov al, imm / push
 * ax, so their high byte is whatever AH held; the cleaned body pushes the
 * same words.
 *
 * Widescreen: no screen constant in this body; DG_SCROLL is reset to 0,
 * the left end of the scroll range. The survey's 0x140 hit belongs to
 * place_centered_text (fn_18E2B), whose bytes follow this retf.
 *
 * src/recomp/fn_18D26_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed.
 *
 * The name start_park_view is inferred from behavior. fn_18D26 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18D26(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18D26");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18D26_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18D26_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5751);            /* mov ax, 0x5751 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xE46)); /* mov word ds:[0x97E3], 0xE46 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xE13)); /* mov word ds:[0x97EB], 0xE13 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xDDB)); /* mov word ds:[0x97EF], 0xDDB */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x575D);            /* mov ax, 0x575D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5769);            /* mov ax, 0x5769 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    VIEW_MODE = 0x3C69, DIRTY_MAP = 0x4292, LEVEL = 0x3F60,
    CB0 = 0x97DF, CB1 = 0x97E3, CB2 = 0x97E7, CB3 = 0x97EB, CB4 = 0x97EF, CB5 = 0x97F3,
    RES_A = 0x5751, SCREEN_NAME = 0x575D, RES_B = 0x5769,
    HANDLE = 0xBA98, STACK_LIMIT = 0x3DE4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_17E5);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* far callback = seg:off (segment word first, as the original stores). */
static void set_cb(CPU *cpu, uint16_t slot, uint16_t seg, uint16_t off)
{
    s(cpu, (uint16_t)(slot + 2), seg);
    s(cpu, slot, off);
}

/* mov ax, [LEVEL] / dec ax / push ax */
static void push_level_minus_1(CPU *cpu)
{
    int carry;
    cpu->ax = g(cpu, LEVEL);
    carry = cf(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    push16(cpu, cpu->ax);
}

static void push_map(CPU *cpu, int flipped)
{
    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
    cpu->ah = 0;
    if (flipped) {
        int carry;
        cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg ax */
        cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);     /* sbb ax, ax */
        carry = cf(cpu);
        cpu->ax = flags_add16(cpu, cpu->ax, 1);             /* inc ax */
        cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    }
    push16(cpu, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void start_park_view(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("start_park_view");

    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    s(cpu, VIEW_MODE, 0x2);
    push16(cpu, cpu->ds);
    cpu->ax = RES_A;
    push16(cpu, cpu->ax);
    call(cpu, fn_0D885, 0x4);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_071EF, 0x4);
    push_map(cpu, 0);
    call(cpu, fn_0C2C3, 0x2);
    push_map(cpu, 1);
    call(cpu, fn_0C2C3, 0x2);
    call(cpu, fn_0BB0B, 0);

    set_cb(cpu, CB1, 0x17E5, 0x0E46);
    set_cb(cpu, CB0, 0x1B5D, 0x0C0C);
    set_cb(cpu, CB2, 0x1B5D, 0x0CD6);
    set_cb(cpu, CB3, 0x17E5, 0x0E13);
    set_cb(cpu, CB4, 0x17E5, 0x0DDB);
    set_cb(cpu, CB5, 0x0000, 0x0000);

    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = SCREEN_NAME;
    push16(cpu, cpu->ax);
    call(cpu, fn_0F033, 0x8);
    call(cpu, fn_0C2EF, 0);
    push16(cpu, cpu->ds);
    cpu->ax = RES_B;
    push16(cpu, cpu->ax);
    call(cpu, fn_08DB7, 0x4);
    s(cpu, HANDLE + 2, cpu->dx);
    s(cpu, HANDLE, cpu->ax);

    s(cpu, DG_SCROLL, 0);                   /* scroll to the left end (0) */
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    call(cpu, fn_0B354, 0x2);
    push_level_minus_1(cpu);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_0B73A, 0x4);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_0B354, 0x2);
    call(cpu, fn_08F75, 0);
    push_level_minus_1(cpu);
    call(cpu, fn_0E659, 0x2);
    retf_no_cs(cpu);
}

void fn_18D26(CPU *cpu) { start_park_view(cpu); }
