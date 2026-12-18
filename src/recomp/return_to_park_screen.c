/*
 * return_to_park_screen.c - cleaned body of fn_256B5 (linear 0x256B5).
 *
 * Far. Entry 234B:2185 (linear 0x256B5). No arguments. Names are
 * inferred.
 *
 * Steps, in order (each callee far unless noted):
 * - save_period_snapshot (fn_1D0A0)(); ds:[0x3C62] = 1; ds:[0x685E] = 0;
 *   fn_0D885(far ds:0x690C); fn_071EF(1, 0) (byte pushes, AH kept);
 *   ds:[0x685E] = 0.
 * - ds:[0xBB22] = (320 - word +0x258 of the record at far ds:[0x97F9]) >> 1
 *   (horizontal centring); ds:[0xBB20] = 0.
 * - ds:[0x3C58] = DG_SCROLL = ds:[0x6870] (the scroll saved by
 *   open_item_screen, fn_24646).
 * - Handler far pointers: 0x97DF = 13C5:4112, 0x97E3 = 234B:1402, 0x97E7
 *   = 1B5D:0CD6, 0x97EB = 234B:1D66, 0x97EF = 234B:1BDC, 0x97F3 =
 *   234B:218F.
 * - fn_0F033(far ds:0x68FF, 0, 0); byte [bp-1] = byte ds:[0xBB37];
 *   fn_04FB8(far ds:0xB91C, far ds:0x4384, 0xC8) (a 200-byte copy);
 *   DG_SCROLL = 0; fn_0BB0B(); fn_08F75().
 * - ds:[0xBA98], [0xBA9C], [0xBAA0], [0xBAA4], [0xBAA8] = fn_08DB7(far
 *   ds:0x6919 / 0x6926 / 0x6932 / 0x693F / 0x694B) (DX:AX).
 * - fn_08CCD(far ds:[0xBAA4], fn_08C93(far ds:[0xBAA4]) + 0x1F40);
 *   fn_24896() (push cs, near call); fn_0B73A(8, ds:[0x3F60] - 1);
 *   fn_08F75(); fn_0E659(ds:[0x3F60] - 1).
 *
 * Exit: AX = 0, flags from xor ax, ax (AF from add sp, 2 before it). BP
 * popped.
 *
 * Widescreen: 0x140 is the screen width (320) in the centring, named
 * SCREEN_W_320. 0xC8 is a copy length (200 bytes), named COPY_LEN_200,
 * not the screen height.
 *
 * The name return_to_park_screen is inferred from behavior (no symbols or debug info).
 * fn_256B5 is a one-line shim.
 *
 * src/recomp/fn_256B5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_256B5(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_256B5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_256B5_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_256B5_000011:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x690C);            /* mov ax, 0x690C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x258)))); /* sub ax, word es:[bx+0x258] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB22], ax */
//     mem_write16(cpu, cpu->ds, 0xBB20, (uint16_t)(0x0)); /* mov word ds:[0xBB20], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6870)); /* mov ax, word ds:[0x6870] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x234B)); /* mov word ds:[0x97E5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x1402)); /* mov word ds:[0x97E3], 0x1402 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x234B)); /* mov word ds:[0x97ED], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1D66)); /* mov word ds:[0x97EB], 0x1D66 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x234B)); /* mov word ds:[0x97F1], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x1BDC)); /* mov word ds:[0x97EF], 0x1BDC */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x234B)); /* mov word ds:[0x97F5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x218F)); /* mov word ds:[0x97F3], 0x218F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68FF);            /* mov ax, 0x68FF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBB37)); /* mov al, byte ds:[0xBB37] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6919);            /* mov ax, 0x6919 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6926);            /* mov ax, 0x6926 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6932);            /* mov ax, 0x6932 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x693F);            /* mov ax, 0x693F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x694B);            /* mov ax, 0x694B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAAA, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAAA], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA8], ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C93(cpu);                           /* call 0862:0673 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1F40)); /* add ax, 0x1F40 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08CCD(cpu);                           /* call 0862:06AD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24896(cpu);                           /* call 0xF1E1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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

/* Screen constant (step 3 routes it through screen.h). */
#define SCREEN_W_320 SCREEN_W /* screen width 320: centring (320 - w) / 2 */
/* Not a screen constant. */
#define COPY_LEN_200 0xC8    /* 200-byte copy ds:0x4384 -> ds:0xB91C, not the screen height */

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_234B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}
static void drop(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }
static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

/* push ds; mov ax, off; push ax */
static void push_ds_ptr(CPU *cpu, uint16_t off)
{
    push16(cpu, cpu->ds);
    cpu->ax = off;
    push16(cpu, cpu->ax);
}

