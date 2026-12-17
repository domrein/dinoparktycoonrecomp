/*
 * start_park_screen.c - cleaned body of fn_18824 (linear 0x18824).
 *
 * Far. Entry 17E5:0974 (linear 0x18824). No arguments, no frame. Names
 * are inferred.
 *
 * Steps, in order (each callee far unless noted):
 * - ds:[0x3C69] = 3; fn_0D885(far ds:0x5711); fn_071EF(1, 0) (byte pushes,
 *   AH kept); fn_0C2C3(byte ds:[0x4292]); fn_0C2C3(byte ds:[0x4292] == 0);
 *   fn_0BB0B().
 * - Handler table: five far pointers (17E5:08DE at 0x97E3, 1B5D:0C0C at 0x97DF, 1B5D:0CD6 at 0x97E7,
 *   17E5:07EE at 0x97EB, 17E5:0676 at 0x97EF) and 0:0 at 0x97F3.
 * - fn_0F033(far ds:0x571C, 0, 0); fn_0C2EF(); fn_08F75();
 *   ds:[0xBA98] = fn_08DB7(far ds:0x5727); ds:[0xBA9C] = fn_08DB7(far
 *   ds:0x5733) (DX:AX each).
 * - layout_bottom_icon_bar (fn_0BCB4)(2, 0xFFFF); DG_SCROLL = 0;
 *   fn_0B354(0); fn_0B73A(0xE, ds:[0x3F60] - 1); fn_0B354(1); fn_08F75();
 *   fn_0E659(ds:[0x3F60] - 1).
 *
 * Exit: flags from add sp, 2 after fn_0E659.
 *
 * Widescreen: no screen constant. DG_SCROLL = 0 is the left edge, not a
 * size. The survey's 0xA0 hit is not in this body (the current gen has
 * mov dx, 0xA0 in fn_1872E and fn_189BD).
 *
 * The name start_park_screen is inferred from behavior (no symbols or debug info).
 * fn_18824 is a one-line shim.
 *
 * src/recomp/fn_18824_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18824(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18824");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18824_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18824_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5711);            /* mov ax, 0x5711 */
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
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x8DE)); /* mov word ds:[0x97E3], 0x8DE */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x7EE)); /* mov word ds:[0x97EB], 0x7EE */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x676)); /* mov word ds:[0x97EF], 0x676 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x571C);            /* mov ax, 0x571C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5727);            /* mov ax, 0x5727 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5733);            /* mov ax, 0x5733 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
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

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_17E5);
    push16(cpu, 0xFFFF);
    fn(cpu);
}
static void drop(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

/* push ds; mov ax, off; push ax: a far pointer into DGROUP */
static void push_ds_ptr(CPU *cpu, uint16_t off)
{
    push16(cpu, cpu->ds);
    cpu->ax = off;
    push16(cpu, cpu->ax);
}

/* mov ax, imm; push ax */
static void push_ax(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

void start_park_screen(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("start_park_screen");
    stack_check(cpu, SEG_17E5);

    set_ds(cpu, 0x3C69, 3);
    push_ds_ptr(cpu, 0x5711);
    far_call(cpu, fn_0D885);
    drop(cpu, 4);
    cpu->al = 0;                                   /* byte pushes keep AH */
    push16(cpu, cpu->ax);
    cpu->al = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_071EF);
    drop(cpu, 4);
    cpu->ax = mem_read8(cpu, cpu->ds, 0x4292);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3);
    drop(cpu, 2);
    cpu->ax = mem_read8(cpu, cpu->ds, 0x4292) ? 0 : 1;   /* neg/sbb/inc */
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3);
    drop(cpu, 2);
    far_call(cpu, fn_0BB0B);

    /* handler table: far pointers seg:off */
    set_ds(cpu, 0x97E5, 0x17E5); set_ds(cpu, 0x97E3, 0x08DE);
    set_ds(cpu, 0x97E1, 0x1B5D); set_ds(cpu, 0x97DF, 0x0C0C);
    set_ds(cpu, 0x97E9, 0x1B5D); set_ds(cpu, 0x97E7, 0x0CD6);
    set_ds(cpu, 0x97ED, 0x17E5); set_ds(cpu, 0x97EB, 0x07EE);
    set_ds(cpu, 0x97F1, 0x17E5); set_ds(cpu, 0x97EF, 0x0676);
    set_ds(cpu, 0x97F5, 0);      set_ds(cpu, 0x97F3, 0);

    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push_ds_ptr(cpu, 0x571C);
    far_call(cpu, fn_0F033);
    drop(cpu, 8);
    far_call(cpu, fn_0C2EF);
    far_call(cpu, fn_08F75);
    push_ds_ptr(cpu, 0x5727);
    far_call(cpu, fn_08DB7);
    drop(cpu, 4);
    set_ds(cpu, 0xBA9A, cpu->dx);
    set_ds(cpu, 0xBA98, cpu->ax);
    push_ds_ptr(cpu, 0x5733);
    far_call(cpu, fn_08DB7);
    drop(cpu, 4);
    set_ds(cpu, 0xBA9E, cpu->dx);
    set_ds(cpu, 0xBA9C, cpu->ax);

    push_ax(cpu, 0xFFFF);
    push_ax(cpu, 2);
    far_call(cpu, fn_0BCB4);
    drop(cpu, 4);
    set_ds(cpu, DG_SCROLL, 0);                     /* scroll to the left edge */
    push_ax(cpu, 0);
    far_call(cpu, fn_0B354);
    drop(cpu, 2);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60) - 1);
    push16(cpu, cpu->ax);
    push_ax(cpu, 0xE);
    far_call(cpu, fn_0B73A);
    drop(cpu, 4);
    push_ax(cpu, 1);
    far_call(cpu, fn_0B354);
    drop(cpu, 2);
    far_call(cpu, fn_08F75);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60) - 1);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E659);
    drop(cpu, 2);
    far_return(cpu);
}

void fn_18824(CPU *cpu) { start_park_screen(cpu); }
