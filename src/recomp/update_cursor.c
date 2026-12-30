/*
 * update_cursor.c - cleaned body of fn_06C43 (linear 0x06C43).
 *
 * Far, entry 0693:0313, no arguments. 11 far call sites (recomp_006.c,
 * recomp_009.c, recomp_010.c, recomp_011.c, recomp_013.c) and the dispatch
 * table; the test compares everything.
 *
 * The per-frame mouse cursor update. Returns at once unless a cursor
 * background is saved (DG_CURSOR_SAVED). Otherwise:
 *
 *  1. ds:[0x98] (pending hotspot action) = 0; set_plane_stride(SCREEN_W).
 *  2. With a mouse (ds:[0x7BAC]): fn_075AA reads it; ds:[0x9A] &= 1
 *     (button); if ds:[0x96] is set, return. If the driver position
 *     ds:[0x7BB0]/[0x7BAE] differs from the cursor position
 *     ds:[0x7BBA]/[0x7BBC], copy it over, call fn_079CB and the host hook
 *     settings_paint_under_cursor.
 *  3. Unless ds:[0x96] is set: hotspot = fn_0BB29(DG_SCROLL + x, y)
 *     (world x). On a button release (ds:[0x9A] == 0, previous ds:[0x9E]
 *     != 0): the hovered hotspot ds:[0x9ABD], when not -1, offers its
 *     action word (table ds:0x9605, 16-byte entries) to fn_0BBB0; when
 *     that is not -1 the action becomes pending with kind 1. If the
 *     release is on the hovered hotspot, ds:[0x9ABB] = 2 when it is also
 *     the last clicked one (ds:[0xB9]) and fewer than 9 ticks of the dword
 *     ds:[0x258] passed since ds:[0xA0] (double click), else 1; the time
 *     and hotspot are remembered. On a press (ds:[0x9A] != 0, previous 0)
 *     the hotspot under the cursor is offered the same way (kind 2), and a
 *     new hotspot resets ds:[0x9ABB] = 0 and becomes ds:[0x9ABD].
 *     ds:[0x9E] = ds:[0x9A].
 *  4. Unless ds:[0x4295] is set: the new rectangle ds:[0xB1/0xB3/0xB5] is
 *     x - hotspot x clamped to 0..ds:[0x7BCC] - hotspot x, y - hotspot y,
 *     and the cursor width cut at ds:[0x7BCC]. If it equals the saved
 *     rectangle and nothing is pending, return. The saved background is
 *     restored (height cut at SCREEN_H), a pending action runs through
 *     fn_0BF31(action, kind) with DG_CURSOR_SAVED = 2 around it (kind 1
 *     clears it afterwards), the host hook runs, the new background is
 *     saved (height cut at SCREEN_H), fn_072B0(0) draws the cursor and
 *     the new rectangle becomes the saved one.
 *
 * Mode X (ds:[0xA27E]) uses slots ds:[0xA2C2] / ds:[0xA2C6] with the map
 * byte ds:[0x4292], width + 3 and ds:[0x7B88]; the linear driver uses
 * ds:[0xA248] / ds:[0xA250] with the buffer ds:[0x428E]:[0x4290].
 *
 * The lifted body holds an unreachable epilogue after two jmps at offset
 * 0x6E and runs past its retf into fn_06F48 (joystick setup, its own
 * dispatch entry; playbook section 4, case b). Neither has a counterpart
 * here; neither can run from this entry.
 *
 * Widescreen: set_plane_stride(0x140) forces the 320 stride, and both
 * background heights are cut at 0xC8 (named SCREEN_W / SCREEN_H below,
 * values unchanged). The hotspot test adds DG_SCROLL to the screen x.
 *
 * src/recomp/fn_06C43_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed and the slots recorded.
 *
 * The name update_cursor is inferred from behavior. fn_06C43 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_06C43(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_06C43");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06C43_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06C43_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06C43_00001D;  /* jne 0x001D */
