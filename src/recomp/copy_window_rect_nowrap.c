/*
 * copy_window_rect_nowrap (inferred) - linear 0x0AB68 (091D:1998).
 *
 * Far call. Saves BP, ES, SI, DI, DS. Sets DS = ES = 0x3020 (DGROUP).
 * Arguments (same layout as copy_linear_window_rect, 0x0AA8F):
 *   ss:[bp+0x6]   source window far pointer (word [0] = stride, pixels at +4)
 *   ss:[bp+0xA]   source x
 *   ss:[bp+0xC]   source y
 *   ss:[bp+0xE]   destination window far pointer
 *   ss:[bp+0x12]  destination x
 *   ss:[bp+0x14]  destination y
 *   ss:[bp+0x16]  width in bytes (copied as width/2 words; odd widths drop a byte)
 *   ss:[bp+0x18]  height in rows (do-while: 0 wraps to 65536 rows)
 *
 * No direct call, slot or data pointer to this entry was found in
 * DINOPARK.EXE; it looks like an unused variant of 0x0AA8F.
 *
 * Copies rows of words from the source window to the destination window.
 * Only the low 16 bits of y * stride are used, and the pointers are not
 * normalized between rows: each row adds stride - width to SI and DI.
 * Honors DF. BP is reused for the word count and restored by the epilogue.
 */
#include "clean_ops.h"

#define DGROUP_SEG   0x3020


/* Normalize es:di: es += (di & 0xFFF0) >> 4; di &= 0xF (flags as the lift). */
#define NORM_ES_DI(cpu) do { \
    (cpu)->ax = (cpu)->di; \
    (cpu)->ax = and16(cpu, (cpu)->ax, 0xFFF0); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->bx = (cpu)->es; \
    (cpu)->ax = flags_add16(cpu, (cpu)->ax, (cpu)->bx); \
    (cpu)->es = (cpu)->ax; \
    (cpu)->di = and16(cpu, (cpu)->di, 0xF); \
} while (0)

/* Normalize ds:si the same way. */
#define NORM_DS_SI(cpu) do { \
    (cpu)->ax = (cpu)->si; \
    (cpu)->ax = and16(cpu, (cpu)->ax, 0xFFF0); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->bx = (cpu)->ds; \
    (cpu)->ax = flags_add16(cpu, (cpu)->ax, (cpu)->bx); \
    (cpu)->ds = (cpu)->ax; \
    (cpu)->si = and16(cpu, (cpu)->si, 0xF); \
} while (0)

/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0AB68(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0AB68");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)))); /* add ax, word ss:[bp+0x12] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov ax, word ss:[bp+0x18] */
//     cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov bp, word ss:[bp+0x16] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->bp)); /* sub dx, bp */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->bp)); /* sub bx, bp */
//     { uint16_t _v = cpu->bp; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bp = (uint16_t)(_r); } } /* shr bp, 0x1 */
// L_fn_0AB68_00006F:;
//     cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0AB68_00006F;  /* jne 0x006F */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_SRC      0x6
#define ARG_SRC_X    0xA
#define ARG_SRC_Y    0xC
#define ARG_DST      0xE
#define ARG_DST_X    0x12
#define ARG_DST_Y    0x14
#define ARG_WIDTH    0x16
#define ARG_HEIGHT   0x18

#define WINDOW_HEADER_SIZE 0x4

/* Linear 0x0AB68. */
void copy_window_rect_nowrap(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0AB68");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Destination es:di = dst + dst_y * dst stride + 4 + dst_x (low 16 bits only). */
    cpu->di = bp16(cpu, ARG_DST);
    cpu->es = bp16(cpu, ARG_DST + 2);
    cpu->ax = bp16(cpu, ARG_DST_Y);
    cpu->cx = mem_read16(cpu, cpu->es, cpu->di);
    mul16(cpu, cpu->cx);
    cpu->ax = flags_add16(cpu, cpu->ax, WINDOW_HEADER_SIZE);
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_DST_X));
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    NORM_ES_DI(cpu);
    push16(cpu, cpu->cx);                    /* destination stride */

    /* Source ds:si = src + src_y * src stride + 4 + src_x (low 16 bits only). */
    cpu->si = bp16(cpu, ARG_SRC);
    cpu->ds = bp16(cpu, ARG_SRC + 2);
    cpu->ax = bp16(cpu, ARG_SRC_Y);
    cpu->cx = mem_read16(cpu, cpu->ds, cpu->si);
    mul16(cpu, cpu->cx);
    cpu->ax = flags_add16(cpu, cpu->ax, WINDOW_HEADER_SIZE);
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_SRC_X));
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
    NORM_DS_SI(cpu);

    /* DX = dst stride - width, BX = src stride - width, BP = width / 2 words,
     * AX = row count. */
    cpu->dx = pop16(cpu);
    cpu->bx = cpu->cx;
    cpu->ax = bp16(cpu, ARG_HEIGHT);
    cpu->bp = bp16(cpu, ARG_WIDTH);
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->bp);
    cpu->bx = flags_sub16(cpu, cpu->bx, cpu->bp);
    cpu->bp = shr16(cpu, cpu->bp, 1);

    /* Copy rows of words; the pointers are not normalized between rows.
     * Runs at least once: a row count of 0 wraps to 65536 rows. */
    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsw(cpu);
        }
        cpu->si = flags_add16(cpu, cpu->si, cpu->bx);
        cpu->di = flags_add16(cpu, cpu->di, cpu->dx);
        cpu->ax = dec16(cpu, cpu->ax);
        RECOMP_TICK(cpu);
    } while (!cc_e(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0AB68: address shim for existing call sites. */
void fn_0AB68(CPU *cpu) { copy_window_rect_nowrap(cpu); }
