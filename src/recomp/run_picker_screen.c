/*
 * run_picker_screen.c - cleaned body of fn_271F1 (linear 0x271F1).
 *
 * Far, entry 2619:1061, one argument (the selection, or -1), 0xE bytes
 * of locals, SI and DI saved. Called far from fn_17AA6, fn_22A6D, fn_25216
 * and fn_28C00 and from the dispatch table; the test compares everything.
 *
 * A modal screen. It saves the state word ds:[0x3C5E] in ds:[0xBE44],
 * stores the argument in ds:[0xBB3E] and ds:[0xBB3C], loads resource
 * ds:0x6BAF, installs six screen handlers in the far-pointer slots
 * ds:0x97DF..0x97F5, and then loops:
 *   fn_0BB0B; icon bar fn_0BCB4(2, -1) after fn_0F01D(1) when the
 *   selection is -1, else fn_0BCB4(6, 2, 7, -1); with selection -1, two
 *   columns of hotspots (ids 100..109 from the rect at ds:0x69E8, ids
 *   110..118 from ds:0x69F8, 13 pixels apart); fn_0F033(ds:0x6BA5,
 *   selection + 1, selection == -1); with selection -1 fn_0F01D(0) and
 *   scroll DG_SCROLL = SCROLL_MAX (the right half of the 640-wide world),
 *   else scroll 0; then the input pass with state 0xB
 *   (fn_0C596, fn_0B354(0), fn_0B73A(0xB, ds:[0x3F60] - 1), fn_0C5AC,
 *   fn_0B354(saved byte ds:[0x3C68])). If the state came back 0x63 it is
 *   set to 0xB and the loop repeats. Otherwise fn_08F75,
 *   fn_0E659(ds:[0x3F60] - 1), and if byte ds:[0x3E02] != 0 the saved
 *   state is restored.
 *
 * The lifted body runs past its retf into fn_2742F, a separate dispatch
 * entry (playbook section 4, case b); it stays there.
 *
 * Widescreen: DG_SCROLL = 0x140 is the scroll that shows the right half
 * of the 640-wide world in a 320-wide viewport. Named SCROLL_MAX below,
 * value unchanged.
 *
 * src/recomp/fn_271F1_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed.
 *
 * The name run_picker_screen is inferred from behavior. fn_271F1 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_271F1(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_271F1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_271F1_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_271F1_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
//     mem_write16(cpu, cpu->ds, 0xBB3C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3C], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BAF);            /* mov ax, 0x6BAF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2619)); /* mov word ds:[0x97E5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xF0F)); /* mov word ds:[0x97E3], 0xF0F */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2619)); /* mov word ds:[0x97ED], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xF7D)); /* mov word ds:[0x97EB], 0xF7D */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2619)); /* mov word ds:[0x97F1], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xEE5)); /* mov word ds:[0x97EF], 0xEE5 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
// L_fn_271F1_000095:;
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_271F1_0000BF;  /* jne 0x00BF */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F01D(cpu);                           /* call 0D88:179D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_271F1_0000D7;                  /* jmp 0x00D7 */
// L_fn_271F1_0000BF:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_271F1_0000D7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFFFF); /* cmp word ss:[bp+0x6], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_271F1_0000E0;   /* je 0x00E0 */
//     goto L_fn_271F1_000189;                  /* jmp 0x0189 */
// L_fn_271F1_0000E0:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x64)); /* mov word ss:[bp+-0x8], 0x64 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x69E8)); /* mov word ss:[bp+-0xC], 0x69E8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov di, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_271F1_000132;                  /* jmp 0x0132 */
// L_fn_271F1_00010C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0xD))); /* add word ss:[bp+-0x6], 0xD */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_271F1_000132:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_271F1_00010C;   /* jl 0x010C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x69F8)); /* mov word ss:[bp+-0xC], 0x69F8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov di, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_271F1_000184;                  /* jmp 0x0184 */
// L_fn_271F1_00015E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0xD))); /* add word ss:[bp+-0x6], 0xD */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_271F1_000184:;
//     flags_cmp16(cpu, cpu->si, 0x9);          /* cmp si, 0x9 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_271F1_00015E;   /* jl 0x015E */
// L_fn_271F1_000189:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_271F1_000195;  /* jne 0x0195 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_271F1_000197;                  /* jmp 0x0197 */
// L_fn_271F1_000195:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_271F1_000197:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB3E)); /* mov ax, word ds:[0xBB3E] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BA5);            /* mov ax, 0x6BA5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_271F1_0001C4;  /* jne 0x01C4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F01D(cpu);                           /* call 0D88:179D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x140)); /* mov word ds:[0x3DEE], 0x140 */
//     goto L_fn_271F1_0001CA;                  /* jmp 0x01CA */
// L_fn_271F1_0001C4:;
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
// L_fn_271F1_0001CA:;
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xB)); /* mov word ds:[0x3C5C], 0xB */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x63); /* cmp word ds:[0x3C5C], 0x63 */
//     if (cc_ne(cpu)) goto L_fn_271F1_000219;  /* jne 0x0219 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xB)); /* mov word ds:[0x3C5C], 0xB */
//     RECOMP_TICK(cpu);
//     goto L_fn_271F1_000095;                  /* jmp 0x0095 */
// L_fn_271F1_000219:;
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x0); /* cmp byte ds:[0x3E02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_271F1_000238;   /* je 0x0238 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
// L_fn_271F1_000238:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_271F1_000249;   /* ja 0x0249 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_271F1_000249:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {

    ARG_SEL = 0x6,
    X1 = -0x2, X2 = -0x4, Y2 = -0x6, HOT_ID = -0x8, RECT_PTR = -0xC, SAVED_3C68 = -0xE,

    STATE = 0x3C5C, STATE_QUIT = 0x63, STATE_PICK = 0xB,
    PREV_STATE = 0x3C5E, SAVED_STATE = 0xBE44, MODE_3C69 = 0x3C69,
    SEL = 0xBB3E, SEL_COPY = 0xBB3C, BYTE_3C68 = 0x3C68, VAL_3F60 = 0x3F60,
    RESTORE_FLAG = 0x3E02, STACK_LIMIT = 0x3DE4,
    RES_6BAF = 0x6BAF, RES_6BA5 = 0x6BA5,
    RECT_LEFT = 0x69E8, RECT_RIGHT = 0x69F8, ROW_H = 0xD, HOT_FIRST = 0x64
};

/* The six handler slots: offset word, segment word (written segment first). */
static const uint16_t handlers[6][3] = {
    { 0x97DF, 0x13C5, 0x4112 },
    { 0x97E3, 0x2619, 0x0F0F },
    { 0x97E7, 0x1B5D, 0x0CD6 },
    { 0x97EB, 0x2619, 0x0F7D },
    { 0x97EF, 0x2619, 0x0EE5 },
    { 0x97F3, 0x2619, 0x0189 },
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* INC/DEC: flags of the add/sub, CF kept. */
static uint16_t step(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_2619);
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

static void zero_ax(CPU *cpu)
{
    flags_logic16(cpu, 0);
    cpu->ax = 0;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* One column of hotspots: rows rows of the rect at ds:rect, ROW_H apart,
 * ids continuing from HOT_ID. */
static void add_column(CPU *cpu, uint16_t rect, uint16_t rows)
{
    set_local(cpu, RECT_PTR + 2, cpu->ds);
    set_local(cpu, RECT_PTR, rect);
    cpu->bx = local(cpu, RECT_PTR);
    cpu->es = local(cpu, RECT_PTR + 2);
    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
    set_local(cpu, X1, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4));
    set_local(cpu, X2, cpu->ax);
    cpu->di = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2));     /* y1 */
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 6));
    set_local(cpu, Y2, cpu->ax);
    flags_logic16(cpu, 0);                      /* xor si, si */
    cpu->si = 0;

    for (;;) {
        flags_cmp16(cpu, cpu->si, rows);
        if (!cc_l(cpu))
            break;
        zero_ax(cpu);
        flags_logic16(cpu, 0);                  /* xor dx, dx */
        cpu->dx = 0;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        push16(cpu, local(cpu, HOT_ID));
        push16(cpu, local(cpu, Y2));
        push16(cpu, local(cpu, X2));
        push16(cpu, cpu->di);
        push16(cpu, local(cpu, X1));
        call(cpu, fn_0B977, 0xE);               /* hotspot (x1, y1, x2, y2, id, 0:0) */
        cpu->di = flags_add16(cpu, cpu->di, ROW_H);
        set_local(cpu, Y2, flags_add16(cpu, local(cpu, Y2), ROW_H));
        set_local(cpu, HOT_ID, step(cpu, local(cpu, HOT_ID), 1));
        cpu->si = step(cpu, cpu->si, 1);
    }
}