//     goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
// L_fn_06C43_00001D:;
//     mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_075AA(cpu);                           /* call 0x0967 */
//     { uint16_t _r = mem_read16(cpu, cpu->ds, 0x9A) & 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(_r)); } /* and word ds:[0x9A], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_00004A;   /* je 0x004A */
//     goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
// L_fn_06C43_00004A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BB0)); /* cmp ax, word ds:[0x7BB0] */
//     if (cc_ne(cpu)) goto L_fn_06C43_00005C;  /* jne 0x005C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BAE)); /* cmp ax, word ds:[0x7BAE] */
//     if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
// L_fn_06C43_00005C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BB0)); /* mov ax, word ds:[0x7BB0] */
//     mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAE)); /* mov ax, word ds:[0x7BAE] */
//     mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_079CB(cpu);                           /* call 0x0D88 */
//     { extern void settings_paint_under_cursor(CPU *cpu);
//       settings_paint_under_cursor(cpu); }
//     goto L_fn_06C43_000077;                  /* jmp 0x0077 */
//     goto L_fn_06C43_000077;                  /* jmp 0x0077 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06C43_000077:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_000081;   /* je 0x0081 */
//     goto L_fn_06C43_000173;                  /* jmp 0x0173 */
// L_fn_06C43_000081:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB29(cpu);                           /* call 0B29:0899 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_0000A1;   /* je 0x00A1 */
//     goto L_fn_06C43_000124;                  /* jmp 0x0124 */
// L_fn_06C43_0000A1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_000124;   /* je 0x0124 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBB0(cpu);                           /* call 0B29:0920 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
// L_fn_06C43_0000D7:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
//     if (cc_e(cpu)) goto L_fn_06C43_0000E0;   /* je 0x00E0 */
//     goto L_fn_06C43_00016D;                  /* jmp 0x016D */
// L_fn_06C43_0000E0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB9), cpu->si); /* cmp word ds:[0xB9], si */
//     if (cc_ne(cpu)) goto L_fn_06C43_000108;  /* jne 0x0108 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA0))); /* sub dx, word ds:[0xA0] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2), 16)); /* sbb ax, word ds:[0xA2] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_g(cpu)) goto L_fn_06C43_000108;   /* jg 0x0108 */
//     if (cc_l(cpu)) goto L_fn_06C43_000100;   /* jl 0x0100 */
//     flags_cmp16(cpu, cpu->dx, 0x9);          /* cmp dx, 0x9 */
//     if (cc_ae(cpu)) goto L_fn_06C43_000108;  /* jae 0x0108 */
// L_fn_06C43_000100:;
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x2)); /* mov word ds:[0x9ABB], 0x2 */
//     goto L_fn_06C43_00010E;                  /* jmp 0x010E */
// L_fn_06C43_000108:;
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
// L_fn_06C43_00010E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ds, 0xA2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2], ax */
//     mem_write16(cpu, cpu->ds, 0xA0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0], dx */
//     mem_write16(cpu, cpu->ds, 0xB9, (uint16_t)(cpu->si)); /* mov word ds:[0xB9], si */
//     goto L_fn_06C43_00016D;                  /* jmp 0x016D */
//     goto L_fn_06C43_00016D;                  /* jmp 0x016D */
// L_fn_06C43_000124:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06C43_00016D;  /* jne 0x016D */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBB0(cpu);                           /* call 0B29:0920 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2)); /* mov word ss:[bp+-0x4], 0x2 */
// L_fn_06C43_00015D:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
//     if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->si)); /* mov word ds:[0x9ABD], si */
// L_fn_06C43_00016D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9A)); /* mov ax, word ds:[0x9A] */
//     mem_write16(cpu, cpu->ds, 0x9E, (uint16_t)(cpu->ax)); /* mov word ds:[0x9E], ax */
// L_fn_06C43_000173:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_00017D;   /* je 0x017D */
//     goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
// L_fn_06C43_00017D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
//     mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB1), 0x0); /* cmp word ds:[0xB1], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_06C43_000196;  /* jge 0x0196 */
//     mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(0x0)); /* mov word ds:[0xB1], 0x0 */
//     goto L_fn_06C43_0001AD;                  /* jmp 0x01AD */
// L_fn_06C43_000196:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1)); /* cmp ax, word ds:[0xB1] */
//     if (cc_ge(cpu)) goto L_fn_06C43_0001AD;  /* jge 0x01AD */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
//     mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
// L_fn_06C43_0001AD:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
//     mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA9)); /* cmp ax, word ds:[0xA9] */
//     if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB)); /* cmp ax, word ds:[0xAB] */
//     if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
//     goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
// L_fn_06C43_0001D3:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x2], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06C43_0001F2;  /* jle 0x01F2 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_06C43_0001F2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06C43_000205;  /* jle 0x0205 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB3))); /* sub ax, word ds:[0xB3] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_06C43_000205:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB5))); /* add ax, word ds:[0xB5] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
//     if (cc_le(cpu)) goto L_fn_06C43_000224;  /* jle 0x0224 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1))); /* sub ax, word ds:[0xB1] */
//     mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
// L_fn_06C43_000224:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_000250;   /* je 0x0250 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_06C43_00026E;                  /* jmp 0x026E */
// L_fn_06C43_000250:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_06C43_00026E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_00029C;   /* je 0x029C */
//     mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x2)); /* mov word ds:[0xAF], 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x98)); /* push word ds:[0x98] */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x1); /* cmp word ss:[bp+-0x4], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_06C43_00029C;  /* jne 0x029C */
//     mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
// L_fn_06C43_00029C:;
//     /* The save below is what the next restore puts back. The plaque
//      * has to be in that rectangle, or the park shows through the button. */
//     { extern void settings_paint_under_cursor(CPU *cpu);
//       settings_paint_under_cursor(cpu); }
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06C43_0002C6;   /* je 0x02C6 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_06C43_0002E2;                  /* jmp 0x02E2 */
// L_fn_06C43_0002C6:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB5)); /* push word ds:[0xB5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
//     { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_06C43_0002E2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_072B0(cpu);                           /* call 0x066D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
//     mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
//     mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
//     mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
// L_fn_06C43_0002FF:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06C43_000310;   /* ja 0x0310 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06C43_000310:;
//     cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax & 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0 */
//     flags_cmp16(cpu, cpu->ax, 0xF0);         /* cmp ax, 0xF0 */
//     if (cc_e(cpu)) goto L_fn_06C43_000325;   /* je 0x0325 */
//     mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(0x0)); /* mov word ds:[0x7B8A], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06C43_000325:;
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07C6F(cpu);                           /* call 07C3:003F */
//     cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x032F; recomp_div0("div16"); } } /* div bx */
//     mem_write16(cpu, cpu->ds, 0x7BA6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BA6], ax */
//     mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0x30)); /* mov word ds:[0x7BA0], 0x30 */
//     mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x1)); /* mov word ds:[0x7BA4], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x2)); /* mov word ds:[0x7BA2], 0x2 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_06FB3(cpu);                           /* call 0x0370 */
//     mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B8A), 0x0); /* cmp word ds:[0x7B8A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06C43_00036F;  /* jne 0x036F */
//     mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0xC0)); /* mov word ds:[0x7BA0], 0xC0 */
//     mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x4)); /* mov word ds:[0x7BA4], 0x4 */
//     mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x8)); /* mov word ds:[0x7BA2], 0x8 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_06FB3(cpu);                           /* call 0x0370 */
//     mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
// L_fn_06C43_00036F:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

