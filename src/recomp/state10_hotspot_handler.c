/*
 * state10_hotspot_handler.c - cleaned body of fn_28C00 (linear 0x28C00).
 *
 * Far, entry 27B0:1100, two arguments (id, event), SI saved. No direct
 * callers: fn_28DF1 (game state 10) installs it in the handler slot
 * ds:0x97EB, so it runs through dispatch_far; the test compares
 * everything. Returns AX = 0.
 *
 * Only event 3 does anything:
 *   id 5000..5009: ds:[0xBF2A] = fn_24ECF(id - 5000, ds:[0xBF2A]); then
 *     fn_0BF31(2, ds:[0xBF2A] == -1)
 *   id 100..106: show_message_box(fn_195ED(id + 0x36), 0, 0, 0)
 *   id 1: state ds:[0x3C5C] = 5
 *   id 2: if ds:[0x685E]: scroll 0, restore the 200-byte table ds:0x4384
 *         from ds:0xB91C (fn_04FB8), fn_2873B, fn_0C1E1, ds:[0x685E] = 0;
 *         else state = 0
 *   id 4: state = 1
 *   id 5: if ds:[0x6BFE] != -1: ds:[0x3C62] = 0, run_picker_screen
 *         (ds:[0x6BFE]), ds:[0xBE5C] = 1, ds:[0x3C62] = 1
 *   id 8: if ds:[0x6BFA] == -1: ds:[0x6BFA] = 7, ds:[0xBF30] = -1,
 *         ds:[0xBF32] = 0, ds:[0xBEF6] = ds:[0xBEF8] = 30, fn_0BF31(8, 0)
 *   ids 3, 6, 7: nothing.
 *
 * The original dispatches ids 1..8 through the word table at cs:0x125C
 * (the 16 bytes right after the retf): 1247 11A9 1257 124F 121E 1257
 * 1257 11E9. The switch below is that table; the code segment is never
 * written, so this is not observable.
 *
 * The lifted body runs on past the table into 27B0:126C, misdecoded
 * (the table bytes read as instructions). 27B0:126C is a separate
 * handler that fn_28DF1 installs in slot ds:0x97F3, but it has no
 * dispatch entry yet. Nothing in this function reaches it, so it is not
 * represented here; the lifted text stays in the commented old code.
 * Open question in the cleanup log.
 *
 * Widescreen: the 0xC8 pushed to fn_04FB8 is a byte count (ten 20-byte
 * entries), not the screen height; named TABLE_BYTES. The 0 written to
 * DG_SCROLL is the left edge. No screen constant.
 *
 * src/recomp/fn_28C00_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed and the real table placed at cs:0x125C.
 *
 * The name state10_hotspot_handler is inferred from behavior. fn_28C00 is
 * a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_28C00(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_28C00");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28C00_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28C00_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_28C00_00001B;   /* je 0x001B */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_00001B:;
