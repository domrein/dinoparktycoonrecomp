/*
 * step_dino_ai_4ab2.c - cleaned body of the species handler at linear
 * 0x1590A (Allosaurus, species table ds:0x453A entry 1, far pointer at
 * ds:0x4556 = 13C5:1CBA).
 *
 * The lifter folded this routine into the tail of fn_15764: after that
 * function's retf come a second retf, the jump table at cs:0x1CB2 decoded
 * as code, and this routine, whose leading push bp (0x55) was decoded as
 * the last byte of the table. The body below is rebuilt from the image
 * (work/image.bin 0x1590A: 55 8b ec 56 ...) and the lifted tail.
 *
 * Far call, entry 13C5:1CBA. Two far pointer arguments: ss:[bp+6]:[bp+8]
 * (dinosaur instance record) and ss:[bp+0xA] (a second record). SI saved.
 * Stack check. 0x1590A had no dispatch table entry, so an indirect call
 * through the species pointer missed; the dispatch table was left
 * at 947 entries. It is now dispatched; the table has 955 entries.
 *
 * The name step_dino_ai_4ab2 is inferred from behavior (script table at
 * ds:0x4AB2). fn_1590A is a one-line shim.
 *
 * src/recomp/fn_1590A_test.c runs the rebuilt lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Lifted tail of fn_15764 (src/recomp/gen/recomp_009.c) with the missing
// push bp restored, kept for review:
//
// void fn_1590A(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_1590A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15764_0001B5;   /* ja 0x01B5 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15764_0001B5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0xFFFF); /* cmp word es:[bx+0x1C], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_15764_000212;  /* jne 0x0212 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x4AB2)); /* mov word es:[bx+0x34], 0x4AB2 */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_15764_0001EA;  /* jne 0x01EA */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x14))); /* sub word es:[bx+0x8], 0x14 */
// L_fn_15764_0001EA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_15723(cpu);                           /* call 0xFFBF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(0x0)); /* mov word es:[bx+0x28], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_15764_000212:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_15764_00022F;   /* je 0x022F */
//     goto L_fn_15764_00033F;                  /* jmp 0x033F */
// L_fn_15764_00022F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov bx, word es:[bx+0x1C] */
//     flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
//     if (cc_be(cpu)) goto L_fn_15764_00023E;  /* jbe 0x023E */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_00023E:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x1E58)); /* jmp word cs:[bx+0x1E58] */
//       switch (_t) {
//         case 0x1DF5: goto L_fn_15764_0002E1;
//         case 0x1E1C: goto L_fn_15764_000308;
//         case 0x1D59: goto L_fn_15764_000245;
//         case 0x1DE4: goto L_fn_15764_0002D0;
//         case 0x1E3C: goto L_fn_15764_000328;
//         case 0x1D84: goto L_fn_15764_000270;
//         case 0x1D90: goto L_fn_15764_00027C;
//         case 0x1DD3: goto L_fn_15764_0002BF;
//         default: recomp_dispatch(cpu, SEG_13C5, _t); return;
//       } }
// L_fn_15764_000245:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x6)); /* mov word es:[bx+0x1C], 0x6 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_15764_00025A;   /* je 0x025A */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_00025A:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_000270:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x7)); /* mov word es:[bx+0x1C], 0x7 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_00027C:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_15764_000297;  /* jne 0x0297 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x8)); /* mov word es:[bx+0x1C], 0x8 */
//     mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(0x0)); /* mov word ds:[0x4BCE], 0x0 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_000297:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4BCE)); /* mov bx, word ds:[0x4BCE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4BC0))); /* mov ax, word ds:[bx+0x4BC0] */
//     mem_write16(cpu, cpu->ds, 0x4B84, (uint16_t)(cpu->ax)); /* mov word ds:[0x4B84], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x4BCE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x4BCE] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4BCE)); /* mov bx, word ds:[0x4BCE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4BC0)), 0xFFFF); /* cmp word ds:[bx+0x4BC0], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_15764_000328;  /* jne 0x0328 */
//     mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(0x0)); /* mov word ds:[0x4BCE], 0x0 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_0002BF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x10], 0xFFFF */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_0002D0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_0002E1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_l(cpu)) goto L_fn_15764_000328;   /* jl 0x0328 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x2)); /* mov word es:[bx+0x1C], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_000308:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
//     if (cc_g(cpu)) goto L_fn_15764_000328;   /* jg 0x0328 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x3)); /* mov word es:[bx+0x1C], 0x3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
//     goto L_fn_15764_000328;                  /* jmp 0x0328 */
// L_fn_15764_000328:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
//     cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4AB2)); /* add ax, 0x4AB2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x34], ax */
// L_fn_15764_00033F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void step_dino_ai_4ab2(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_1590A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_13C5);
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0xFFFF); /* cmp word es:[bx+0x1C], 0xFFFF */
    if (!cc_ne(cpu)) {                          /* jne 0x0212 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x4AB2)); /* mov word es:[bx+0x34], 0x4AB2 */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
        if (cc_e(cpu)) {                        /* jne 0x01EA */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x14))); /* sub word es:[bx+0x8], 0x14 */
        }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    far_call(cpu, SEG_13C5, fn_15723);        /* push cs / call 0xFFBF  */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(0x0)); /* mov word es:[bx+0x28], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
        return;
    }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
    if (cc_e(cpu)) {                            /* je 0x022F; else jmp 0x033F */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov bx, word es:[bx+0x1C] */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
        if (cc_be(cpu)) {                       /* jbe 0x023E; else jmp 0x0328 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
            switch (mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x1E58))) { /* jmp word cs:[bx+0x1E58] */
            case 0x1D59:                     /* -> 0x0245, state 2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x6)); /* mov word es:[bx+0x1C], 0x6 */
    far_call(cpu, SEG_13C5, fn_09054);                           /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_e(cpu)) {                /* je 0x025A; else jmp 0x0328 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
    far_call(cpu, SEG_13C5, fn_08AB8);                           /* call 0862:0498 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
                }
                /* the unreachable second jmp 0x0328 at 0x026D is kept only in the commented copy */
                break;
            case 0x1D84:                     /* -> 0x0270, state 5 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x7)); /* mov word es:[bx+0x1C], 0x7 */
                break;
            case 0x1D90:                     /* -> 0x027C, state 6 */
    far_call(cpu, SEG_13C5, fn_09054);                           /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_ne(cpu)) {              /* jne 0x0297 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x8)); /* mov word es:[bx+0x1C], 0x8 */
    mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(0x0)); /* mov word ds:[0x4BCE], 0x0 */
                } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4BCE)); /* mov bx, word ds:[0x4BCE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4BC0))); /* mov ax, word ds:[bx+0x4BC0] */
    mem_write16(cpu, cpu->ds, 0x4B84, (uint16_t)(cpu->ax)); /* mov word ds:[0x4B84], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x4BCE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x4BCE] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4BCE)); /* mov bx, word ds:[0x4BCE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4BC0)), 0xFFFF); /* cmp word ds:[bx+0x4BC0], 0xFFFF */
                    if (cc_e(cpu)) {            /* jne 0x0328 */
    mem_write16(cpu, cpu->ds, 0x4BCE, (uint16_t)(0x0)); /* mov word ds:[0x4BCE], 0x0 */
                    }
                }
                /* the unreachable second jmp 0x0328 at 0x02BD is kept only in the commented copy */
                break;
            case 0x1DD3:                     /* -> 0x02BF, state 7 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x1)); /* mov word es:[bx+0x1C], 0x1 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x10], 0xFFFF */
                break;
            case 0x1DE4:                     /* -> 0x02D0, state 3 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
                break;
            case 0x1DF5:                     /* -> 0x02E1, state 0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
                if (!cc_l(cpu)) {               /* jl 0x0328 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x2)); /* mov word es:[bx+0x1C], 0x2 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
                }
                /* the unreachable second jmp 0x0328 at 0x0306 is kept only in the commented copy */
                break;
            case 0x1E1C:                     /* -> 0x0308, state 1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
                if (!cc_g(cpu)) {               /* jg 0x0328 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x3)); /* mov word es:[bx+0x1C], 0x3 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
                }
                break;
            case 0x1E3C:                     /* -> 0x0328, states 4 and 8 */
                break;
            default:
                recomp_dispatch(cpu, SEG_13C5, mem_read16(cpu, SEG_13C5, (uint16_t)(cpu->bx + 0x1E58)));
                return;
            }
        }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C))); /* mov ax, word es:[bx+0x1C] */
    cpu->dx = (uint16_t)(0x1E);              /* mov dx, 0x1E */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4AB2)); /* add ax, 0x4AB2 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x36), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x36], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x34], ax */
    }
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1590A: address of this handler; dispatch entry added with the park-open fix. */
void fn_1590A(CPU *cpu) { step_dino_ai_4ab2(cpu); }