extern void settings_paint_under_cursor(CPU *cpu);

enum {

    PENDING = 0x98, BUTTON = 0x9A, PREV_BUTTON = 0x9E, CURSOR_OFF = 0x96,
    HOVER = 0x9ABD, CLICK_KIND = 0x9ABB, LAST_CLICKED = 0xB9,
    CLICK_TIME_LO = 0xA0, CLICK_TIME_HI = 0xA2,
    TICKS_LO = 0x258, TICKS_HI = 0x25A,
    HOTSPOT_ACTIONS = 0x9605,           /* [bx - 0x69FB]: 16-byte entries */
    DOUBLE_CLICK_TICKS = 9,
    MOUSE_PRESENT = 0x7BAC, DRV_X = 0x7BB0, DRV_Y = 0x7BAE,
    MOUSE_X = 0x7BBA, MOUSE_Y = 0x7BBC, HOT_X = 0x7BBE, HOT_Y = 0x7BC0,
    CURSOR_W_BYTE = 0x7BC2, PTR_RIGHT = 0x7BCC,
    NEW_X = 0xB1, NEW_Y = 0xB3, NEW_W = 0xB5,
    NO_SAVE = 0x4295, BLIT_ARG = 0x7B88,
    MODE_X = 0xA27E, DIRTY_MAP = 0x4292, LIN_BUF_LO = 0x428E, LIN_BUF_HI = 0x4290,
    SLOT_MX_RESTORE = 0xA2C2, SLOT_MX_SAVE = 0xA2C6,
    SLOT_LIN_RESTORE = 0xA248, SLOT_LIN_SAVE = 0xA250,
    STACK_LIMIT = 0x3DE4,

