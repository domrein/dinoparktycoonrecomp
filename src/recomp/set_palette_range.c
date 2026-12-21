/*
 * set_palette_range.c - cleaned body of fn_101F0 (linear 0x101F0).
 *
 * Far (retf), entry 0F0B:1140. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  far pointer to a palette (3 bytes per entry)
 *   ss:[bp+0xA]           first palette index
 *   ss:[bp+0xC]           last palette index
 * SI is saved. Stack check.
 *
 * Uploads palette entries first..last:
 *   fn_0ACEC(first, last - first + 1, palette + 3 * first)
 * fn_0ACEC waits for the vertical retrace and writes the DAC. Callers
 * pass e.g. ds:0x9ABF with ranges 0x30..0x30 and 0x31..0x31.
 *
 * The name set_palette_range is inferred from behavior. fn_101F0 is a
 * one-line shim.
 *
 * src/recomp/fn_101F0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PAL_OFF   0x6   /* palette far pointer: offset */
#define ARG_PAL_SEG   0x8   /* palette far pointer: segment */
#define ARG_FIRST     0xA   /* first palette index */
#define ARG_LAST      0xC   /* last palette index */

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_101F0(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_101F0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_101F0_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_101F0_000012:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0ACEC(cpu);                           /* call 091D:1B1C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_palette_range(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_101F0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_FIRST); /* mov si, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0F0B);

    /* AX = first * 3: byte offset of the first entry */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */

    /* Push the pointer to that entry (segment, offset + first * 3) */
    cpu->dx = bp16(cpu, ARG_PAL_OFF); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, bp16(cpu, ARG_PAL_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->dx);                    /* push dx */

    /* Push the entry count (last - first + 1) and the first index */
    cpu->ax = bp16(cpu, ARG_LAST); /* mov ax, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0F0B, fn_0ACEC); /* call 091D:1B1C */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_101F0(CPU *cpu) { set_palette_range(cpu); }
