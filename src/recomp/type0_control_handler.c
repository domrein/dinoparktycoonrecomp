/*
 * type0_control_handler.c - cleaned body of fn_113FA (linear 0x113FA).
 *
 * Far, entry 10AE:091A. Control type handler in the DG_CTRLS table
 * (ds:[0x42A8 + 4 * type], type 0; checked in DINOPARK.EXE). Arguments
 * at ss:[bp+0x6..0xE]: (record_off, record_seg, message, param_lo,
 * param_hi). SI keeps the message (ss:[bp+0xA]). Locals: [bp-0x4..-0x2]
 * a far pointer (text).
 * Message dispatch:
 * - 0x35: fill_rect_on_page(0, record[+4], record[+6], record[+8],
 *   record[+0xA], 0xF5) (fn_0FA1E), then falls into the 0x32 path.
 * - 0x32 and 0x35: the far pointer is record[+0x12..+0x14] for 0x32,
 *   else the param pair (param_lo, param_hi). If it is not 0:0,
 *   fn_1101A(text_off, text_seg, record[+4], record[+6], 0, 0).
 * - anything else: nothing.
 * Returns DX:AX = 0.
 *
 * Callers: only through the DG_CTRLS table (entry 0) and the dispatch
 * entry 0x113FA; no direct call sites.
 *
 * The name type0_control_handler is inferred from behavior (no symbols or
 * debug info). fn_113FA is a one-line shim.
 *
 * src/recomp/fn_113FA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_113FA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_113FA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_113FA_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_113FA_000015:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_113FA_000044;   /* je 0x0044 */
//     flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
//     if (cc_e(cpu)) goto L_fn_113FA_000023;   /* je 0x0023 */
//     goto L_fn_113FA_000090;                  /* jmp 0x0090 */
// L_fn_113FA_000023:;
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_113FA_000044:;
//     flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
//     if (cc_ne(cpu)) goto L_fn_113FA_00005C;  /* jne 0x005C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* mov ax, word es:[bx+0x14] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov dx, word es:[bx+0x12] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_113FA_000068;                  /* jmp 0x0068 */
// L_fn_113FA_00005C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_113FA_000068:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_113FA_000090;   /* je 0x0090 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xFC20 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_113FA_000090;                  /* jmp 0x0090 */
// L_fn_113FA_000090:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x113FA. */
void type0_control_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("type0_control_handler");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (bp16(cpu, 0xA)); /* mov si, word ss:[bp+0xA] */
    stack_check(cpu, SEG_10AE);
    cpu->ax = cpu->si;           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_113FA_000044;   /* je 0x0044 */
    flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
    if (cc_e(cpu)) goto L_fn_113FA_000023;   /* je 0x0023 */
    goto L_fn_113FA_000090;                  /* jmp 0x0090 */
L_fn_113FA_000023:;
    cpu->al = 0xF5;               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0FA1E);
    pop_args(cpu, 0xC);
L_fn_113FA_000044:;
    flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
    if (cc_ne(cpu)) goto L_fn_113FA_00005C;  /* jne 0x005C */
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* mov ax, word es:[bx+0x14] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov dx, word es:[bx+0x12] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, -0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_113FA_000068;                  /* jmp 0x0068 */
L_fn_113FA_00005C:;
    cpu->ax = (bp16(cpu, 0xE)); /* mov ax, word ss:[bp+0xE] */
    cpu->dx = (bp16(cpu, 0xC)); /* mov dx, word ss:[bp+0xC] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, -0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
L_fn_113FA_000068:;
    cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | bp16(cpu, -0x2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_113FA_000090;   /* je 0x0090 */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
    far_call(cpu, SEG_10AE, fn_1101A);
    pop_args(cpu, 0xC);
    goto L_fn_113FA_000090;                  /* jmp 0x0090 */
L_fn_113FA_000090:;
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->si = pop16(cpu);        /* pop si */
    cpu->sp = cpu->bp;           /* mov sp, bp */
    cpu->bp = pop16(cpu);        /* pop bp */
    far_return(cpu);
}

/* 0x113FA: address shim for existing call sites. */
void fn_113FA(CPU *cpu) { type0_control_handler(cpu); }