//     flags_cmp16(cpu, cpu->si, 0x1388);       /* cmp si, 0x1388 */
//     if (cc_l(cpu)) goto L_fn_28C00_00006B;   /* jl 0x006B */
//     flags_cmp16(cpu, cpu->si, 0x1391);       /* cmp si, 0x1391 */
//     if (cc_g(cpu)) goto L_fn_28C00_00006B;   /* jg 0x006B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF2A)); /* push word ds:[0xBF2A] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24ECF(cpu);                           /* call 234B:1A1F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBF2A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF2A], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2A), 0xFFFF); /* cmp word ds:[0xBF2A], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_28C00_000056;  /* jne 0x0056 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_000056:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_00006B:;
//     flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
//     if (cc_l(cpu)) goto L_fn_28C00_000097;   /* jl 0x0097 */
//     flags_cmp16(cpu, cpu->si, 0x6A);         /* cmp si, 0x6A */
//     if (cc_g(cpu)) goto L_fn_28C00_000097;   /* jg 0x0097 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_000097:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
//     if (cc_be(cpu)) goto L_fn_28C00_0000A2;  /* jbe 0x00A2 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_0000A2:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_27B0, (uint16_t)(cpu->bx + 0x125C)); /* jmp word cs:[bx+0x125C] */
//       switch (_t) {
//         case 0x1247: goto L_fn_28C00_000147;
//         case 0x11A9: goto L_fn_28C00_0000A9;
//         case 0x1257: goto L_fn_28C00_000157;
//         case 0x124F: goto L_fn_28C00_00014F;
//         case 0x121E: goto L_fn_28C00_00011E;
//         case 0x11E9: goto L_fn_28C00_0000E9;
//         default: recomp_dispatch(cpu, SEG_27B0, _t); return;
//       } }
// L_fn_28C00_0000A9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_28C00_0000DF;   /* je 0x00DF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2873B(cpu);                           /* call 0xFB3B */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_0000DF:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_0000E9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_28C00_000157;  /* jne 0x0157 */
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0x7)); /* mov word ds:[0x6BFA], 0x7 */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF30], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
//     cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
//     mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBEF6], ax */
//     mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBEF8], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_00011E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_28C00_000157;   /* je 0x0157 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE)); /* push word ds:[0x6BFE] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_271F1(cpu);                           /* call 2619:1061 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xBE5C, (uint16_t)(0x1)); /* mov word ds:[0xBE5C], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_000147:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_00014F:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_28C00_000157;                  /* jmp 0x0157 */
// L_fn_28C00_000157:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->ch = (uint8_t)(flags_adc(cpu, cpu->ch, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x5711)), 8)); /* adc ch, byte ds:[bx+di+0x5711] */
//     cpu->cl = (uint8_t)(flags_adc(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x12)), 8)); /* adc cl, byte ds:[bx+0x12] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->dl = (uint8_t)(flags_adc(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x12)), 8)); /* adc dl, byte ds:[bx+0x12] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ch = (uint8_t)(flags_adc(cpu, cpu->ch, cpu->cl, 8)); /* adc ch, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dx, 16))); /* adc word ds:[di+-0x75], dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28C00_00017D;   /* ja 0x017D */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28C00_00017D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_28C00_000195;   /* je 0x0195 */
//     flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
//     if (cc_e(cpu)) goto L_fn_28C00_00018B;   /* je 0x018B */
//     goto L_fn_28C00_0001C6;                  /* jmp 0x01C6 */
// L_fn_28C00_00018B:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x6F0F)); /* mov word ss:[bp+-0x4], 0x6F0F */
//     goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
// L_fn_28C00_000195:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28C00_0001B0;  /* jne 0x01B0 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
// L_fn_28C00_0001B0:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
//     goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
// L_fn_28C00_0001C6:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
// L_fn_28C00_0001D0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_28C00_0001ED;   /* je 0x01ED */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_28C00_0001ED:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    TABLE_BYTES = 0xC8,     /* 200 = 10 entries x 20 bytes of ds:0x4384; byte count, not the screen height */

    ARG_ID = 0x6, ARG_EVENT = 0x8, EVENT_CLICK = 0x3,
    LIST_FIRST = 0x1388, LIST_LAST = 0x1391, LIST_BIAS = 0xEC78,   /* 5000..5009, -5000 */
    MSG_FIRST = 0x64, MSG_LAST = 0x6A, MSG_BIAS = 0x36,
    BTN_COUNT = 0x7,

    STATE = 0x3C5C, LIST_SEL = 0xBF2A, RESTORE_PENDING = 0x685E,
    TABLE = 0x4384, TABLE_BACKUP = 0xB91C, SCROLL_SHADOW = 0x3C58,
    PICK_ARG = 0x6BFE, PICK_BUSY = 0x3C62, PICK_DONE = 0xBE5C,
    MODE_6BFA = 0x6BFA, VAL_BF30 = 0xBF30, VAL_BF32 = 0xBF32, VAL_BEF6 = 0xBEF6, VAL_BEF8 = 0xBEF8,
    STACK_LIMIT = 0x3DE4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static uint16_t arg(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_27B0);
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

/* fn_0BF31(2 or 8, flag): flag pushed first. */
static void set_button(CPU *cpu, uint16_t which, int on)
{
    if (on)
        cpu->ax = 0x1;
    else
        zero_ax(cpu);
    push16(cpu, cpu->ax);
    push_imm(cpu, which);
    call(cpu, fn_0BF31, 0x4);
}

static void pick_list_entry(CPU *cpu)
{
    push16(cpu, g(cpu, LIST_SEL));
    cpu->ax = flags_add16(cpu, cpu->si, LIST_BIAS);     /* id - 5000 */
    push16(cpu, cpu->ax);
    call(cpu, fn_24ECF, 0x4);
    s(cpu, LIST_SEL, cpu->ax);
    flags_cmp16(cpu, g(cpu, LIST_SEL), 0xFFFF);
    set_button(cpu, 0x2, zf(cpu));
}

