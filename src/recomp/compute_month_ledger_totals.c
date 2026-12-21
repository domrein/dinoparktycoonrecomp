/*
 * compute_month_ledger_totals.c - cleaned body of fn_20C80 (linear 0x20C80).
 *
 * Far, entry 202C:09C0. Arguments:
 *   ss:[bp+6]   year slot
 *   ss:[bp+8]   month index
 *   ss:[bp+0xA]  far pointer: income out (int32)
 *   ss:[bp+0xE]  far pointer: expenses out (int32)
 *   ss:[bp+0x12] far pointer: income - expenses out (int32)
 * No locals. SI and DI saved. Called from the report drawing fn_20E95.
 *
 * Entry i = year slot * 0x30 + month * 4 of the monthly history arrays
 * (int32 per month, 12 months per year slot):
 *   scaled   = CB03[i] * CBF3[i] / 100 (32-bit multiply, unsigned divide)
 *   income   = scaled + C8AB[i] + C7BB[i] + C4EB[i]
 *   expenses = C3FB[i] + C6CB[i] + C5DB[i] + C30B[i] + C21B[i] + C12B[i]
 *              + C03B[i]
 *   profit   = income - expenses
 *
 * Name inferred from behavior. fn_20C80 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20C80(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_20C80");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20C80_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20C80_000013:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340B))); /* mov cx, word ds:[bx+-0x340B] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340D))); /* mov bx, word ds:[bx+-0x340D] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x34FB))); /* mov dx, word ds:[si+-0x34FB] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x34FD))); /* mov ax, word ds:[si+-0x34FD] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755)))); /* add dx, word ds:[bx+-0x3755] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753)), 16)); /* adc ax, word ds:[bx+-0x3753] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845)))); /* add dx, word ds:[bx+-0x3845] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843)), 16)); /* adc ax, word ds:[bx+-0x3843] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15)))); /* add dx, word ds:[bx+-0x3B15] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13)), 16)); /* adc ax, word ds:[bx+-0x3B13] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C03))); /* mov ax, word ds:[bx+-0x3C03] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C05))); /* mov dx, word ds:[bx+-0x3C05] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935)))); /* add ax, word ds:[bx+-0x3935] */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933)), 16)); /* adc dx, word ds:[bx+-0x3933] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25)))); /* add dx, word ds:[bx+-0x3A25] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23)), 16)); /* adc ax, word ds:[bx+-0x3A23] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)))); /* add dx, word ds:[bx+-0x3CF5] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), 16)); /* adc ax, word ds:[bx+-0x3CF3] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)))); /* add dx, word ds:[bx+-0x3DE5] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), 16)); /* adc ax, word ds:[bx+-0x3DE3] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED5)))); /* add dx, word ds:[bx+-0x3ED5] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED3)), 16)); /* adc ax, word ds:[bx+-0x3ED3] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC5)))); /* add dx, word ds:[bx+-0x3FC5] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC3)), 16)); /* adc ax, word ds:[bx+-0x3FC3] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx))); /* sub dx, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 16)); /* sbb ax, word es:[bx+0x2] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_YEAR_OFF     0x6    /* year slot */
#define ARG_MONTH        0x8    /* month index */
#define ARG_INCOME       0xA    /* far pointer: income out */
#define ARG_EXPENSE      0xE    /* far pointer: expenses out */
#define ARG_PROFIT       0x12   /* far pointer: income - expenses out */

/* Monthly history arrays, int32 per month, 12 months (0x30 bytes) per year slot. */
#define HIST_CB03        (-0x34FD) /* ds:0xCB03 */
#define HIST_CBF3        (-0x340D) /* ds:0xCBF3 */
#define HIST_C8AB        (-0x3755) /* ds:0xC8AB */
#define HIST_C7BB        (-0x3845) /* ds:0xC7BB */
#define HIST_C4EB        (-0x3B15) /* ds:0xC4EB */
#define HIST_C3FB        (-0x3C05) /* ds:0xC3FB */
#define HIST_C6CB        (-0x3935) /* ds:0xC6CB */
#define HIST_C5DB        (-0x3A25) /* ds:0xC5DB */
#define HIST_C30B        (-0x3CF5) /* ds:0xC30B */
#define HIST_C21B        (-0x3DE5) /* ds:0xC21B */
#define HIST_C12B        (-0x3ED5) /* ds:0xC12B */
#define HIST_C03B        (-0x3FC5) /* ds:0xC03B */