/* One pass of the screen, from the loop label at 0x95 to the state test. */
static void show(CPU *cpu)
{
    call(cpu, fn_0BB0B, 0);
    flags_cmp16(cpu, g(cpu, SEL), 0xFFFF);
    if (zf(cpu)) {
        push_imm(cpu, 0x1);
        call(cpu, fn_0F01D, 0x2);
        push_imm(cpu, 0xFFFF);
        push_imm(cpu, 0x2);
        call(cpu, fn_0BCB4, 0x4);               /* layout_bottom_icon_bar(2, -1) */
    } else {
        push_imm(cpu, 0xFFFF);
        push_imm(cpu, 0x7);
        push_imm(cpu, 0x2);
        push_imm(cpu, 0x6);
        call(cpu, fn_0BCB4, 0x8);               /* layout_bottom_icon_bar(6, 2, 7, -1) */
    }

    flags_cmp16(cpu, local(cpu, ARG_SEL), 0xFFFF);
    if (zf(cpu)) {
        set_local(cpu, HOT_ID, HOT_FIRST);
        add_column(cpu, RECT_LEFT, 0xA);
        add_column(cpu, RECT_RIGHT, 0x9);
    }

    flags_cmp16(cpu, g(cpu, SEL), 0xFFFF);
    if (zf(cpu))
        cpu->ax = 0x1;
    else
        zero_ax(cpu);
    push16(cpu, cpu->ax);
    cpu->ax = step(cpu, g(cpu, SEL), 1);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    push_imm(cpu, RES_6BA5);
    call(cpu, fn_0F033, 0x8);

    flags_cmp16(cpu, g(cpu, SEL), 0xFFFF);
    if (zf(cpu)) {
        zero_ax(cpu);
        push16(cpu, cpu->ax);
        call(cpu, fn_0F01D, 0x2);
        s(cpu, DG_SCROLL, SCROLL_MAX);          /* scroll 320: right half of the 640-wide world */
    } else {
        s(cpu, DG_SCROLL, 0);
    }

    call(cpu, fn_0C596, 0);
    cpu->al = mem_read8(cpu, cpu->ds, BYTE_3C68);
    cpu->ah = 0;
    set_local(cpu, SAVED_3C68, cpu->ax);
    zero_ax(cpu);
    push16(cpu, cpu->ax);
    call(cpu, fn_0B354, 0x2);
    s(cpu, STATE, STATE_PICK);
    cpu->ax = step(cpu, g(cpu, VAL_3F60), 0);
    push16(cpu, cpu->ax);
    push_imm(cpu, STATE_PICK);
    call(cpu, fn_0B73A, 0x4);
    call(cpu, fn_0C5AC, 0);
    push16(cpu, local(cpu, SAVED_3C68));
    call(cpu, fn_0B354, 0x2);
}

