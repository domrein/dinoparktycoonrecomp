/*
 * step_park_actor.c - cleaned body of fn_15437 (linear 0x15437).
 *
 * Far, entry 13C5:17E7; reached by near call that pushes CS and 0xFFFF.
 * One word argument: actor index ss:[bp+6] (SI). SI is saved; a 4-byte
 * frame holds the far pointer to the 0x30-byte actor record
 * (far ds:[0xA5EE] + index * 0x30). Stack check.
 *
 * Advances one park actor by one tick:
 *   - skips actor 0x15 unless +0x12 == 0x50;
 *   - if wait timer +0x1C != 0:
 *       state +0xC == 2: if byte ds:0xA498[+6] == 0, clears +0x1C and
 *         calls commit_actor_location(record);
 *       otherwise: decrements +0x1C, calling commit_actor_location(record)
 *         when it reaches 0;
 *       sets animation frame +0x14 = 1 and returns;
 *   - if step delay +0x18 != 0: decrements +0x18 and returns;
 *   - if steps remaining +0x1E == 0: calls update_park_actor(index),
 *     else decrements +0x1E;
 *   - Bresenham step: if +0x20 >= 0 adds (+0x26, +0x28, +0x2A) to
 *     (+0x0, +0x2, +0x20), else adds (+0x22, +0x24, +0x2C);
 *   - increments frame +0x14 mod 4 and reloads +0x18 = +0x16.
 *
 * The lifted body continues after the retf at L_fn_15437_000120 with an
 * unreachable function tail. It is not reached from this entry and stays
 * unchanged in the commented lifted copy.
 *
 * The name step_park_actor is inferred from behavior. fn_15437 is a
 * one-line shim.
 *
 * src/recomp/fn_15437_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_INDEX           0x6
#define LOCAL_REC_SEG       (-0x2)
#define LOCAL_REC_OFF       (-0x4)
#define ACTOR_RECORDS_OFF   0xA5EE
#define ACTOR_RECORDS_SEG   0xA5F0
#define ACTOR_REC_SIZE      0x30
#define SPECIAL_ACTOR       0x15
#define SPECIAL_READY       0x50
#define REC_X               0x0
#define REC_Y               0x2
#define REC_LOC_TO          0x6
#define REC_STATE           0xC
#define REC_KIND            0x12
#define REC_FRAME           0x14
#define REC_DELAY_RELOAD    0x16
#define REC_DELAY           0x18
#define REC_WAIT            0x1C
#define REC_STEPS           0x1E
#define REC_ERR             0x20
#define REC_DX_NEG          0x22
#define REC_DY_NEG          0x24
#define REC_DX_POS          0x26
#define REC_DY_POS          0x28
#define REC_ERR_POS         0x2A
#define REC_ERR_NEG         0x2C
#define LOCATION_COUNTS     (-0x5B68) /* byte table ds:0xA498 */

