/*
 * enter_screen_mode_2.c - cleaned body of fn_18B26 (linear 0x18B26).
 *
 * Far, entry 17E5:0CD6, no frame, no arguments. Callers: the screen
 * switches fn_0CCD7 and fn_0CDDB (case targets, then jmp to their exit).
 *
 *   ds:[0x3C69] = 2; fn_0D885(ds:0x573F)
 *   preamble: fn_071EF(1, 0); fn_0C2C3(sel); fn_0C2C3(!sel); fn_0BB0B()
 *             (sel = byte ds:[0x4292])
 *   handler far pointers at ds:0x97DF, 0x97E3, 0x97E7, 0x97EB, 0x97EF,
 *             0x97F3 = 1B5D:0C0C, 17E5:0B6D, 1B5D:0CD6, 17E5:0B3A, 17E5:0B02, null
 *   fn_0F033(ds:0x5748, 0, 0); fn_0C2EF()
 *   ds:[0xBA98] = fn_08DB7(ds:0x56A0) (dx:ax)
 *   DG_SCROLL ds:[0x3DEE] = 0
 *   fn_0B354(0); fn_0B73A(1, ds:[0x3F60] - 1); fn_0B354(1); fn_08F75();
 *   fn_0E659(ds:[0x3F60] - 1)
 *
 * The name enter_screen_mode_2 is inferred from behavior (no symbols or debug info).
 * fn_18B26 is a one-line shim.
 *
 * src/recomp/fn_18B26_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18B26(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18B26");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18B26_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18B26_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x573F);            /* mov ax, 0x573F */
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
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xB6D)); /* mov word ds:[0x97E3], 0xB6D */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xB3A)); /* mov word ds:[0x97EB], 0xB3A */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xB02)); /* mov word ds:[0x97EF], 0xB02 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5748);            /* mov ax, 0x5748 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56A0);            /* mov ax, 0x56A0 */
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

/* The screen-enter preamble shared with the other screen setups:
 * fn_071EF(1, 0), fn_0C2C3(byte ds:[0x4292]), fn_0C2C3(!byte ds:[0x4292]),
 * fn_0BB0B(). The ! is the lift's neg / sbb / inc (AH 0 first). */
static void enter_preamble(CPU *cpu)
{
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_071EF);
    pop_args(cpu, 0x4);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0C2C3);
    pop_args(cpu, 0x2);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);        /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);                 /* 1 if the byte was 0, else 0 */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0C2C3);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_17E5, fn_0BB0B);
}

/* ds:0x97DF..0x97F6: five far pointers (offset, segment) of screen handlers. */
static void set_handlers(CPU *cpu, const uint16_t w[12])
{
    static const uint16_t at[12] = { 0x97E5, 0x97E3, 0x97E1, 0x97DF, 0x97E9, 0x97E7,
                                     0x97ED, 0x97EB, 0x97F1, 0x97EF, 0x97F5, 0x97F3 };
    for (int k = 0; k < 12; k++)
        mem_write16(cpu, cpu->ds, at[k], w[k]);
}

void enter_screen_mode_2(CPU *cpu)
{
    static const uint16_t handlers[12] = { 0x17E5, 0xB6D, 0x1B5D, 0xC0C, 0x1B5D, 0xCD6,
                                           0x17E5, 0xB3A, 0x17E5, 0xB02, 0x0, 0x0 };
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("enter_screen_mode_2");
    stack_check(cpu, SEG_17E5);
    mem_write16(cpu, cpu->ds, 0x3C69, 0x2);         /* screen mode 2 */
    push16(cpu, cpu->ds);
    cpu->ax = 0x573F;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0D885);
    pop_args(cpu, 0x4);
    enter_preamble(cpu);
    set_handlers(cpu, handlers);

    cpu->ax = logic16(cpu, 0);                      /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x5748;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0F033);
    pop_args(cpu, 0x8);
    far_call(cpu, SEG_17E5, fn_0C2EF);
    push16(cpu, cpu->ds);
    cpu->ax = 0x56A0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_08DB7);
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, 0xBA9A, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xBA98, cpu->ax);
    mem_write16(cpu, cpu->ds, 0x3DEE, 0x0);         /* screen: DG_SCROLL = 0, left edge of the scroll range (max 0x140) */

    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B354);
    pop_args(cpu, 0x2);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B73A);
    pop_args(cpu, 0x4);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B354);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_17E5, fn_08F75);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0E659);
    pop_args(cpu, 0x2);
    far_return(cpu);
}

void fn_18B26(CPU *cpu) { enter_screen_mode_2(cpu); }
