/*
 * far_strlen.c - cleaned body of fn_00AEA (linear 0x00AEA), named far_strlen.
 *
 * Far call, one far pointer argument at [bp+6] (offset, then segment).
 * Returns in AX the number of bytes before the first 0 (0xFFFE when none of
 * the 65535 bytes it looks at is 0). CX is left as ~(what the scan left), the
 * count plus one. BP, ES and DI are saved and restored; DF is not cleared.
 * retf: SP += 4, the caller pops the argument.
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_000.c and keeps
 * its whole CPU-level contract: registers, flags, SP, the stack bytes it
 * writes, and its memory reads in order. Each change from the lift is
 * justified in the comments below and in docs/examples/fn_00AEA.md.
 * src/recomp/fn_00AEA_test.c runs a verbatim copy of the lifted body beside it.
 *
 * The name far_strlen is inferred from behavior (what the code computes); the
 * game has no symbols or debug info. Paul authorized naming it on 2026-12-14.
 * fn_00AEA stays as a one-line shim for the existing call sites; the dispatch
 * entry for 0x00AEA points at far_strlen.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_00AEA(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_00AEA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
//     while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
//         flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
//         if (zf(cpu)) break;
//     }
//     cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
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

void far_strlen(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("far_strlen");

    /* push bp / mov bp, sp / push es / push di. All three come back from the
     * pops below; the pushed words stay in the stack, as in the original. */
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->di);

    /* les di, [bp+6]: the far pointer argument, offset word then segment word. */
    uint16_t str_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
    uint16_t str_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8));
    cpu->di = str_off;
    cpu->es = str_seg;

    /* xor ax, ax: AL = 0 is the byte to look for. Its flag writes are dropped:
     * the first scasb compare rewrites CF, OF, SF, ZF, PF, and it always runs
     * because CX starts at 0xFFFF. */
    cpu->ax = 0;

    /* mov cx, 0xFFFF / repnz scasb over es:di, in the caller's direction. */
    cpu->cx = 0xFFFF;
    repnz_scasb(cpu);

    /* not cx / mov ax, cx / dec ax: CX keeps ~CX; AX = CX - 1 is the length.
     * dec keeps CF from the last compare (clear when a 0 was found). */
    cpu->cx = (uint16_t)~cpu->cx;
    cpu->ax = dec16(cpu, cpu->cx);

    cpu->di = pop16(cpu);       /* pop di */
    cpu->es = pop16(cpu);       /* pop es */
    /* mov sp, bp: dropped. SP already equals BP here: two pushes after
     * mov bp, sp, two pops, and nothing else moves SP. */
    cpu->bp = pop16(cpu);       /* pop bp */
    retf(cpu);                  /* retf: SP += 4 */
}

/* 0x00AEA: the address symbol, a one-line shim for the existing call sites. */
void fn_00AEA(CPU *cpu) { far_strlen(cpu); }
