/*
 * update_object_animations.c - cleaned body of fn_1EA48 (linear 0x1EA48).
 *
 * Far. Entry 1D0A:1948 (linear 0x1EA48). No arguments. Names are
 * inferred.
 *
 * For each object i < ds:[0x5E63] (signed): the record is ds:0x5D1F +
 * i * 0x36 (far pointer kept in [bp-0xA]/[bp-8]); a second table row is
 * ds:0x5C67 + i * 32. Objects whose row word +0 is 0 and whose state
 * (record +0x30) is 3 are skipped. Otherwise x, y = record +4, +6 and by
 * state (the lift's jump table cs:[0x1B8A] -> switch):
 * - 0: frame = +8; countdown +0x32: when 0, +0x32 = fn_01B4D() % 50
 *   (idiv by 0x32) and state = 1; else +0x32 is decremented.
 * - 1: frame = +8 + word +0xA[+0x34]; +0x34 is advanced and wraps to 0 at
 *   +0x1E (state set to 1 again).
 * - 2: frame = +0x20 at (+0x22, +0x24).
 * - 3: frame = +0x26 + +0x34 at (+0x22, +0x24).
 * - other: frame [bp-6] is left from the previous object.
 * State 3 (after the switch): fn_0DC3F(row word +0x16), fn_0C392(frame,
 * 3, x, y, 0), fn_0DC76(); +0x34 advanced, at +0x28 it goes to 0 and the
 * state to 2; then for each row entry +2 + 2*k until 0xFFFF that equals
 * the frame, fn_08AB8(far ds:[row word +0xC + 2*k] * 4 - 0x4568).
 * Other states: fn_0C392(frame, 3, x, y, 0). Then fn_06C43() per object.
 * After the loop fn_1E440() (push cs, near call).
 *
 * The byte argument 3 is pushed as mov al, 3; push ax (AH kept). Exit:
 * flags from the last cmp di, ds:[0x5E63]; DI, SI, BP popped. Flags
 * inside the loop only feed branches and are overwritten, so only the loop
 * compare keeps its flag helper.
 *
 * The bytes after the retf are the jump table and then fn_1EC32
 * (shift_objects_d_e_by_viewport, already cleaned, own dispatch entry), so
 * the cleaned body stops at the retf (playbook section 4, case b). The
 * 0x140 survey hits for this function are all in fn_1EC32.
 *
 * Widescreen: no screen constant in this body.
 *
 * The name update_object_animations is inferred from behavior (no symbols or debug info).
 * fn_1EA48 is a one-line shim.
 *
 * src/recomp/fn_1EA48_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1EA48(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1EA48");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1EA48_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1EA48_000013:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1EA48_0001CF;                  /* jmp 0x01CF */
