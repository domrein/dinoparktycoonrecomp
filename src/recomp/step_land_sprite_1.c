/*
 * step_land_sprite_1.c - cleaned body of fn_1D8F3 (linear 0x1D8F3).
 *
 * Near (SEG_1D0A), called from animate_land_screen (fn_1DBE5, push cs /
 * near call). No arguments. Frame of 4 bytes: far pointer ds:0xBA62 at
 * [bp-4]. Jump table at cs:0xA14 indexed by the state word +4 (states
 * 0..6; above 6 unsigned does nothing). The second 10-byte land sprite
 * record ds:0xBA62 = ds:0xBA58 + 0xA: +0 x, +2 y, +4 state, +6 frame,
 * +8 timer.
 *
 *   0: frame 0 -> frame 0x17, state 1; else frame 0x24, state 5;
 *      x = ds:[0x5C4A], y = ds:[0x5C4C]
 *   1: frame == 0x20 -> frame 0x21, state 5; else frame++
 *   4: frame 0x29, state 2, timer 0xA
 *   2: frame 0x2A -> fn_08AB8(ds:0xBA9C far); frame 0x2E -> frame 0x24,
 *      state 7; else timer != 0 -> timer--, else frame++
 *   3: timer == 0 -> state 5; else timer--
 *   5: rand() % 5 == 1 -> frame = byte ds:[0x5C52], ds:[0x5C5D] = 0,
 *      state 6; else frame = 0x21 + rand() % 2, timer = rand() % 50,
 *      state 3
 *   6: frame = byte ds:0x5C52[ds:0x5C5D]; ds:0x5C5D++; frame == 0xFF ->
 *      state 5, frame = byte ds:[ds:0x5C5D + 0x5C50]
 *
 * The unreachable tail after the retf is kept verbatim.
 *
 * The name step_land_sprite_1 is inferred from behavior. fn_1D8F3 is kept as a one-line shim.
 *
 * src/recomp/fn_1D8F3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1D8F3(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D8F3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D8F3_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D8F3_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA62)); /* mov word ss:[bp+-0x4], 0xBA62 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_1D8F3_000028;  /* jbe 0x0028 */
//     goto L_fn_1D8F3_0001BD;                  /* jmp 0x01BD */
// L_fn_1D8F3_000028:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0xA14)); /* jmp word cs:[bx+0xA14] */
//       switch (_t) {
//         case 0x0882: goto L_fn_1D8F3_00002F;
//         case 0x08BD: goto L_fn_1D8F3_00006A;
//         case 0x08FF: goto L_fn_1D8F3_0000AC;
//         case 0x0954: goto L_fn_1D8F3_000101;
//         case 0x08E6: goto L_fn_1D8F3_000093;
//         case 0x0977: goto L_fn_1D8F3_000124;
//         case 0x09D8: goto L_fn_1D8F3_000185;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1D8F3_00002F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_000047;  /* jne 0x0047 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x17)); /* mov word es:[bx+0x6], 0x17 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
//     goto L_fn_1D8F3_000056;                  /* jmp 0x0056 */
// L_fn_1D8F3_000047:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x24)); /* mov word es:[bx+0x6], 0x24 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x5)); /* mov word es:[bx+0x4], 0x5 */
// L_fn_1D8F3_000056:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C4A)); /* mov ax, word ds:[0x5C4A] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C4C)); /* mov ax, word ds:[0x5C4C] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_00006A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x20); /* cmp word es:[bx+0x6], 0x20 */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_000084;  /* jne 0x0084 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x21)); /* mov word es:[bx+0x6], 0x21 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x5)); /* mov word es:[bx+0x4], 0x5 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000084:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000093:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x29)); /* mov word es:[bx+0x6], 0x29 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x2)); /* mov word es:[bx+0x4], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xA)); /* mov word es:[bx+0x8], 0xA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_0000AC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x2A); /* cmp word es:[bx+0x6], 0x2A */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_0000C6;  /* jne 0x00C6 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1D8F3_0000C6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x2E); /* cmp word es:[bx+0x6], 0x2E */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_0000E0;  /* jne 0x00E0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x24)); /* mov word es:[bx+0x6], 0x24 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x7)); /* mov word es:[bx+0x4], 0x7 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_0000E0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1D8F3_0000F2;   /* je 0x00F2 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_0000F2:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000101:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_000115;  /* jne 0x0115 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x5)); /* mov word es:[bx+0x4], 0x5 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000115:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000124:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x012D; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_000150;  /* jne 0x0150 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5C52)); /* mov al, byte ds:[0x5C52] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C5D, (uint16_t)(0x0)); /* mov word ds:[0x5C5D], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x6)); /* mov word es:[bx+0x4], 0x6 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000150:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0159; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x21)); /* add dx, 0x21 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016E; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x3)); /* mov word es:[bx+0x4], 0x3 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_000185:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C5D)); /* mov bx, word ds:[0x5C5D] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C52))); /* mov al, byte ds:[bx+0x5C52] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5C5D, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C5D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5C5D] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFF); /* cmp word es:[bx+0x6], 0xFF */
//     if (cc_ne(cpu)) goto L_fn_1D8F3_0001BD;  /* jne 0x01BD */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x5)); /* mov word es:[bx+0x4], 0x5 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C5D)); /* mov bx, word ds:[0x5C5D] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C50))); /* mov al, byte ds:[bx+0x5C50] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D8F3_0001BD:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)) | 0xBD; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(_r)); } /* or byte ds:[bx+si], 0xBD */
//     { uint8_t _r = cpu->bh | cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* or bh, bh */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x9)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x9), (uint8_t)(_r)); } /* or byte ds:[si+0x9], dl */
//     port_out8(cpu, 0x08, cpu->al);           /* out 0x8, al */
//     if (cc_a(cpu)) { recomp_dispatch(cpu, 0x1DAC, 0x9); return; } /* tail-jcc 0x01DAC9 */ /* ja 0x01D6 */
//     /* FPU: esc_0 byte ds:[bx+di] */         /* esc_0 byte ds:[bx+di] */
//     fn_1DAC2(cpu); return;                   /* fallthrough 0x01DAC2 */
// }

