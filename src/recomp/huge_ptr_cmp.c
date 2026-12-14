/*
 * huge_ptr_cmp.c - cleaned body of fn_01AFF (linear 0x01AFF), named huge_ptr_cmp.
 *
 * Near call, register arguments: two far pointers, DX:AX and CX:BX
 * (segment:offset). Each is normalized (segment + offset/16, offset & 0xF) and
 * the two are compared, segment first, then offset; the result is only in the
 * flags (the one caller reads CF with jae). Leaves DX and CX as the normalized
 * segments and AX and BX as the normalized offsets. SP += 2 (ret).
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_001.c and keeps
 * its whole CPU-level contract: registers, flags, SP, the stack bytes it
 * writes, and its memory reads in order. Each change from the lift is
 * justified in the comments below and in docs/examples/fn_01AFF.md.
 * src/recomp/fn_01AFF_test.c runs a verbatim copy of the lifted body beside it.
 *
 * The name huge_ptr_cmp is inferred from behavior (what the code computes); the
 * game has no symbols or debug info. Paul authorized naming it on 2026-12-14.
 * fn_01AFF stays as a one-line shim for the existing call sites; the dispatch
 * entry for 0x01AFF points at huge_ptr_cmp.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_001.c), kept for review:
//
// void fn_01AFF(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_01AFF");
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->ch = (uint8_t)(cpu->al);            /* mov ch, al */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
//     cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
//     cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
//     { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
//     { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
//     flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
//     if (cc_ne(cpu)) goto L_fn_01AFF_000020;  /* jne 0x0020 */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
// L_fn_01AFF_000020:;
//     cpu->sp += 2; return;                    /* ret */
// }


void huge_ptr_cmp(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("huge_ptr_cmp");

    /* push cx. CX is popped back before it is used; the pushed word stays in
     * the stack below the return address, as in the original. */
    push16(cpu, cpu->cx);

    uint16_t off1 = cpu->ax, seg1 = cpu->dx;    /* first pointer, DX:AX */
    uint16_t off2 = cpu->bx;                    /* second pointer, CX:BX */

    /* mov ch, al / mov cl, 4 / shr ax, cl / add dx, ax: DX = first segment
     * plus the paragraphs in its offset (16-bit wrap, as add does). */
    cpu->dx = (uint16_t)(seg1 + (off1 >> 4));

    /* mov al, ch / mov ah, bl / shr bx, cl / pop cx / add cx, bx: CX is the
     * second segment again, popped from the stack, plus the paragraphs in
     * its offset. */
    uint16_t seg2 = pop16(cpu);
    cpu->cx = (uint16_t)(seg2 + (off2 >> 4));

    /* mov bl, ah / and ax, 0xF / and bx, 0xF: AL and BL hold the offsets' low
     * bytes again, so AX and BX are the offsets' low nibbles. CL = 4 and the
     * CH copy were scratch; the pop restored CX before the add. */
    cpu->ax = (uint16_t)(off1 & 0xF);
    cpu->bx = (uint16_t)(off2 & 0xF);

    /* The flags from shr, add and and are dropped: cmp dx, cx always runs and
     * rewrites all six arithmetic flags.
     * cmp dx, cx / jne / cmp ax, bx: compare the segments, and only when they
     * are equal compare the offsets. */
    flags_cmp16(cpu, cpu->dx, cpu->cx);
    if (zf(cpu))
        flags_cmp16(cpu, cpu->ax, cpu->bx);

    cpu->sp += 2;               /* ret: the near return word */
}

/* 0x01AFF: the address symbol, a one-line shim for the existing call sites. */
void fn_01AFF(CPU *cpu) { huge_ptr_cmp(cpu); }
