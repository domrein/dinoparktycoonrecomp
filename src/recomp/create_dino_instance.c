/*
 * create_dino_instance.c - cleaned body of fn_13F47 (linear 0x13F47).
 *
 * Far, entry 13C5:02F7. Arguments: pen at ss:[bp+6], species at ss:[bp+8].
 * Frame of 0xC bytes holding three far pointers:
 *   ss:[bp-0x4]  dino           = &ds:0xA5FA[dino count]  (0x40-byte records)
 *   ss:[bp-0x8]  species record = &ds:0x453A[species]     (0x1A-byte records)
 *   ss:[bp-0xC]  pen record     = &ds:0x42E2[pen]         (0x10-byte records)
 * SI and DI are saved; DI holds the species.
 *
 *   if species == -1: species = rand() % species count ds:0x4742
 *   if species >= count (signed): species %= count
 *   if dino count ds:0x4526 == 10: return (table full)
 *   dino +0x00 = species; dino +0x02 = dino +0x04 = 0
 *   dino +0x20 = dino +0x22 = species +0x0E
 *   dino +0x24 = dino +0x26 = species +0x0C
 *   dino +0x3C/+0x3E = far pointer from species +0x04
 *   dino +0x2C = pen; dino +0x1C = -1
 *   dino +0x12 = species +0x08; dino +0x14 = species +0x0A
 *   dino +0x2E/+0x30 = int32 price from species +0x16
 *   dino +0x06 = 1
 *   call the far function pointer at dino +0x3C (dino far, pen record far)
 *   fn_13E5D(dino far, pen record far)
 *   if dino +0x2C == 5 and dino +0x06 == 1: dino +0x1A = 1, dino +0x10 = -dino +0x10
 *   else dino +0x1A = 0
 *   dino count++
 *   for slot si = 0 .. ds:0x444C - 1:
 *       if (byte ds:0x444E[si] & 0x0F) == pen: ds:0xA87A[si] = dino far
 *
 * Caller: setup_park_screen fn_17777. The name create_dino_instance is
 * inferred from behavior. fn_13F47 is a one-line shim.
 *
 * src/recomp/fn_13F47_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SPECIES_COUNT   0x4742   /* number of species */
#define DINO_COUNT      0x4526   /* dinos in the table (max 10) */
#define DINO_TABLE      0xA5FA   /* dino records, stride 0x40 */
#define PEN_TABLE       0x42E2   /* pen records, stride 0x10 */
#define SPECIES_TABLE   0x453A   /* species records, stride 0x1A */
#define SLOT_COUNT      0x444C
#define SLOT_KINDS      0x444E   /* byte[slot]: low nibble is the pen */
#define SLOT_DINO_OFF   (-0x5786) /* far pointer[slot] to the slot's dino: 0xA87A */
#define SLOT_DINO_SEG   (-0x5784) /* 0xA87C */
#define ARG_PEN         0x6
#define ARG_SPECIES     0x8
#define DINO_SEG        (-0x2)
#define DINO_OFF        (-0x4)
#define SPECIES_SEG     (-0x6)
#define SPECIES_OFF     (-0x8)
#define PEN_SEG         (-0xA)
#define PEN_OFF         (-0xC)