    OLD_H = -0x2, KIND = -0x4, ACTION = -0x6
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

static int is(CPU *cpu, uint16_t a, uint16_t b) { flags_cmp16(cpu, a, b); return zf(cpu); }

static void call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, g(cpu, (uint16_t)(slot + 2)), g(cpu, slot));
    cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
}

/* Blit a cursor rectangle through the active driver's slot. */
static void cursor_blit(CPU *cpu, uint16_t mx_slot, uint16_t lin_slot,
                        uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
#ifdef DINO_DYNAMIC_VGA
    if (!wide_wings_clip_guest_rect(&x, &w))
        return;
#endif
    flags_cmp16(cpu, g(cpu, MODE_X), 0);
    if (!zf(cpu)) {
        push16(cpu, g(cpu, BLIT_ARG));
        push16(cpu, h);
        cpu->ax = flags_add16(cpu, w, 0x3);
        push16(cpu, cpu->ax);
        push16(cpu, y);
        push16(cpu, x);
        cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
        cpu->ah = 0;
        push16(cpu, cpu->ax);
        call_slot(cpu, mx_slot);
    } else {
        push16(cpu, g(cpu, LIN_BUF_HI));
        push16(cpu, g(cpu, LIN_BUF_LO));
        push16(cpu, h);
        push16(cpu, w);
        push16(cpu, y);
        push16(cpu, x);
        call_slot(cpu, lin_slot);
    }
}

/* bx = hotspot; shl bx, 4 (CL = 4); action = [bx + 0x9605]; offer it to
 * fn_0BBB0 and make it pending with this kind unless it answers -1. */
static void offer_action(CPU *cpu, uint16_t hotspot, uint16_t kind)
{
    uint16_t v = hotspot;
    uint16_t r;
    int c;

    cpu->bx = v;
    cpu->cl = 0x4;
    r = (uint16_t)(v << 4);
    c = (v >> 12) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    cpu->bx = r;
    cpu->ax = g(cpu, (uint16_t)(cpu->bx + HOTSPOT_ACTIONS));
    set_local(cpu, ACTION, cpu->ax);
    push16(cpu, cpu->ax);
    call(cpu, fn_0BBB0);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
    if (is(cpu, cpu->ax, 0xFFFF))
        return;
    cpu->ax = local(cpu, ACTION);
    s(cpu, PENDING, cpu->ax);
    set_local(cpu, KIND, kind);
}

/* Release on the hovered hotspot: single (1) or double (2) click. */
static void classify_release(CPU *cpu)
{
    int dbl = 0;

    if (is(cpu, g(cpu, LAST_CLICKED), cpu->si)) {
        cpu->ax = g(cpu, TICKS_HI);
        cpu->dx = g(cpu, TICKS_LO);
        cpu->dx = flags_sub16(cpu, cpu->dx, g(cpu, CLICK_TIME_LO));
        cpu->ax = flags_sbb(cpu, cpu->ax, g(cpu, CLICK_TIME_HI), 16);
        flags_logic16(cpu, cpu->ax);    /* or ax, ax */
        if (cc_g(cpu))
            dbl = 0;
        else if (cc_l(cpu))
            dbl = 1;
        else {
            flags_cmp16(cpu, cpu->dx, DOUBLE_CLICK_TICKS);
            dbl = !cc_ae(cpu);
        }
    }
    s(cpu, CLICK_KIND, dbl ? 2 : 1);
    cpu->ax = g(cpu, TICKS_HI);
    cpu->dx = g(cpu, TICKS_LO);
    s(cpu, CLICK_TIME_HI, cpu->ax);
    s(cpu, CLICK_TIME_LO, cpu->dx);
    s(cpu, LAST_CLICKED, cpu->si);
}

