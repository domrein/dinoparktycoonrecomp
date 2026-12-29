/*
 * step_land_sprite_0.c - cleaned body of fn_1D786 (linear 0x1D786).
 *
 * Far, entry 1D0A:06E6 (push cs / near call from animate_land_screen
 * fn_1DBE5). No arguments. Frame of 4 bytes: far pointer ds:0xBA58 at
 * [bp-4]. Stack check. Jump table at cs:0x845 indexed by the state word
 * +4 (states 0..6; above 6 unsigned does nothing). The first 10-byte land
 * sprite record ds:0xBA58: +0 x, +2 y, +4 state, +6 frame, +8 timer.
 *
 *   0: frame 6, state 1; x = ds:[0x5C46], y = ds:[0x5C48]
 *   1: state 3; timer = rand() % 0xC8 (signed idiv remainder)
 *   4: frame 9, state 2, timer 0xA
 *   2: frame == 0xA -> fn_08AB8(ds:0xBA9C far);
 *      frame == 0xD -> frame -1, state 7;
 *      else timer != 0 -> timer--, else frame++
 *   3: timer == 0 -> state 5, frame 7; else timer--
 *   5: frame == 7 -> fn_08AB8(ds:0xBA98 far), frame 8;
 *      else sound_effect_playing() == 0 -> state 6, frame 7
 *   6: frame 6, state 1
 *
 * The jump table is still read from the code segment, as in the lift; an
 * unknown entry goes to recomp_dispatch. Each path has one epilogue; the
 * duplicate epilogues after some retfs and the jump-table data after the
 * last retf are unreachable and stay in the lifted comment.
 *
 * The name step_land_sprite_0 is inferred from behavior (it steps the
 * first land sprite record, beside step_land_sprite_1/2). fn_1D786 is a
 * one-line shim.
 *
 * src/recomp/fn_1D786_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D786(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D786");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D786_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D786_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA58)); /* mov word ss:[bp+-0x4], 0xBA58 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_1D786_000028;  /* jbe 0x0028 */
//     goto L_fn_1D786_00015B;                  /* jmp 0x015B */
// L_fn_1D786_000028:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x845)); /* jmp word cs:[bx+0x845] */
//       switch (_t) {
//         case 0x0715: goto L_fn_1D786_00002F;
//         case 0x0735: goto L_fn_1D786_00004F;
//         case 0x076D: goto L_fn_1D786_000087;
//         case 0x07C2: goto L_fn_1D786_0000DC;
//         case 0x0754: goto L_fn_1D786_00006E;
//         case 0x07EB: goto L_fn_1D786_000105;
//         case 0x0832: goto L_fn_1D786_00014C;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1D786_00002F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x6)); /* mov word es:[bx+0x6], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C46)); /* mov ax, word ds:[0x5C46] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C48)); /* mov ax, word ds:[0x5C48] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_00004F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x3)); /* mov word es:[bx+0x4], 0x3 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xC8);              /* mov bx, 0xC8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0061; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_00006E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x9)); /* mov word es:[bx+0x6], 0x9 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x2)); /* mov word es:[bx+0x4], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xA)); /* mov word es:[bx+0x8], 0xA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_000087:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xA); /* cmp word es:[bx+0x6], 0xA */
//     if (cc_ne(cpu)) goto L_fn_1D786_0000A1;  /* jne 0x00A1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1D786_0000A1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xD); /* cmp word es:[bx+0x6], 0xD */
//     if (cc_ne(cpu)) goto L_fn_1D786_0000BB;  /* jne 0x00BB */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x6], 0xFFFF */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x7)); /* mov word es:[bx+0x4], 0x7 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_0000BB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1D786_0000CD;   /* je 0x00CD */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_0000CD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_0000DC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D786_0000F6;  /* jne 0x00F6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x5)); /* mov word es:[bx+0x4], 0x5 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x7)); /* mov word es:[bx+0x6], 0x7 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_0000F6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_000105:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x7); /* cmp word es:[bx+0x6], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_1D786_00012C;  /* jne 0x012C */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x8)); /* mov word es:[bx+0x6], 0x8 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_00012C:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1D786_00015B;  /* jne 0x015B */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x6)); /* mov word es:[bx+0x4], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x7)); /* mov word es:[bx+0x6], 0x7 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D786_00014C:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x6)); /* mov word es:[bx+0x6], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
// L_fn_1D786_00015B:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x3507, 16)); /* adc ax, 0x3507 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, cpu->di, port_in16(cpu, cpu->dx)); cpu->di += df(cpu) ? -2 : 2; /* insw */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp += 0x5409; return;               /* ret 0x5407 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     recomp_dispatch(cpu, 0x1D8F, 0x8); return; /* tail-jmp 0x01D8F8 */ /* jmp 0x0172 */
//     { uint8_t _r = cpu->cl ^ mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)); flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* xor cl, byte ds:[bx+si] */
//     fn_1D8F3(cpu); return;                   /* fallthrough 0x01D8F3 */
// }