// Old lifted code, kept for review:
//
// void fn_13F47(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_13F47");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13F47_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13F47_000016:;
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_13F47_000027;  /* jne 0x0027 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x4742); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv word ds:[0x4742] */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
// L_fn_13F47_000027:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp di, word ds:[0x4742] */
//     if (cc_l(cpu)) goto L_fn_13F47_000036;   /* jl 0x0036 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x4742); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0030; recomp_div0("idiv16"); } } /* idiv word ds:[0x4742] */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
// L_fn_13F47_000036:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4526), 0xA); /* cmp word ds:[0x4526], 0xA */
//     if (cc_ne(cpu)) goto L_fn_13F47_000040;  /* jne 0x0040 */
//     goto L_fn_13F47_000184;                  /* jmp 0x0184 */
// L_fn_13F47_000040:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4526)); /* mov ax, word ds:[0x4526] */
//     cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA5FA)); /* add ax, 0xA5FA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x42E2)); /* add ax, 0x42E2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x453A)); /* add ax, 0x453A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x20], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x22], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x24], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x26], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3E), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x3E], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3C), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x3C], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2C], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x1C], 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x14], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18))); /* mov ax, word es:[bx+0x18] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov dx, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x30], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2E], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x1)); /* mov word es:[bx+0x6], 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13E5D(cpu);                           /* call 0xFF16 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_13F47_000135;  /* jne 0x0135 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
//     if (cc_e(cpu)) goto L_fn_13F47_000140;   /* je 0x0140 */
// L_fn_13F47_000135:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
//     goto L_fn_13F47_000153;                  /* jmp 0x0153 */
// L_fn_13F47_000140:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x1)); /* mov word es:[bx+0x1A], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x10], ax */
// L_fn_13F47_000153:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x4526, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x4526), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x4526] */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_13F47_00017E;                  /* jmp 0x017E */
// L_fn_13F47_00015B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x444E))); /* mov al, byte ds:[si+0x444E] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
//     if (cc_ne(cpu)) goto L_fn_13F47_00017D;  /* jne 0x017D */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5784), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5784], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5786), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5786], dx */
// L_fn_13F47_00017D:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_13F47_00017E:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_13F47_00015B;   /* jl 0x015B */
// L_fn_13F47_000184:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void create_dino_instance(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_13F47");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    /* DI = species argument; -1 means pick one at random */
    cpu->di = (uint16_t)(bp16(cpu, ARG_SPECIES)); /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_13C5);
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    /* species == -1: species = rand() % species count */
    if (cc_e(cpu)) {
        far_call(cpu, SEG_13C5, fn_01B4D);           /* call 0000:1B4D */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, SPECIES_COUNT); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv word ds:[0x4742] */
        cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    }
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* cmp di, word ds:[0x4742] */
    /* species >= count (signed): species %= count */
    if (cc_ge(cpu)) {
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, SPECIES_COUNT); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0030; recomp_div0("idiv16"); } } /* idiv word ds:[0x4742] */
        cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DINO_COUNT), 0xA); /* cmp word ds:[0x4526], 0xA */
    /* only when the dino table holds fewer than 10 dinos */
    if (cc_ne(cpu)) {   /* cmp word ds:[0x4526], 0xA; jne 0x0040: table not full */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DINO_COUNT)); /* mov ax, word ds:[0x4526] */
        cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
        cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, DINO_TABLE)); /* add ax, 0xA5FA */
        /* dino = &DINO_TABLE[dino count] (records of 0x40 bytes) */
        set_bp16(cpu, DINO_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, DINO_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
        cpu->ax = (uint16_t)(bp16(cpu, ARG_PEN)); /* mov ax, word ss:[bp+0x6] */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_TABLE)); /* add ax, 0x42E2 */
        /* pen record = &PEN_TABLE[pen] (records of 0x10 bytes) */
        set_bp16(cpu, PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
        set_bp16(cpu, PEN_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x00 = species; +0x02 and +0x04 = 0 */
        mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
        cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SPECIES_TABLE)); /* add ax, 0x453A */
        /* species record = &SPECIES_TABLE[species] (records of 0x1A bytes) */
        set_bp16(cpu, SPECIES_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
        set_bp16(cpu, SPECIES_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x20 = dino +0x22 = species +0x0E */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x20], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x22], ax */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x24 = dino +0x26 = species +0x0C */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x24], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x26], ax */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x3C/+0x3E = far function pointer from species +0x04 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3E), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x3E], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3C), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x3C], dx */
        cpu->ax = (uint16_t)(bp16(cpu, ARG_PEN)); /* mov ax, word ss:[bp+0x6] */
        /* dino +0x2C = pen; +0x1C = -1 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2C], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x1C], 0xFFFF */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x12 = species +0x08 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x14 = species +0x0A */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x14], ax */
        { uint16_t _o = bp16(cpu, SPECIES_OFF); uint16_t _s = bp16(cpu, SPECIES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18))); /* mov ax, word es:[bx+0x18] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov dx, word es:[bx+0x16] */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        /* dino +0x2E/+0x30 = int32 price from species +0x16 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x30], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2E], dx */
        /* dino +0x06 = 1 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x1)); /* mov word es:[bx+0x6], 0x1 */
        push16(cpu, bp16(cpu, PEN_SEG)); /* push word ss:[bp+-0xA] */
        push16(cpu, bp16(cpu, PEN_OFF)); /* push word ss:[bp+-0xC] */
        push16(cpu, bp16(cpu, DINO_SEG)); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->bx);                    /* push bx */
        /* call the species function pointer with (dino far, pen record far) */
        { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
        pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        push16(cpu, bp16(cpu, PEN_SEG)); /* push word ss:[bp+-0xA] */
        push16(cpu, bp16(cpu, PEN_OFF)); /* push word ss:[bp+-0xC] */
        push16(cpu, bp16(cpu, DINO_SEG)); /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, DINO_OFF)); /* push word ss:[bp+-0x4] */
        /* fn_13E5D(dino far, pen record far) */
        push16(cpu, SEG_13C5);                       /* push cs */
        near_call(cpu, fn_13E5D);                    /* call 0xFF16 */
        pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
        /* pen 5 and dino +0x06 == 1: dino +0x1A = 1 and negate dino +0x10; otherwise +0x1A = 0 */
        if (cc_e(cpu)) {   /* cmp word es:[bx+0x2C], 0x5; pen == 5 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
            if (cc_e(cpu)) {   /* cmp word es:[bx+0x6], 0x1 */
                { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x1)); /* mov word es:[bx+0x1A], 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
                cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x10], ax */
            } else {
                { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
            }
        } else {
            { uint16_t _o = bp16(cpu, DINO_OFF); uint16_t _s = bp16(cpu, DINO_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
        }
        /* dino count++ */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, DINO_COUNT, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, DINO_COUNT), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x4526] */
        /* for each slot si: if (slot kind & 0x0F) == pen, slot dino pointer = new dino */
        cpu->si = logic16(cpu, 0); /* xor si, si */
        for (;;) {
            flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SLOT_COUNT)); /* cmp si, word ds:[0x444C] */
            RECOMP_TICK(cpu);
            if (cc_ge(cpu)) break;
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + SLOT_KINDS))); /* mov al, byte ds:[si+0x444E] */
            cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax & 0xF)); /* and ax, 0xF */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_PEN)); /* cmp ax, word ss:[bp+0x6] */
            if (cc_e(cpu)) {
                cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                cpu->ax = (uint16_t)(bp16(cpu, DINO_SEG)); /* mov ax, word ss:[bp+-0x2] */
                cpu->dx = (uint16_t)(bp16(cpu, DINO_OFF)); /* mov dx, word ss:[bp+-0x4] */
                mem_write16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + SLOT_DINO_SEG)), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5784], ax */
                mem_write16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + SLOT_DINO_OFF)), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5786], dx */
            }
            cpu->si = inc16(cpu, cpu->si); /* inc si */
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_13F47(CPU *cpu) { create_dino_instance(cpu); }