/* far pointer = fn_08DB7(far ds:name), stored at ds:dst (DX:AX) */
static void load_resource(CPU *cpu, uint16_t name, uint16_t dst)
{
    push_ds_ptr(cpu, name);
    far_call(cpu, fn_08DB7);
    drop(cpu, 4);
    set_ds(cpu, (uint16_t)(dst + 2), cpu->dx);
    set_ds(cpu, dst, cpu->ax);
}

void return_to_park_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("return_to_park_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x2);
    stack_check(cpu, SEG_234B);

    far_call(cpu, fn_1D0A0);
    set_ds(cpu, 0x3C62, 1);
    set_ds(cpu, 0x685E, 0);
    push_ds_ptr(cpu, 0x690C);
    far_call(cpu, fn_0D885);
    drop(cpu, 4);
    cpu->al = 0;                                   /* byte pushes keep AH */
    push16(cpu, cpu->ax);
    cpu->al = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_071EF);
    drop(cpu, 4);
    set_ds(cpu, 0x685E, 0);

#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 1);
#endif
    /* centre: (SCREEN_W - width) / 2, width = word +0x258 of far ds:[0x97F9] */
    cpu->bx = dsw(cpu, 0x97F9);
    cpu->es = dsw(cpu, 0x97FB);
    cpu->ax = (uint16_t)(SCREEN_W_320 - mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x258)));
    cpu->ax = (uint16_t)(cpu->ax >> 1);
    set_ds(cpu, 0xBB22, cpu->ax);
    set_ds(cpu, 0xBB20, 0);

    cpu->ax = dsw(cpu, 0x6870);                    /* saved scroll */
    set_ds(cpu, 0x3C58, cpu->ax);
    set_ds(cpu, DG_SCROLL, cpu->ax);

    /* handler table: far pointers seg:off */
    set_ds(cpu, 0x97E5, 0x234B); set_ds(cpu, 0x97E3, 0x1402);
    set_ds(cpu, 0x97E1, 0x13C5); set_ds(cpu, 0x97DF, 0x4112);
    set_ds(cpu, 0x97E9, 0x1B5D); set_ds(cpu, 0x97E7, 0x0CD6);
    set_ds(cpu, 0x97ED, 0x234B); set_ds(cpu, 0x97EB, 0x1D66);
    set_ds(cpu, 0x97F1, 0x234B); set_ds(cpu, 0x97EF, 0x1BDC);
    set_ds(cpu, 0x97F5, 0x234B); set_ds(cpu, 0x97F3, 0x218F);

    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push_ds_ptr(cpu, 0x68FF);
    far_call(cpu, fn_0F033);
    drop(cpu, 8);
    cpu->al = mem_read8(cpu, cpu->ds, 0xBB37);
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 1), cpu->al);
    cpu->ax = COPY_LEN_200;
    push16(cpu, cpu->ax);
    push_ds_ptr(cpu, 0x4384);
    push_ds_ptr(cpu, 0xB91C);
    far_call(cpu, fn_04FB8);                       /* copy 200 bytes */
    drop(cpu, 0xA);
    set_ds(cpu, DG_SCROLL, 0);
    far_call(cpu, fn_0BB0B);
    far_call(cpu, fn_08F75);

    load_resource(cpu, 0x6919, 0xBA98);
    load_resource(cpu, 0x6926, 0xBA9C);
    load_resource(cpu, 0x6932, 0xBAA0);
    load_resource(cpu, 0x693F, 0xBAA4);
    load_resource(cpu, 0x694B, 0xBAA8);

    push16(cpu, dsw(cpu, 0xBAA6));
    push16(cpu, dsw(cpu, 0xBAA4));
    far_call(cpu, fn_08C93);
    drop(cpu, 4);
    cpu->ax = (uint16_t)(cpu->ax + 0x1F40);
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, 0xBAA6));
    push16(cpu, dsw(cpu, 0xBAA4));
    far_call(cpu, fn_08CCD);
    drop(cpu, 6);
    far_call(cpu, fn_24896);                       /* push cs; near call */
    cpu->ax = (uint16_t)(dsw(cpu, 0x3F60) - 1);
    push16(cpu, cpu->ax);
    cpu->ax = 8;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B73A);
    drop(cpu, 4);
    far_call(cpu, fn_08F75);
    cpu->ax = (uint16_t)(dsw(cpu, 0x3F60) - 1);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E659);
    drop(cpu, 2);
#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 0);
#endif

    cpu->ax = 0;
    flags_logic16(cpu, cpu->ax);                   /* xor ax, ax */
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_256B5(CPU *cpu) { return_to_park_screen(cpu); }