void run_picker_screen(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("run_picker_screen");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

#ifdef DINO_DYNAMIC_VGA
    int was_wide = vga_is_wide_screen();
    if (was_wide) vga_set_wide_screen(cpu, 0);
#endif
    cpu->ax = g(cpu, PREV_STATE);
    s(cpu, SAVED_STATE, cpu->ax);
    call(cpu, fn_0BB0B, 0);
    s(cpu, MODE_3C69, 0x2);
    cpu->ax = local(cpu, ARG_SEL);
    s(cpu, SEL, cpu->ax);
    s(cpu, SEL_COPY, cpu->ax);
    push16(cpu, cpu->ds);
    push_imm(cpu, RES_6BAF);
    call(cpu, fn_0D885, 0x4);
    call(cpu, fn_0F5C8, 0);
    cpu->al = 0x0;                              /* mov al, 0 / push ax (AH as it is) */
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_071EF, 0x4);
    for (int k = 0; k < 6; k++) {
        s(cpu, (uint16_t)(handlers[k][0] + 2), handlers[k][1]);
        s(cpu, handlers[k][0], handlers[k][2]);
    }

    for (;;) {
        show(cpu);
        flags_cmp16(cpu, g(cpu, STATE), STATE_QUIT);
        if (!zf(cpu))
            break;
        s(cpu, STATE, STATE_PICK);
    }

    call(cpu, fn_08F75, 0);
    cpu->ax = step(cpu, g(cpu, VAL_3F60), 0);
    push16(cpu, cpu->ax);
    call(cpu, fn_0E659, 0x2);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, RESTORE_FLAG), 0);
    if (!zf(cpu)) {
        cpu->ax = g(cpu, SAVED_STATE);
        s(cpu, STATE, cpu->ax);
    }

#ifdef DINO_DYNAMIC_VGA
    if (was_wide) vga_set_wide_screen(cpu, 1);
#endif
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_271F1(CPU *cpu) { run_picker_screen(cpu); }