/* les bx, ss:[bp+off] */
#define LES_ARG(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }
/* bx = si = year_off * 0x30 + month * 4 (index of the int32 entry) */
#define INDEX_BX \
    cpu->ax = cpu->di; cpu->dx = 0x30; imul16(cpu, cpu->dx); \
    cpu->dx = bp16(cpu, ARG_MONTH); cpu->dx = shl16(cpu, cpu->dx, cpu->cl); \
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); cpu->bx = cpu->ax
/* The same, but month * 4 shifted (cl is still 2 from the first index). */
#define INDEX_BX_SHL \
    cpu->ax = cpu->di; cpu->bx = 0x30; imul16(cpu, cpu->bx); \
    cpu->dx = bp16(cpu, ARG_MONTH); cpu->dx = shl16(cpu, cpu->dx, cpu->cl); \
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); cpu->bx = cpu->ax
/* DX:AX += int32 ds:[bx + table] (low word first) */
#define ADD_ENTRY(table) \
    cpu->dx = flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + (table)))); \
    cpu->ax = flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + (table) + 2)), 16)
/* *ptr = DX:AX */
#define STORE_DXAX(arg) \
    LES_ARG(arg); \
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ax); \
    mem_write16(cpu, cpu->es, cpu->bx, cpu->dx)

/* Linear 0x20C80. */
void compute_month_ledger_totals(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20C80");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_YEAR_OFF);
    stack_check(cpu, SEG_202C);

    /* scaled = (uint32)CB03[i] * (uint32)CBF3[i] / 100 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    cpu->dx = 0x64;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = cpu->di;
    cpu->dx = 0x30;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_MONTH);
    cpu->cl = 0x2;
    cpu->dx = shl16(cpu, cpu->dx, cpu->cl);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->cx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_CBF3 + 2));
    cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_CBF3));
    cpu->ax = cpu->di;
    cpu->dx = 0x30;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_MONTH);
    push16(cpu, cpu->cx);
    cpu->cl = 0x2;
    cpu->dx = shl16(cpu, cpu->dx, cpu->cl);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    cpu->si = cpu->ax;
    cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + HIST_CB03 + 2));
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + HIST_CB03));
    cpu->cx = pop16(cpu);
    far_call(cpu, SEG_202C, fn_0163F);        /* long multiply */
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_01736);        /* unsigned long divide by 100 */

    /* income = scaled + C8AB[i] + C7BB[i] + C4EB[i] */
    push16(cpu, cpu->ax);
    cpu->ax = cpu->di;
    cpu->bx = 0x30;
    push16(cpu, cpu->dx);
    imul16(cpu, cpu->bx);
    cpu->dx = bp16(cpu, ARG_MONTH);
    cpu->cl = 0x2;
    cpu->dx = shl16(cpu, cpu->dx, cpu->cl);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C8AB);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C7BB);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C4EB);
    STORE_DXAX(ARG_INCOME);

    /* expenses = C3FB[i] + C6CB[i] + C5DB[i] + C30B[i] + C21B[i] + C12B[i] + C03B[i] */
    INDEX_BX;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_C3FB + 2));
    cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_C3FB));
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    INDEX_BX_SHL;
    cpu->ax = pop16(cpu);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_C6CB)));
    cpu->dx = pop16(cpu);
    cpu->dx = flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HIST_C6CB + 2)), 16);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    INDEX_BX_SHL;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C5DB);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C30B);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C21B);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C12B);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    INDEX_BX;
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    ADD_ENTRY(HIST_C03B);
    STORE_DXAX(ARG_EXPENSE);

    /* profit = income - expenses */
    LES_ARG(ARG_INCOME);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
    cpu->dx = mem_read16(cpu, cpu->es, cpu->bx);
    LES_ARG(ARG_EXPENSE);
    cpu->dx = flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx));
    cpu->ax = flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 16);
    STORE_DXAX(ARG_PROFIT);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x20C80: address shim for existing call sites. */
void fn_20C80(CPU *cpu) { compute_month_ledger_totals(cpu); }
