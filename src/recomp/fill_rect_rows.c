/*
 * fill_rect_rows.c - cleaned body of fn_0F905 (linear 0x0F905).
 *
 * Far, C convention. Entry 0F0B:0855. Fills a rectangle one horizontal line
 * at a time: for i = 0 .. ds:[0x4293] - 1 (signed compare) it draws the line
 * at y = [bp+0xC] + i, x = [bp+8], length [bp+0xA], colour byte [bp+0xE].
 *
 * [bp+6] (byte) picks the target:
 * - with the Mode X driver (ds:[0xA27E] != 0) each line goes through the
 *   far slot ds:[0xA258] with a window index first: 0 -> ds:[0x4292];
 *   3 -> 1 when ds:[0x4292] is 0, else 0 (neg / sbb / inc); 1 -> 1;
 *   2 -> 2, bracketed by set_plane_stride(0x280) before and
 *   set_plane_stride(0x140) after; anything else -> 2;
 * - without it, each line is draw_hline (fn_0A379) on a far buffer chosen by
 *   the same byte: 0 -> 0:0, 2 -> ds:[0xA0BF]/[0xA0C1], 3 ->
 *   ds:[0xA0C3]/[0xA0C5], others -> whatever is in the two locals.
 *
 * 0x280 (640) and 0x140 (320) are the world and screen widths handed to
 * set_plane_stride; both are kept as in the image.
 *
 * The name fill_rect_rows is inferred from behavior (no symbols or debug info).
 * fn_0F905 is a one-line shim.
 *
 * src/recomp/fn_0F905_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0F905(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F905");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F905_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F905_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0F905_00001D;  /* jne 0x001D */
//     goto L_fn_0F905_0000AB;                  /* jmp 0x00AB */
// L_fn_0F905_00001D:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0F905_00002C;  /* jne 0x002C */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0F905_000065;                  /* jmp 0x0065 */
// L_fn_0F905_00002C:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp byte ss:[bp+0x6], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0F905_000040;  /* jne 0x0040 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0F905_000065;                  /* jmp 0x0065 */
// L_fn_0F905_000040:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp byte ss:[bp+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0F905_00004B;  /* jne 0x004B */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_0F905_000065;                  /* jmp 0x0065 */
// L_fn_0F905_00004B:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0F905_000062;  /* jne 0x0062 */
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0F905_000065;                  /* jmp 0x0065 */
// L_fn_0F905_000062:;
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
// L_fn_0F905_000065:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0F905_000084;                  /* jmp 0x0084 */
// L_fn_0F905_000069:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o=0xA258; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA258] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F905_000084:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4293)); /* cmp si, word ds:[0x4293] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0F905_000069;   /* jl 0x0069 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0F905_000093;   /* je 0x0093 */
//     goto L_fn_0F905_000113;                  /* jmp 0x0113 */
// L_fn_0F905_000093:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0F905_0000AB:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0F905_0000C0;   /* je 0x00C0 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0F905_0000DB;   /* je 0x00DB */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_0F905_0000CC;   /* je 0x00CC */
//     goto L_fn_0F905_0000E8;                  /* jmp 0x00E8 */
// L_fn_0F905_0000C0:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_0F905_0000E8;                  /* jmp 0x00E8 */
// L_fn_0F905_0000CC:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_0F905_0000E8;                  /* jmp 0x00E8 */
// L_fn_0F905_0000DB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_0F905_0000E8:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0F905_00010D;                  /* jmp 0x010D */
// L_fn_0F905_0000EC:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0A379(cpu);                           /* call 091D:11A9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F905_00010D:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4293)); /* cmp si, word ds:[0x4293] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0F905_0000EC;   /* jl 0x00EC */
// L_fn_0F905_000113:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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

#define DG_MODEX_DRIVER 0xA27E    /* non-zero: Mode X driver installed */
#define DG_WINDOW_SEL   0x4292    /* byte */
#define DG_RECT_ROWS    0x4293    /* rows to fill */
#define DG_HLINE_SLOT   0xA258    /* far slot: Mode X horizontal line */

