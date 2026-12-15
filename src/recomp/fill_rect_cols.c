/*
 * fill_rect_cols.c - cleaned body of fn_0F7E9 (linear 0x0F7E9).
 *
 * Far, C convention. Entry 0F0B:0739. The vertical counterpart of
 * fill_rect_rows (fn_0F905): for i = 0 .. ds:[0x4293] - 1 (signed compare)
 * it draws the column at x = [bp+8] + i between the rows [bp+0xA] and
 * [bp+0xC], colour byte [bp+0xE].
 *
 * [bp+6] (byte) picks the target:
 * - with the Mode X driver (ds:[0xA27E] != 0) each column goes through the
 *   far slot ds:[0xA254] with a window index first, chosen by the jump table
 *   at cs:[0x084D] for modes 0..3 (0x0769, 0x0780, 0x0785, 0x0772; written
 *   here as a switch on the table word): 0 -> ds:[0x4292]; 1 -> 1;
 *   2 -> 2, bracketed by set_plane_stride(0x280) before and
 *   set_plane_stride(0x140) after; 3 -> 1 when ds:[0x4292] is 0, else 0;
 *   above 3 -> 2;
 * - without it, each column is linear_vline (fn_0A4C0) on a far buffer
 *   chosen by the same byte: 0 -> 0:0, 2 -> ds:[0xA0BF]/[0xA0C1],
 *   3 -> ds:[0xA0C3]/[0xA0C5], others -> whatever is in the two locals.
 *
 * 0x280 (640) and 0x140 (320) are the world and screen widths handed to
 * set_plane_stride; both are kept as in the image. The bytes after the last
 * retf (imul / test / jb) are the start of fill_rect_rows, which the lift
 * also decoded here; they are unreachable and dropped.
 *
 * The name fill_rect_cols is inferred from behavior (no symbols or debug info).
 * fn_0F7E9 is a one-line shim.
 *
 * src/recomp/fn_0F7E9_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0F7E9(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F7E9");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F7E9_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F7E9_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0F7E9_00001D;  /* jne 0x001D */
//     goto L_fn_0F7E9_0000A6;                  /* jmp 0x00A6 */
// L_fn_0F7E9_00001D:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_a(cpu)) goto L_fn_0F7E9_00005D;   /* ja 0x005D */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_0F0B, (uint16_t)(cpu->bx + 0x84D)); /* jmp word cs:[bx+0x84D] */
//       switch (_t) {
//         case 0x0769: goto L_fn_0F7E9_000030;
//         case 0x0780: goto L_fn_0F7E9_000047;
//         case 0x0785: goto L_fn_0F7E9_00004C;
//         case 0x0772: goto L_fn_0F7E9_000039;
//         default: recomp_dispatch(cpu, SEG_0F0B, _t); return;
//       } }
// L_fn_0F7E9_000030:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0F7E9_000060;                  /* jmp 0x0060 */
// L_fn_0F7E9_000039:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0F7E9_000060;                  /* jmp 0x0060 */
// L_fn_0F7E9_000047:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_0F7E9_000060;                  /* jmp 0x0060 */
// L_fn_0F7E9_00004C:;
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0F7E9_000060;                  /* jmp 0x0060 */
// L_fn_0F7E9_00005D:;
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
// L_fn_0F7E9_000060:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0F7E9_00007F;                  /* jmp 0x007F */
// L_fn_0F7E9_000064:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o=0xA254; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA254] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F7E9_00007F:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4293)); /* cmp si, word ds:[0x4293] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0F7E9_000064;   /* jl 0x0064 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0F7E9_00008E;   /* je 0x008E */
//     goto L_fn_0F7E9_00010E;                  /* jmp 0x010E */
// L_fn_0F7E9_00008E:;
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
// L_fn_0F7E9_0000A6:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0F7E9_0000BB;   /* je 0x00BB */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0F7E9_0000D6;   /* je 0x00D6 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_0F7E9_0000C7;   /* je 0x00C7 */
//     goto L_fn_0F7E9_0000E3;                  /* jmp 0x00E3 */
// L_fn_0F7E9_0000BB:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_0F7E9_0000E3;                  /* jmp 0x00E3 */
// L_fn_0F7E9_0000C7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_0F7E9_0000E3;                  /* jmp 0x00E3 */
// L_fn_0F7E9_0000D6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_0F7E9_0000E3:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0F7E9_000108;                  /* jmp 0x0108 */
// L_fn_0F7E9_0000E7:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0A4C0(cpu);                           /* call 091D:12F0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F7E9_000108:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4293)); /* cmp si, word ds:[0x4293] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0F7E9_0000E7;   /* jl 0x00E7 */
// L_fn_0F7E9_00010E:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, cpu->bx)) * (int16_t)(0x780); cpu->ax = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul ax, 0x780 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, cpu->bx) & cpu->ax); /* test word ds:[bx], ax */
//     if (cc_b(cpu)) { recomp_dispatch(cpu, 0xF90, 0xC); return; } /* tail-jcc 0x00F90C */ /* jb 0x0123 */
//     fn_0F905(cpu); return;                   /* fallthrough 0x00F905 */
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
#define DG_RECT_ROWS    0x4293    /* lines to draw (columns here) */
#define DG_VLINE_SLOT   0xA254    /* far slot: Mode X vertical line */
#define WINDOW_TABLE    0x084D    /* cs: jump table, modes 0..3 */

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

