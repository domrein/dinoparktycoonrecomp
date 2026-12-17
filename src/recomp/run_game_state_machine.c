/*
 * run_game_state_machine.c - cleaned body of fn_0CDDB (linear 0x0CDDB).
 *
 * Far, entry 0C6A:073B, no arguments, no frame. Called from fn_0C6A6
 * (recomp_007.c:1134, push cs / near call) and the dispatch table; the
 * test compares everything.
 *
 * The game's top-level loop (runtime16.c's DINO_STATEWORD note calls it
 * the state machine). Setup:
 *   fn_10032(0, 0, SCREEN_BOTTOM, SCREEN_RIGHT)  (full-screen rectangle)
 *   clear_fullscreen; flush_keys_reset_cursor; reset_park_session_state
 *   DG_FONT_ID = fn_0D885(ds:0x3EF8); from the font DG_FONT: ds:[0x95F7]
 *   = word +0x190, ds:[0x95F5] = byte +0x192 (button size); ds:[0x9964] =
 *   fn_0D885(ds:0x3F01); save_period_snapshot; if ds:[0x3DFC]: fn_18186
 *   state ds:[0x3C5C] = 0x12; fn_18228(0, 0); ds:[0x91D9] =
 *   fn_01D09(0, 0); fn_01B3C(that)
 * Then, until the state is 0x63: fn_08F75() and run state 0..0x14:
 *    0 fn_17B50, save_period_snapshot   1 fn_1B793    2 start_period_view
 *    3 start_view3                      4 fn_201E8    5 fn_208E6
 *    6 fn_23373    7 fn_24532    8 fn_256B5    9 nothing   10 fn_28DF1
 *   11 state = 6  12, 13 nothing  14 fn_18824  15 fn_25FE2  16 fn_18B26
 *   17 start_park_view  18 while (fn_0C5D0()) fn_0C5AC(); fn_0C596;
 *   fn_19224   19 fn_19509   20 fn_07683(ds:0x3F0E)
 *   (states above 0x14 run nothing). Finally fn_10EEB().
 *
 * The original dispatches through the word table at cs:0x8AB (the 21
 * entries right after the retf). The switch below is that table: entry
 * k's target is the case for state k. The code segment is never written,
 * so reading the table at run time and switching on the state give the
 * same result; the table read was not observable. The lifted body's
 * default (a target outside the known labels) cannot happen with this
 * table. RECOMP_TICK stays at the two loop back edges where the lift has
 * it.
 *
 * Widescreen: the full-screen rectangle passed to fn_10032 uses the
 * literal right edge 0x13F (319) and bottom edge 0xC7 (199). Named
 * SCREEN_RIGHT / SCREEN_BOTTOM below, values unchanged.
 *
 * src/recomp/fn_0CDDB_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed (they move the state word) and the real
 * jump table placed at cs:0x8AB.
 *
 * The name run_game_state_machine is inferred from behavior. fn_0CDDB is
 * a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0CDDB(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CDDB");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CDDB_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CDDB_00000B:;
//     cpu->ax = (uint16_t)(0x13F);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FD31(cpu);                           /* call 0F0B:0C81 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B299(cpu);                           /* call 0B29:0009 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_290BC(cpu);                           /* call 28FF:00CC */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EF8);            /* mov ax, 0x3EF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x9AAB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAB], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x190))); /* mov ax, word es:[bx+0x190] */
//     mem_write16(cpu, cpu->ds, 0x95F7, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F7], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192))); /* mov al, byte es:[bx+0x192] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x95F5, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F5], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3F01);            /* mov ax, 0x3F01 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x9964, (uint16_t)(cpu->ax)); /* mov word ds:[0x9964], ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DFC), 0x0); /* cmp word ds:[0x3DFC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0CDDB_000075;   /* je 0x0075 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18186(cpu);                           /* call 17E5:0336 */
// L_fn_0CDDB_000075:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18228(cpu);                           /* call 17E5:03D8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x91D9, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D9], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B3C(cpu);                           /* call 0000:1B3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000A6:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov bx, word ds:[0x3C5C] */
//     flags_cmp16(cpu, cpu->bx, 0x14);         /* cmp bx, 0x14 */
//     if (cc_be(cpu)) goto L_fn_0CDDB_0000B7;  /* jbe 0x00B7 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000B7:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_0C6A, (uint16_t)(cpu->bx + 0x8AB)); /* jmp word cs:[bx+0x8AB] */
//       switch (_t) {
//         case 0x07F9: goto L_fn_0CDDB_0000BE;
//         case 0x0806: goto L_fn_0CDDB_0000CB;
//         case 0x080E: goto L_fn_0CDDB_0000D3;
//         case 0x0816: goto L_fn_0CDDB_0000DB;
//         case 0x081D: goto L_fn_0CDDB_0000E2;
//         case 0x0824: goto L_fn_0CDDB_0000E9;
//         case 0x082B: goto L_fn_0CDDB_0000F0;
//         case 0x0832: goto L_fn_0CDDB_0000F7;
//         case 0x0839: goto L_fn_0CDDB_0000FE;
//         case 0x089B: goto L_fn_0CDDB_000160;
//         case 0x0840: goto L_fn_0CDDB_000105;
//         case 0x0847: goto L_fn_0CDDB_00010C;
//         case 0x084F: goto L_fn_0CDDB_000114;
//         case 0x0856: goto L_fn_0CDDB_00011B;
//         case 0x085D: goto L_fn_0CDDB_000122;
//         case 0x0864: goto L_fn_0CDDB_000129;
//         case 0x0872: goto L_fn_0CDDB_000137;
//         case 0x0887: goto L_fn_0CDDB_00014C;
//         case 0x088E: goto L_fn_0CDDB_000153;
//         default: recomp_dispatch(cpu, SEG_0C6A, _t); return;
//       } }
// L_fn_0CDDB_0000BE:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17B50(cpu);                           /* call 13C5:3F00 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000CB:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1B793(cpu);                           /* call 1B5D:01C3 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000D3:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E2C1(cpu);                           /* call 1D0A:1221 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000DB:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1F360(cpu);                           /* call 1D0A:22C0 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000E2:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_201E8(cpu);                           /* call 1D0A:3148 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000E9:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_208E6(cpu);                           /* call 202C:0626 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000F0:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_23373(cpu);                           /* call 202C:30B3 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000F7:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24532(cpu);                           /* call 234B:1082 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_0000FE:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_256B5(cpu);                           /* call 234B:2205 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_000105:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_28DF1(cpu);                           /* call 27B0:12F1 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_00010C:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_000114:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18824(cpu);                           /* call 17E5:09D4 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_00011B:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_25FE2(cpu);                           /* call 234B:2B32 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_000122:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18B26(cpu);                           /* call 17E5:0CD6 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_000129:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18D26(cpu);                           /* call 17E5:0ED6 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
//     goto L_fn_0CDDB_000137;                  /* jmp 0x0137 */
// L_fn_0CDDB_000132:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
// L_fn_0CDDB_000137:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0CDDB_000132;  /* jne 0x0132 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19224(cpu);                           /* call 17E5:13D4 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_00014C:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19509(cpu);                           /* call 17E5:16B9 */
//     goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
// L_fn_0CDDB_000153:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3F0E);            /* mov ax, 0x3F0E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07683(cpu);                           /* call 0693:0D53 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0CDDB_000160:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x63); /* cmp word ds:[0x3C5C], 0x63 */
//     if (cc_e(cpu)) goto L_fn_0CDDB_00016A;   /* je 0x016A */
//     RECOMP_TICK(cpu);
//     goto L_fn_0CDDB_0000A6;                  /* jmp 0x00A6 */
// L_fn_0CDDB_00016A:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10EEB(cpu);                           /* call 10AE:040B */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0x1608) | cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x1608, (uint8_t)(_r)); } /* or byte ds:[0x1608], cl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->si) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(_r)); } /* or byte ds:[si], ah */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) | cpu->ch; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* or byte ss:[bp+di], ch */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(_r)); } /* or byte ss:[bp+si], dh */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) | cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(_r)); } /* or byte ds:[bx+di], bh */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4008], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8), (uint8_t)(_r)); } /* or byte ds:[bx+0x8], al */
//     /* wait */                               /* wait */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4F08], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint8_t)(_r)); } /* or byte ss:[bp+0x8], dl */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8)) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8), (uint8_t)(_r)); } /* or byte ds:[si+0x8], ah */
//     if (cc_b(cpu)) { recomp_dispatch(cpu, 0xCF7, 0x9); return; } /* tail-jcc 0x00CF79 */ /* jb 0x019E */
//     { uint16_t _t = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cpu->cx)); cpu->cx = (uint16_t)(_t); } /* xchg word ds:[bx+si], cx */
//     cpu->cs = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov cs, word ds:[bx+si] */
//     fn_0CF75(cpu); return;                   /* fallthrough 0x00CF75 */
// }

