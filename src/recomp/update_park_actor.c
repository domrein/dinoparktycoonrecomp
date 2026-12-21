/*
 * update_park_actor.c - cleaned body of fn_14CFC (linear 0x14CFC).
 *
 * Far, entry 13C5:10AC; reached by near calls that push CS and 0xFFFF.
 * One word argument: actor index ss:[bp+6] (SI). SI and DI are saved; a
 * 0xA-byte frame holds the record pointer, the location entry pointer
 * and a kind. Stack check. Called from fn_14326 and fn_15437.
 *
 * Advances one 0x30-byte park actor record (far ds:[0xA5EE] + index * 0x30):
 *   if +0xC != 2: +0x1C = 0
 *   actor 0x15 with +0x12 == 0x50, ds:[0xA4DA] != -100: 1 in 4 chance
 *     (+0x12 = 0x71, +0x18 = 2)
 *   +4 = +6; step the location from the 0xC-byte entry ds:0x4744[+4 * 0xC]
 *   when the timer +8 runs out, pick new timers (state +0xC == 2 uses
 *     locations 0x17 / 0x1C / 0x21 and the word table ds:0xA4D4)
 *   next location +6 in 1000..1004: jump table cs:0x1535 (5 entries)
 *     1000..1002: maybe move on to a free location, else by direction +0xA
 *     1003: choose 0x2A / 0x2B from the linked slot +0x2E or at random
 *     1004: linked slot, or remove_park_actor(index); SI = -1
 *   if SI != -1: fn_14AB3(SI); if DI != 0: commit_actor_location(record)
 *
 * The lifted body continues after the retf with jump-table data and a
 * copy of spawn_park_actor (fn_1518F). They are not reached from this
 * entry and stay unchanged in the commented lifted copy.
 *
 * The name update_park_actor is inferred from behavior. fn_14CFC is a
 * one-line shim.
 *
 * src/recomp/fn_14CFC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_INDEX          0x6
#define LOCAL_REC_SEG      (-0x2)
#define LOCAL_REC_OFF      (-0x4)
#define LOCAL_KIND         (-0x6)
#define LOCAL_LOC_SEG      (-0x8)
#define LOCAL_LOC_OFF      (-0xA)
#define ACTOR_RECORDS_OFF  0xA5EE
#define ACTOR_RECORDS_SEG  0xA5F0
#define REC_LOC_FROM       0x4
#define REC_LOC_TO         0x6
#define REC_TIMER          0x8
#define REC_DIR            0xA
#define REC_STATE          0xC
#define REC_LINK           0x2E
#define LOCATION_TABLE     0x4744
#define LOCATION_COUNTS    (-0x5B68) /* byte table ds:0xA498 */
#define KIND_TABLE         (-0x5B2C) /* word table ds:0xA4D4 */
#define SLOT_FIELD_8       (-0x5BD6) /* ds:0xA422 + 8 */
#define DG_A4DA            0xA4DA


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_14CFC(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_14CFC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_14CFC_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_14CFC_000016:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000040;   /* je 0x0040 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
// L_fn_14CFC_000040:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_e(cpu)) goto L_fn_14CFC_000075;   /* je 0x0075 */
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000075;  /* jne 0x0075 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000075;  /* jne 0x0075 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x005F; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000075;  /* jne 0x0075 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x71)); /* mov word es:[bx+0x12], 0x71 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x2)); /* mov word es:[bx+0x18], 0x2 */
// L_fn_14CFC_000075:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4744)); /* add ax, 0x4744 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_0000C7;   /* je 0x00C7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x25); /* cmp word es:[bx+0x4], 0x25 */
//     if (cc_l(cpu)) goto L_fn_14CFC_0000C7;   /* jl 0x00C7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x2E); /* cmp word es:[bx+0x4], 0x2E */
//     if (cc_g(cpu)) goto L_fn_14CFC_0000C7;   /* jg 0x00C7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_0000C7;  /* jne 0x00C7 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x2)); /* mov word es:[bx+0x8], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     goto L_fn_14CFC_00010B;                  /* jmp 0x010B */
// L_fn_14CFC_0000C7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_0000E1;   /* je 0x00E1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     goto L_fn_14CFC_0000EF;                  /* jmp 0x00EF */
// L_fn_14CFC_0000E1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
// L_fn_14CFC_0000EF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* cmp ax, word es:[bx+0xA] */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000104;  /* jne 0x0104 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)) ^ 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(_r)); } /* xor word es:[bx+0xA], 0x1 */
// L_fn_14CFC_000104:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
// L_fn_14CFC_00010B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_le(cpu)) goto L_fn_14CFC_000118;  /* jle 0x0118 */
//     goto L_fn_14CFC_0001FB;                  /* jmp 0x01FB */
// L_fn_14CFC_000118:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000122;   /* je 0x0122 */
//     goto L_fn_14CFC_0001C1;                  /* jmp 0x01C1 */
// L_fn_14CFC_000122:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     flags_cmp16(cpu, cpu->ax, 0x17);         /* cmp ax, 0x17 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000137;   /* je 0x0137 */
//     flags_cmp16(cpu, cpu->ax, 0x1C);         /* cmp ax, 0x1C */
//     if (cc_e(cpu)) goto L_fn_14CFC_00014B;   /* je 0x014B */
//     flags_cmp16(cpu, cpu->ax, 0x21);         /* cmp ax, 0x21 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000152;   /* je 0x0152 */
//     goto L_fn_14CFC_00018F;                  /* jmp 0x018F */
// L_fn_14CFC_000137:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000160;  /* jne 0x0160 */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(0x1)); /* mov word ds:[0xA4DA], 0x1 */
//     goto L_fn_14CFC_000160;                  /* jmp 0x0160 */
//     goto L_fn_14CFC_000160;                  /* jmp 0x0160 */
// L_fn_14CFC_00014B:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     goto L_fn_14CFC_000160;                  /* jmp 0x0160 */
// L_fn_14CFC_000152:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
// L_fn_14CFC_000160:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B2C))); /* mov ax, word ds:[bx+-0x5B2C] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x1C], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0181; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
// L_fn_14CFC_00018F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_14CFC_0001B0;  /* jne 0x01B0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
// L_fn_14CFC_0001B0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x3E8)); /* mov word es:[bx+0x1C], 0x3E8 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
// L_fn_14CFC_0001C1:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01CA; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01DC; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x1C], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01EE; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
//     goto L_fn_14CFC_0001FE;                  /* jmp 0x01FE */
// L_fn_14CFC_0001FB:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_14CFC_0001FE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x3E8); /* cmp word es:[bx+0x6], 0x3E8 */
//     if (cc_ge(cpu)) goto L_fn_14CFC_00020C;  /* jge 0x020C */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_00020C:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x3E8)); /* sub bx, 0x3E8 */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_be(cpu)) goto L_fn_14CFC_00021C;  /* jbe 0x021C */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_00021C:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x1535)); /* jmp word cs:[bx+0x1535] */
//       switch (_t) {
//         case 0x12CF: goto L_fn_14CFC_000223;
//         case 0x135E: goto L_fn_14CFC_0002B2;
//         case 0x13C6: goto L_fn_14CFC_00031A;
//         case 0x142E: goto L_fn_14CFC_000382;
//         case 0x14B2: goto L_fn_14CFC_000406;
//         default: recomp_dispatch(cpu, SEG_13C5, _t); return;
//       } }
// L_fn_14CFC_000223:;
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_00022F;  /* jne 0x022F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000290;  /* jne 0x0290 */
// L_fn_14CFC_00022F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov ax, word ds:[0xBFBF] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x452E)); /* cmp ax, word ds:[0x452E] */
//     if (cc_ge(cpu)) goto L_fn_14CFC_000256;  /* jge 0x0256 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x22)); /* mov word es:[bx+0x6], 0x22 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x2)); /* mov word es:[bx+0x8], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000256:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC3), 0x0); /* cmp word ds:[0xBFC3], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000290;   /* je 0x0290 */
//     cpu->bx = (uint16_t)(0x18);              /* mov bx, 0x18 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC3))); /* sub bx, word ds:[0xBFC3] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000290;  /* jne 0x0290 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFC3))); /* sub ax, word ds:[0xBFC3] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x2)); /* mov word es:[bx+0xC], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000290:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_0002A3;   /* je 0x02A3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x10)); /* mov word es:[bx+0x6], 0x10 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_0002A3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_0002B2:;
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_0002BE;  /* jne 0x02BE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_ne(cpu)) goto L_fn_14CFC_0002F8;  /* jne 0x02F8 */
// L_fn_14CFC_0002BE:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC5), 0x0); /* cmp word ds:[0xBFC5], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_0002F8;   /* je 0x02F8 */
//     cpu->bx = (uint16_t)(0x1D);              /* mov bx, 0x1D */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC5))); /* sub bx, word ds:[0xBFC5] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_14CFC_0002F8;  /* jne 0x02F8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1D);              /* mov ax, 0x1D */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFC5))); /* sub ax, word ds:[0xBFC5] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x2)); /* mov word es:[bx+0xC], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_0002F8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_00030B;   /* je 0x030B */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xD)); /* mov word es:[bx+0x6], 0xD */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_00030B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xB)); /* mov word es:[bx+0x6], 0xB */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_00031A:;
//     flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000326;  /* jne 0x0326 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000360;  /* jne 0x0360 */
// L_fn_14CFC_000326:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC1), 0x0); /* cmp word ds:[0xBFC1], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000360;   /* je 0x0360 */
//     cpu->bx = (uint16_t)(0x22);              /* mov bx, 0x22 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC1))); /* sub bx, word ds:[0xBFC1] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000360;  /* jne 0x0360 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFC1))); /* sub ax, word ds:[0xBFC1] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x2)); /* mov word es:[bx+0xC], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000360:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000373;   /* je 0x0373 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2)); /* mov word es:[bx+0x6], 0x2 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000373:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000382:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14CFC_0003CD;   /* je 0x03CD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)), 0x6); /* cmp word es:[bx+0x2E], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_14CFC_0003B3;  /* jge 0x03B3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2A)); /* mov word es:[bx+0x6], 0x2A */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)))); /* sub ax, word es:[bx+0x2E] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_0003B3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2B)); /* mov word es:[bx+0x6], 0x2B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word es:[bx+0x2E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFB)); /* add ax, 0xFFFB */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_0003CD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x03DF; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_14CFC_0003F0;   /* je 0x03F0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2A)); /* mov word es:[bx+0x6], 0x2A */
//     goto L_fn_14CFC_0003F9;                  /* jmp 0x03F9 */
// L_fn_14CFC_0003F0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x2B)); /* mov word es:[bx+0x6], 0x2B */
// L_fn_14CFC_0003F9:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x14)); /* mov word es:[bx+0x8], 0x14 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
//     goto L_fn_14CFC_000465;                  /* jmp 0x0465 */
// L_fn_14CFC_000406:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14CFC_00045A;   /* je 0x045A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000433;   /* je 0x0433 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word es:[bx+0x2E] */
//     cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD6), (uint16_t)(0x1)); /* mov word ds:[bx+-0x5BD6], 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x3)); /* mov word es:[bx+0xC], 0x3 */
//     goto L_fn_14CFC_000462;                  /* jmp 0x0462 */
// L_fn_14CFC_000433:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word es:[bx+0x2E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x25)); /* add ax, 0x25 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x044A; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     goto L_fn_14CFC_000462;                  /* jmp 0x0462 */
//     goto L_fn_14CFC_000462;                  /* jmp 0x0462 */
// L_fn_14CFC_00045A:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_142D0(cpu);                           /* call 0xF5D4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_14CFC_000462:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_14CFC_000465:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14CFC_000483;   /* je 0x0483 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14AB3(cpu);                           /* call 0xFDB7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_14CFC_000483;   /* je 0x0483 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14CAB(cpu);                           /* call 0xFFAF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_14CFC_000483:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     /* iret - return from interrupt */       /* iret */
//     return;
//     cpu->bl = (uint8_t)(flags_adc(cpu, cpu->bl, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x13)), 8)); /* adc bl, byte ss:[bp+0x13] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(0x2E)); /* mov byte ss:[bp+di], 0x2E */
//     cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0xB2, 8)); /* adc al, 0xB2 */
//     cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x55, 8)); /* adc al, 0x55 */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_14CFC_0004A6;   /* ja 0x04A6 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_14CFC_0004A6:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 0x20); /* cmp word ds:[0x452C], 0x20 */
//     if (cc_l(cpu)) goto L_fn_14CFC_0004B0;   /* jl 0x04B0 */
//     goto L_fn_14CFC_000735;                  /* jmp 0x0735 */
// L_fn_14CFC_0004B0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     goto L_fn_14CFC_00072C;                  /* jmp 0x072C */
// L_fn_14CFC_0004C5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0xFFFF); /* cmp word es:[bx+0x12], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14CFC_0004D2;   /* je 0x04D2 */
//     goto L_fn_14CFC_000725;                  /* jmp 0x0725 */
// L_fn_14CFC_0004D2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_14CFC_000512;  /* jne 0x0512 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x13);              /* mov bx, 0x13 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x04E2; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x04F4; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0506; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     goto L_fn_14CFC_00054B;                  /* jmp 0x054B */
// L_fn_14CFC_000512:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x051B; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_14CFC_000526;   /* je 0x0526 */
//     cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
//     goto L_fn_14CFC_000529;                  /* jmp 0x0529 */
// L_fn_14CFC_000526:;
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
// L_fn_14CFC_000529:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x053F; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
// L_fn_14CFC_00054B:;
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
//     if (cc_l(cpu)) goto L_fn_14CFC_0005B0;   /* jl 0x05B0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     goto L_fn_14CFC_0005DA;                  /* jmp 0x05DA */
// L_fn_14CFC_0005B0:;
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
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x05CA; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
// L_fn_14CFC_0005DA:;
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
//     if (cc_ge(cpu)) goto L_fn_14CFC_000615;  /* jge 0x0615 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_14CFC_000618;                  /* jmp 0x0618 */
// L_fn_14CFC_000615:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_14CFC_000618:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x0)); /* mov word es:[bx+0x18], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(0x0)); /* mov word es:[bx+0x1E], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0xA); /* cmp word ds:[0xA5F6], 0xA */
//     if (cc_l(cpu)) goto L_fn_14CFC_000641;   /* jl 0x0641 */
//     goto L_fn_14CFC_0006FC;                  /* jmp 0x06FC */
// L_fn_14CFC_000641:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0xA422)); /* mov word ss:[bp+-0xE], 0xA422 */
//     goto L_fn_14CFC_0006F2;                  /* jmp 0x06F2 */
// L_fn_14CFC_00064E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14CFC_00065B;   /* je 0x065B */
//     goto L_fn_14CFC_0006ED;                  /* jmp 0x06ED */
// L_fn_14CFC_00065B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xA], al */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(cpu->di)); /* mov word es:[bx+0x2E], di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_14CFC_00068F;   /* je 0x068F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x280)); /* mov word es:[bx], 0x280 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x8], 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x3)); /* mov word es:[bx+0xC], 0x3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
//     goto L_fn_14CFC_0006A5;                  /* jmp 0x06A5 */
// L_fn_14CFC_00068F:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4A12))); /* mov ax, word ds:[bx+0x4A12] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
// L_fn_14CFC_0006A5:;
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
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x06BF; recomp_div0("idiv16"); } } /* idiv bx */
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
//     goto L_fn_14CFC_000705;                  /* jmp 0x0705 */
// L_fn_14CFC_0006ED:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0xB))); /* add word ss:[bp+-0xE], 0xB */
// L_fn_14CFC_0006F2:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     if (cc_ge(cpu)) goto L_fn_14CFC_0006FA;  /* jge 0x06FA */
//     RECOMP_TICK(cpu);
//     goto L_fn_14CFC_00064E;                  /* jmp 0x064E */
// L_fn_14CFC_0006FA:;
//     goto L_fn_14CFC_000705;                  /* jmp 0x0705 */
// L_fn_14CFC_0006FC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x2E], 0xFFFF */
// L_fn_14CFC_000705:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x3); /* cmp word es:[bx+0xC], 0x3 */
//     if (cc_e(cpu)) goto L_fn_14CFC_000717;   /* je 0x0717 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[bx+-0x5B68] */
// L_fn_14CFC_000717:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x452C] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x452E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x452E] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_14CFC_000725:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x30))); /* add word ss:[bp+-0x4], 0x30 */
// L_fn_14CFC_00072C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x20); /* cmp word ss:[bp+-0xA], 0x20 */
//     if (cc_ge(cpu)) goto L_fn_14CFC_000735;  /* jge 0x0735 */
//     RECOMP_TICK(cpu);
//     goto L_fn_14CFC_0004C5;                  /* jmp 0x04C5 */
// L_fn_14CFC_000735:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
//
#define LES_REC { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
#define LES_LOC { uint16_t _o = bp16(cpu, LOCAL_LOC_OFF); uint16_t _s = bp16(cpu, LOCAL_LOC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */

