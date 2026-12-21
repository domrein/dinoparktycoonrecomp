/*
 * step_dino_ai_5008.c - cleaned body of fn_16527 (linear 0x16527).
 *
 * Far, entry 13C5:28D7. Two far pointer arguments:
 *   ss:[bp+6]:[bp+8]   dino record (0x40 bytes)
 *   ss:[bp+0xA]:[bp+0xC] pen record
 * SI is saved; no locals. Stack check.
 *
 * Dinosaur pen behavior callback using the 3-state script table at ds:0x5008
 * (stride 0x1E bytes per state):
 *   - if state (+0x1C) == -1 (init): zeroes frame (+0x2), sets script pointer
 *     (+0x34/+0x36) to ds:0x5008, copies dino[+8] = pen[+0], sets speed
 *     (+0x10) = 1, calls set_actor_sprite_size (fn_15723), zeroes state
 *     (+0x1C) and timer (+0x28), returns 0;
 *   - else if the current script word *(far [+0x34] + [+0x2] * 2) == -1:
 *       state 0: if dino[+8] + dino[+0x16] < pen[+4] (signed) or rand % 5 == 3:
 *         timer +0x28 = rand % 500, state = 1, speed +0x10 = 0;
 *       state 1: if rand % 2 != 0 -> state = 2;
 *         else if dino[+8] + dino[+0x16] < pen[+4] -> state = 0, speed = 1;
 *       state 2: if dino[+8] + dino[+0x16] < pen[+4] -> state = 0, speed = 1;
 *         else state = 1;
 *     sets script pointer (+0x34/+0x36) to ds:(0x5008 + state * 0x1E).
 *   - returns AX = 0.
 *
 * The name step_dino_ai_5008 is inferred from behavior. fn_16527 is a
 * one-line shim.
 *
 * src/recomp/fn_16527_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_DINO_OFF        0x6
#define ARG_DINO_SEG        0x8
#define ARG_PEN_OFF         0xA
#define ARG_PEN_SEG         0xC
#define DINO_FRAME          0x2
#define DINO_X              0x8
#define DINO_SPEED          0x10
#define DINO_WIDTH          0x16
#define DINO_STATE          0x1C
#define DINO_TIMER          0x28
#define DINO_SCRIPT_OFF     0x34
#define DINO_SCRIPT_SEG     0x36
#define PEN_RIGHT           0x4
#define SCRIPT_TABLE_BASE   0x5008
#define SCRIPT_TABLE_STRIDE 0x1E

static inline void load_dino_bx(CPU *cpu)
{
    cpu->bx = bp16(cpu, ARG_DINO_OFF);
    cpu->es = bp16(cpu, ARG_DINO_SEG);
}

static inline void load_pen_bx(CPU *cpu)
{
    cpu->bx = bp16(cpu, ARG_PEN_OFF);
    cpu->es = bp16(cpu, ARG_PEN_SEG);
}

static inline void cmp_dino_right_to_pen(CPU *cpu)
{
    load_dino_bx(cpu);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_X));
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_WIDTH)));
    load_pen_bx(cpu);
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_RIGHT)));
}

static inline void idiv16_const(CPU *cpu, uint16_t divisor, uint16_t fault_ip)
{
    cpu->bx = divisor;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)cpu->bx;
    long long q = d ? (long long)n / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)n % d);
    } else {
        cpu->cs = SEG_13C5;
        cpu->ip = fault_ip;
        recomp_div0("idiv16");
    }
}


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_16527(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_16527");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_16527_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_16527_00000F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0xFFFF); /* cmp word es:[bx+0x1C], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_16527_00005D;  /* jne 0x005D */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x5008)); /* mov word es:[bx+0x34], 0x5008 */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_15723(cpu);                           /* call 0xF1FC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(0x0)); /* mov word es:[bx+0x28], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_16527_00005D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_16527_00007A;   /* je 0x007A */
//     goto L_fn_16527_000166;                  /* jmp 0x0166 */
// L_fn_16527_00007A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_16527_000095;   /* je 0x0095 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_16527_0000DE;   /* je 0x00DE */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_16527_000092;  /* jne 0x0092 */
//     goto L_fn_16527_00011F;                  /* jmp 0x011F */
// L_fn_16527_000092:;
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_000095:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_l(cpu)) goto L_fn_16527_0000BC;   /* jl 0x00BC */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00B2; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_16527_0000BC;   /* je 0x00BC */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_0000BC:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00C5; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_0000DE:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00E7; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_16527_0000F8;   /* je 0x00F8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x2)); /* mov word es:[bx+0x1C], 0x2 */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_0000F8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_ge(cpu)) goto L_fn_16527_00014F;  /* jge 0x014F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_00011F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_ge(cpu)) goto L_fn_16527_000144;  /* jge 0x0144 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_000144:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     goto L_fn_16527_00014F;                  /* jmp 0x014F */
// L_fn_16527_00014F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
//     cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5008)); /* add ax, 0x5008 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x34], ax */
// L_fn_16527_000166:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void step_dino_ai_5008(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_16527");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_13C5);

    /* State -1: initialize dinosaur record from pen[0] */
    load_dino_bx(cpu);                       /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE)), 0xFFFF);
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_FRAME), 0x0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_SEG), cpu->ds);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_OFF), SCRIPT_TABLE_BASE);
        push16(cpu, cpu->es);
        cpu->si = bp16(cpu, ARG_PEN_OFF);
        cpu->es = bp16(cpu, ARG_PEN_SEG);    /* les si, word ss:[bp+0xA] */
        cpu->ax = mem_read16(cpu, cpu->es, cpu->si);
        cpu->es = pop16(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_X), cpu->ax);
        cpu->es = bp16(cpu, ARG_DINO_SEG);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SPEED), 0x1);
        push16(cpu, bp16(cpu, ARG_DINO_SEG));
        push16(cpu, cpu->bx);
        far_call(cpu, SEG_13C5, set_actor_sprite_size);
        pop_args(cpu, 0x4);
        load_dino_bx(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_TIMER), 0x0);
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
        cpu->si = pop16(cpu);                /* pop si */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* Advance state only when the current script entry is the -1 terminator */
    load_dino_bx(cpu);
    {
        uint16_t off = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_OFF));
        uint16_t seg = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_SEG));
        cpu->bx = off;
        cpu->es = seg;
    }
    push16(cpu, cpu->es);
    cpu->si = bp16(cpu, ARG_DINO_OFF);
    cpu->es = bp16(cpu, ARG_DINO_SEG);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + DINO_FRAME));
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->es = pop16(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF);
    if (cc_e(cpu)) {
        load_dino_bx(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE));
        cpu->ax = logic16(cpu, cpu->ax);
        if (cc_e(cpu)) {
            /* State 0: enter state 1 if past pen right edge or 1-in-5 random */
            cmp_dino_right_to_pen(cpu);
            int enter_s1 = cc_l(cpu);
            if (!enter_s1) {
                far_call(cpu, SEG_13C5, fn_01B4D);
                idiv16_const(cpu, 0x5, 0x00B2);
                flags_cmp16(cpu, cpu->dx, 0x3);
                enter_s1 = cc_e(cpu);
            }
            if (enter_s1) {
                far_call(cpu, SEG_13C5, fn_01B4D);
                idiv16_const(cpu, 0x1F4, 0x00C5);
                load_dino_bx(cpu);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_TIMER), cpu->dx);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x1);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SPEED), 0x0);
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0x1);
            if (cc_e(cpu)) {
                /* State 1: 50% -> state 2; else if within pen -> state 0 (speed 1) */
                far_call(cpu, SEG_13C5, fn_01B4D);
                idiv16_const(cpu, 0x2, 0x00E7);
                cpu->dx = logic16(cpu, cpu->dx);
                if (!cc_e(cpu)) {
                    load_dino_bx(cpu);
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x2);
                } else {
                    cmp_dino_right_to_pen(cpu);
                    if (!cc_ge(cpu)) {
                        load_dino_bx(cpu);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x0);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SPEED), 0x1);
                    }
                }
            } else {
                flags_cmp16(cpu, cpu->ax, 0x2);
                if (cc_e(cpu)) {
                    /* State 2: within pen -> state 0 (speed 1), else -> state 1 */
                    cmp_dino_right_to_pen(cpu);
                    if (!cc_ge(cpu)) {
                        load_dino_bx(cpu);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x0);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SPEED), 0x1);
                    } else {
                        load_dino_bx(cpu);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x1);
                    }
                }
            }
        }

        /* Point script table to ds:(0x5008 + state * 0x1E) */
        load_dino_bx(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE));
        cpu->dx = SCRIPT_TABLE_STRIDE;
        imul16(cpu, cpu->dx);
        cpu->ax = flags_add16(cpu, cpu->ax, SCRIPT_TABLE_BASE);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_SEG), cpu->ds);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_OFF), cpu->ax);
    }

    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_16527(CPU *cpu) { step_dino_ai_5008(cpu); }
