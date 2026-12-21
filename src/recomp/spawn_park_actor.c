/*
 * spawn_park_actor.c - cleaned body of fn_1518F (linear 0x1518F).
 *
 * Far, entry 13C5:153F; reached by near calls that push CS and 0xFFFF.
 * No arguments. SI and DI are saved; a 0xE-byte frame holds three far
 * pointers and the record index. Stack check.
 *
 * Adds one park actor (visitor) if word ds:[0x452C] < 0x20. It finds the
 * first free 0x30-byte record (+0x12 == -1) in the 32 records at far
 * ds:[0xA5EE] and fills it:
 *   ds:[0xBA92] == 0: +6 = rand % 0x13; +0xA = rand % 2;
 *                     +8 = rand % 4 + 1
 *   otherwise:        +6 = (rand % 2) ? 0x24 : 0x2F; +0xA = 0;
 *                     +8 = rand % 10 + 10
 *   +4 = +6; location entry = ds:0x4744 + (+4) * 0xC
 *   +0x12 = index * 3 + 0x11; +0xE = word shape[0] (shape table far
 *     ds:[0x97F9], 0x19-byte entries)
 *   x +0 = entry[0] + rand % (entry[4] - entry[0] - 1 - +0xE) when
 *     +0xE < entry[4] - entry[0] (signed), else entry[0]
 *   y +2 = entry[2]; +0x10 = byte shape[8]; +0x14 = 0;
 *   +0x16 = (+0x10 >= 0xD); +0x18 = +0x1E = +0x1C = +0xC = 0
 *   if ds:[0xA5F6] >= 0xA: +0x2E = -1; otherwise the first free 11-byte
 *     slot at ds:0xA422 (word +6 == -1, 10 slots) gets byte +0xA = index,
 *     +0x2E = slot, slot +0/+8 from ds:0x4A12 or (ds:[0xBA92] != 0)
 *     0x280 / -1 with +0xC = 3 and +0xA = 0, slot +2 = ds:0x4A14,
 *     slot +6 = rand % 0xD + 0x79, slot +4 = byte shape[2], and
 *     ds:[0xA5F6]++.
 *   unless +0xC == 3: byte ds:0xA498[+4]++
 *   ds:[0x452C]++; ds:[0x452E]++
 * Called from update_pen_dinos (fn_1446A) when its spawn counter runs out.
 *
 * The name spawn_park_actor is inferred from behavior. fn_1518F is a
 * one-line shim.
 *
 * src/recomp/fn_1518F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_REC_SEG       (-0x2)  /* far pointer to the actor record */