#define LOCAL_SPR_OFF  -0x4
#define SPR_X          0x0
#define SPR_Y          0x2
#define SPR_STATE      0x4
#define SPR_FRAME      0x6
#define SPR_TIMER      0x8
#define SPR_TABLE      0x845
#define SPR0_START_X   0x5C46
#define SPR0_START_Y   0x5C48

/* les bx, ss:[bp-4]: BX = record offset, ES = record segment. */
static void les_sprite(CPU *cpu)
{
    cpu->bx = bp16(cpu, LOCAL_SPR_OFF);
    cpu->es = bp16(cpu, LOCAL_SPR_OFF + 2);
}

static uint16_t spr16(CPU *cpu, uint16_t off)
{
    return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + off));
}

static void set_spr16(CPU *cpu, uint16_t off, uint16_t v)
{
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v);
}

#define EPILOGUE(cpu) do { \
    (cpu)->sp = (cpu)->bp; /* mov sp, bp */ \
    (cpu)->bp = pop16(cpu); /* pop bp */ \
    far_return(cpu); /* retf */ \
} while (0)

void step_land_sprite_0(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D786");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    stack_check(cpu, SEG_1D0A);

    set_bp16(cpu, -0x2, cpu->ds);            /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, -0x4, 0xBA58);             /* mov word ss:[bp+-0x4], 0xBA58 */
    les_sprite(cpu);                         /* les bx, word ss:[bp+-0x4] */
    cpu->bx = spr16(cpu, SPR_STATE);         /* mov bx, word es:[bx+0x4] */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
    if (cc_be(cpu)) {                        /* jbe 0x0028; otherwise jmp 0x015B */
        uint16_t target;
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        target = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + SPR_TABLE)); /* jmp word cs:[bx+0x845] */
        switch (target) {
        case 0x0715:                         /* state 0 */
            les_sprite(cpu);
            set_spr16(cpu, SPR_FRAME, 0x6);  /* mov word es:[bx+0x6], 0x6 */
            set_spr16(cpu, SPR_STATE, 0x1);  /* mov word es:[bx+0x4], 0x1 */
            cpu->ax = mem_read16(cpu, cpu->ds, SPR0_START_X); /* mov ax, word ds:[0x5C46] */
            set_spr16(cpu, SPR_X, cpu->ax);  /* mov word es:[bx], ax */
            cpu->ax = mem_read16(cpu, cpu->ds, SPR0_START_Y); /* mov ax, word ds:[0x5C48] */
            set_spr16(cpu, SPR_Y, cpu->ax);  /* mov word es:[bx+0x2], ax */
            break;
        case 0x0735:                         /* state 1 */
            les_sprite(cpu);
            set_spr16(cpu, SPR_STATE, 0x3);  /* mov word es:[bx+0x4], 0x3 */
            far_call(cpu, SEG_1D0A, fn_01B4D); /* call 0000:1B4D rand */
            cpu->bx = 0xC8;                  /* mov bx, 0xC8 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0061; recomp_div0("idiv16"); } } /* idiv bx */
            les_sprite(cpu);
            set_spr16(cpu, SPR_TIMER, cpu->dx); /* mov word es:[bx+0x8], dx */
            break;
        case 0x0754:                         /* state 4 */
            les_sprite(cpu);
            set_spr16(cpu, SPR_FRAME, 0x9);  /* mov word es:[bx+0x6], 0x9 */
            set_spr16(cpu, SPR_STATE, 0x2);  /* mov word es:[bx+0x4], 0x2 */
            set_spr16(cpu, SPR_TIMER, 0xA);  /* mov word es:[bx+0x8], 0xA */
            break;
        case 0x076D:                         /* state 2 */
            les_sprite(cpu);
            flags_cmp16(cpu, spr16(cpu, SPR_FRAME), 0xA); /* cmp word es:[bx+0x6], 0xA */
            if (cc_e(cpu)) {                 /* jne 0x00A1 */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
                far_call(cpu, SEG_1D0A, fn_08AB8); /* call 0862:0498 */
                pop_args(cpu, 0x4);          /* add sp, 0x4 */
            }
            les_sprite(cpu);
            flags_cmp16(cpu, spr16(cpu, SPR_FRAME), 0xD); /* cmp word es:[bx+0x6], 0xD */
            if (cc_e(cpu)) {                 /* jne 0x00BB */
                set_spr16(cpu, SPR_FRAME, 0xFFFF); /* mov word es:[bx+0x6], 0xFFFF */
                set_spr16(cpu, SPR_STATE, 0x7); /* mov word es:[bx+0x4], 0x7 */
                break;
            }
            les_sprite(cpu);
            flags_cmp16(cpu, spr16(cpu, SPR_TIMER), 0x0); /* cmp word es:[bx+0x8], 0x0 */
            if (!cc_e(cpu))                  /* je 0x00CD */
                set_spr16(cpu, SPR_TIMER, dec16(cpu, spr16(cpu, SPR_TIMER))); /* dec word es:[bx+0x8] */
            else
                set_spr16(cpu, SPR_FRAME, inc16(cpu, spr16(cpu, SPR_FRAME))); /* inc word es:[bx+0x6] */
            break;
        case 0x07C2:                         /* state 3 */
            les_sprite(cpu);
            flags_cmp16(cpu, spr16(cpu, SPR_TIMER), 0x0); /* cmp word es:[bx+0x8], 0x0 */
            if (cc_e(cpu)) {                 /* jne 0x00F6 */
                set_spr16(cpu, SPR_STATE, 0x5); /* mov word es:[bx+0x4], 0x5 */
                set_spr16(cpu, SPR_FRAME, 0x7); /* mov word es:[bx+0x6], 0x7 */
            } else {
                les_sprite(cpu);
                set_spr16(cpu, SPR_TIMER, dec16(cpu, spr16(cpu, SPR_TIMER))); /* dec word es:[bx+0x8] */
            }
            break;
        case 0x07EB:                         /* state 5 */
            les_sprite(cpu);
            flags_cmp16(cpu, spr16(cpu, SPR_FRAME), 0x7); /* cmp word es:[bx+0x6], 0x7 */
            if (cc_e(cpu)) {                 /* jne 0x012C */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
                far_call(cpu, SEG_1D0A, fn_08AB8); /* call 0862:0498 */
                pop_args(cpu, 0x4);          /* add sp, 0x4 */
                les_sprite(cpu);
                set_spr16(cpu, SPR_FRAME, 0x8); /* mov word es:[bx+0x6], 0x8 */
                break;
            }
            far_call(cpu, SEG_1D0A, fn_09054); /* call 0862:0A34 sound_effect_playing */
            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | cpu->ax)); /* or ax, ax */
            if (cc_ne(cpu))                  /* jne 0x015B */
                break;
            les_sprite(cpu);
            set_spr16(cpu, SPR_STATE, 0x6);  /* mov word es:[bx+0x4], 0x6 */
            set_spr16(cpu, SPR_FRAME, 0x7);  /* mov word es:[bx+0x6], 0x7 */
            break;
        case 0x0832:                         /* state 6 */
            les_sprite(cpu);
            set_spr16(cpu, SPR_FRAME, 0x6);  /* mov word es:[bx+0x6], 0x6 */
            set_spr16(cpu, SPR_STATE, 0x1);  /* mov word es:[bx+0x4], 0x1 */
            break;
        default:
            recomp_dispatch(cpu, SEG_1D0A, target);
            return;
        }
    }
    EPILOGUE(cpu);
}

/* 0x1D786: address shim for existing call sites. */
void fn_1D786(CPU *cpu) { step_land_sprite_0(cpu); }
