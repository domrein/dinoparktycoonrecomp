/*
 * copy_buf_to_window_rect (inferred) - linear 0x093D2 (0907:0362).
 *
 * Far call. Saves BP, ES, SI, DI, DS.
 * Arguments:
 *   ss:[bp+0x6]   x offset inside window
 *   ss:[bp+0x8]   y offset inside window
 *   ss:[bp+0xA]   width in bytes
 *   ss:[bp+0xC]   height in rows (loop runs at least once; 0 wraps 65536)
 *   ss:[bp+0xE]   src far pointer (contiguous input buffer)
 *   ss:[bp+0x12]  window far pointer (word [0] = stride, pixel data at +4)
 *
 * Copies a width x height rectangle from contiguous buffer src into (x, y)
 * in the window, stepping the destination row pointer by stride each row.
 * Does not clear DF. Inverse of copy_window_rect_to_buf (0x0937C).
 */
#include "clean_ops.h"

// void fn_093D2(CPU *cpu)
// {
//     cpu->cs = SEG_0907;
//     RECOMP_ENTER("fn_093D2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x12] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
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
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
// L_fn_093D2_000046:;
//     cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_093D2_000046;  /* jne 0x0046 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_X               0x6
#define ARG_Y               0x8
#define ARG_WIDTH           0xA
#define ARG_HEIGHT          0xC
#define ARG_SRC             0xE
#define ARG_WINDOW          0x12

#define DGROUP_SEG          0x3020
#define WINDOW_HEADER_SIZE  0x4

/* Linear 0x093D2. */
void copy_buf_to_window_rect(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_093D2");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Compute normalized destination row start es:di = window + 4 + y * stride + x. */
    cpu->di = bp16(cpu, ARG_WINDOW);
    cpu->es = bp16(cpu, ARG_WINDOW + 2);
    cpu->cx = mem_read16(cpu, cpu->es, cpu->di); /* window stride */
    push16(cpu, cpu->cx);
    cpu->di = flags_add16(cpu, cpu->di, WINDOW_HEADER_SIZE);
    cpu->ax = bp16(cpu, ARG_Y);
    mul16(cpu, cpu->cx);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);

    cpu->ax = cpu->di;
    cpu->ax = and16(cpu, cpu->ax, 0xFFF0);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->bx = cpu->es;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->es = cpu->ax;
    cpu->di = and16(cpu, cpu->di, 0xF);
    cpu->ax = bp16(cpu, ARG_X);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);

    /* Load src (ds:si), row height (bx), stride (ax), and width (bp). */
    cpu->si = bp16(cpu, ARG_SRC);
    cpu->ds = bp16(cpu, ARG_SRC + 2);
    cpu->dx = cpu->di;
    cpu->bx = bp16(cpu, ARG_HEIGHT);
    cpu->ax = pop16(cpu);
    cpu->bp = bp16(cpu, ARG_WIDTH);

    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsb(cpu);
        }
        cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
        cpu->di = cpu->dx;
        cpu->bx = dec16(cpu, cpu->bx);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x093D2: address shim for existing call sites. */
void fn_093D2(CPU *cpu) { copy_buf_to_window_rect(cpu); }
