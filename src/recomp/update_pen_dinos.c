/*
 * update_pen_dinos.c - cleaned body of fn_1446A (linear 0x1446A).
 *
 * Far, entry 13C5:08AA. SI and DI are saved. Per-frame update and draw
 * of the dinosaurs in the pens.
 *
 *   - sets the plane stride to SCREEN_W, selects the palette ds:[0xA4D2],
 *     sets the draw mode, draws the background pieces and calls the
 *     setup routines; if ds:[0x6FB6] is set, draws an extra piece unless
 *     fn_0C5D0 returns nonzero;
 *   - if ds:[0x6FB6] differs from ds:[0xA4DE], calls fn_0BA53 and
 *     remembers the value;
 *   - for each of the ds:[0x444C] pen entries in the table at ds:0xA87A:
 *     empty entries are skipped; otherwise multi_dino_pen_before runs,
 *     then either the visible-dinosaur path (pen flag ds:[pen*2+0xA5DA]
 *     nonzero) or the hidden path;
 *     visible: calls the dinosaur method at +0x3C, counts down the
 *     timers +0x28 and +0x22, advances the animation frame, moves the
 *     dinosaur horizontally within the pen bounds, updates its y from
 *     the ground table, draws it and (for older dinosaurs) its extras;
 *     hidden: draws the slot marker; when the +0x28 timer runs out and
 *     byte ds:[0x3DFE] is set, copies a loaded pen flag from another
 *     pen or loads the sprite, then calls fn_17198;
 *     then multi_dino_pen_after runs;
 *   - restores the palette and draw mode, calls fn_1D14B, counts down
 *     ds:[0xA5F8] or picks a new random delay and maybe plays a sound,
 *     draws two overlay pieces (the second only when ds:[0x258] is odd),
 *     and when ds:[0xBFBF] > ds:[0x452E] counts down ds:[0xBA90] or
 *     calls fn_1518F and resets the counter to a random 15..24.
 *
 * Widescreen: the stride argument to fn_0B099 is SCREEN_W.
 *
 * The name update_pen_dinos is inferred from behavior. fn_1446A is a
 * one-line shim.
 *
 * src/recomp/fn_1446A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"
#include "multi_dino.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_1446A(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_1446A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1E)); /* sub sp, 0x1E */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1446A_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1446A_000013:;
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DBF1(cpu);                           /* call 0D88:0371 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_140D1(cpu);                           /* call 0xFC67 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD63))); /* mov al, byte es:[bx+0xD63] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x210);             /* mov ax, 0x210 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x89);              /* mov ax, 0x89 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1426B(cpu);                           /* call 0xFE01 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_15615(cpu);                           /* call 0x11AB */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14326(cpu);                           /* call 0xFEBC */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14211(cpu);                           /* call 0xFDA7 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_14177(cpu);                           /* call 0xFD0D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_00009F;   /* je 0x009F */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1446A_00009F;  /* jne 0x009F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192))); /* mov al, byte es:[bx+0x192] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xAF);              /* mov ax, 0xAF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x25F);             /* mov ax, 0x25F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1426B(cpu);                           /* call 0xFE01 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1446A_00009F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB6)); /* mov ax, word ds:[0x6FB6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA4DE)); /* cmp ax, word ds:[0xA4DE] */
//     if (cc_e(cpu)) goto L_fn_1446A_0000CE;   /* je 0x00CE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_0000B4;   /* je 0x00B4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_1446A_0000B6;                  /* jmp 0x00B6 */
// L_fn_1446A_0000B4:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_1446A_0000B6:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB6)); /* mov ax, word ds:[0x6FB6] */
//     mem_write16(cpu, cpu->ds, 0xA4DE, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4DE], ax */
// L_fn_1446A_0000CE:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xA87A)); /* mov word ss:[bp+-0xA], 0xA87A */
//     goto L_fn_1446A_000576;                  /* jmp 0x0576 */
// L_fn_1446A_0000DE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
//     if (cc_ne(cpu)) goto L_fn_1446A_0000ED;  /* jne 0x00ED */
//     goto L_fn_1446A_skip_after;              /* jmp 0x056F */
// L_fn_1446A_0000ED:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     multi_dino_pen_before(cpu, cpu->ax, cpu->dx);
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x42E2)); /* add ax, 0x42E2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32))); /* mov ax, word es:[bx+0x32] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x10], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26))); /* mov ax, word ds:[bx+-0x5A26] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_000136;  /* jne 0x0136 */
//     goto L_fn_1446A_000417;                  /* jmp 0x0417 */
// L_fn_1446A_000136:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DBF1(cpu);                           /* call 0D88:0371 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_000166;   /* je 0x0166 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x28] */
//     goto L_fn_1446A_0002CC;                  /* jmp 0x02CC */
// L_fn_1446A_000166:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_1446A_00017E;  /* jne 0x017E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_000185;  /* jne 0x0185 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1446A_000185;  /* jne 0x0185 */
// L_fn_1446A_00017E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x22] */
// L_fn_1446A_000185:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22)), 0x0); /* cmp word es:[bx+0x22], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_000192;   /* je 0x0192 */
//     goto L_fn_1446A_0002CC;                  /* jmp 0x02CC */
// L_fn_1446A_000192:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov ax, word es:[bx+0x20] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x22], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x2] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x26] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1446A_0001D6;  /* jne 0x01D6 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
// L_fn_1446A_0001D6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov ax, word es:[bx+0x26] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* cmp ax, word es:[bx+0x24] */
//     if (cc_ge(cpu)) goto L_fn_1446A_0001E6;  /* jge 0x01E6 */
//     goto L_fn_1446A_0002CC;                  /* jmp 0x02CC */
// L_fn_1446A_0001E6:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_0001F0;  /* jne 0x01F0 */
//     goto L_fn_1446A_0002C3;                  /* jmp 0x02C3 */
// L_fn_1446A_0001F0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), cpu->ax))); /* add word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->ax))); /* add word es:[bx+0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
//     if (cc_g(cpu)) goto L_fn_1446A_000235;   /* jg 0x0235 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     goto L_fn_1446A_0002C3;                  /* jmp 0x02C3 */
// L_fn_1446A_000235:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_le(cpu)) goto L_fn_1446A_0002B8;  /* jle 0x02B8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* sub ax, word es:[bx+0x16] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
//     if (cc_ge(cpu)) goto L_fn_1446A_000261;  /* jge 0x0261 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     goto L_fn_1446A_00026F;                  /* jmp 0x026F */
// L_fn_1446A_000261:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* sub ax, word es:[bx+0x16] */
// L_fn_1446A_00026F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     goto L_fn_1446A_00027F;                  /* jmp 0x027F */
// L_fn_1446A_000278:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x2] */
// L_fn_1446A_00027F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1446A_000278;  /* jne 0x0278 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     goto L_fn_1446A_0002C3;                  /* jmp 0x02C3 */
// L_fn_1446A_0002B8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), cpu->ax))); /* add word es:[bx+0xC], ax */
// L_fn_1446A_0002C3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(0x0)); /* mov word es:[bx+0x26], 0x0 */
// L_fn_1446A_0002CC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_e(cpu)) goto L_fn_1446A_000300;   /* je 0x0300 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xC] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x8))); /* mov ax, word es:[si+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     goto L_fn_1446A_00031D;                  /* jmp 0x031D */
// L_fn_1446A_000300:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438C))); /* mov ax, word ds:[bx+0x438C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
// L_fn_1446A_00031D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* add ax, word es:[bx+0x18] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
//     if (cc_g(cpu)) goto L_fn_1446A_000386;   /* jg 0x0386 */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_000386:;
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)))); /* add ax, word es:[bx+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* add ax, word es:[bx+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x38) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x38] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4))); /* mov ax, word es:[si+0x4] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A)), 0x0); /* cmp word es:[bx+0x2A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_0003D3;   /* je 0x03D3 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x2A] */
//     goto L_fn_1446A_0003DA;                  /* jmp 0x03DA */
// L_fn_1446A_0003D3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x4] */
// L_fn_1446A_0003DA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x3); /* cmp word es:[bx+0x6], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1446A_0003E7;   /* je 0x03E7 */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_0003E7:;
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x43)); /* add ax, 0x43 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_000417:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_e(cpu)) goto L_fn_1446A_00044B;   /* je 0x044B */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xC] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x8))); /* mov ax, word es:[si+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     goto L_fn_1446A_000468;                  /* jmp 0x0468 */
// L_fn_1446A_00044B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438C))); /* mov ax, word ds:[bx+0x438C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
// L_fn_1446A_000468:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x1C], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* push word ss:[bp+-0x1C] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* push word ss:[bp+-0x1E] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10606(cpu);                           /* call 0F0B:1556 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1E] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* push word ss:[bp+-0x18] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C434(cpu);                           /* call 0B29:11A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_0004D7;  /* jne 0x04D7 */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_0004D7:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x28] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_0004E5;   /* je 0x04E5 */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_0004E5:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_0004EF;  /* jne 0x04EF */
//     goto L_fn_1446A_00056F;                  /* jmp 0x056F */
// L_fn_1446A_0004EF:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1446A_00052B;                  /* jmp 0x052B */
// L_fn_1446A_0004F3:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
//     if (cc_ne(cpu)) goto L_fn_1446A_00052A;  /* jne 0x052A */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_00052A;   /* je 0x052A */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26))); /* mov ax, word ds:[bx+-0x5A26] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5A26], ax */
//     goto L_fn_1446A_000531;                  /* jmp 0x0531 */
// L_fn_1446A_00052A:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1446A_00052B:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1446A_0004F3;   /* jl 0x04F3 */
// L_fn_1446A_000531:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
//     if (cc_ne(cpu)) goto L_fn_1446A_000560;  /* jne 0x0560 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB4)); /* add ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5A26], ax */
// L_fn_1446A_000560:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* push word es:[bx+0x2C] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17198(cpu);                           /* call 0x2D2E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1446A_00056F:;
//     multi_dino_pen_after(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)));
// L_fn_1446A_skip_after:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x4))); /* add word ss:[bp+-0xA], 0x4 */
// L_fn_1446A_000576:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp ax, word ds:[0x444C] */
//     if (cc_ge(cpu)) goto L_fn_1446A_000582;  /* jge 0x0582 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1446A_0000DE;                  /* jmp 0x00DE */
// L_fn_1446A_000582:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DBF1(cpu);                           /* call 0D88:0371 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_140D1(cpu);                           /* call 0xFC67 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D14B(cpu);                           /* call 1D0A:00AB */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F8), 0x0); /* cmp word ds:[0xA5F8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_0005AB;   /* je 0x05AB */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA5F8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA5F8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xA5F8] */
//     goto L_fn_1446A_0005D7;                  /* jmp 0x05D7 */
// L_fn_1446A_0005AB:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3E8);             /* mov bx, 0x3E8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x05B4; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1F4)); /* add dx, 0x1F4 */
//     mem_write16(cpu, cpu->ds, 0xA5F8, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F8], dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1446A_0005D7;  /* jne 0x05D7 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1446A_0005D7:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEB);              /* mov ax, 0xEB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE8);              /* mov ax, 0xE8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EEDB(cpu);                           /* call 0D88:165B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov ax, word ds:[0x258] */
//     { uint16_t _r = cpu->ax & 0x1; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1 */
//     { uint16_t _r = cpu->ax | 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x0 */
//     if (cc_e(cpu)) goto L_fn_1446A_000612;   /* je 0x0612 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEF);              /* mov ax, 0xEF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEC);              /* mov ax, 0xEC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EEDB(cpu);                           /* call 0D88:165B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1446A_000612:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov ax, word ds:[0xBFBF] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x452E)); /* cmp ax, word ds:[0x452E] */
//     if (cc_le(cpu)) goto L_fn_1446A_000643;  /* jle 0x0643 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0); /* cmp word ds:[0xBA90], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1446A_00063F;  /* jne 0x063F */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1518F(cpu);                           /* call 0x0D25 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0630; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA90], dx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1446A_00063F:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA90] */
// L_fn_1446A_000643:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void update_pen_dinos(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_1446A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1E)); /* sub sp, 0x1E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_13C5);
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0B099); /* call 091D:1EC9 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
    far_call(cpu, SEG_13C5, fn_0DBF1); /* call 0D88:0371 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_140D1); /* push cs / call near 0xFC67 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD63))); /* mov al, byte es:[bx+0xD63] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    set_bp16(cpu, -0x14, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0x14)); /* push word ss:[bp+-0x14] */
    cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x210);             /* mov ax, 0x210 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x89);              /* mov ax, 0x89 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_1426B); /* push cs / call near 0xFE01 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    /* nop */                                /* nop */
    far_call(cpu, SEG_13C5, fn_15615); /* push cs / call near 0x11AB */
    far_call(cpu, SEG_13C5, fn_14326); /* push cs / call near 0xFEBC */
    far_call(cpu, SEG_13C5, fn_14211); /* push cs / call near 0xFDA7 */
    far_call(cpu, SEG_13C5, fn_14177); /* push cs / call near 0xFD0D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (!cc_e(cpu)) {
    far_call(cpu, SEG_13C5, fn_0C5D0); /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (!cc_ne(cpu)) {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192))); /* mov al, byte es:[bx+0x192] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xAF);              /* mov ax, 0xAF */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x25F);             /* mov ax, 0x25F */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_1426B); /* push cs / call near 0xFE01 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        }
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB6)); /* mov ax, word ds:[0x6FB6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA4DE)); /* cmp ax, word ds:[0xA4DE] */
    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
        if (!cc_e(cpu))
            cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
        else
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0BA53); /* call 0B29:07C3 */
        pop_args(cpu, 0x8); /* add sp, 0x8 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB6)); /* mov ax, word ds:[0x6FB6] */
        mem_write16(cpu, cpu->ds, 0xA4DE, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4DE], ax */
    }
    set_bp16(cpu, -0x2, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, -0x8, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
    set_bp16(cpu, -0xA, (uint16_t)(0xA87A)); /* mov word ss:[bp+-0xA], 0xA87A */
    /* For each pen slot */
    for (;;) {
    cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp ax, word ds:[0x444C] */
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);
    { uint16_t _o = bp16(cpu, -0xA); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
        if (cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, -0xA); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
            set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
            set_bp16(cpu, -0x6, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
            multi_dino_pen_before(cpu, cpu->ax, cpu->dx);
            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
            cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
            { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x42E2)); /* add ax, 0x42E2 */
            set_bp16(cpu, -0xC, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
            set_bp16(cpu, -0xE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32))); /* mov ax, word es:[bx+0x32] */
            { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
            set_bp16(cpu, -0x10, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x10], ds */
            set_bp16(cpu, -0x12, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
            { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26))); /* mov ax, word ds:[bx+-0x5A26] */
            set_bp16(cpu, -0x16, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
            flags_cmp16(cpu, bp16(cpu, -0x16), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
            if (cc_ne(cpu)) {
                /* visible dinosaur */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_13C5, fn_0DBF1); /* call 0D88:0371 */
                pop_args(cpu, 0x2); /* add sp, 0x2 */
                push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
                push16(cpu, bp16(cpu, -0xE)); /* push word ss:[bp+-0xE] */
                push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
                push16(cpu, bp16(cpu, -0x6)); /* push word ss:[bp+-0x6] */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
                int step_pos = 0;
                if (!cc_e(cpu)) {
                    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x28] */
                } else {
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
                    int dec_timer = 1;
                    if (cc_e(cpu)) {
                        dec_timer = 0;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                        if (cc_e(cpu)) {
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
                            if (cc_e(cpu))
                                dec_timer = 1;
                        }
                    }
                    if (dec_timer)
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x22] */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22)), 0x0); /* cmp word es:[bx+0x22], 0x0 */
                    if (cc_e(cpu)) {
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov ax, word es:[bx+0x20] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x22], ax */
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x2] */
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x26] */
                        { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
                        push16(cpu, cpu->es);                    /* push es */
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
                        { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                        cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
                        if (cc_e(cpu)) {
                            push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
                            push16(cpu, bp16(cpu, -0xE)); /* push word ss:[bp+-0xE] */
                            push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
                            push16(cpu, cpu->si);                    /* push si */
                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                            { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
                            pop_args(cpu, 0x8); /* add sp, 0x8 */
                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
                        }
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov ax, word es:[bx+0x26] */
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* cmp ax, word es:[bx+0x24] */
                        if (cc_ge(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                            if (!cc_ne(cpu)) {
                                step_pos = 1;
                            } else {
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), cpu->ax))); /* add word es:[bx+0x8], ax */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
                                { uint16_t _o = bp16(cpu, -0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
                                mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
                                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
                                { uint16_t _o = bp16(cpu, -0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->ax))); /* add word es:[bx+0x4], ax */
                                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                                { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
                                if (!cc_g(cpu)) {
                                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                    push16(cpu, cpu->es);                    /* push es */
                                    { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
                                    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
                                    step_pos = 1;
                                } else {
                                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
                                    { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
                                    if (cc_le(cpu)) {
                                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
                                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), cpu->ax))); /* add word es:[bx+0xC], ax */
                                    } else {
                                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* sub ax, word es:[bx+0x16] */
                                        { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
                                        if (!cc_ge(cpu))
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                                        else {
                                            { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* sub ax, word es:[bx+0x16] */
                                        }
                                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
                                        for (;;) {
                                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                            { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
                                            push16(cpu, cpu->es);                    /* push es */
                                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
                                            { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                                            cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                                            flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
                                            RECOMP_TICK(cpu);
                                            if (!cc_ne(cpu))
                                                break;
                                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                            { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x2] */
                                        }
                                        push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
                                        push16(cpu, bp16(cpu, -0xE)); /* push word ss:[bp+-0xE] */
                                        push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
                                        push16(cpu, cpu->si);                    /* push si */
                                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                        { uint16_t _o=(uint16_t)(cpu->bx + 0x3C); uint16_t _s=cpu->es; push16(cpu,SEG_13C5); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x3C] */
                                        pop_args(cpu, 0x8); /* add sp, 0x8 */
                                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
                                    }
                                    step_pos = 1;
                                }
                            }
                        }
                    }
                }
                if (step_pos) {
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26), (uint16_t)(0x0)); /* mov word es:[bx+0x26], 0x0 */
                }
                /* 02CC: vertical position, draw */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
                if (!cc_e(cpu)) {
                    { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xC] */
                    push16(cpu, cpu->es);                    /* push es */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x8))); /* mov ax, word es:[si+0x8] */
                    { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
                    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
                } else {
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
                    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438C))); /* mov ax, word ds:[bx+0x438C] */
                    cpu->bx = (uint16_t)(bp16(cpu, -0x6)); /* mov bx, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
                }
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
                { uint16_t _o = bp16(cpu, -0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* add ax, word es:[bx+0x18] */
                { uint16_t _o = bp16(cpu, -0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x34)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x34) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x34] */
                push16(cpu, cpu->es);                    /* push es */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2))); /* mov ax, word es:[si+0x2] */
                { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                far_call(cpu, SEG_13C5, fn_0C392); /* call 0B29:1102 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x1); /* cmp word es:[bx+0x6], 0x1 */
                if (cc_g(cpu)) {
                    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)))); /* add ax, word es:[bx+0xE] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* add ax, word es:[bx+0xC] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x38) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x38] */
                    push16(cpu, cpu->es);                    /* push es */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4))); /* mov ax, word es:[si+0x4] */
                    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                    far_call(cpu, SEG_13C5, fn_0C392); /* call 0B29:1102 */
                    pop_args(cpu, 0xA); /* add sp, 0xA */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A)), 0x0); /* cmp word es:[bx+0x2A], 0x0 */
                    if (!cc_e(cpu)) {
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x2A] */
                    } else {
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x4] */
                    }
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x3); /* cmp word es:[bx+0x6], 0x3 */
                    if (cc_e(cpu)) {
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x43)); /* add ax, 0x43 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_13C5, fn_0C392); /* call 0B29:1102 */
                        pop_args(cpu, 0xA); /* add sp, 0xA */
                    }
                }
            } else {
                /* hidden: draw the pen slot marker */
    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
                if (!cc_e(cpu)) {
                        { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
                        { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xC] */
                        push16(cpu, cpu->es);                    /* push es */
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x8))); /* mov ax, word es:[si+0x8] */
                        { uint16_t _o = bp16(cpu, -0xE); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0xE] */
                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
                        { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                        cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
                } else {
                        { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
                        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438C))); /* mov ax, word ds:[bx+0x438C] */
                        cpu->bx = (uint16_t)(bp16(cpu, -0x6)); /* mov bx, word ss:[bp+-0x6] */
                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
                }
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
                    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
                    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
                    set_bp16(cpu, -0x1C, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x1C], ds */
                    set_bp16(cpu, -0x1E, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
                    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
                    set_bp16(cpu, -0x1A, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
                    set_bp16(cpu, -0x18, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, bp16(cpu, -0x1C)); /* push word ss:[bp+-0x1C] */
                    push16(cpu, bp16(cpu, -0x1E)); /* push word ss:[bp+-0x1E] */
                    far_call(cpu, SEG_13C5, fn_10606); /* call 0F0B:1556 */
                    pop_args(cpu, 0xC); /* add sp, 0xC */
                    { uint16_t _o = bp16(cpu, -0x1E); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1E] */
                    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
                    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                    push16(cpu, bp16(cpu, -0x1A)); /* push word ss:[bp+-0x1A] */
                    push16(cpu, bp16(cpu, -0x18)); /* push word ss:[bp+-0x18] */
                    far_call(cpu, SEG_13C5, fn_0C434); /* call 0B29:11A4 */
                    pop_args(cpu, 0x8); /* add sp, 0x8 */
                    { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
                if (cc_ne(cpu)) {
                        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x28] */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28)), 0x0); /* cmp word es:[bx+0x28], 0x0 */
                    if (cc_e(cpu)) {
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
                        if (cc_ne(cpu)) {
                            { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
                            for (;;) {
                                flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
                                RECOMP_TICK(cpu);
                                if (!cc_l(cpu))
                                    break;
                                cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                                { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
                                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
                                if (!cc_ne(cpu)) {
                                    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                                    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
                                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
                                    if (!cc_e(cpu)) {
                                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                                        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
                                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26))); /* mov ax, word ds:[bx+-0x5A26] */
                                        cpu->bx = (uint16_t)(bp16(cpu, -0x6)); /* mov bx, word ss:[bp+-0x6] */
                                        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
                                        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
                                        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5A26], ax */
                                        break;
                                    }
                                }
                                { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
                            }
                            flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
                            if (cc_e(cpu)) {
                                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB4)); /* add ax, 0xB4 */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_13C5, fn_195ED); /* call 195E:000D */
                                pop_args(cpu, 0x2); /* add sp, 0x2 */
                                push16(cpu, cpu->dx);                    /* push dx */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_13C5, fn_0D885); /* call 0D88:0005 */
                                pop_args(cpu, 0x4); /* add sp, 0x4 */
                                { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
                                { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
                                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5A26], ax */
                            }
                            { uint16_t _o = bp16(cpu, -0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* push word es:[bx+0x2C] */
                            /* nop */                                /* nop */
                            far_call(cpu, SEG_13C5, fn_17198); /* push cs / call near 0x2D2E */
                            pop_args(cpu, 0x2); /* add sp, 0x2 */
                        }
                    }
                }
            }
            multi_dino_pen_after(cpu, bp16(cpu, -0x4), bp16(cpu, -0x6));
        }
    { int _cf = cf(cpu); set_bp16(cpu, -0x2, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
    set_bp16(cpu, -0xA, (uint16_t)(flags_add16(cpu, bp16(cpu, -0xA), 0x4))); /* add word ss:[bp+-0xA], 0x4 */
    }
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
    far_call(cpu, SEG_13C5, fn_0DBF1); /* call 0D88:0371 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_140D1); /* push cs / call near 0xFC67 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    far_call(cpu, SEG_13C5, fn_1D14B); /* call 1D0A:00AB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F8), 0x0); /* cmp word ds:[0xA5F8], 0x0 */
    if (!cc_e(cpu)) {
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA5F8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA5F8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xA5F8] */
    } else {
        far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
        cpu->bx = (uint16_t)(0x3E8);             /* mov bx, 0x3E8 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x05B4; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1F4)); /* add dx, 0x1F4 */
        mem_write16(cpu, cpu->ds, 0xA5F8, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F8], dx */
        far_call(cpu, SEG_13C5, fn_09054); /* call 0862:0A34 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (!cc_ne(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
            far_call(cpu, SEG_13C5, fn_08AB8); /* call 0862:0498 */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
        }
    }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEB);              /* mov ax, 0xEB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE8);              /* mov ax, 0xE8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0EEDB); /* call 0D88:165B */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov ax, word ds:[0x258] */
    { uint16_t _r = cpu->ax & 0x1; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1 */
    { uint16_t _r = cpu->ax | 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x0 */
    if (!cc_e(cpu)) {
        cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xEF);              /* mov ax, 0xEF */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xEC);              /* mov ax, 0xEC */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0EEDB); /* call 0D88:165B */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov ax, word ds:[0xBFBF] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x452E)); /* cmp ax, word ds:[0x452E] */
    if (!cc_le(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0); /* cmp word ds:[0xBA90], 0x0 */
        if (!cc_ne(cpu)) {
            /* nop */                                /* nop */
            far_call(cpu, SEG_13C5, fn_1518F); /* push cs / call near 0x0D25 */
            far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0630; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
            mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA90], dx */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA90] */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1446A(CPU *cpu) { update_pen_dinos(cpu); }
