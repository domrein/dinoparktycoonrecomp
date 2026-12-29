/*
 * clear_linear_window_rows (inferred) - linear 0x0A561 (091D:1391).
 *
 * Far call. Saves BP, ES, SI, DI, DS. Sets DS = ES = 0x3020 (DGROUP).
 * Arguments:
 *   ss:[bp+0x6]   window far pointer (word [0] = stride, word [2] = height, pixels at +4)
 *   ss:[bp+0xA]   row A
 *   ss:[bp+0xC]   row B
 *
 * Linear-buffer counterpart of clear_mode_x_rows (0x096C6) and
 * clear_vga_rows (0x0A1C5). Installed by init_graphics_driver in slot
 * ds:[0xA292] for the linear driver; clear_fullscreen (fn_0FD31) calls that
 * slot with a window pointer and rows 0 and 0xC7.
 *
 * Stores the stride at cs:[0x1C] and the header height word at cs:[0x1E]
 * (never read again). The signed-lower row is the start; the inclusive span
 * is (higher - lower) + 1. Clears stride * span bytes (32-bit product) at
 * window + 4 + stride * start, normalized. rep stosb clears the low 16 bits
 * of the count; if the high word is nonzero, four more 0x4000-byte blocks
 * (one more 64K) are cleared, normalizing es:di before each. A high word
 * above 1 still clears only one extra 64K (the original does not loop on it).
 * rep stosb honors DF.
 *
 * The image's jl lands on a nop and then the xchg; the nop changes nothing,
 * so the cleaned compare swaps directly.
 */
#include "clean_ops.h"

#define DGROUP_SEG   0x3020

/* stosb of AL (the callers set AL = 0 first), honoring DF. */
static inline void stosb_al(CPU *cpu)
{
    mem_write8(cpu, cpu->es, cpu->di, cpu->al);
    cpu->di += df(cpu) ? -1 : 1;
}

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
// void fn_0A561(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A561");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
//     mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov ax, word cs:[0x1C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
//     if (cc_l(cpu)) goto L_fn_0A561_000034;   /* jl 0x0034 */
//     goto L_fn_0A561_000036;                  /* jmp 0x0036 */
//     /* nop */                                /* nop */
// L_fn_0A561_000034:;
//     { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
// L_fn_0A561_000036:;
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->bx)); /* sub cx, bx */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov ax, word cs:[0x1C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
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
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0A561_000069;  /* jne 0x0069 */
//     goto L_fn_0A561_0000E1;                  /* jmp 0x00E1 */
//     /* nop */                                /* nop */
// L_fn_0A561_000069:;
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
//     cpu->cx = (uint16_t)(0x4000);            /* mov cx, 0x4000 */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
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
//     cpu->cx = (uint16_t)(0x4000);            /* mov cx, 0x4000 */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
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
//     cpu->cx = (uint16_t)(0x4000);            /* mov cx, 0x4000 */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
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
//     cpu->cx = (uint16_t)(0x4000);            /* mov cx, 0x4000 */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
// L_fn_0A561_0000E1:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_WINDOW   0x6
#define ARG_ROW_A    0xA
#define ARG_ROW_B    0xC

/* Code segment scratch (SEG_091D) */
#define CS_STRIDE    0x1C   /* window stride */
#define CS_HEIGHT    0x1E   /* window header word [2], stored only */
#define BLOCK_BYTES  0x4000

/* Linear 0x0A561. */
void clear_linear_window_rows(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A561");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Window header: stride -> cs:[0x1C], height word -> cs:[0x1E] (stored, never read). */
    cpu->di = bp16(cpu, ARG_WINDOW);
    cpu->es = bp16(cpu, ARG_WINDOW + 2);
    cpu->ax = mem_read16(cpu, cpu->es, cpu->di);
    mem_write16(cpu, SEG_091D, CS_STRIDE, cpu->ax);
    cpu->di = inc16(cpu, cpu->di);
    cpu->di = inc16(cpu, cpu->di);
    cpu->ax = mem_read16(cpu, cpu->es, cpu->di);
    mem_write16(cpu, SEG_091D, CS_HEIGHT, cpu->ax);
    cpu->di = inc16(cpu, cpu->di);
    cpu->di = inc16(cpu, cpu->di);

    /* BX = lower row, CX = higher row (signed compare); CX = inclusive span. */
    cpu->ax = mem_read16(cpu, SEG_091D, CS_STRIDE);
    cpu->bx = bp16(cpu, ARG_ROW_A);
    cpu->cx = bp16(cpu, ARG_ROW_B);
    flags_cmp16(cpu, cpu->cx, cpu->bx);
    if (cc_l(cpu)) {
        uint16_t t = cpu->bx;
        cpu->bx = cpu->cx;
        cpu->cx = t;
    }
    cpu->cx = flags_sub16(cpu, cpu->cx, cpu->bx);
    cpu->cx = inc16(cpu, cpu->cx);

    /* DX:CX = stride * span (32-bit byte count). */
    mul16(cpu, cpu->cx);
    cpu->cx = cpu->ax;
    push16(cpu, cpu->dx);

    /* DI = window + 4 + stride * lower row, normalized. */
    cpu->ax = mem_read16(cpu, SEG_091D, CS_STRIDE);
    mul16(cpu, cpu->bx);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    NORM_ES_DI(cpu);
    cpu->dx = pop16(cpu);

    /* Clear the low 16 bits of the count, then, if the high word is nonzero,
     * four more 0x4000-byte blocks (one more 64K), normalizing each time. */
    cpu->ax = 0x0;
    while (cpu->cx != 0) {
        cpu->cx--;
        stosb_al(cpu);
    }
    cpu->dx = or16(cpu, cpu->dx, cpu->dx);
    if (!cc_e(cpu)) {
        for (int block = 0; block < 4; block++) {
            NORM_ES_DI(cpu);
            cpu->cx = BLOCK_BYTES;
            cpu->ax = 0x0;
            while (cpu->cx != 0) {
                cpu->cx--;
                stosb_al(cpu);
            }
        }
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0A561: address shim for existing call sites. */
void fn_0A561(CPU *cpu) { clear_linear_window_rows(cpu); }
