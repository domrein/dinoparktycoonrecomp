/*
 * step_dino_ai_4bd0.c - cleaned body of fn_15ABA (linear 0x15ABA).
 *
 * Far, entry 13C5:1E6A. One far pointer argument ss:[bp+6]:[bp+8] (a 0x40-byte
 * dinosaur instance record). SI is saved; no locals. Stack check.
 *
 * Dinosaur pen behavior callback using the 3-state script table at ds:0x4BD0
 * (stride 0x1E bytes per state):
 *   - if state (+0x1C) == -1 (init): zeroes frame (+0x2), speed (+0x10),
 *     state (+0x1C), timer (+0x28), sets script pointer (+0x34/+0x36) to
 *     ds:0x4BD0, calls set_actor_sprite_size (fn_15723) and
 *     set_dino_pen_field8 (fn_170D0), returns 0;
 *   - else if the current script word *(far [+0x34] + [+0x2] * 2) == -1:
 *       state 0: 1-in-5 (rand % 5 == 4) -> state = 1, timer +0x28 = rand % 50;
 *       state 1: if pen +0x2C is 1 or 3, or rand % 2 == 0 -> state = 0,
 *         else state = 2;
 *       state 2: 1-in-4 (rand % 4 == 3) -> state = 0;
 *     sets script pointer (+0x34/+0x36) to ds:(0x4BD0 + state * 0x1E).
 *   - returns AX = 0.
 *
 * The name step_dino_ai_4bd0 is inferred from behavior. fn_15ABA is a
 * one-line shim.
 *
 * src/recomp/fn_15ABA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_DINO_OFF        0x6
#define ARG_DINO_SEG        0x8
#define DINO_FRAME          0x2
#define DINO_SPEED          0x10
#define DINO_STATE          0x1C
#define DINO_TIMER          0x28
#define DINO_PEN            0x2C
#define DINO_SCRIPT_OFF     0x34
#define DINO_SCRIPT_SEG     0x36
#define SCRIPT_TABLE_BASE   0x4BD0
#define SCRIPT_TABLE_STRIDE 0x1E

static inline void load_dino_bx(CPU *cpu)
{
    cpu->bx = bp16(cpu, ARG_DINO_OFF);
    cpu->es = bp16(cpu, ARG_DINO_SEG);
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
// void fn_15ABA(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_15ABA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15ABA_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15ABA_00000F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0xFFFF); /* cmp word es:[bx+0x1C], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_15ABA_000059;  /* jne 0x0059 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x4BD0)); /* mov word es:[bx+0x34], 0x4BD0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(0x0)); /* mov word es:[bx+0x28], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_15723(cpu);                           /* call 0xFC69 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_170D0(cpu);                           /* call 0x1616 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_15ABA_000059:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_15ABA_000076;   /* je 0x0076 */
//     goto L_fn_15ABA_000127;                  /* jmp 0x0127 */
// L_fn_15ABA_000076:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_15ABA_0000AB;   /* je 0x00AB */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_15ABA_0000DA;   /* je 0x00DA */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_15ABA_00008E;   /* je 0x008E */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
// L_fn_15ABA_00008E:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0097; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_15ABA_000110;  /* jne 0x0110 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
// L_fn_15ABA_0000AB:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00B4; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x4);          /* cmp dx, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_15ABA_000110;  /* jne 0x0110 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00CD; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
// L_fn_15ABA_0000DA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x1); /* cmp word es:[bx+0x2C], 0x1 */
//     if (cc_e(cpu)) goto L_fn_15ABA_000105;   /* je 0x0105 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x3); /* cmp word es:[bx+0x2C], 0x3 */
//     if (cc_e(cpu)) goto L_fn_15ABA_000105;   /* je 0x0105 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00F4; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_15ABA_000105;   /* je 0x0105 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x2)); /* mov word es:[bx+0x1C], 0x2 */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
// L_fn_15ABA_000105:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     goto L_fn_15ABA_000110;                  /* jmp 0x0110 */
// L_fn_15ABA_000110:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
//     cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4BD0)); /* add ax, 0x4BD0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x34], ax */
// L_fn_15ABA_000127:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void step_dino_ai_4bd0(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15ABA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_13C5);

    /* State -1: initialize dinosaur record */
    load_dino_bx(cpu);                       /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE)), 0xFFFF);
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_FRAME), 0x0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_SEG), cpu->ds);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SCRIPT_OFF), SCRIPT_TABLE_BASE);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_SPEED), 0x0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_TIMER), 0x0);
        push16(cpu, bp16(cpu, ARG_DINO_SEG));
        push16(cpu, cpu->bx);
        far_call(cpu, SEG_13C5, set_actor_sprite_size);
        pop_args(cpu, 0x4);
        push16(cpu, bp16(cpu, ARG_DINO_SEG));
        push16(cpu, bp16(cpu, ARG_DINO_OFF));
        far_call(cpu, SEG_13C5, set_dino_pen_field8);
        pop_args(cpu, 0x4);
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
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = bp16(cpu, ARG_DINO_OFF);
    cpu->es = bp16(cpu, ARG_DINO_SEG);       /* les si, word ss:[bp+0x6] */
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + DINO_FRAME));
    cpu->ax = shl16(cpu, cpu->ax, 0x1);      /* shl ax, 0x1 */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    cpu->es = pop16(cpu);                    /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF);
    if (cc_e(cpu)) {
        load_dino_bx(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE));
        cpu->ax = logic16(cpu, cpu->ax);     /* or ax, ax */
        if (cc_e(cpu)) {
            /* State 0: 1-in-5 chance to enter state 1 with random timer 0..49 */
            far_call(cpu, SEG_13C5, fn_01B4D);
            idiv16_const(cpu, 0x5, 0x00B4);
            flags_cmp16(cpu, cpu->dx, 0x4);
            if (cc_e(cpu)) {
                load_dino_bx(cpu);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x1);
                far_call(cpu, SEG_13C5, fn_01B4D);
                idiv16_const(cpu, 0x32, 0x00CD);
                load_dino_bx(cpu);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_TIMER), cpu->dx);
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0x1);
            if (cc_e(cpu)) {
                /* State 1: pen 1 or 3 (or 50% random) -> state 0, else state 2 */
                load_dino_bx(cpu);
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_PEN)), 0x1);
                int to_zero = cc_e(cpu);
                if (!to_zero) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_PEN)), 0x3);
                    to_zero = cc_e(cpu);
                }
                if (!to_zero) {
                    far_call(cpu, SEG_13C5, fn_01B4D);
                    idiv16_const(cpu, 0x2, 0x00F4);
                    cpu->dx = logic16(cpu, cpu->dx);
                    to_zero = cc_e(cpu);
                }
                load_dino_bx(cpu);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), to_zero ? 0x0 : 0x2);
            } else {
                flags_cmp16(cpu, cpu->ax, 0x2);
                if (cc_e(cpu)) {
                    /* State 2: 1-in-4 chance to return to state 0 */
                    far_call(cpu, SEG_13C5, fn_01B4D);
                    idiv16_const(cpu, 0x4, 0x0097);
                    flags_cmp16(cpu, cpu->dx, 0x3);
                    if (cc_e(cpu)) {
                        load_dino_bx(cpu);
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_STATE), 0x0);
                    }
                }
            }
        }

        /* Point script table to ds:(0x4BD0 + state * 0x1E) */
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

void fn_15ABA(CPU *cpu) { step_dino_ai_4bd0(cpu); }