/* Offset 0x124: the press edge (button down now, up before). */
static void handle_press(CPU *cpu)
{
    if (is(cpu, g(cpu, BUTTON), 0))
        return;
    if (!is(cpu, g(cpu, PREV_BUTTON), 0))
        return;
    if (!is(cpu, cpu->si, 0xFFFF))
        offer_action(cpu, cpu->si, 2);
    if (!is(cpu, cpu->si, g(cpu, HOVER))) {
        s(cpu, CLICK_KIND, 0);
        s(cpu, HOVER, cpu->si);
    }
}

static void track_hotspots(CPU *cpu)
{
    push16(cpu, g(cpu, MOUSE_Y));
    cpu->ax = flags_add16(cpu, g(cpu, DG_SCROLL), g(cpu, MOUSE_X));   /* world x */
    push16(cpu, cpu->ax);
    call(cpu, fn_0BB29);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x4);
    cpu->si = cpu->ax;

    if (is(cpu, g(cpu, BUTTON), 0) && !is(cpu, g(cpu, PREV_BUTTON), 0)) {
        /* release */
        if (!is(cpu, g(cpu, HOVER), 0xFFFF))
            offer_action(cpu, g(cpu, HOVER), 1);
        if (is(cpu, cpu->si, g(cpu, HOVER)))
            classify_release(cpu);
    } else {
        /* Offset 0x124 is reached both when the button is down and when
         * it is up with no previous press; it re-tests ds:[0x9A] itself. */
        handle_press(cpu);
    }
    cpu->ax = g(cpu, BUTTON);
    s(cpu, PREV_BUTTON, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void redraw_cursor(CPU *cpu)
{
    /* new x, clamped to 0 .. pointer right - hotspot x */
    cpu->ax = flags_sub16(cpu, g(cpu, MOUSE_X), g(cpu, HOT_X));
    s(cpu, NEW_X, cpu->ax);
#ifdef DINO_DYNAMIC_VGA
    if (!wide_wings_active())
#endif
    {
        flags_cmp16(cpu, g(cpu, NEW_X), 0);
        if (!cc_ge(cpu)) {
            s(cpu, NEW_X, 0);
        } else {
            cpu->ax = flags_sub16(cpu, g(cpu, PTR_RIGHT), g(cpu, HOT_X));
            flags_cmp16(cpu, cpu->ax, g(cpu, NEW_X));
            if (!cc_ge(cpu)) {
                cpu->ax = flags_sub16(cpu, g(cpu, PTR_RIGHT), g(cpu, HOT_X));
                s(cpu, NEW_X, cpu->ax);
            }
        }
    }
    cpu->ax = flags_sub16(cpu, g(cpu, MOUSE_Y), g(cpu, HOT_Y));
    s(cpu, NEW_Y, cpu->ax);

    cpu->ax = g(cpu, NEW_X);
    if (is(cpu, cpu->ax, g(cpu, DG_CURSOR_X))) {
        cpu->ax = g(cpu, NEW_Y);
        if (is(cpu, cpu->ax, g(cpu, DG_CURSOR_Y)) && is(cpu, g(cpu, PENDING), 0))
            return;
    }

    /* heights: old and new, both cut at the bottom of the screen */
    cpu->al = mem_read8(cpu, cpu->ds, DG_CURSOR_H);
    cpu->ah = 0;
    cpu->di = cpu->ax;
    set_local(cpu, OLD_H, cpu->di);
    cpu->ax = flags_add16(cpu, g(cpu, DG_CURSOR_Y), local(cpu, OLD_H));
    flags_cmp16(cpu, cpu->ax, SCREEN_H);                /* bottom edge: screen height */
    if (!cc_le(cpu)) {
        cpu->ax = flags_sub16(cpu, SCREEN_H, g(cpu, DG_CURSOR_Y));
        set_local(cpu, OLD_H, cpu->ax);
    }
    cpu->ax = flags_add16(cpu, g(cpu, NEW_Y), cpu->di);
    flags_cmp16(cpu, cpu->ax, SCREEN_H);                /* bottom edge: screen height */
    if (!cc_le(cpu)) {
        cpu->ax = flags_sub16(cpu, SCREEN_H, g(cpu, NEW_Y));
        cpu->di = cpu->ax;
    }

    /* new width, cut at the pointer rectangle's right edge */
    cpu->al = mem_read8(cpu, cpu->ds, CURSOR_W_BYTE);
    cpu->ah = 0;
    s(cpu, NEW_W, cpu->ax);
    cpu->ax = flags_add16(cpu, g(cpu, NEW_X), g(cpu, NEW_W));
    flags_cmp16(cpu, cpu->ax, g(cpu, PTR_RIGHT));
#ifdef DINO_DYNAMIC_VGA
    if (!wide_wings_active())
#endif
    {
        if (!cc_le(cpu)) {
            cpu->ax = flags_sub16(cpu, g(cpu, PTR_RIGHT), g(cpu, NEW_X));
            s(cpu, NEW_W, cpu->ax);
        }
    }

    cursor_blit(cpu, SLOT_MX_RESTORE, SLOT_LIN_RESTORE,
                g(cpu, DG_CURSOR_X), g(cpu, DG_CURSOR_Y), g(cpu, DG_CURSOR_W), local(cpu, OLD_H));

    if (!is(cpu, g(cpu, PENDING), 0)) {
        s(cpu, DG_CURSOR_SAVED, 2);
        push16(cpu, local(cpu, KIND));
        push16(cpu, g(cpu, PENDING));
        call(cpu, fn_0BF31);
        cpu->sp = flags_add16(cpu, cpu->sp, 0x4);
        s(cpu, DG_CURSOR_SAVED, 1);
        if (is(cpu, local(cpu, KIND), 1))
            s(cpu, PENDING, 0);
    }

    settings_paint_under_cursor(cpu);
    cursor_blit(cpu, SLOT_MX_SAVE, SLOT_LIN_SAVE,
                g(cpu, NEW_X), g(cpu, NEW_Y), g(cpu, NEW_W), cpu->di);

    flags_logic16(cpu, 0);                              /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    call(cpu, fn_072B0);                                /* push cs + near call */
    cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
    cpu->ax = g(cpu, NEW_X);
    s(cpu, DG_CURSOR_X, cpu->ax);
    cpu->ax = g(cpu, NEW_Y);
    s(cpu, DG_CURSOR_Y, cpu->ax);
    cpu->ax = g(cpu, NEW_W);
    s(cpu, DG_CURSOR_W, cpu->ax);
}

static void body(CPU *cpu)
{
    if (is(cpu, g(cpu, DG_CURSOR_SAVED), 0))
        return;
    s(cpu, PENDING, 0);
    cpu->ax = SCREEN_W;                                 /* stride: screen width */
    push16(cpu, cpu->ax);
    call(cpu, fn_0B099);                                /* set_plane_stride */
    cpu->sp = flags_add16(cpu, cpu->sp, 0x2);

    if (!is(cpu, g(cpu, MOUSE_PRESENT), 0)) {
        call(cpu, fn_075AA);                            /* push cs + near call */
        {
            uint16_t r = g(cpu, BUTTON) & 0x1;
            flags_logic16(cpu, r);
            s(cpu, BUTTON, r);
        }
        if (!is(cpu, g(cpu, CURSOR_OFF), 0))
            return;
        cpu->ax = g(cpu, MOUSE_X);
        if (!is(cpu, cpu->ax, g(cpu, DRV_X)) || (cpu->ax = g(cpu, MOUSE_Y), !is(cpu, cpu->ax, g(cpu, DRV_Y)))) {
            cpu->ax = g(cpu, DRV_X);
            s(cpu, MOUSE_X, cpu->ax);
            cpu->ax = g(cpu, DRV_Y);
            s(cpu, MOUSE_Y, cpu->ax);
            call(cpu, fn_079CB);                        /* push cs + near call */
            settings_paint_under_cursor(cpu);
        }
    }

    if (is(cpu, g(cpu, CURSOR_OFF), 0))
        track_hotspots(cpu);

    if (!is(cpu, g(cpu, NO_SAVE), 0))
        return;
    redraw_cursor(cpu);
}

void update_cursor(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("update_cursor");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF);

    body(cpu);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_06C43(CPU *cpu) { update_cursor(cpu); }