// L_fn_1EA48_000018:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5D1F)); /* add ax, 0x5D1F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C67)), 0x0); /* cmp word ds:[bx+0x5C67], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1EA48_000042;  /* jne 0x0042 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30)), 0x3); /* cmp word es:[bx+0x30], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1EA48_000042;  /* jne 0x0042 */
//     goto L_fn_1EA48_0001CE;                  /* jmp 0x01CE */
// L_fn_1EA48_000042:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30))); /* mov bx, word es:[bx+0x30] */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_be(cpu)) goto L_fn_1EA48_00005F;  /* jbe 0x005F */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
// L_fn_1EA48_00005F:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1B8A)); /* jmp word cs:[bx+0x1B8A] */
//       switch (_t) {
//         case 0x1A0E: goto L_fn_1EA48_000066;
//         case 0x1A44: goto L_fn_1EA48_00009C;
//         case 0x1A7B: goto L_fn_1EA48_0000D3;
//         case 0x1A95: goto L_fn_1EA48_0000ED;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1EA48_000066:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32)), 0x0); /* cmp word es:[bx+0x32], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1EA48_000091;  /* jne 0x0091 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0080; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x32], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30), (uint16_t)(0x1)); /* mov word es:[bx+0x30], 0x1 */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
// L_fn_1EA48_000091:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x32] */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
// L_fn_1EA48_00009C:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34))); /* mov dx, word es:[bx+0x34] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x34] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34))); /* mov ax, word es:[bx+0x34] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E))); /* cmp ax, word es:[bx+0x1E] */
//     if (cc_ne(cpu)) goto L_fn_1EA48_000109;  /* jne 0x0109 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x0)); /* mov word es:[bx+0x34], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30), (uint16_t)(0x1)); /* mov word es:[bx+0x30], 0x1 */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
// L_fn_1EA48_0000D3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov ax, word es:[bx+0x20] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov ax, word es:[bx+0x24] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_1EA48_000109;                  /* jmp 0x0109 */
// L_fn_1EA48_0000ED:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov ax, word es:[bx+0x24] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov ax, word es:[bx+0x26] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)))); /* add ax, word es:[bx+0x34] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
// L_fn_1EA48_000109:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30)), 0x3); /* cmp word es:[bx+0x30], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1EA48_000116;   /* je 0x0116 */
//     goto L_fn_1EA48_0001B2;                  /* jmp 0x01B2 */
// L_fn_1EA48_000116:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C7D))); /* push word ds:[bx+0x5C7D] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x34] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34))); /* mov ax, word es:[bx+0x34] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* cmp ax, word es:[bx+0x28] */
//     if (cc_ne(cpu)) goto L_fn_1EA48_000161;  /* jne 0x0161 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34), (uint16_t)(0x0)); /* mov word es:[bx+0x34], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x30), (uint16_t)(0x2)); /* mov word es:[bx+0x30], 0x2 */
// L_fn_1EA48_000161:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1EA48_00019D;                  /* jmp 0x019D */
// L_fn_1EA48_000165:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C69))); /* mov ax, word ds:[bx+0x5C69] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_ne(cpu)) goto L_fn_1EA48_00019C;  /* jne 0x019C */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C73))); /* mov bx, word ds:[bx+0x5C73] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566))); /* push word ds:[bx+-0x4566] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568))); /* push word ds:[bx+-0x4568] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1EA48_00019C:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1EA48_00019D:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C69)), 0xFFFF); /* cmp word ds:[bx+0x5C69], 0xFFFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1EA48_000165;  /* jne 0x0165 */
//     goto L_fn_1EA48_0001C9;                  /* jmp 0x01C9 */
// L_fn_1EA48_0001B2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1EA48_0001C9:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
// L_fn_1EA48_0001CE:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1EA48_0001CF:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
//     if (cc_ge(cpu)) goto L_fn_1EA48_0001D8;  /* jge 0x01D8 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1EA48_000018;                  /* jmp 0x0018 */
// L_fn_1EA48_0001D8:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E440(cpu);                           /* call 0xF9F8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A)), 8)); /* sbb al, byte ds:[si+0x1A] */
//     if (cc_np(cpu)) goto L_fn_1EA48_000202;  /* jnp 0x0202 */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bp); cpu->bp = (uint16_t)(_t); } /* xchg ax, bp */
//     cpu->dl = (uint8_t)(flags_sbb(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), 8)); /* sbb dl, byte ds:[di+-0x75] */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1EA48_0001FF;   /* ja 0x01FF */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1EA48_0001FF:;
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
// L_fn_1EA48_000202:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1EA48_00022E;   /* je 0x022E */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
//     if (cc_le(cpu)) goto L_fn_1EA48_000248;  /* jle 0x0248 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
//     goto L_fn_1EA48_000248;                  /* jmp 0x0248 */
//     goto L_fn_1EA48_000248;                  /* jmp 0x0248 */
// L_fn_1EA48_00022E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_ge(cpu)) goto L_fn_1EA48_000248;  /* jge 0x0248 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
// L_fn_1EA48_000248:;
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1EA48_00027D;   /* je 0x027D */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
//     if (cc_le(cpu)) goto L_fn_1EA48_000297;  /* jle 0x0297 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1EA48_00027D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_ge(cpu)) goto L_fn_1EA48_000297;  /* jge 0x0297 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
// L_fn_1EA48_000297:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#define OBJ_BASE   0x5D1F  /* object records, 0x36 bytes each (inferred) */
#define OBJ_SIZE   0x36
#define ROW_BASE   0x5C67  /* per-object rows, 32 bytes each (inferred) */
#define OBJ_COUNT  0x5E63  /* word: number of objects */
#define L_X     0x2        /* [bp-2] x */
#define L_Y     0x4        /* [bp-4] y */
#define L_FRAME 0x6        /* [bp-6] frame */
#define L_OBJ   0xA        /* [bp-0xA]/[bp-8] far pointer to the record */