static inline void load_rec_ptr(CPU *cpu)
{
    cpu->bx = bp16(cpu, LOCAL_REC_OFF);
    cpu->es = bp16(cpu, LOCAL_REC_SEG);
}


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_15437(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_15437");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15437_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15437_000015:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_15437_00003E;  /* jne 0x003E */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
//     if (cc_e(cpu)) goto L_fn_15437_00003E;   /* je 0x003E */
//     goto L_fn_15437_000120;                  /* jmp 0x0120 */
// L_fn_15437_00003E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0x0); /* cmp word es:[bx+0x1C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_15437_000096;   /* je 0x0096 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_15437_000074;  /* jne 0x0074 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_15437_000088;  /* jne 0x0088 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14CAB(cpu);                           /* call 0xF874 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_15437_000088;                  /* jmp 0x0088 */
//     goto L_fn_15437_000088;                  /* jmp 0x0088 */
// L_fn_15437_000074:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x1C] */
//     if (cc_ne(cpu)) goto L_fn_15437_000088;  /* jne 0x0088 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14CAB(cpu);                           /* call 0xF874 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_15437_000088:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x1)); /* mov word es:[bx+0x14], 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_15437_000096:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 0x0); /* cmp word es:[bx+0x18], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_15437_000119;  /* jne 0x0119 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E)), 0x0); /* cmp word es:[bx+0x1E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_15437_0000B1;  /* jne 0x00B1 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14CFC(cpu);                           /* call 0xF8C5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_15437_0000B8;                  /* jmp 0x00B8 */
// L_fn_15437_0000B1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x1E] */
// L_fn_15437_0000B8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), 0x0); /* cmp word es:[bx+0x20], 0x0 */
//     if (cc_l(cpu)) goto L_fn_15437_0000DB;   /* jl 0x00DB */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* mov ax, word es:[bx+0x28] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), cpu->ax))); /* add word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov ax, word es:[bx+0x26] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A))); /* mov ax, word es:[bx+0x2A] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), cpu->ax))); /* add word es:[bx+0x20], ax */
//     goto L_fn_15437_0000F5;                  /* jmp 0x00F5 */
// L_fn_15437_0000DB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov ax, word es:[bx+0x24] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), cpu->ax))); /* add word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), cpu->ax))); /* add word es:[bx+0x20], ax */
// L_fn_15437_0000F5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x14] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)), 0x4); /* cmp word es:[bx+0x14], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_15437_000109;  /* jne 0x0109 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
// L_fn_15437_000109:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov ax, word es:[bx+0x16] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x18], ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_15437_000119:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x18] */
// L_fn_15437_000120:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15437_000132;   /* ja 0x0132 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15437_000132:;
//     cpu->ax = (uint16_t)(0x3A);              /* mov ax, 0x3A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA498);            /* mov ax, 0xA498 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_15437_000161;                  /* jmp 0x0161 */
// L_fn_15437_00014A:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0153; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B2C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5B2C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_15437_000161:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_15437_00014A;   /* jl 0x014A */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_15437_00017E;                  /* jmp 0x017E */
// L_fn_15437_00016A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA5EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA5EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA5EE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_15437_00017E:;
//     flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_15437_00016A;   /* jl 0x016A */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov di, word ds:[0xBFBF] */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_15437_000197;  /* jne 0x0197 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
//     if (cc_e(cpu)) goto L_fn_15437_000197;   /* je 0x0197 */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_15437_000197:;
//     mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(0x0)); /* mov word ds:[0x452C], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_15437_0001A6;                  /* jmp 0x01A6 */
// L_fn_15437_0001A1:;
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1518F(cpu);                           /* call 0xFD58 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_15437_0001A6:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_15437_0001A1;   /* jl 0x01A1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x452C)); /* mov ax, word ds:[0x452C] */
//     mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(cpu->ax)); /* mov word ds:[0x452E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8C), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_15437_0001D7;  /* jne 0x01D7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0x0); /* cmp word ds:[0xA5F6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_15437_0001D7;   /* je 0x01D7 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0xA5F6); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01C4; recomp_div0("idiv16"); } } /* idiv word ds:[0xA5F6] */
//     cpu->bx = (uint16_t)(0xB);               /* mov bx, 0xB */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0x86)); /* mov word ds:[bx+-0x5BD8], 0x86 */
// L_fn_15437_0001D7:;
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_141ED(cpu);                           /* call 0xEDB6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void step_park_actor(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15437");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_INDEX);          /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);

    /* Compute far pointer to actor record: far ds:[0xA5EE] + si * 0x30 */
    cpu->ax = cpu->si;                       /* mov ax, si */
    cpu->dx = ACTOR_REC_SIZE;                /* mov dx, 0x30 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dx = mem_read16(cpu, cpu->ds, ACTOR_RECORDS_SEG); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = mem_read16(cpu, cpu->ds, ACTOR_RECORDS_OFF); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    set_bp16(cpu, LOCAL_REC_SEG, cpu->dx);   /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_REC_OFF, cpu->bx);   /* mov word ss:[bp+-0x4], bx */

    /* Actor 0x15 only runs when its +0x12 kind is 0x50 */
    flags_cmp16(cpu, cpu->si, SPECIAL_ACTOR); /* cmp si, 0x15 */
    if (cc_e(cpu)) {
        cpu->es = bp16(cpu, LOCAL_REC_SEG);  /* mov es, word ss:[bp+-0x2] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_KIND)), SPECIAL_READY);
        if (!cc_e(cpu)) {
            cpu->si = pop16(cpu);            /* pop si */
            cpu->sp = cpu->bp;               /* mov sp, bp */
            cpu->bp = pop16(cpu);            /* pop bp */
            far_return(cpu);                 /* retf */
            return;
        }
    }

    /* Waiting state (+0x1C != 0): hold frame 1 and commit once wait finishes */
    load_rec_ptr(cpu);                       /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WAIT)), 0x0);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE)), 0x2);
        if (cc_e(cpu)) {
            cpu->bx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO));
            cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS));
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
            if (cc_e(cpu)) {
                cpu->bx = bp16(cpu, LOCAL_REC_OFF);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WAIT), 0x0);
                push16(cpu, bp16(cpu, LOCAL_REC_SEG));
                push16(cpu, cpu->bx);
                far_call(cpu, SEG_13C5, commit_actor_location);
                pop_args(cpu, 0x4);
            }
        } else {
            load_rec_ptr(cpu);
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WAIT),
                dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WAIT))));
            if (cc_e(cpu)) {
                push16(cpu, bp16(cpu, LOCAL_REC_SEG));
                push16(cpu, cpu->bx);
                far_call(cpu, SEG_13C5, commit_actor_location);
                pop_args(cpu, 0x4);
            }
        }
        load_rec_ptr(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FRAME), 0x1);
        cpu->si = pop16(cpu);                /* pop si */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* Delay countdown (+0x18 != 0) */
    load_rec_ptr(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DELAY)), 0x0);
    if (!cc_e(cpu)) {
        load_rec_ptr(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DELAY),
            dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DELAY))));
        cpu->si = pop16(cpu);                /* pop si */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* Advance path segment when steps remaining (+0x1E) hits 0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STEPS)), 0x0);
    if (cc_e(cpu)) {
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_13C5, update_park_actor); /* push cs + call 0xF8C5 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
    } else {
        load_rec_ptr(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STEPS),
            dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STEPS))));
    }

    /* Bresenham movement step */
    load_rec_ptr(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR)), 0x0);
    if (!cc_l(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DY_POS));
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_Y),
            flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_Y)), cpu->ax));
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DX_POS));
        mem_write16(cpu, cpu->es, cpu->bx,
            flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax));
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR_POS));
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR),
            flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR)), cpu->ax));
    } else {
        load_rec_ptr(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DY_NEG));
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_Y),
            flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_Y)), cpu->ax));
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DX_NEG));
        mem_write16(cpu, cpu->es, cpu->bx,
            flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax));
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR_NEG));
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR),
            flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_ERR)), cpu->ax));
    }

    /* Cycle animation frame (+0x14) 0..3 and reload step delay */
    load_rec_ptr(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FRAME),
        inc16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FRAME))));
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FRAME)), 0x4);
    if (cc_e(cpu))
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FRAME), 0x0);

    load_rec_ptr(cpu);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DELAY_RELOAD));
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DELAY), cpu->ax);

    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_15437(CPU *cpu) { step_park_actor(cpu); }