enum {
    SCREEN_RIGHT  = 0x13F,  /* 319 = screen width - 1: right edge (step 3: screen.h) */
    SCREEN_BOTTOM = 0xC7,   /* 199 = screen height - 1: bottom edge (step 3: screen.h) */

    STATE = 0x3C5C, STATE_QUIT = 0x63, STATE_MAX = 0x14,
    BTN_W = 0x95F7, BTN_H = 0x95F5, VAL_9964 = 0x9964, FLAG_3DFC = 0x3DFC,
    VAL_91D9 = 0x91D9, STACK_LIMIT = 0x3DE4,
    RES_3EF8 = 0x3EF8, RES_3F01 = 0x3F01, RES_3F0E = 0x3F0E
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_0C6A);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_imm(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

/* xor ax, ax / xor dx, dx / push ax / push dx */
static void push_two_zeros(CPU *cpu)
{
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->dx = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
}

static void load_res(CPU *cpu, uint16_t name)
{
    push16(cpu, cpu->ds);
    push_imm(cpu, name);
    call(cpu, fn_0D885, 0x4);
}

static void setup(CPU *cpu)
{
    push_imm(cpu, SCREEN_RIGHT);            /* right edge: screen width - 1 */
    push_imm(cpu, SCREEN_BOTTOM);           /* bottom edge: screen height - 1 */
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    call(cpu, fn_10032, 0x8);
    call(cpu, fn_0FD31, 0);                 /* clear_fullscreen */
    call(cpu, fn_0B299, 0);                 /* flush_keys_reset_cursor */
    call(cpu, fn_290BC, 0);                 /* reset_park_session_state */

    load_res(cpu, RES_3EF8);
    s(cpu, DG_FONT_ID, cpu->ax);
    cpu->bx = g(cpu, DG_FONT);
    cpu->es = g(cpu, DG_FONT + 2);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x190));
    s(cpu, BTN_W, cpu->ax);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192));
    cpu->ah = 0;
    s(cpu, BTN_H, cpu->ax);
    load_res(cpu, RES_3F01);
    s(cpu, VAL_9964, cpu->ax);
    call(cpu, fn_1D0A0, 0);                 /* save_period_snapshot */
    flags_cmp16(cpu, g(cpu, FLAG_3DFC), 0);
    if (!zf(cpu))
        call(cpu, fn_18186, 0);

    s(cpu, STATE, 0x12);
    push_two_zeros(cpu);
    call(cpu, fn_18228, 0x4);
    push_two_zeros(cpu);
    call(cpu, fn_01D09, 0x4);
    s(cpu, VAL_91D9, cpu->ax);
    push16(cpu, cpu->ax);
    call(cpu, fn_01B3C, 0x2);
}