/* Push colour, y1, y0 and x + i for one column (SI = i). */
static void push_column_args(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ah = 0;
    push16(cpu, cpu->ax);
    push16(cpu, arg16(cpu, 0xC));
    push16(cpu, arg16(cpu, 0xA));
    cpu->ax = flags_add16(cpu, arg16(cpu, 0x8), cpu->si);
    push16(cpu, cpu->ax);
}

/* for (si = 0; si < ds:[DG_RECT_ROWS]; si++) as the asm tests it. */
static int next_column(CPU *cpu)
{
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DG_RECT_ROWS));
    RECOMP_TICK(cpu);
    return cc_l(cpu);
}

static void finish(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fill_rect_cols(CPU *cpu)
{
    uint16_t mode_at, target;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fill_rect_cols");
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
        cpu->al = MODE;
        cpu->ah = 0;
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, cpu->bx, 3);
        if (cc_a(cpu)) {
            cpu->di = 2;
        } else {
            cpu->bx = shl16(cpu, cpu->bx, 1);
            target = mem_read16(cpu, SEG_0F0B, (uint16_t)(cpu->bx + WINDOW_TABLE));
            switch (target) {
            case 0x0769:                        /* mode 0: the selected window */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                cpu->di = cpu->ax;
                break;
            case 0x0772:                        /* mode 3: the other of windows 0/1 */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg */
                cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
                cpu->ax = inc16(cpu, cpu->ax);
                cpu->di = cpu->ax;
                break;
            case 0x0780:                        /* mode 1 */
                cpu->di = 1;
                break;
            case 0x0785:                        /* mode 2: the 640-wide world */
                cpu->di = 2;
                call_set_plane_stride(cpu, WORLD_STRIDE);
                break;
            default:
                recomp_dispatch(cpu, SEG_0F0B, target);
                return;
            }
        }
        cpu->si = 0;
        flags_logic16(cpu, 0);
        while (next_column(cpu)) {
            push_column_args(cpu);
            push16(cpu, cpu->di);
            push16(cpu, SEG_0F0B);
            push16(cpu, 0xFFFF);
            dispatch_far(cpu, mem_read16(cpu, cpu->ds, DG_VLINE_SLOT + 2), mem_read16(cpu, cpu->ds, DG_VLINE_SLOT));
            cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
            cpu->si = inc16(cpu, cpu->si);
        }
        flags_cmp8(cpu, MODE, 2);
        if (MODE == 2)
            call_set_plane_stride(cpu, SCREEN_STRIDE);
    } else {
        /* No Mode X driver: linear_vline into a far buffer chosen by mode. */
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
        while (next_column(cpu)) {
            push_column_args(cpu);
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2)));
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4)));
            push16(cpu, SEG_0F0B);
            push16(cpu, 0xFFFF);
            fn_0A4C0(cpu);
            cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
            cpu->si = inc16(cpu, cpu->si);
        }
    }
#undef MODE
    finish(cpu);
}

void fn_0F7E9(CPU *cpu) { fill_rect_cols(cpu); }