#define WORLD_STRIDE    0x280     /* 640 */
#define SCREEN_STRIDE   0x140     /* 320 */

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

/* Push colour, y + i, length and x for one line (SI = i). */
static void push_line_args(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ah = 0;
    push16(cpu, cpu->ax);
    cpu->ax = flags_add16(cpu, arg16(cpu, 0xC), cpu->si);
    push16(cpu, cpu->ax);
    push16(cpu, arg16(cpu, 0xA));
    push16(cpu, arg16(cpu, 0x8));
}

/* for (si = 0; si < ds:[DG_RECT_ROWS]; si++) as the asm tests it. */
static int next_row(CPU *cpu)
{
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DG_RECT_ROWS));
    RECOMP_TICK(cpu);
    return cc_l(cpu);
}

void fill_rect_rows(CPU *cpu)
{
    uint16_t mode_at;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fill_rect_rows");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 4);     /* locals: far buffer [bp-4] */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0F0B);
    mode_at = (uint16_t)(cpu->bp + 6);
#define MODE mem_read8(cpu, cpu->ss, mode_at)

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER), 0);
    if (mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER) != 0) {
        /* Window index for the slot, in DI. */
        flags_cmp8(cpu, MODE, 0);
        if (MODE == 0) {
            cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
            cpu->ah = 0;
            cpu->di = cpu->ax;
        } else {
            flags_cmp8(cpu, MODE, 3);
            if (MODE == 3) {
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg */
                cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
                cpu->ax = inc16(cpu, cpu->ax);                      /* 1 if the byte was 0, else 0 */
                cpu->di = cpu->ax;
            } else {
                flags_cmp8(cpu, MODE, 1);
                if (MODE == 1) {
                    cpu->di = 1;
                } else {
                    flags_cmp8(cpu, MODE, 2);
                    cpu->di = 2;
                    if (MODE == 2)
                        call_set_plane_stride(cpu, WORLD_STRIDE);
                }
            }
        }
        cpu->si = 0;
        flags_logic16(cpu, 0);
        while (next_row(cpu)) {
            push_line_args(cpu);
            push16(cpu, cpu->di);
            push16(cpu, SEG_0F0B);
            push16(cpu, 0xFFFF);
            dispatch_far(cpu, mem_read16(cpu, cpu->ds, DG_HLINE_SLOT + 2), mem_read16(cpu, cpu->ds, DG_HLINE_SLOT));
            cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
            cpu->si = inc16(cpu, cpu->si);
        }
        flags_cmp8(cpu, MODE, 2);
        if (MODE == 2)
            call_set_plane_stride(cpu, SCREEN_STRIDE);
    } else {
        /* No Mode X driver: draw_hline into a far buffer chosen by mode. */
        cpu->al = MODE;
        cpu->ah = 0;
        flags_logic16(cpu, cpu->ax);
        if (cpu->ax == 0) {
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), 0);
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), 0);
        } else {
            flags_cmp16(cpu, cpu->ax, 2);
            if (cpu->ax == 2) {
                cpu->ax = mem_read16(cpu, cpu->ds, 0xA0C1);
                cpu->dx = mem_read16(cpu, cpu->ds, 0xA0BF);
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ax);
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->dx);
            } else {
                flags_cmp16(cpu, cpu->ax, 3);
                if (cpu->ax == 3) {
                    cpu->ax = mem_read16(cpu, cpu->ds, 0xA0C5);
                    cpu->dx = mem_read16(cpu, cpu->ds, 0xA0C3);
                    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ax);
                    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->dx);
                }
            }
        }
        cpu->si = 0;
        flags_logic16(cpu, 0);
        while (next_row(cpu)) {
            push_line_args(cpu);
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2)));
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4)));
            push16(cpu, SEG_0F0B);
            push16(cpu, 0xFFFF);
            fn_0A379(cpu);
            cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
            cpu->si = inc16(cpu, cpu->si);
        }
    }
#undef MODE
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0F905(CPU *cpu) { fill_rect_rows(cpu); }
