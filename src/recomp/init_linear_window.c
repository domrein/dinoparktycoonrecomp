/*
 * init_linear_window (inferred) - linear 0x0ABE8 (091D:1A18).
 *
 * Far call. Saves BP, ES, SI, DI, DS. Sets DS = ES = 0x3020 (DGROUP).
 * Arguments:
 *   ss:[bp+0x6]   window far pointer
 *   ss:[bp+0xA]   width (stride)
 *   ss:[bp+0xC]   height (rows)
 *
 * Installed by init_graphics_driver in slot ds:[0xA2AE]; init_graphics_driver
 * calls it with (ds:0xA0C3, 320, 200) and (ds:0xA0BF, 640, 200), and
 * init_text_system / load_font / run_mall_scene call it directly.
 *
 * Writes the width at word [0] and the height at word [2] of the window,
 * then clears height rows of width bytes from +4, normalizing es:di after
 * each row. A height of 0 clears nothing. rep stosb honors DF.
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
// void fn_0ABE8(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0ABE8");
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
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->bx)); /* mov word es:[di], bx */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0ABE8_000021:;
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     if (cc_ne(cpu)) goto L_fn_0ABE8_000028;  /* jne 0x0028 */
//     goto L_fn_0ABE8_00004A;                  /* jmp 0x004A */
//     /* nop */                                /* nop */
// L_fn_0ABE8_000028:;
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
//     push16(cpu, cpu->bx);                    /* push bx */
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
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     RECOMP_TICK(cpu);
//     goto L_fn_0ABE8_000021;                  /* jmp 0x0021 */
// L_fn_0ABE8_00004A:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_WINDOW   0x6
#define ARG_WIDTH    0xA
#define ARG_HEIGHT   0xC

/* Linear 0x0ABE8. */
void init_linear_window(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ABE8");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Header: word [0] = width, word [2] = height; pixels start at +4. */
    cpu->di = bp16(cpu, ARG_WINDOW);
    cpu->es = bp16(cpu, ARG_WINDOW + 2);
    cpu->dx = bp16(cpu, ARG_WIDTH);
    mem_write16(cpu, cpu->es, cpu->di, cpu->dx);
    cpu->di = inc16(cpu, cpu->di);
    cpu->di = inc16(cpu, cpu->di);
    cpu->bx = bp16(cpu, ARG_HEIGHT);
    mem_write16(cpu, cpu->es, cpu->di, cpu->bx);
    cpu->di = inc16(cpu, cpu->di);
    cpu->di = inc16(cpu, cpu->di);

    /* Clear BX rows of DX bytes, normalizing es:di after each row. */
    while ((cpu->bx = or16(cpu, cpu->bx, cpu->bx)) != 0) {
        cpu->ax = 0x0;
        cpu->cx = cpu->dx;
        while (cpu->cx != 0) {
            cpu->cx--;
            stosb_al(cpu);
        }
        push16(cpu, cpu->bx);
        NORM_ES_DI(cpu);
        cpu->bx = pop16(cpu);
        cpu->bx = dec16(cpu, cpu->bx);
        RECOMP_TICK(cpu);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0ABE8: address shim for existing call sites. */
void fn_0ABE8(CPU *cpu) { init_linear_window(cpu); }
