/*
 * near_strlen.c - cleaned body of fn_01DD7 (linear 0x01DD7), named near_strlen.
 *
 * Near call. Counts the bytes before the first 0 in the string at ES:DI and
 * returns the count in CX (0xFFFE when none of the 65535 bytes it looks at is
 * 0). DI is saved and restored; AL is left 0; ES is unchanged; the caller's
 * direction flag decides which way the scan walks. SP += 2 (ret).
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_002.c and keeps
 * its whole CPU-level contract: registers, flags, SP, the stack bytes it
 * writes, and its memory reads in order. Each change from the lift is
 * justified in the comments below and in docs/examples/fn_01DD7.md.
 * src/recomp/fn_01DD7_test.c runs a verbatim copy of the lifted body beside it.
 *
 * The name near_strlen is inferred from behavior (what the code computes); the
 * game has no symbols or debug info. Paul authorized naming it on 2026-12-14.
 * fn_01DD7 stays as a one-line shim for the existing call sites; the dispatch
 * entry for 0x01DD7 points at near_strlen.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_01DD7(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_01DD7");
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
//     { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
//     while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
//         flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
//         if (zf(cpu)) break;
//     }
//     cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->sp += 2; return;                    /* ret */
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

void near_strlen(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("near_strlen");

    /* push di. DI comes back from the pop below; the pushed word stays in the
     * stack below the return address, as in the original. */
    push16(cpu, cpu->di);

    /* xor al, al: look for a 0 byte. Its flag writes (CF, OF, SF, ZF, PF) are
     * dropped: the first scasb compare rewrites all of them, and that compare
     * always runs because CX starts at 0xFFFF. */
    cpu->al = 0;

    /* mov cx, 0xFFFF / repnz scasb over es:di. DF is not cleared here, so the
     * caller's direction flag decides which way DI walks. */
    cpu->cx = 0xFFFF;
    repnz_scasb(cpu);

    /* not cx / dec cx: CX = the number of bytes before the 0, or 0xFFFE when
     * none of the 65535 was 0. not writes no flags; dec keeps CF from the last
     * compare (clear when a 0 was found, set when not). */
    cpu->cx = dec16(cpu, (uint16_t)~cpu->cx);

    cpu->di = pop16(cpu);       /* pop di */
    cpu->sp += 2;               /* ret: the near return word */
}

/* 0x01DD7: the address symbol, a one-line shim for the existing call sites. */
void fn_01DD7(CPU *cpu) { near_strlen(cpu); }