static void run_state(CPU *cpu, uint16_t state)
{
    switch (state) {
    case 0:
        call(cpu, fn_17B50, 0);
        call(cpu, fn_1D0A0, 0);             /* save_period_snapshot */
        break;
    case 1:  call(cpu, fn_1B793, 0); break;
    case 2:  call(cpu, fn_1E2C1, 0); break; /* start_period_view */
    case 3:  call(cpu, fn_1F360, 0); break; /* start_view3 */
    case 4:  call(cpu, fn_201E8, 0); break;
    case 5:  call(cpu, fn_208E6, 0); break;
    case 6:  call(cpu, fn_23373, 0); break;
    case 7:  call(cpu, fn_24532, 0); break;
    case 8:  call(cpu, fn_256B5, 0); break;
    case 10: call(cpu, fn_28DF1, 0); break;
    case 11: s(cpu, STATE, 0x6); break;
    case 14: call(cpu, fn_18824, 0); break;
    case 15: call(cpu, fn_25FE2, 0); break;
    case 16: call(cpu, fn_18B26, 0); break;
    case 17: call(cpu, fn_18D26, 0); break; /* start_park_view */
    case 18:
        for (;;) {
            call(cpu, fn_0C5D0, 0);
            flags_logic16(cpu, cpu->ax);    /* or ax, ax */
            RECOMP_TICK(cpu);
            if (zf(cpu))
                break;
            call(cpu, fn_0C5AC, 0);
        }
        call(cpu, fn_0C596, 0);
        call(cpu, fn_19224, 0);
        break;
    case 19: call(cpu, fn_19509, 0); break;
    case 20:
        push16(cpu, cpu->ds);
        push_imm(cpu, RES_3F0E);
        call(cpu, fn_07683, 0x4);
        break;
    default:                                /* 9, 12, 13: table entry 0x089B, no work */
        break;
    }
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void run_game_state_machine(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("run_game_state_machine");

    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    setup(cpu);

    for (;;) {
        flags_cmp16(cpu, g(cpu, STATE), STATE_QUIT);
        if (zf(cpu))
            break;
        RECOMP_TICK(cpu);

        call(cpu, fn_08F75, 0);
        cpu->bx = g(cpu, STATE);
        flags_cmp16(cpu, cpu->bx, STATE_MAX);
        if (cc_be(cpu)) {
            /* shl bx, 1 (the table index), flags as the lift computes them */
            uint16_t v = cpu->bx, r = (uint16_t)(v << 1);
            int c = (v >> 15) & 1;
            cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
            flags_shift16(cpu, r);
            cpu->bx = r;
            run_state(cpu, v);
        }
    }

    call(cpu, fn_10EEB, 0);
    retf_no_cs(cpu);
}

void fn_0CDDB(CPU *cpu) { run_game_state_machine(cpu); }
