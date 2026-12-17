/*
 * enter_park_view.c - cleaned body of fn_17B50 (linear 0x17B50).
 *
 * Far, no arguments, only SI saved. Entry 13C5:3F00. AX / DX are left by
 * the last call.
 *
 * ds:[0xA4D2] = ds:[0x3F60]; fn_0D885(ds:0x5653); fn_09429(0x140, 0xC9, 0)
 * (0x140 = 320, the screen width; 0xC9 = 201 lines, one more than the
 * 200-line screen; both kept); ds:[0x3C69] = 1. Far slots installed:
 * ds:[0x97DF] 13C5:4112, ds:[0x97E3] 13C5:081A, ds:[0x97E7] 1B5D:0CD6,
 * ds:[0x97EB] 13C5:3E56, ds:[0x97EF] 13C5:3D01, ds:[0x97F3] 13C5:3DC7.
 * fn_08F75; three handles from fn_08DB7(ds:0x565C / 0x5666 / 0x5671) go to
 * ds:[0xBA98], ds:[0xBAA0], ds:[0xBAA4] (far, DX:AX); fn_0B73A(0,
 * ds:[0x3F60] - 1); fn_17198(i) for i = 0..9 (push cs / call near);
 * fn_08F75; fn_0E659(ds:[0xA4D2]).
 *
 * The name enter_park_view is inferred from behavior (no symbols or debug info).
 * fn_17B50 is a one-line shim.
 *
 * src/recomp/fn_17B50_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17B50(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17B50");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17B50_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17B50_00000C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     mem_write16(cpu, cpu->ds, 0xA4D2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4D2], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5653);            /* mov ax, 0x5653 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09429(cpu);                           /* call 091D:0259 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x13C5)); /* mov word ds:[0x97E5], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x81A)); /* mov word ds:[0x97E3], 0x81A */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x13C5)); /* mov word ds:[0x97ED], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3E56)); /* mov word ds:[0x97EB], 0x3E56 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x13C5)); /* mov word ds:[0x97F1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x3D01)); /* mov word ds:[0x97EF], 0x3D01 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x13C5)); /* mov word ds:[0x97F5], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x3DC7)); /* mov word ds:[0x97F3], 0x3DC7 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x565C);            /* mov ax, 0x565C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5666);            /* mov ax, 0x5666 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5671);            /* mov ax, 0x5671 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_17B50_0000DE;                  /* jmp 0x00DE */
// L_fn_17B50_0000D5:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17198(cpu);                           /* call 0xF648 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_17B50_0000DE:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17B50_0000D5;   /* jl 0x00D5 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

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

#define SCREEN_WIDTH    SCREEN_W /* 320: screen width (window stride) */
#define WINDOW_LINES    0xC9      /* 201: screen height 200 + 1 (window lines) */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void set_slot(CPU *cpu, uint16_t slot, uint16_t seg, uint16_t off)
{
    mem_write16(cpu, cpu->ds, (uint16_t)(slot + 2), seg);
    mem_write16(cpu, cpu->ds, slot, off);
}

/* fn_08DB7(ds:name) -> DX:AX stored at ds:[dst] */
static void load_handle(CPU *cpu, uint16_t name, uint16_t dst)
{
    push16(cpu, cpu->ds);
    cpu->ax = name;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_08DB7, 4);
    mem_write16(cpu, cpu->ds, (uint16_t)(dst + 2), cpu->dx);
    mem_write16(cpu, cpu->ds, dst, cpu->ax);
}

void enter_park_view(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("enter_park_view");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_13C5);

#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 1);
#endif
    cpu->ax = dsw(cpu, 0x3F60);
    mem_write16(cpu, cpu->ds, 0xA4D2, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x5653;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0D885, 4);

    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    cpu->ax = WINDOW_LINES;
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_WIDTH;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_09429, 6);
    mem_write16(cpu, cpu->ds, 0x3C69, 1);

    /* Park draw slots (same write order as the image). */
    set_slot(cpu, 0x97E3, 0x13C5, 0x081A);
    set_slot(cpu, 0x97DF, 0x13C5, 0x4112);
    set_slot(cpu, 0x97E7, 0x1B5D, 0x0CD6);
    set_slot(cpu, 0x97EB, 0x13C5, 0x3E56);
    set_slot(cpu, 0x97EF, 0x13C5, 0x3D01);
    set_slot(cpu, 0x97F3, 0x13C5, 0x3DC7);

    far_call(cpu, fn_08F75, 0);
    load_handle(cpu, 0x565C, 0xBA98);
    load_handle(cpu, 0x5666, 0xBAA0);
    load_handle(cpu, 0x5671, 0xBAA4);

    cpu->ax = dec16(cpu, dsw(cpu, 0x3F60));
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B73A, 4);

    cpu->si = 0;
    flags_logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        push16(cpu, cpu->si);
        push16(cpu, SEG_13C5);                  /* push cs / call near */
        push16(cpu, 0xFFFF);
        fn_17198(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 2);
        cpu->si = inc16(cpu, cpu->si);
    }

    far_call(cpu, fn_08F75, 0);
    push16(cpu, dsw(cpu, 0xA4D2));
    far_call(cpu, fn_0E659, 2);
#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 0);
#endif
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_17B50(CPU *cpu) { enter_park_view(cpu); }
