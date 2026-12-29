/*
 * clear_page_rows (inferred) - linear 0x0FC7D (0F0B:0BCD).
 *
 * Far call. Arguments: page byte ss:[bp+0x6], row words ss:[bp+0x8] and
 * ss:[bp+0xA] (held in SI and DI). BP, SI, DI saved; one local byte
 * [bp-0x1]. Stack check. show_fatal_error calls it as fn_0FC7D(3, 0, 0xC7),
 * fn_0FC7D(0, 0, 0xC7) and fn_0FC7D(3, 0, 0xC7) to clear the screen.
 *
 * Clears rows SI..DI of one drawing page, the row-span twin of
 * clear_fullscreen (fn_0FD31):
 *   Mode X driver present (ds:[0xA27E] != 0): window =
 *     page 0 -> ds:[0x4292]; page 3 -> 1 if ds:[0x4292] == 0 else 0
 *     (neg / sbb / inc); page 1 -> 1; other -> 2.
 *     slot ds:[0xA296](window, SI, DI).
 *   otherwise: page 0 -> slot ds:[0xA296](0, SI, DI);
 *     page 2 -> slot ds:[0xA292](ds:[0xA0BF]:[0xA0C1], SI, DI);
 *     other -> slot ds:[0xA292](ds:[0xA0C3]:[0xA0C5], SI, DI).
 *
 * The four retf paths of the lift share one epilogue here.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_0FC7D(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FC7D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FC7D_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FC7D_000019:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0FC7D_000068;   /* je 0x0068 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FC7D_00002E;  /* jne 0x002E */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FC7D_000053;                  /* jmp 0x0053 */
// L_fn_0FC7D_00002E:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp byte ss:[bp+0x6], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0FC7D_000043;  /* jne 0x0043 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FC7D_000053;                  /* jmp 0x0053 */
// L_fn_0FC7D_000043:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp byte ss:[bp+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0FC7D_00004F;  /* jne 0x004F */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x1], 0x1 */
//     goto L_fn_0FC7D_000053;                  /* jmp 0x0053 */
// L_fn_0FC7D_00004F:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x2)); /* mov byte ss:[bp+-0x1], 0x2 */
// L_fn_0FC7D_000053:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FC7D_000068:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FC7D_000080;  /* jne 0x0080 */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FC7D_000080:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FC7D_00009D;  /* jne 0x009D */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FC7D_00009D:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_PAGE     0x6
#define ARG_ROW0     0x8
#define ARG_ROW1     0xA
#define LOC_WINDOW   (-0x1)
#define DG_MODE_X    0xA27E  /* word: Mode X driver present when nonzero */
#define DG_WINDOW    0x4292  /* byte: current window */
#define SLOT_ROWS    0xA296  /* far slot: clear rows of a Mode X window */
#define SLOT_BUFFER  0xA292  /* far slot: clear rows of a linear buffer */

/* call far word ds:[slot]: the slot is read at the call, as in the lift. */
static void call_slot(CPU *cpu, uint16_t slot)
{
    uint16_t off = mem_read16(cpu, cpu->ds, slot);
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2));
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, seg, off);
}

/* Linear 0x0FC7D. */
void clear_page_rows(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FC7D");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, ARG_ROW0);
    cpu->di = bp16(cpu, ARG_ROW1);
    stack_check(cpu, SEG_0F0B);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MODE_X), 0x0);
    if (!cc_e(cpu)) {
        flags_cmp8(cpu, bp8(cpu, ARG_PAGE), 0x0);
        if (cc_e(cpu)) {
            cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW);
            set_bp8(cpu, LOC_WINDOW, cpu->al);
        } else {
            flags_cmp8(cpu, bp8(cpu, ARG_PAGE), 0x3);
            if (cc_e(cpu)) {
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW);
                cpu->ah = 0x0;
                cpu->ax = flags_sub16(cpu, 0, cpu->ax);          /* neg ax */
                cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
                cpu->ax = inc16(cpu, cpu->ax);
                set_bp8(cpu, LOC_WINDOW, cpu->al);
            } else {
                flags_cmp8(cpu, bp8(cpu, ARG_PAGE), 0x1);
                if (cc_e(cpu))
                    set_bp8(cpu, LOC_WINDOW, 0x1);
                else
                    set_bp8(cpu, LOC_WINDOW, 0x2);
            }
        }
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        cpu->al = bp8(cpu, LOC_WINDOW);
        cpu->ah = 0x0;
        push16(cpu, cpu->ax);
        call_slot(cpu, SLOT_ROWS);
        pop_args(cpu, 0x6);
    } else {
        flags_cmp8(cpu, bp8(cpu, ARG_PAGE), 0x0);
        if (cc_e(cpu)) {
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            call_slot(cpu, SLOT_ROWS);
            pop_args(cpu, 0x6);
        } else {
            flags_cmp8(cpu, bp8(cpu, ARG_PAGE), 0x2);
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            if (cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1));
                push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF));
            } else {
                push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5));
                push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3));
            }
            call_slot(cpu, SLOT_BUFFER);
            pop_args(cpu, 0x8);
        }
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0FC7D: address shim for existing call sites. */
void fn_0FC7D(CPU *cpu) { clear_page_rows(cpu); }
