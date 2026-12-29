/*
 * step_dino_ai_538c.c - Apatosaurus species handler at linear 0x16DD5
 * (species table ds:0x453A entry 3, far pointer 13C5:3185).
 *
 * The lifter folded this routine into fn_16C7B. Its push bp and mov bp, sp
 * were decoded as part of the preceding jump table, so the lifted tail
 * starts at push si. Those two instructions are restored from the image
 * (0x16DD5: 55 8b ec 56).
 *
 * Far call, entry 13C5:3185. Dinosaur instance at ss:[bp+6]:[bp+8] and
 * pen record at ss:[bp+0xA]:[bp+0xC]. SI saved. Stack check.
 *
 * When dino +0x1C is -1, stores animation tables ds:0x538C at +0x34 and
 * ds:0x53C8 at +0x38. 0x16DD5 had no dispatch table entry, so the indirect
 * species call missed.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

void fn_16DD5(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_16DD5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_16C7B_000169;   /* ja 0x0169 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_16C7B_000169:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0xFFFF); /* cmp word es:[bx+0x1C], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_16C7B_0001E6;  /* jne 0x01E6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x538C)); /* mov word es:[bx+0x34], 0x538C */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3A), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x3A], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38), (uint16_t)(0x53C8)); /* mov word es:[bx+0x38], 0x53C8 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_15723(cpu);                           /* call 0xEAA8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x2)); /* mov word es:[bx+0x1E], 0x2 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01B6; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A), (uint16_t)(0x0)); /* mov word es:[bx+0x2A], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2)); /* mov word es:[bx+0x6], 0x2 */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x4E)); /* mov word es:[bx+0xC], 0x4E */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0x2B)); /* mov word es:[bx+0xE], 0x2B */
L_fn_16C7B_0001E6:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_16C7B_000203;   /* je 0x0203 */
    goto L_fn_16C7B_0002BD;                  /* jmp 0x02BD */
L_fn_16C7B_000203:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov bx, word es:[bx+0x1C] */
    flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
    if (cc_be(cpu)) goto L_fn_16C7B_000212;  /* jbe 0x0212 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
L_fn_16C7B_000212:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x3396)); /* jmp word cs:[bx+0x3396] */
      switch (_t) {
        case 0x3244: goto L_fn_16C7B_000219;
        case 0x325E: goto L_fn_16C7B_000233;
        case 0x32D1: goto L_fn_16C7B_0002A6;
        case 0x3299: goto L_fn_16C7B_00026E;
        case 0x32B3: goto L_fn_16C7B_000288;
        default: recomp_dispatch(cpu, SEG_13C5, _t); return;
      } }
L_fn_16C7B_000219:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0222; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
L_fn_16C7B_000233:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x023C; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E)), 0x2); /* cmp word es:[bx+0x1E], 0x2 */
    if (cc_ne(cpu)) goto L_fn_16C7B_000261;  /* jne 0x0261 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_16C7B_000261;  /* jne 0x0261 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x4)); /* mov word es:[bx+0x1C], 0x4 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x1)); /* mov word es:[bx+0x6], 0x1 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
L_fn_16C7B_000261:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
L_fn_16C7B_00026E:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0277; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x5)); /* mov word es:[bx+0x1C], 0x5 */
    goto L_fn_16C7B_0002A6;                  /* jmp 0x02A6 */
L_fn_16C7B_000288:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0291; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x28], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2)); /* mov word es:[bx+0x6], 0x2 */
L_fn_16C7B_0002A6:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
    cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x538C)); /* add ax, 0x538C */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x34], ax */
L_fn_16C7B_0002BD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x2); /* cmp word es:[bx+0x6], 0x2 */
    if (cc_ne(cpu)) goto L_fn_16C7B_0002D5;  /* jne 0x02D5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFE7)); /* mov word es:[bx+0x12], 0xFFE7 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x27)); /* mov word es:[bx+0x14], 0x27 */
    goto L_fn_16C7B_0002E4;                  /* jmp 0x02E4 */
L_fn_16C7B_0002D5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xD)); /* mov word es:[bx+0x12], 0xD */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0xF)); /* mov word es:[bx+0x14], 0xF */
L_fn_16C7B_0002E4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x38) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x38] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4))); /* mov ax, word es:[si+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_16C7B_000366;  /* jne 0x0366 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E))); /* mov ax, word es:[bx+0x1E] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_16C7B_000311;   /* je 0x0311 */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_16C7B_00032E;   /* je 0x032E */
    goto L_fn_16C7B_000349;                  /* jmp 0x0349 */
L_fn_16C7B_000311:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x3)); /* mov word es:[bx+0x1E], 0x3 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0323; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2A], dx */
    goto L_fn_16C7B_000349;                  /* jmp 0x0349 */
L_fn_16C7B_00032E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x2)); /* mov word es:[bx+0x1E], 0x2 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0340; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2A], dx */
L_fn_16C7B_000349:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E))); /* mov ax, word es:[bx+0x1E] */
    cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x538C)); /* add ax, 0x538C */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3A), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x3A], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x38], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x0)); /* mov word es:[bx+0x4], 0x0 */
L_fn_16C7B_000366:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