#define LOCAL_REC_OFF       (-0x4)
#define LOCAL_LOC_SEG       (-0x6)  /* far pointer to the location entry */
#define LOCAL_LOC_OFF       (-0x8)
#define LOCAL_INDEX         (-0xA)
#define LOCAL_SLOT_SEG      (-0xC)  /* far pointer to the 11-byte slot */
#define LOCAL_SLOT_OFF      (-0xE)
#define ACTOR_RECORDS_OFF   0xA5EE  /* far pointer to the 0x30-byte records */
#define ACTOR_RECORDS_SEG   0xA5F0
#define REC_LOC_FROM        0x4
#define REC_LOC_TO          0x6
#define REC_TIMER           0x8
#define REC_DIR             0xA
#define REC_STATE           0xC
#define REC_WIDTH           0xE
#define REC_SHAPE           0x12
#define REC_LINK            0x2E
#define SHAPE_TABLE         0x97F9  /* far pointer: shape table */
#define LOCATION_TABLE      0x4744  /* 0xC-byte location entries */
#define LOCATION_COUNTS     (-0x5B68) /* byte table ds:0xA498 */
#define SLOT_RECORDS        0xA422  /* 11-byte slots */
#define SLOT_COUNT          0xA5F6
#define SLOT_X_TABLE        0x4A12
#define SLOT_Y_TABLE        0x4A14
#define COUNT_452C          0x452C
#define COUNT_452E          0x452E
#define DG_BA92             0xBA92


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_1518F(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_1518F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1518F_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1518F_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 0x20); /* cmp word ds:[0x452C], 0x20 */
//     if (cc_l(cpu)) goto L_fn_1518F_00001D;   /* jl 0x001D */
//     goto L_fn_1518F_0002A2;                  /* jmp 0x02A2 */
// L_fn_1518F_00001D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     goto L_fn_1518F_000299;                  /* jmp 0x0299 */
// L_fn_1518F_000032:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0xFFFF); /* cmp word es:[bx+0x12], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1518F_00003F;   /* je 0x003F */
//     goto L_fn_1518F_000292;                  /* jmp 0x0292 */
// L_fn_1518F_00003F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1518F_00007F;  /* jne 0x007F */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x13);              /* mov bx, 0x13 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x004F; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0061; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0073; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     goto L_fn_1518F_0000B8;                  /* jmp 0x00B8 */
// L_fn_1518F_00007F:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0088; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1518F_000093;   /* je 0x0093 */
//     cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
//     goto L_fn_1518F_000096;                  /* jmp 0x0096 */
// L_fn_1518F_000093:;
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
// L_fn_1518F_000096:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00AC; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
// L_fn_1518F_0000B8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4744)); /* add ax, 0x4744 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x11)); /* add ax, 0x11 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4))); /* mov ax, word es:[si+0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), cpu->ax); /* cmp word es:[bx+0xE], ax */
//     if (cc_l(cpu)) goto L_fn_1518F_00011D;   /* jl 0x011D */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     goto L_fn_1518F_000147;                  /* jmp 0x0147 */
// L_fn_1518F_00011D:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx))); /* sub dx, word es:[bx] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)))); /* sub dx, word es:[bx+0xE] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0137; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
// L_fn_1518F_000147:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov al, byte es:[bx+0x8] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x10], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0xD); /* cmp word es:[bx+0x10], 0xD */
//     if (cc_ge(cpu)) goto L_fn_1518F_000182;  /* jge 0x0182 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1518F_000185;                  /* jmp 0x0185 */
// L_fn_1518F_000182:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_1518F_000185:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x0)); /* mov word es:[bx+0x18], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x0)); /* mov word es:[bx+0x1E], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0xA); /* cmp word ds:[0xA5F6], 0xA */
//     if (cc_l(cpu)) goto L_fn_1518F_0001AE;   /* jl 0x01AE */
//     goto L_fn_1518F_000269;                  /* jmp 0x0269 */
// L_fn_1518F_0001AE:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0xA422)); /* mov word ss:[bp+-0xE], 0xA422 */
//     goto L_fn_1518F_00025F;                  /* jmp 0x025F */
// L_fn_1518F_0001BB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1518F_0001C8;   /* je 0x01C8 */
//     goto L_fn_1518F_00025A;                  /* jmp 0x025A */
// L_fn_1518F_0001C8:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xA], al */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(cpu->di)); /* mov word es:[bx+0x2E], di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1518F_0001FC;   /* je 0x01FC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x280)); /* mov word es:[bx], 0x280 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x8], 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x3)); /* mov word es:[bx+0xC], 0x3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
//     goto L_fn_1518F_000212;                  /* jmp 0x0212 */
// L_fn_1518F_0001FC:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4A12))); /* mov ax, word ds:[bx+0x4A12] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
// L_fn_1518F_000212:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4A14))); /* mov ax, word ds:[bx+0x4A14] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xD);               /* mov bx, 0xD */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x022C; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x79)); /* add dx, 0x79 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA5F6, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xA5F6] */
//     goto L_fn_1518F_000272;                  /* jmp 0x0272 */
// L_fn_1518F_00025A:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0xB))); /* add word ss:[bp+-0xE], 0xB */
// L_fn_1518F_00025F:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     if (cc_ge(cpu)) goto L_fn_1518F_000267;  /* jge 0x0267 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1518F_0001BB;                  /* jmp 0x01BB */
// L_fn_1518F_000267:;
//     goto L_fn_1518F_000272;                  /* jmp 0x0272 */
// L_fn_1518F_000269:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x2E], 0xFFFF */
// L_fn_1518F_000272:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x3); /* cmp word es:[bx+0xC], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1518F_000284;   /* je 0x0284 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[bx+-0x5B68] */
// L_fn_1518F_000284:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x452C] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x452E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x452E] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1518F_000292:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x30))); /* add word ss:[bp+-0x4], 0x30 */
// L_fn_1518F_000299:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x20); /* cmp word ss:[bp+-0xA], 0x20 */
//     if (cc_ge(cpu)) goto L_fn_1518F_0002A2;  /* jge 0x02A2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1518F_000032;                  /* jmp 0x0032 */
// L_fn_1518F_0002A2:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
#define LES_REC  { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
#define LES_LOC  { uint16_t _o = bp16(cpu, LOCAL_LOC_OFF); uint16_t _s = bp16(cpu, LOCAL_LOC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
#define LES_SLOT { uint16_t _o = bp16(cpu, LOCAL_SLOT_OFF); uint16_t _s = bp16(cpu, LOCAL_SLOT_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
#define LES_SHAPE { uint16_t _o = mem_read16(cpu, cpu->ds, SHAPE_TABLE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(SHAPE_TABLE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
#define RAND()   far_call(cpu, SEG_13C5, fn_01B4D) /* call 0000:1B4D */
#define CWD()    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000 /* cwd */
#define IDIV_BX(at) { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = at; recomp_div0("idiv16"); } } /* idiv bx */
#define SHL(v, c, n) { uint16_t _v = v; uint8_t _c = (n) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); v = (uint16_t)(_r); } } /* shl */