/* Frame slots */
#define LOCAL_SPR_SEG       (-0x2)      /* far pointer ds:0xBA62: segment */
#define LOCAL_SPR_OFF       (-0x4)      /* far pointer ds:0xBA62: offset */
#define FRAME_LOCALS        0x4

/* DGROUP globals */
#define LAND_SPRITE_1       0xBA62      /* second 10-byte land sprite record (ds:0xBA58 + 0xA) */
#define SPR_X               0x0
#define SPR_Y               0x2
#define SPR_STATE           0x4
#define SPR_FRAME           0x6
#define SPR_TIMER           0x8
#define SPR1_START_X        0x5C4A      /* word: initial x */
#define SPR1_START_Y        0x5C4C      /* word: initial y */
#define SPR1_SEQ            0x5C52      /* byte[]: frame sequence, 0xFF ends it */
#define SPR1_SEQ_PREV       0x5C50      /* byte ds:[index + 0x5C50] read after the sequence ends */
#define SPR1_SEQ_INDEX      0x5C5D      /* word: index into SPR1_SEQ */
#define SOUND_BA9C_LO       0xBA9C      /* far pointer to a sound */
#define SOUND_BA9C_HI       0xBA9E
#define JUMP_TABLE          0xA14       /* cs:0xA14: jump table for states 0..6 */

#define LES_SPR(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_SPR_OFF); (cpu)->es = bp16((cpu), LOCAL_SPR_SEG); } while (0)
#define SPR16(cpu, off) mem_read16((cpu), (cpu)->es, (uint16_t)((cpu)->bx + (off)))
#define SET_SPR16(cpu, off, v) mem_write16((cpu), (cpu)->es, (uint16_t)((cpu)->bx + (off)), (uint16_t)(v))

/* Epilogue: drop the frame, retf. */
#define EPILOGUE(cpu) do { \
    (cpu)->sp = (cpu)->bp; \
    (cpu)->bp = pop16(cpu); \
    far_return(cpu); \
} while (0)