static uint16_t loc(CPU *cpu, uint16_t neg) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg)); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }

/* les bx, [bp-0xA] */
static void load_obj(CPU *cpu)
{
    cpu->bx = loc(cpu, L_OBJ);
    cpu->es = loc(cpu, L_OBJ - 2);
}
static uint16_t objw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + off)); }
static void set_objw(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v); }

/* mov bx, di; mov cl, 5; shl bx, cl: the row offset */
static void row_index(CPU *cpu)
{
    cpu->bx = cpu->di;
    cpu->cl = 5;
    cpu->bx = (uint16_t)(cpu->bx << 5);
}

/* row_index, then bx += si * 2 (mov ax, si; shl ax, 1; add bx, ax) */
static void row_entry(CPU *cpu)
{
    row_index(cpu);
    cpu->ax = (uint16_t)(cpu->si << 1);
    cpu->bx = (uint16_t)(cpu->bx + cpu->ax);
}

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* fn_0C392(frame, 3, x, y, 0); the 3 is mov al, 3; push ax */
static void draw_frame(CPU *cpu)
{
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, loc(cpu, L_Y));
    push16(cpu, loc(cpu, L_X));
    cpu->al = 3;
    push16(cpu, cpu->ax);
    push16(cpu, loc(cpu, L_FRAME));
    far_call(cpu, fn_0C392);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
}

