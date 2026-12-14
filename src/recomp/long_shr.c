/*
 * long_shr.c - cleaned body of fn_017DD (linear 0x017DD), named long_shr.
 *
 * Far call, register arguments: DX:AX shifted right (logically) by CL,
 * result in DX:AX. CH is not read. CL < 16 also leaves BX = the bits that
 * moved from DX into AX and CL = 16 - count; CL >= 16 leaves BX alone and
 * CL = count - 16, and the shift of the high word masks that count to 5 bits
 * (see docs/examples/fn_017DD.md). retf: SP += 4.
 *
 * The lifted block also held three bytes past the second retf (pop es, push
 * cs, push es, then a fall-through into fn_017FE). Both paths return before
 * them, so they are not part of this function; see the end of this file.
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_001.c and keeps
 * its whole CPU-level contract: registers, flags, SP, the stack bytes it
 * writes, and its memory reads in order. Each change from the lift is
 * justified in the comments below and in docs/examples/fn_017DD.md.
 * src/recomp/fn_017DD_test.c runs a verbatim copy of the lifted body beside it.
 *
 * The name long_shr is inferred from behavior (what the code computes); the
 * game has no symbols or debug info. Paul authorized naming it on 2026-12-14.
 * fn_017DD stays as a one-line shim for the existing call sites; the dispatch
 * entry for 0x017DD points at long_shr.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_001.c), kept for review:
//
// void fn_017DD(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_017DD");
//     flags_cmp8(cpu, cpu->cl, 0x10);          /* cmp cl, 0x10 */
//     if (cc_ae(cpu)) goto L_fn_017DD_000015;  /* jae 0x0015 */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
//     cpu->cl = (uint8_t)(flags_sub8(cpu, 0, cpu->cl)); /* neg cl */
//     cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, 0x10)); /* add cl, 0x10 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     { uint16_t _r = cpu->ax | cpu->bx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, bx */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_017DD_000015:;
//     cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, 0x10)); /* sub cl, 0x10 */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, SEG_0000);                   /* push cs */
//     push16(cpu, cpu->es);                    /* push es */
//     fn_017FE(cpu); return;                   /* fallthrough 0x0017FE */
// }

/* shr r16, cl as the lift runs it: the count is masked to 5 bits (as on a
 * 286 or later); a zero count changes nothing, flags included; a count of 16
 * or more gives 0. CF is the last bit shifted out (0 past 16), OF is the
 * operand's old top bit, SF/ZF/PF come from the result, and AF is untouched. */
static uint16_t shr16(CPU *cpu, uint16_t value, uint8_t cl)
{
    uint8_t count = cl & 0x1F;
    if (count == 0)
        return value;
    uint16_t result = count >= 16 ? 0 : (uint16_t)(value >> count);
    int carry = count <= 16 ? (value >> (count - 1)) & 1 : 0;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (carry ? FLAG_CF : 0) | ((value & 0x8000) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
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

void long_shr(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("long_shr");

    uint8_t count = cpu->cl;

    /* cmp cl, 0x10 / jae: the branch is taken when CF is clear, that is when
     * the count is 16 or more (unsigned byte compare). The compare's flags
     * are dropped: on the short path neg cl and on the long path sub cl, 0x10
     * rewrite all six arithmetic flags before anything reads them, and the
     * shifts in between do not read flags. */
    if (count < 0x10) {
        uint16_t high = cpu->dx;                     /* mov bx, dx */

        /* shr ax, cl / shr dx, cl: count < 16, so no masking applies; a
         * count of 0 changes nothing. Their flags are dropped: neg cl
         * rewrites all six. */
        cpu->ax = (uint16_t)(cpu->ax >> count);
        cpu->dx = (uint16_t)(cpu->dx >> count);

        /* neg cl / add cl, 0x10: CL = 16 - count, from 1 to 16. neg's flags
         * are dropped (add rewrites all six); add's AF survives to the end,
         * because shl and or below do not write AF. */
        cpu->cl = (uint8_t)(0 - count);
        cpu->cl = flags_add8(cpu, cpu->cl, 0x10);

        /* shl bx, cl: the high word's low bits, moved up to the top of the
         * low word. A count of 16 shifts everything out. Its CF, OF, SF, ZF
         * and PF are dropped: or rewrites them. */
        cpu->bx = cpu->cl >= 16 ? 0 : (uint16_t)(high << cpu->cl);

        /* or ax, bx: CF = OF = 0, SF/ZF/PF from AX. */
        cpu->ax = (uint16_t)(cpu->ax | cpu->bx);
        flags_logic16(cpu, cpu->ax);
    } else {
        /* sub cl, 0x10: CL = count - 16; all six flags from the subtract. */
        cpu->cl = flags_sub8(cpu, count, 0x10);

        /* xchg ax, dx / xor dx, dx: AX = the high word; the old AX that the
         * xchg put in DX is zeroed straight away. xor: CF = OF = 0, ZF = PF =
         * 1, SF = 0, AF kept from the subtract. */
        cpu->ax = cpu->dx;
        cpu->dx = 0;
        flags_logic16(cpu, cpu->dx);

        /* shr ax, cl, with the lift's 5-bit mask on the count. */
        cpu->ax = shr16(cpu, cpu->ax, cpu->cl);
    }

    retf(cpu);                  /* retf on both paths: SP += 4 */

    /* Not carried over: the lifted block's tail after the second retf,
     *     pop es / push cs / push es / fallthrough 0x0017FE.
     * In the lift it comes after an unconditional return, so it never runs.
     * In the original it is the three bytes at 0x17FB..0x17FD, after the retf
     * at 0x17FA, in front of fn_017FE; nothing in fn_017DD reaches them. */
}

/* 0x017DD: the address symbol, a one-line shim for the existing call sites. */
void fn_017DD(CPU *cpu) { long_shr(cpu); }
