/*
 * far_strlen_or_zero.c - cleaned body of fn_05EE3 (linear 0x05EE3), named far_strlen_or_zero.
 *
 * Far call, one far pointer argument at [bp+6] (offset, then segment).
 * A null pointer (segment 0 and offset 0) returns AX = 0 without reading the
 * string. Otherwise it clears DF and returns in AX the number of bytes before
 * the first 0 (0xFFFE when none of the 65535 bytes it looks at is 0), with
 * CX = 0. ES is not restored: it is left as the pointer's segment. BP and DI
 * are saved and restored. retf: SP += 4, the caller pops the argument.
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_004.c and keeps
 * its whole CPU-level contract: registers, flags, SP, the stack bytes it
 * writes, and its memory reads in order. Each change from the lift is
 * justified in the comments below and in docs/examples/fn_05EE3.md.
 * src/recomp/fn_05EE3_test.c runs a verbatim copy of the lifted body beside it.
 *
 * The name far_strlen_or_zero is inferred from behavior (what the code computes); the
 * game has no symbols or debug info. Paul authorized naming it on 2026-12-14.
 * fn_05EE3 stays as a one-line shim for the existing call sites; the dispatch
 * entry for 0x05EE3 points at far_strlen_or_zero.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_05EE3(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_05EE3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
//     if (cc_ne(cpu)) goto L_fn_05EE3_000012;  /* jne 0x0012 */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_e(cpu)) goto L_fn_05EE3_00001C;   /* je 0x001C */
// L_fn_05EE3_000012:;
//     cpu->flags &= ~FLAG_DF;                  /* cld */
//     cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
//     while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
//         flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
//         if (zf(cpu)) break;
//     }
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
//     cpu->ax = (uint16_t)(~cpu->ax);          /* not ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
// L_fn_05EE3_00001C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* repnz scasb, as the lift runs it. While CX is not 0: CX -= 1, compare AL
 * with es:[di] (this writes CF, OF, AF, SF, ZF, PF), step DI by the direction
 * flag, and stop when they were equal (ZF). One byte read per step, in order,
 * so a read hook sees the same accesses. */
static void repnz_scasb(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        uint8_t byte = mem_read8(cpu, cpu->es, cpu->di);
        flags_cmp8(cpu, cpu->al, byte);
        cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
        if (byte == cpu->al)        /* ZF from the compare */
            break;
    }
}

/* dec r16: OF, AF, SF, ZF, PF from value - 1; CF is left as it was. */
static uint16_t dec16(CPU *cpu, uint16_t value)
{
    uint16_t carry = (uint16_t)(cpu->flags & FLAG_CF);
    uint16_t result = flags_sub16(cpu, value, 1);
    cpu->flags = (uint16_t)((cpu->flags & ~FLAG_CF) | carry);
    return result;
}

/* retf, as the lift runs it: pop IP, then CS. A real return address goes to
 * dispatch; the 0xFFFF marker a lifted far call pushes (and 0) does not. */
static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void far_strlen_or_zero(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("far_strlen_or_zero");

    /* push bp / mov bp, sp / push di. Both come back from the pops below; the
     * pushed words stay in the stack, as in the original. */
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->di);

    /* les di, [bp+6]: the far pointer argument, offset word then segment word.
     * ES is not saved by this function, so the caller gets this segment back. */
    uint16_t str_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
    uint16_t str_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8));
    cpu->di = str_off;
    cpu->es = str_seg;

    /* xor ax, ax. Its flag writes are dropped: cmp ax, [bp+8] next rewrites
     * all six arithmetic flags. */
    cpu->ax = 0;

    /* cmp ax, [bp+8] / jne, then cmp ax, di / je: the pointer is null only
     * when the segment word and the offset are both 0. The original reads
     * the segment word from the stack again for the compare; so does this. */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)));
    int is_null = 0;
    if (zf(cpu)) {
        flags_cmp16(cpu, cpu->ax, cpu->di);
        is_null = zf(cpu);
    }

    /* A null pointer jumps straight to the pops: AX = 0, CX and DF are
     * untouched, and the flags are those of cmp ax, di (equal). */
    if (!is_null) {
        cpu->flags &= (uint16_t)~FLAG_DF;   /* cld */
        cpu->cx = 0xFFFF;                   /* mov cx, 0xFFFF */
        repnz_scasb(cpu);                   /* repnz scasb, forward */

        /* xchg ax, cx / not ax / dec ax. AX was 0, so CX ends 0, and AX is
         * the length. dec keeps CF from the last compare. */
        uint16_t left = cpu->cx;
        cpu->cx = cpu->ax;
        cpu->ax = dec16(cpu, (uint16_t)~left);
    }

    cpu->di = pop16(cpu);       /* pop di */
    cpu->bp = pop16(cpu);       /* pop bp */
    retf(cpu);                  /* retf: SP += 4 */
}

/* 0x05EE3: the address symbol, a one-line shim for the existing call sites. */
void fn_05EE3(CPU *cpu) { far_strlen_or_zero(cpu); }