/* Locations 1000..1002: si != 0x15 or ds:[0xA4DA] == -100 lets the actor
 * move on (case 0 first checks the actor count); otherwise, and when the
 * move is not possible, the next location depends on direction +0xA. */
static void exit_location(CPU *cpu, int case0, uint16_t count_dg, uint16_t base,
                          uint16_t dir1, uint16_t dir0)
{
    int move_on = 1;
    flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
    if (!cc_ne(cpu)) {                       /* jne move-on part */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_A4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
        if (cc_ne(cpu)) move_on = 0;         /* jne direction part */
    }
    if (move_on && case0) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov ax, word ds:[0xBFBF] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x452E)); /* cmp ax, word ds:[0x452E] */
        if (!cc_ge(cpu)) {                   /* jge next check */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x22)); /* mov word es:[bx+0x6], 0x22 */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x2)); /* mov word es:[bx+0x8], 0x2 */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
            return;
        }
    }
    if (move_on) {
        int free_loc = 0;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, count_dg), 0x0); /* cmp word ds:[count], 0x0 */
        if (!cc_e(cpu)) {                    /* je direction part */
            cpu->bx = (uint16_t)(base);      /* mov bx, base */
            cpu->bx = flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, count_dg)); /* sub bx, word ds:[count] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS))); /* mov al, byte ds:[bx+-0x5B68] */
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
            if (cc_e(cpu)) free_loc = 1;     /* jne direction part */
        }
        if (free_loc) {
            LES_REC
            cpu->ax = (uint16_t)(base);      /* mov ax, base */
            cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, count_dg)); /* sub ax, word ds:[count] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x2)); /* mov word es:[bx+0xC], 0x2 */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
            return;
        }
    }
    LES_REC
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
    if (!cc_e(cpu)) {                        /* je other direction */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(dir1)); /* mov word es:[bx+0x6], dir1 */
    } else {
        LES_REC
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(dir0)); /* mov word es:[bx+0x6], dir0 */
    }
}