static void spawn_finish(CPU *cpu)
{
    /* Unless state +0xC == 3, count the actor in its location's byte */
    LES_REC
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE)), 0x3); /* cmp word es:[bx+0xC], 0x3 */
    if (!cc_e(cpu)) {                        /* je 0x0284 */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov bx, word es:[bx+0x4] */
        mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS), inc8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS)))); /* inc byte ds:[bx+-0x5B68] */
    }
    mem_write16(cpu, cpu->ds, COUNT_452C, inc16(cpu, mem_read16(cpu, cpu->ds, COUNT_452C))); /* inc word ds:[0x452C] */
    mem_write16(cpu, cpu->ds, COUNT_452E, inc16(cpu, mem_read16(cpu, cpu->ds, COUNT_452E))); /* inc word ds:[0x452E] */
}

void spawn_park_actor(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_1518F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_13C5);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNT_452C), 0x20); /* cmp word ds:[0x452C], 0x20 */
    if (cc_l(cpu)) {                         /* jl 0x001D; jmp 0x02A2 */
        /* Record pointer = far ds:[0xA5EE]; index [bp-0xA] = 0 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_SEG)); /* mov ax, word ds:[0xA5F0] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_OFF)); /* mov dx, word ds:[0xA5EE] */
        set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
        set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
        set_bp16(cpu, LOCAL_INDEX, (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */

        /* Find the first free record (+0x12 == -1) among the 32 */
        for (;;) {
            flags_cmp16(cpu, bp16(cpu, LOCAL_INDEX), 0x20); /* cmp word ss:[bp+-0xA], 0x20 */
            if (cc_ge(cpu)) break;           /* jge 0x02A2 */
            RECOMP_TICK(cpu);
            LES_REC
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_SHAPE)), 0xFFFF); /* cmp word es:[bx+0x12], 0xFFFF */
            if (cc_e(cpu)) {                 /* je 0x003F; jmp 0x0292 */
                /* Pick the location +6, direction +0xA and timer +8 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_BA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
                if (cc_e(cpu)) {             /* jne 0x007F */
                    RAND();
                    cpu->bx = (uint16_t)(0x13); /* mov bx, 0x13 */
                    CWD();
                    IDIV_BX(0x004F)
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
                    RAND();
                    cpu->bx = (uint16_t)(0x2); /* mov bx, 0x2 */
                    CWD();
                    IDIV_BX(0x0061)
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
                    RAND();
                    cpu->bx = (uint16_t)(0x4); /* mov bx, 0x4 */
                    CWD();
                    IDIV_BX(0x0073)
                    cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
                } else {
                    RAND();
                    cpu->bx = (uint16_t)(0x2); /* mov bx, 0x2 */
                    CWD();
                    IDIV_BX(0x0088)
                    cpu->dx = logic16(cpu, cpu->dx | cpu->dx); /* or dx, dx */
                    if (!cc_e(cpu))          /* je 0x0093 */
                        cpu->ax = (uint16_t)(0x24); /* mov ax, 0x24 */
                    else
                        cpu->ax = (uint16_t)(0x2F); /* mov ax, 0x2F */
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
                    RAND();
                    cpu->bx = (uint16_t)(0xA); /* mov bx, 0xA */
                    CWD();
                    IDIV_BX(0x00AC)
                    cpu->dx = flags_add16(cpu, cpu->dx, 0xA); /* add dx, 0xA */
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
                }

                /* +4 = +6; location table entry ds:0x4744 + (+4) * 0xC */
                LES_REC
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO))); /* mov ax, word es:[bx+0x6] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov ax, word es:[bx+0x4] */
                cpu->dx = (uint16_t)(0xC);   /* mov dx, 0xC */
                imul16(cpu, cpu->dx);        /* imul dx */
                cpu->ax = flags_add16(cpu, cpu->ax, LOCATION_TABLE); /* add ax, 0x4744 */
                set_bp16(cpu, LOCAL_LOC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
                set_bp16(cpu, LOCAL_LOC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */

                /* Shape +0x12 = index * 3 + 0x11; width +0xE = shape width */
                cpu->ax = bp16(cpu, LOCAL_INDEX); /* mov ax, word ss:[bp+-0xA] */
                SHL(cpu->ax, , 0x1)          /* shl ax, 0x1 */
                cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, LOCAL_INDEX)); /* add ax, word ss:[bp+-0xA] */
                cpu->ax = flags_add16(cpu, cpu->ax, 0x11); /* add ax, 0x11 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_SHAPE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_SHAPE))); /* mov ax, word es:[bx+0x12] */
                cpu->dx = (uint16_t)(0x19);  /* mov dx, 0x19 */
                imul16(cpu, cpu->dx);        /* imul dx */
                LES_SHAPE
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WIDTH), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */

                /* x: random inside the location's span if the shape fits */
                push16(cpu, cpu->es);        /* push es */
                { uint16_t _o = bp16(cpu, LOCAL_LOC_OFF); uint16_t _s = bp16(cpu, LOCAL_LOC_OFF + 2); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x8] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4))); /* mov ax, word es:[si+0x4] */
                cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si)); /* sub ax, word es:[si] */
                cpu->es = (uint16_t)(pop16(cpu)); /* pop es */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WIDTH)), cpu->ax); /* cmp word es:[bx+0xE], ax */
                if (cc_l(cpu)) {             /* jl 0x011D */
                    RAND();
                    LES_LOC
                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
                    cpu->dx = flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx)); /* sub dx, word es:[bx] */
                    cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
                    LES_REC
                    cpu->dx = flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_WIDTH))); /* sub dx, word es:[bx+0xE] */
                    push16(cpu, cpu->dx);    /* push dx */
                    CWD();
                    cpu->bx = (uint16_t)(pop16(cpu)); /* pop bx */
                    IDIV_BX(0x0137)
                    LES_LOC
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
                    LES_REC
                    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
                } else {
                    LES_LOC
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                    LES_REC
                    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
                }

                /* y +2 = location entry +2; +0x10 = shape byte +8 */
                LES_LOC
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_SHAPE))); /* mov ax, word es:[bx+0x12] */
                cpu->dx = (uint16_t)(0x19);  /* mov dx, 0x19 */
                imul16(cpu, cpu->dx);        /* imul dx */
                LES_SHAPE
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov al, byte es:[bx+0x8] */
                cpu->ah = (uint8_t)(0x0);    /* mov ah, 0x0 */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x10], ax */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0xD); /* cmp word es:[bx+0x10], 0xD */
                if (cc_ge(cpu))              /* jge 0x0182 */
                    cpu->ax = (uint16_t)(0x1); /* mov ax, 0x1 */
                else
                    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x0)); /* mov word es:[bx+0x18], 0x0 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x0)); /* mov word es:[bx+0x1E], 0x0 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */

                /* Link a free 11-byte slot (ds:0xA422, +6 == -1), if fewer than 10 in use */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SLOT_COUNT), 0xA); /* cmp word ds:[0xA5F6], 0xA */
                if (!cc_l(cpu)) {            /* jl 0x01AE; jmp 0x0269 */
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x2E], 0xFFFF */
                } else {
                    cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */
                    set_bp16(cpu, LOCAL_SLOT_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
                    set_bp16(cpu, LOCAL_SLOT_OFF, (uint16_t)(SLOT_RECORDS)); /* mov word ss:[bp+-0xE], 0xA422 */
                    for (;;) {
                        flags_cmp16(cpu, cpu->di, 0xA); /* cmp di, 0xA */
                        if (cc_ge(cpu)) break; /* jge 0x0267 */
                        RECOMP_TICK(cpu);
                        LES_SLOT
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
                        if (cc_e(cpu)) {     /* je 0x01C8; jmp 0x025A */
                            cpu->al = bp8(cpu, LOCAL_INDEX); /* mov al, byte ss:[bp+-0xA] */
                            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xA], al */
                            LES_REC
                            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK), (uint16_t)(cpu->di)); /* mov word es:[bx+0x2E], di */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_BA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
                            if (!cc_e(cpu)) { /* je 0x01FC */
                                LES_SLOT
                                mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x280)); /* mov word es:[bx], 0x280 */
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x8], 0xFFFF */
                                LES_REC
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE), (uint16_t)(0x3)); /* mov word es:[bx+0xC], 0x3 */
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
                            } else {
                                cpu->bx = (uint16_t)(cpu->di); /* mov bx, di */
                                cpu->cl = (uint8_t)(0x2); /* mov cl, 0x2 */
                                SHL(cpu->bx, cpu->cl, cpu->cl) /* shl bx, cl */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SLOT_X_TABLE))); /* mov ax, word ds:[bx+0x4A12] */
                                LES_SLOT
                                mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
                            }
                            cpu->bx = (uint16_t)(cpu->di); /* mov bx, di */
                            cpu->cl = (uint8_t)(0x2); /* mov cl, 0x2 */
                            SHL(cpu->bx, cpu->cl, cpu->cl) /* shl bx, cl */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SLOT_Y_TABLE))); /* mov ax, word ds:[bx+0x4A14] */
                            LES_SLOT
                            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
                            RAND();
                            cpu->bx = (uint16_t)(0xD); /* mov bx, 0xD */
                            CWD();
                            IDIV_BX(0x022C)
                            cpu->dx = flags_add16(cpu, cpu->dx, 0x79); /* add dx, 0x79 */
                            LES_SLOT
                            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                            cpu->dx = (uint16_t)(0x19); /* mov dx, 0x19 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            LES_SHAPE
                            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
                            cpu->ah = (uint8_t)(0x0); /* mov ah, 0x0 */
                            LES_SLOT
                            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
                            mem_write16(cpu, cpu->ds, SLOT_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, SLOT_COUNT))); /* inc word ds:[0xA5F6] */
                            break;
                        }
                        cpu->di = inc16(cpu, cpu->di); /* inc di */
                        set_bp16(cpu, LOCAL_SLOT_OFF, flags_add16(cpu, bp16(cpu, LOCAL_SLOT_OFF), 0xB)); /* add word ss:[bp+-0xE], 0xB */
                    }
                }

                spawn_finish(cpu);
                break;                       /* returns after spawning one */
            }
            set_bp16(cpu, LOCAL_INDEX, inc16(cpu, bp16(cpu, LOCAL_INDEX))); /* inc word ss:[bp+-0xA] */
            set_bp16(cpu, LOCAL_REC_OFF, flags_add16(cpu, bp16(cpu, LOCAL_REC_OFF), 0x30)); /* add word ss:[bp+-0x4], 0x30 */
        }
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1518F(CPU *cpu) { spawn_park_actor(cpu); }