static void show_message(CPU *cpu)
{
    zero_ax(cpu);
    push16(cpu, cpu->ax);
    flags_logic16(cpu, 0);                      /* xor dx, dx */
    cpu->dx = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->si, MSG_BIAS);
    push16(cpu, cpu->ax);
    call(cpu, fn_195ED, 0x2);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    call(cpu, fn_13336, 0xA);                   /* show_message_box(DX:AX, 0, 0, 0) */
}

static void button(CPU *cpu, uint16_t id)
{
    switch (id) {
    case 1:
        s(cpu, STATE, 0x5);
        break;
    case 2:
        flags_cmp16(cpu, g(cpu, RESTORE_PENDING), 0);
        if (zf(cpu)) {
            s(cpu, STATE, 0x0);
            break;
        }
        zero_ax(cpu);
        s(cpu, SCROLL_SHADOW, cpu->ax);
        s(cpu, DG_SCROLL, cpu->ax);             /* scroll 0: left edge */
        push_imm(cpu, TABLE_BYTES);             /* byte count, not a screen size */
        push16(cpu, cpu->ds);
        push_imm(cpu, TABLE_BACKUP);
        push16(cpu, cpu->ds);
        push_imm(cpu, TABLE);
        call(cpu, fn_04FB8, 0xA);               /* copy (dst ds:0x4384, src ds:0xB91C, 200) */
        call(cpu, fn_2873B, 0);                 /* push cs + near call */
        call(cpu, fn_0C1E1, 0);
        s(cpu, RESTORE_PENDING, 0);
        break;
    case 4:
        s(cpu, STATE, 0x1);
        break;
    case 5:
        flags_cmp16(cpu, g(cpu, PICK_ARG), 0xFFFF);
        if (zf(cpu))
            break;
        s(cpu, PICK_BUSY, 0);
        push16(cpu, g(cpu, PICK_ARG));
        call(cpu, fn_271F1, 0x2);               /* run_picker_screen */
        s(cpu, PICK_DONE, 1);
        s(cpu, PICK_BUSY, 1);
        break;
    case 8:
        flags_cmp16(cpu, g(cpu, MODE_6BFA), 0xFFFF);
        if (!zf(cpu))
            break;
        s(cpu, MODE_6BFA, 0x7);
        s(cpu, VAL_BF30, 0xFFFF);
        s(cpu, VAL_BF32, 0);
        cpu->ax = 0x1E;
        s(cpu, VAL_BEF6, cpu->ax);
        s(cpu, VAL_BEF8, cpu->ax);
        set_button(cpu, 0x8, 0);
        break;
    default:                                    /* 3, 6, 7: table entry 0x1257, no work */
        break;
    }
}

static void on_click(CPU *cpu)
{
    flags_cmp16(cpu, cpu->si, LIST_FIRST);
    if (!cc_l(cpu)) {
        flags_cmp16(cpu, cpu->si, LIST_LAST);
        if (!cc_g(cpu)) {
            pick_list_entry(cpu);
            return;
        }
    }
    flags_cmp16(cpu, cpu->si, MSG_FIRST);
    if (!cc_l(cpu)) {
        flags_cmp16(cpu, cpu->si, MSG_LAST);
        if (!cc_g(cpu)) {
            show_message(cpu);
            return;
        }
    }
    {
        int carry = cf(cpu);                    /* dec bx keeps CF */
        cpu->bx = flags_sub16(cpu, cpu->si, 1);
        cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    }
    flags_cmp16(cpu, cpu->bx, BTN_COUNT);
    if (!cc_be(cpu))
        return;
    {
        /* shl bx, 1 (the table index), flags as the lift computes them */
        uint16_t v = cpu->bx, r = (uint16_t)(v << 1);
        int c = (v >> 15) & 1;
        cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
        flags_shift16(cpu, r);
        cpu->bx = r;
        button(cpu, (uint16_t)(v + 1));
    }
}

void state10_hotspot_handler(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("state10_hotspot_handler");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = arg(cpu, ARG_ID);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    flags_cmp16(cpu, arg(cpu, ARG_EVENT), EVENT_CLICK);
    if (zf(cpu))
        on_click(cpu);

    zero_ax(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_28C00(CPU *cpu) { state10_hotspot_handler(cpu); }