void update_park_actor(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14CFC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, ARG_INDEX);          /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);

    /* DI = 1 (commit the location later); record = far ds:[0xA5EE] + si * 0x30 */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_SEG)); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_OFF)); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    cpu->es = bp16(cpu, LOCAL_REC_SEG);      /* mov es, word ss:[bp+-0x2] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
    if (!cc_e(cpu))                          /* je 0x0040 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */

    /* Actor 0x15 with shape +0x12 == 0x50: 1 in 4 chance to change shape */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_A4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
    if (!cc_e(cpu)) {                        /* je 0x0075 */
        flags_cmp16(cpu, cpu->si, 0x15);     /* cmp si, 0x15 */
        if (!cc_ne(cpu)) {                   /* jne 0x0075 */
            LES_REC
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
            if (!cc_ne(cpu)) {               /* jne 0x0075 */
                far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0x4);   /* mov bx, 0x4 */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x005F; recomp_div0("idiv16"); } } /* idiv bx */
                flags_cmp16(cpu, cpu->dx, 0x1); /* cmp dx, 0x1 */
                if (!cc_ne(cpu)) {           /* jne 0x0075 */
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x71)); /* mov word es:[bx+0x12], 0x71 */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x2)); /* mov word es:[bx+0x18], 0x2 */
                }
            }
        }
    }

    /* +4 = +6; location entry ds:0x4744 + (+4) * 0xC */
    LES_REC
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO))); /* mov ax, word es:[bx+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov ax, word es:[bx+0x4] */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = flags_add16(cpu, cpu->ax, LOCATION_TABLE); /* add ax, 0x4744 */
    set_bp16(cpu, LOCAL_LOC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
    set_bp16(cpu, LOCAL_LOC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */

    /* Advance the animation / location step */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
    if (!cc_e(cpu) &&
        (flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM)), 0x25), !cc_l(cpu)) &&
        (flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM)), 0x2E), !cc_g(cpu)) &&
        (flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER)), 0x1), !cc_ne(cpu))) { /* je/jl/jg/jne 0x00C7 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov ax, word es:[bx+0x4] */
        cpu->ax = flags_add16(cpu, cpu->ax, 0xB); /* add ax, 0xB */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(0x2)); /* mov word es:[bx+0x8], 0x2 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
    } else {
        LES_REC
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
        if (!cc_e(cpu)) {                    /* je 0x00E1 */
            LES_LOC
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
        } else {
            LES_LOC
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
        }
        LES_LOC
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* cmp ax, word es:[bx+0xA] */
        if (cc_e(cpu)) {                     /* jne 0x0104 */
            LES_REC
            { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR)) ^ 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(_r)); } /* xor word es:[bx+0xA], 0x1 */
        }
        LES_REC
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER)))); /* dec word es:[bx+0x8] */
    }

    /* Timer +8 ran out? */
    LES_REC
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (!cc_le(cpu)) {                       /* jle 0x0118; jmp 0x01FB */
        cpu->di = (uint16_t)(0x1);           /* mov di, 0x1 */
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
        if (cc_e(cpu)) {                     /* je 0x0122; jmp 0x01C1 */
            int special = 1;
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov ax, word es:[bx+0x4] */
            flags_cmp16(cpu, cpu->ax, 0x17); /* cmp ax, 0x17 */
            if (cc_e(cpu)) {                 /* je 0x0137 */
                set_bp16(cpu, LOCAL_KIND, (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
                flags_cmp16(cpu, cpu->si, 0x15); /* cmp si, 0x15 */
                if (!cc_ne(cpu))             /* jne 0x0160 */
                    mem_write16(cpu, cpu->ds, DG_A4DA, (uint16_t)(0x1)); /* mov word ds:[0xA4DA], 0x1 */
            } else {
                flags_cmp16(cpu, cpu->ax, 0x1C); /* cmp ax, 0x1C */
                if (cc_e(cpu)) {             /* je 0x014B */
                    set_bp16(cpu, LOCAL_KIND, (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x21); /* cmp ax, 0x21 */
                    if (cc_e(cpu)) {         /* je 0x0152; jmp 0x018F */
                        set_bp16(cpu, LOCAL_KIND, (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
                        LES_REC
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
                    } else {
                        special = 0;         /* jmp 0x018F */
                    }
                }
            }
            if (special) {                   /* 0x17 / 0x1C / 0x21 join 0x0160 */
                cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */
                cpu->bx = bp16(cpu, LOCAL_KIND); /* mov bx, word ss:[bp+-0x6] */
                cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + KIND_TABLE))); /* mov ax, word ds:[bx+-0x5B2C] */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x1C], ax */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
                far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0x4);   /* mov bx, 0x4 */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0181; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->dx = flags_add16(cpu, cpu->dx, 0x3); /* add dx, 0x3 */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
            } else {
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO))); /* mov bx, word es:[bx+0x6] */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS))); /* mov al, byte ds:[bx+-0x5B68] */
                cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
                if (cc_e(cpu)) {             /* jne 0x01B0 */
                    cpu->bx = bp16(cpu, LOCAL_REC_OFF); /* mov bx, word ss:[bp+-0x4] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
                } else {
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x3E8)); /* mov word es:[bx+0x1C], 0x3E8 */
                    cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */
                }
            }
        } else {
            far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x5);       /* mov bx, 0x5 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01CA; recomp_div0("idiv16"); } } /* idiv bx */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
            far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x64);      /* mov bx, 0x64 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01DC; recomp_div0("idiv16"); } } /* idiv bx */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x1C], dx */
            far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x2);       /* mov bx, 0x2 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01EE; recomp_div0("idiv16"); } } /* idiv bx */
            LES_REC
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
        }
    }

    /* Next location +6 in 1000..1004: jump table cs:0x1535 */
    LES_REC
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO)), 0x3E8); /* cmp word es:[bx+0x6], 0x3E8 */
    if (cc_ge(cpu)) {                        /* jge 0x020C; jmp 0x0465 */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO))); /* mov bx, word es:[bx+0x6] */
        cpu->bx = flags_sub16(cpu, cpu->bx, 0x3E8); /* sub bx, 0x3E8 */
        flags_cmp16(cpu, cpu->bx, 0x4);      /* cmp bx, 0x4 */
        if (cc_be(cpu)) {                    /* jbe 0x021C; jmp 0x0465 */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            { uint16_t _t = mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x1535)); /* jmp word cs:[bx+0x1535] */
              switch (_t) {
              case 0x12CF:                   /* location 1000 */
                exit_location(cpu, 1, 0xBFC3, 0x18, 0x10, 0xE);
                break;
              case 0x135E:                   /* location 1001 */
                exit_location(cpu, 0, 0xBFC5, 0x1D, 0xD, 0xB);
                break;
              case 0x13C6:                   /* location 1002 */
                exit_location(cpu, 0, 0xBFC1, 0x22, 0x2, 0x0);
                break;
              case 0x142E:                   /* location 1003 */
                LES_REC
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
                if (!cc_e(cpu)) {            /* je 0x03CD */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK)), 0x6); /* cmp word es:[bx+0x2E], 0x6 */
                    if (!cc_ge(cpu)) {       /* jge 0x03B3 */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(0x2A)); /* mov word es:[bx+0x6], 0x2A */
                        cpu->ax = (uint16_t)(0x6); /* mov ax, 0x6 */
                        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK))); /* sub ax, word es:[bx+0x2E] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
                    } else {
                        LES_REC
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(0x2B)); /* mov word es:[bx+0x6], 0x2B */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK))); /* mov ax, word es:[bx+0x2E] */
                        cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFB); /* add ax, 0xFFFB */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
                    }
                } else {
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR), (uint16_t)(0x1)); /* mov word es:[bx+0xA], 0x1 */
                    far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
                    cpu->bx = (uint16_t)(0x2); /* mov bx, 0x2 */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x03DF; recomp_div0("idiv16"); } } /* idiv bx */
                    cpu->dx = logic16(cpu, cpu->dx | cpu->dx); /* or dx, dx */
                    if (!cc_e(cpu)) {        /* je 0x03F0 */
                        LES_REC
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(0x2A)); /* mov word es:[bx+0x6], 0x2A */
                    } else {
                        LES_REC
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(0x2B)); /* mov word es:[bx+0x6], 0x2B */
                    }
                    LES_REC
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(0x14)); /* mov word es:[bx+0x8], 0x14 */
                }
                break;
              case 0x14B2:                   /* location 1004 */
                LES_REC
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
                if (!cc_e(cpu)) {            /* je 0x045A */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DIR)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
                    if (!cc_e(cpu)) {        /* je 0x0433 */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK))); /* mov ax, word es:[bx+0x2E] */
                        cpu->dx = (uint16_t)(0xB); /* mov dx, 0xB */
                        imul16(cpu, cpu->dx); /* imul dx */
                        cpu->bx = (uint16_t)(cpu->ax); /* mov bx, ax */
                        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + SLOT_FIELD_8), (uint16_t)(0x1)); /* mov word ds:[bx+-0x5BD6], 0x1 */
                        cpu->bx = bp16(cpu, LOCAL_REC_OFF); /* mov bx, word ss:[bp+-0x4] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE), (uint16_t)(0x3)); /* mov word es:[bx+0xC], 0x3 */
                    } else {
                        LES_REC
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LINK))); /* mov ax, word es:[bx+0x2E] */
                        cpu->ax = flags_add16(cpu, cpu->ax, 0x25); /* add ax, 0x25 */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
                        far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
                        cpu->bx = (uint16_t)(0xA); /* mov bx, 0xA */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x044A; recomp_div0("idiv16"); } } /* idiv bx */
                        cpu->dx = flags_add16(cpu, cpu->dx, 0xA); /* add dx, 0xA */
                        LES_REC
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_TIMER), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
                    }
                } else {
                    push16(cpu, cpu->si);    /* push si */
                    push16(cpu, SEG_13C5);   /* push cs */
                    near_call(cpu, fn_142D0); /* call 0xF5D4 */
                    pop_args(cpu, 0x2);      /* add sp, 0x2 */
                }
                cpu->si = (uint16_t)(0xFFFF); /* mov si, 0xFFFF */
                break;
              default:
                recomp_dispatch(cpu, SEG_13C5, _t);
                return;
              } }
        }
    }

    /* Unless the actor was removed, update its position and maybe commit */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (!cc_e(cpu)) {                        /* je 0x0483 */
        push16(cpu, cpu->si);                /* push si */
        push16(cpu, SEG_13C5);               /* push cs */
        near_call(cpu, fn_14AB3);            /* call 0xFDB7 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        cpu->di = logic16(cpu, cpu->di | cpu->di); /* or di, di */
        if (!cc_e(cpu)) {                    /* je 0x0483 */
            push16(cpu, bp16(cpu, LOCAL_REC_SEG)); /* push word ss:[bp+-0x2] */
            push16(cpu, bp16(cpu, LOCAL_REC_OFF)); /* push word ss:[bp+-0x4] */
            push16(cpu, SEG_13C5);           /* push cs */
            near_call(cpu, fn_14CAB);        /* call 0xFFAF */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
        }
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_14CFC(CPU *cpu) { update_park_actor(cpu); }