#define RAND_MOD(cpu, m, ipt) do { \
    far_call((cpu), SEG_1D0A, fn_01B4D); \
    (cpu)->bx = (m); \
    (cpu)->dx = ((cpu)->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */ \
    { int32_t _n = (int32_t)(((uint32_t)(cpu)->dx << 16) | (cpu)->ax); int16_t _d = (int16_t)(cpu)->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { (cpu)->ax = (uint16_t)(int16_t)_q; (cpu)->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { (cpu)->cs = SEG_1D0A; (cpu)->ip = (ipt); recomp_div0("idiv16"); } } /* idiv bx */ \
} while (0)

/* Linear 0x1D8F3. */
void step_land_sprite_1(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D8F3");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1D0A);

    /* [bp-4] = ds:0xBA62; BX = state (+4). States above 6 (unsigned) do nothing. */
    set_bp16(cpu, LOCAL_SPR_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_SPR_OFF, LAND_SPRITE_1);
    LES_SPR(cpu);
    cpu->bx = SPR16(cpu, SPR_STATE);
    flags_cmp16(cpu, cpu->bx, 0x6);
    if (cc_a(cpu)) {
        EPILOGUE(cpu);
        return;
    }
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + JUMP_TABLE)); /* jmp word cs:[bx+0xA14] */
      switch (_t) {
        case 0x0882:
            /* State 0: frame 0 -> frame 0x17, state 1; otherwise frame 0x24, state 5.
             * x/y from ds:0x5C4A/0x5C4C. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x0);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0x17);
                SET_SPR16(cpu, SPR_STATE, 0x1);
            } else {
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_FRAME, 0x24);
                SET_SPR16(cpu, SPR_STATE, 0x5);
            }
            LES_SPR(cpu);
            cpu->ax = mem_read16(cpu, cpu->ds, SPR1_START_X);
            SET_SPR16(cpu, SPR_X, cpu->ax);
            cpu->ax = mem_read16(cpu, cpu->ds, SPR1_START_Y);
            SET_SPR16(cpu, SPR_Y, cpu->ax);
            break;
        case 0x08BD:
            /* State 1: advance the frame; at 0x20 go to frame 0x21, state 5. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x20);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0x21);
                SET_SPR16(cpu, SPR_STATE, 0x5);
            } else {
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_FRAME, inc16(cpu, SPR16(cpu, SPR_FRAME)));
            }
            break;
        case 0x08E6:
            /* State 4: begin the action animation: frame 0x29, state 2, timer 0xA. */
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, 0x29);
            SET_SPR16(cpu, SPR_STATE, 0x2);
            SET_SPR16(cpu, SPR_TIMER, 0xA);
            break;
        case 0x08FF:
            /* State 2: play the sound at frame 0x2A; at frame 0x2E go to frame 0x24, state 7;
             * otherwise count the timer down, then advance the frame. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x2A);
            if (cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_HI));
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_LO));
                far_call(cpu, SEG_1D0A, fn_08AB8);       /* call 0862:0498 */
                pop_args(cpu, 0x4);
            }
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x2E);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0x24);
                SET_SPR16(cpu, SPR_STATE, 0x7);
                break;
            }
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_TIMER), 0x0);
            if (cc_ne(cpu)) {
                SET_SPR16(cpu, SPR_TIMER, dec16(cpu, SPR16(cpu, SPR_TIMER)));
                break;
            }
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, inc16(cpu, SPR16(cpu, SPR_FRAME)));
            break;
        case 0x0954:
            /* State 3: timer 0 -> state 5; otherwise count it down. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_TIMER), 0x0);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_STATE, 0x5);
            } else {
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_TIMER, dec16(cpu, SPR16(cpu, SPR_TIMER)));
            }
            break;
        case 0x0977:
            /* State 5: 1 in 5 start the frame sequence (state 6); otherwise pick frame
             * 0x21 or 0x22 and a timer 0..49, state 3. */
            RAND_MOD(cpu, 0x5, 0x012D);
            flags_cmp16(cpu, cpu->dx, 0x1);
            if (cc_e(cpu)) {
                cpu->al = mem_read8(cpu, cpu->ds, SPR1_SEQ);
                cpu->ah = 0;
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_FRAME, cpu->ax);
                mem_write16(cpu, cpu->ds, SPR1_SEQ_INDEX, 0x0);
                SET_SPR16(cpu, SPR_STATE, 0x6);
                break;
            }
            RAND_MOD(cpu, 0x2, 0x0159);
            cpu->dx = flags_add16(cpu, cpu->dx, 0x21);
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, cpu->dx);
            RAND_MOD(cpu, 0x32, 0x016E);
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_TIMER, cpu->dx);
            SET_SPR16(cpu, SPR_STATE, 0x3);
            break;
        case 0x09D8:
            /* State 6: frame = sequence[index]; index++. At 0xFF go to state 5 and
             * frame = byte ds:[index + 0x5C50]. */
            cpu->bx = mem_read16(cpu, cpu->ds, SPR1_SEQ_INDEX);
            cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + SPR1_SEQ));
            cpu->ah = 0;
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, cpu->ax);
            mem_write16(cpu, cpu->ds, SPR1_SEQ_INDEX, inc16(cpu, mem_read16(cpu, cpu->ds, SPR1_SEQ_INDEX)));
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0xFF);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_STATE, 0x5);
                cpu->bx = mem_read16(cpu, cpu->ds, SPR1_SEQ_INDEX);
                cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + SPR1_SEQ_PREV));
                cpu->ah = 0;
                cpu->bx = bp16(cpu, LOCAL_SPR_OFF);
                SET_SPR16(cpu, SPR_FRAME, cpu->ax);
            }
            break;
        default:
            recomp_dispatch(cpu, SEG_1D0A, _t);
            return;
      } }
    EPILOGUE(cpu);
    return;

    /* Unreachable tail after the retf (data bytes decoded as code), kept verbatim. */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)) | 0xBD; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(_r)); } /* or byte ds:[bx+si], 0xBD */
    { uint8_t _r = cpu->bh | cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* or bh, bh */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x9)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x9), (uint8_t)(_r)); } /* or byte ds:[si+0x9], dl */
    port_out8(cpu, 0x08, cpu->al);           /* out 0x8, al */
    if (cc_a(cpu)) { recomp_dispatch(cpu, 0x1DAC, 0x9); return; } /* tail-jcc 0x01DAC9 */ /* ja 0x01D6 */
    /* FPU: esc_0 byte ds:[bx+di] */         /* esc_0 byte ds:[bx+di] */
    fn_1DAC2(cpu); return;                   /* fallthrough 0x01DAC2 */
}

/* 0x1D8F3: address shim for existing call sites. */
void fn_1D8F3(CPU *cpu) { step_land_sprite_1(cpu); }