void update_object_animations(CPU *cpu)
{
    int16_t v;
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("update_object_animations");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0xA);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1D0A);

    for (cpu->di = 0; ; cpu->di++) {
        flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, OBJ_COUNT));
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);

        /* record pointer: ds:(OBJ_BASE + di * 0x36), imul leaves DX */
        {
            int32_t p = (int32_t)(int16_t)cpu->di * OBJ_SIZE;
            cpu->ax = (uint16_t)p;
            cpu->dx = (uint16_t)((uint32_t)p >> 16);
        }
        cpu->ax = (uint16_t)(cpu->ax + OBJ_BASE);
        set_loc(cpu, L_OBJ - 2, cpu->ds);
        set_loc(cpu, L_OBJ, cpu->ax);
        row_index(cpu);
        if (mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ROW_BASE)) == 0) {
            load_obj(cpu);
            if (objw(cpu, 0x30) == 3)
                continue;
        }

        load_obj(cpu);
        cpu->ax = objw(cpu, 0x4);
        set_loc(cpu, L_X, cpu->ax);
        cpu->ax = objw(cpu, 0x6);
        set_loc(cpu, L_Y, cpu->ax);
        cpu->bx = objw(cpu, 0x30);
        if (cpu->bx <= 3) {
            cpu->bx = (uint16_t)(cpu->bx << 1);
            /* jmp word cs:[bx+0x1B8A]: table 0x1A0E, 0x1A44, 0x1A7B, 0x1A95
             * (code-segment constants) for states 0..3. */
            switch (cpu->bx >> 1) {
            case 0:                                       /* waiting */
                load_obj(cpu);
                cpu->ax = objw(cpu, 0x8);
                set_loc(cpu, L_FRAME, cpu->ax);
                if (objw(cpu, 0x32) == 0) {
                    far_call(cpu, fn_01B4D);
                    cpu->bx = 0x32;
                    v = (int16_t)cpu->ax;                 /* cwd; idiv bx */
                    cpu->ax = (uint16_t)(int16_t)(v / 0x32);
                    cpu->dx = (uint16_t)(int16_t)(v % 0x32);
                    load_obj(cpu);
                    set_objw(cpu, 0x32, cpu->dx);
                    set_objw(cpu, 0x30, 1);
                } else {
                    load_obj(cpu);
                    set_objw(cpu, 0x32, (uint16_t)(objw(cpu, 0x32) - 1));
                }
                break;
            case 1:                                       /* frame sequence */
                load_obj(cpu);
                cpu->ax = objw(cpu, 0x8);
                cpu->dx = (uint16_t)(objw(cpu, 0x34) << 1);
                cpu->bx = (uint16_t)(cpu->bx + cpu->dx);
                cpu->ax = (uint16_t)(cpu->ax + objw(cpu, 0xA));
                set_loc(cpu, L_FRAME, cpu->ax);
                cpu->bx = loc(cpu, L_OBJ);
                set_objw(cpu, 0x34, (uint16_t)(objw(cpu, 0x34) + 1));
                cpu->ax = objw(cpu, 0x34);
                if (cpu->ax == objw(cpu, 0x1E)) {
                    set_objw(cpu, 0x34, 0);
                    set_objw(cpu, 0x30, 1);
                }
                break;
            case 2:                                       /* still frame */
                load_obj(cpu);
                cpu->ax = objw(cpu, 0x20);
                set_loc(cpu, L_FRAME, cpu->ax);
                cpu->ax = objw(cpu, 0x22);
                set_loc(cpu, L_X, cpu->ax);
                cpu->ax = objw(cpu, 0x24);
                set_loc(cpu, L_Y, cpu->ax);
                break;
            case 3:                                       /* one-shot run */
                load_obj(cpu);
                cpu->ax = objw(cpu, 0x22);
                set_loc(cpu, L_X, cpu->ax);
                cpu->ax = objw(cpu, 0x24);
                set_loc(cpu, L_Y, cpu->ax);
                cpu->ax = (uint16_t)(objw(cpu, 0x26) + objw(cpu, 0x34));
                set_loc(cpu, L_FRAME, cpu->ax);
                break;
            }
        }

        load_obj(cpu);
        if (objw(cpu, 0x30) == 3) {
            row_index(cpu);
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C7D)));
            far_call(cpu, fn_0DC3F);
            cpu->sp = flags_add16(cpu, cpu->sp, 2);
            draw_frame(cpu);
            far_call(cpu, fn_0DC76);
            load_obj(cpu);
            set_objw(cpu, 0x34, (uint16_t)(objw(cpu, 0x34) + 1));
            cpu->ax = objw(cpu, 0x34);
            if (cpu->ax == objw(cpu, 0x28)) {
                set_objw(cpu, 0x34, 0);
                set_objw(cpu, 0x30, 2);
            }
            /* sounds: row entries +2.. until 0xFFFF that match the frame */
            for (cpu->si = 0; ; cpu->si++) {
                row_entry(cpu);
                RECOMP_TICK(cpu);
                if (mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C69)) == 0xFFFF)
                    break;
                row_entry(cpu);
                cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C69));
                if (cpu->ax == loc(cpu, L_FRAME)) {
                    row_entry(cpu);
                    cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C73));
                    cpu->cl = 2;
                    cpu->bx = (uint16_t)(cpu->bx << 2);
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566)));
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568)));
                    far_call(cpu, fn_08AB8);
                    cpu->sp = flags_add16(cpu, cpu->sp, 4);
                }
            }
        } else {
            draw_frame(cpu);
        }
        far_call(cpu, fn_06C43);
    }

    far_call(cpu, fn_1E440);                              /* push cs; near call */
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1EA48(CPU *cpu) { update_object_animations(cpu); }
