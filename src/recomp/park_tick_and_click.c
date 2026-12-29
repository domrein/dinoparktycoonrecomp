/*
 * park_tick_and_click.c - cleaned body of fn_1C6F8 (linear 0x1C6F8).
 *
 * Far, entry 1B5D:1128, arguments (id, event), 0xE bytes of locals, SI
 * and DI saved. No direct callers (it runs through a handler slot and the
 * dispatch table); the test compares everything. Returns AX = the local
 * result word (0, or a message-box answer).
 *
 *  1. Pending marker: if ds:[0x584E] > -1, fn_0C392(0, 3 in AL, ds:[0xB8DF],
 *     ds:[0xB8DD], ds:[0xB8DB]) and fn_27D79(ds:[0xB8DF] + (13 or 19),
 *     ds:[0xB8DD]); if it is below -1, state = -(ds:[0x584E] + 100) and
 *     ds:[0x584E] = -1.
 *  2. If ds:[0xA8B8]: draw the 44-pixel strip of the record at far
 *     ds:[0x91D1] at x = rec+0x89 + 0x17, y = rec+0x8B + 4, source column
 *     ds:[0x5850]. Clipped at the left edge and at SCREEN_W, the width is
 *     cut down to a multiple of 4. Drawn with blit_transparent_to_mode_x
 *     when ds:[0xA27E] != 0, else blit_transparent_to_bitmap_clipped into
 *     the bitmap at ds:[0xA0C3]. On odd ticks (ds:[0x258] & 1) the
 *     column moves 2; at ds:[0xB8D9] fn_1B677 (push cs + near).
 *  3. Event 3 with id != 0: ids 100..105 whose word at ds:0x547E + id*10
 *     is 0 show message 0xDE. Otherwise ds:[0x5858] = id - 100,
 *     ds:[0x585C] = ds:[0x585A] = 0, then by id:
 *       1 -> state 5; 3 -> two yes/no boxes (messages 0xCF and 0x19,
 *       answer 2 runs fn_29A05(1) / fn_290BC + byte 0x3E02 = 0 + state
 *       0x12); 11 -> unless ds:[0xBA96] == -1: byte 0xBFBA |= 2, wait
 *       while fn_0C5D0() calling fn_0C5AC, fn_2DC93, state 0; 100 ->
 *       state 4; 101 -> state 8; 102 -> state 3; 103 -> state 2 or, when
 *       all ten 20-byte entries at ds:0x4384 have +0xA <= -2, message
 *       0xC7; 104 -> state 6; 105 -> state 7; 106 -> state 10.
 *  4. fn_0B4CC(); if state != -1 and ds:[0x584E] != -1: ds:[0x584E] =
 *     -state - 100, state = -1, byte rec+0x64B = 0.
 *
 * Ids 103..106 go through the word table at cs:0x14BB (the 8 bytes after
 * the retf: 1342 13B4 13BD 1476). The switch below is that table; the
 * code segment is never written, so this is not observable. The other ids
 * are a compare chain in the original; the cleaned code keeps the same
 * compares (their flags are part of the compared state). The lift runs
 * past the table into draw_objects_to_wide_buffer (fn_1CA93), its own
 * function (playbook section 4, case b). Unreachable duplicate jmps and
 * the empty jne/jmp pair after fn_0B4CC are not represented beyond the
 * flags they leave.
 *
 * Widescreen: the strip's right clip uses SCREEN_W 0x140 (cmp x + w,
 * cmp x, and 0x140 - x). The 0xC7 here is message number 199, not the
 * screen bottom (named MSG_TABLE_FULL).
 *
 * src/recomp/fn_1C6F8_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed and the real table at cs:0x14BB.
 *
 * The name park_tick_and_click is inferred from behavior. fn_1C6F8 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1C6F8(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1C6F8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C6F8_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C6F8_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_1C6F8_00005B;  /* jle 0x005B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DB)); /* push word ds:[0xB8DB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DD)); /* push word ds:[0xB8DD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DF)); /* push word ds:[0xB8DF] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8DF)); /* mov di, word ds:[0xB8DF] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB8DB), 0x0); /* cmp word ds:[0xB8DB], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000049;  /* jne 0x0049 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
//     goto L_fn_1C6F8_00004C;                  /* jmp 0x004C */
// L_fn_1C6F8_000049:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x13)); /* add di, 0x13 */
// L_fn_1C6F8_00004C:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DD)); /* push word ds:[0xB8DD] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27D79(cpu);                           /* call 27B0:0279 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1C6F8_000073;                  /* jmp 0x0073 */
// L_fn_1C6F8_00005B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
//     if (cc_ge(cpu)) goto L_fn_1C6F8_000073;  /* jge 0x0073 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov ax, word ds:[0x584E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
// L_fn_1C6F8_000073:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_00007D;  /* jne 0x007D */
//     goto L_fn_1C6F8_000167;                  /* jmp 0x0167 */
// L_fn_1C6F8_00007D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x17)); /* add ax, 0x17 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->si = (uint16_t)(0x2C);              /* mov si, 0x2C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ge(cpu)) goto L_fn_1C6F8_0000B2;  /* jge 0x00B2 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
//     cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax))); /* add word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1C6F8_0000D8;                  /* jmp 0x00D8 */
// L_fn_1C6F8_0000B2:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_l(cpu)) goto L_fn_1C6F8_0000D8;   /* jl 0x00D8 */
//     flags_cmp16(cpu, cpu->di, 0x140);        /* cmp di, 0x140 */
//     if (cc_l(cpu)) goto L_fn_1C6F8_0000C6;   /* jl 0x00C6 */
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
//     goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
// L_fn_1C6F8_0000C6:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
//     goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
// L_fn_1C6F8_0000D1:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
// L_fn_1C6F8_0000D2:;
//     flags_logic16(cpu, cpu->si & 0x3);       /* test si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0000D1;  /* jne 0x00D1 */
// L_fn_1C6F8_0000D8:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_le(cpu)) goto L_fn_1C6F8_00014A;  /* jle 0x014A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C6F8_000119;   /* je 0x0119 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E3)); /* push word ds:[0xB8E3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09729(cpu);                           /* call 091D:0559 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     goto L_fn_1C6F8_00014A;                  /* jmp 0x014A */
// L_fn_1C6F8_000119:;
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E3)); /* push word ds:[0xB8E3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B198(cpu);                           /* call 091D:1FC8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
// L_fn_1C6F8_00014A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov ax, word ds:[0x258] */
//     { uint16_t _r = cpu->ax & 0x1; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1 */
//     { uint16_t _r = cpu->ax | 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C6F8_00015A;   /* je 0x015A */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x2))); /* add word ds:[0x5850], 0x2 */
// L_fn_1C6F8_00015A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB8D9)); /* cmp ax, word ds:[0xB8D9] */
//     if (cc_l(cpu)) goto L_fn_1C6F8_000167;   /* jl 0x0167 */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1B677(cpu);                           /* call 0xEF7F */
// L_fn_1C6F8_000167:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1C6F8_000170;   /* je 0x0170 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000170:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000179;  /* jne 0x0179 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000179:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x64); /* cmp word ss:[bp+0x6], 0x64 */
//     if (cc_l(cpu)) goto L_fn_1C6F8_0001B6;   /* jl 0x01B6 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x69); /* cmp word ss:[bp+0x6], 0x69 */
//     if (cc_g(cpu)) goto L_fn_1C6F8_0001B6;   /* jg 0x01B6 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x547E)), 0x0); /* cmp word ds:[bx+0x547E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001B6;  /* jne 0x01B6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xDE);              /* mov ax, 0xDE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_0001B6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(cpu->ax)); /* mov word ds:[0x5858], ax */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001D6;  /* jne 0x01D6 */
//     goto L_fn_1C6F8_00027A;                  /* jmp 0x027A */
// L_fn_1C6F8_0001D6:;
//     if (cc_g(cpu)) goto L_fn_1C6F8_000208;   /* jg 0x0208 */
//     flags_cmp16(cpu, cpu->bx, 0xB);          /* cmp bx, 0xB */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001E0;  /* jne 0x01E0 */
//     goto L_fn_1C6F8_0002A7;                  /* jmp 0x02A7 */
// L_fn_1C6F8_0001E0:;
//     if (cc_g(cpu)) goto L_fn_1C6F8_0001F5;   /* jg 0x01F5 */
//     flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001EA;  /* jne 0x01EA */
//     goto L_fn_1C6F8_000346;                  /* jmp 0x0346 */
// L_fn_1C6F8_0001EA:;
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001F2;  /* jne 0x01F2 */
//     goto L_fn_1C6F8_0002D4;                  /* jmp 0x02D4 */
// L_fn_1C6F8_0001F2:;
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_0001F5:;
//     flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0001FD;  /* jne 0x01FD */
//     goto L_fn_1C6F8_000283;                  /* jmp 0x0283 */
// L_fn_1C6F8_0001FD:;
//     flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000205;  /* jne 0x0205 */
//     goto L_fn_1C6F8_00029E;                  /* jmp 0x029E */
// L_fn_1C6F8_000205:;
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000208:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x67)); /* sub bx, 0x67 */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_be(cpu)) goto L_fn_1C6F8_000213;  /* jbe 0x0213 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000213:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1B5D, (uint16_t)(cpu->bx + 0x14BB)); /* jmp word cs:[bx+0x14BB] */
//       switch (_t) {
//         case 0x1342: goto L_fn_1C6F8_00021A;
//         case 0x13B4: goto L_fn_1C6F8_00028C;
//         case 0x13BD: goto L_fn_1C6F8_000295;
//         case 0x1476: goto L_fn_1C6F8_00034E;
//         default: recomp_dispatch(cpu, SEG_1B5D, _t); return;
//       } }
// L_fn_1C6F8_00021A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
//     goto L_fn_1C6F8_000242;                  /* jmp 0x0242 */
// L_fn_1C6F8_00022E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_1C6F8_00023B;  /* jle 0x023B */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_1C6F8_00023B:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
// L_fn_1C6F8_000242:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xA); /* cmp word ss:[bp+-0x2], 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1C6F8_00022E;   /* jl 0x022E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA); /* cmp word ss:[bp+-0x4], 0xA */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_00026E;  /* jne 0x026E */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_00026E:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x2)); /* mov word ds:[0x3C5C], 0x2 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_00027A:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x3)); /* mov word ds:[0x3C5C], 0x3 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000283:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x4)); /* mov word ds:[0x3C5C], 0x4 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_00028C:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000295:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x7)); /* mov word ds:[0x3C5C], 0x7 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_00029E:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x8)); /* mov word ds:[0x3C5C], 0x8 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_0002A7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0002B1;  /* jne 0x02B1 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_0002B1:;
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBFBA) | 0x2; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(_r)); } /* or byte ds:[0xBFBA], 0x2 */
//     goto L_fn_1C6F8_0002BD;                  /* jmp 0x02BD */
// L_fn_1C6F8_0002B8:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
// L_fn_1C6F8_0002BD:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1C6F8_0002B8;  /* jne 0x02B8 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2DC93(cpu);                           /* call 28FF:4CA3 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_0002D4:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xCF);              /* mov ax, 0xCF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2); /* cmp word ss:[bp+-0x4], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000309;  /* jne 0x0309 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_29A05(cpu);                           /* call 28FF:0A15 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1C6F8_000309:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2); /* cmp word ss:[bp+-0x4], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000356;  /* jne 0x0356 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_290BC(cpu);                           /* call 28FF:00CC */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000346:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_00034E:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xA)); /* mov word ds:[0x3C5C], 0xA */
//     goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
// L_fn_1C6F8_000356:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B4CC(cpu);                           /* call 0B29:023C */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1C6F8_000361;  /* jne 0x0361 */
//     goto L_fn_1C6F8_000361;                  /* jmp 0x0361 */
// L_fn_1C6F8_000361:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C6F8_00038A;   /* je 0x038A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C6F8_00038A;   /* je 0x038A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(cpu->ax)); /* mov word ds:[0x584E], ax */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C5C], 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64B), (uint8_t)(0x0)); /* mov byte es:[bx+0x64B], 0x0 */
// L_fn_1C6F8_00038A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x42ED)), 16)); /* adc si, word ds:[si+-0x42ED] */
//     cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)), 16)); /* adc si, word ss:[bp+0x14] */
//     fn_1CA93(cpu); return;                   /* fallthrough 0x01CA93 */
// }

enum {

    MSG_LOCKED = 0xDE, MSG_TABLE_FULL = 0xC7, MSG_ASK_1 = 0xCF, MSG_ASK_2 = 0x19,  /* message numbers, not sizes */

    ARG_ID = 0x6, ARG_EVENT = 0x8,
    RESULT = -0x4, COLUMN = -0x6, REC_PTR = -0xA, COUNT = -0x4, INDEX = -0x2, ENTRY_PTR = -0xE,

    STRIP_W = 0x2C, STATE = 0x3C5C, MARKER = 0x584E, COLUMN_POS = 0x5850, COLUMN_END = 0xB8D9,
    MK_A = 0xB8DB, MK_B = 0xB8DD, MK_C = 0xB8DF, STRIP_SRC = 0xB8E1,
    DRAW_ON = 0xA8B8, REC = 0x91D1, MODE_X = 0xA27E, BITMAP = 0xA0C3, PAGE_FLAG = 0x4292,
    TICKS = 0x258, LOCK_TABLE = 0x547E, SEL_ID = 0x5858, SEL_B = 0x585C, SEL_A = 0x585A,
    TABLE = 0x4384, BA96 = 0xBA96, BFBA = 0xBFBA, RESTORE_FLAG = 0x3E02,
    STACK_LIMIT = 0x3DE4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

static uint16_t step(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_1B5D);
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

static void les_local(CPU *cpu, int off)
{
    cpu->bx = local(cpu, off);
    cpu->es = local(cpu, off + 2);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* show_message_box(fn_195ED(msg), 0, 0, 0 or 1): the first push is
 * 'first' (xor ax gives 0 for the plain boxes). */
static void message(CPU *cpu, uint16_t msg, int ask)
{
    if (ask) {
        push_imm(cpu, 0x1);
        zero_ax(cpu);
        flags_logic16(cpu, 0);                  /* xor dx, dx */
        cpu->dx = 0;
    } else {
        zero_ax(cpu);
        push16(cpu, cpu->ax);
        flags_logic16(cpu, 0);                  /* xor dx, dx */
        cpu->dx = 0;
    }
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push_imm(cpu, msg);
    call(cpu, fn_195ED, 0x2);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    call(cpu, fn_13336, 0xA);                   /* show_message_box */
}

static void pending_marker(CPU *cpu)
{
    flags_cmp16(cpu, g(cpu, MARKER), 0xFFFF);
    if (!cc_le(cpu)) {
        push16(cpu, g(cpu, MK_A));
        push16(cpu, g(cpu, MK_B));
        push16(cpu, g(cpu, MK_C));
        cpu->al = 0x3;                          /* mov al, 3 / push ax (AH as it is) */
        push16(cpu, cpu->ax);
        zero_ax(cpu);
        push16(cpu, cpu->ax);
        call(cpu, fn_0C392, 0xA);
        cpu->di = g(cpu, MK_C);
        flags_cmp16(cpu, g(cpu, MK_A), 0);
        if (zf(cpu))
            cpu->di = flags_add16(cpu, cpu->di, 0xD);
        else
            cpu->di = flags_add16(cpu, cpu->di, 0x13);
        push16(cpu, g(cpu, MK_B));
        push16(cpu, cpu->di);
        call(cpu, fn_27D79, 0x4);
        return;
    }
    flags_cmp16(cpu, g(cpu, MARKER), 0xFFFF);
    if (!cc_ge(cpu)) {
        cpu->ax = flags_add16(cpu, g(cpu, MARKER), 0x64);
        cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
        s(cpu, STATE, cpu->ax);
        s(cpu, MARKER, 0xFFFF);
    }
}

/* Step 2: x in DI, width in SI, source column in local COLUMN. */
static void draw_strip(CPU *cpu)
{
    cpu->ax = g(cpu, REC + 2);
    cpu->dx = g(cpu, REC);
    set_local(cpu, REC_PTR + 2, cpu->ax);
    set_local(cpu, REC_PTR, cpu->dx);
    les_local(cpu, REC_PTR);
    cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0x17);
    cpu->di = cpu->ax;
    cpu->si = STRIP_W;
    cpu->ax = g(cpu, COLUMN_POS);
    set_local(cpu, COLUMN, cpu->ax);

    flags_logic16(cpu, cpu->di);                /* or di, di */
    if (!cc_ge(cpu)) {                          /* left clip */
        cpu->si = flags_add16(cpu, cpu->si, cpu->di);
        cpu->ax = flags_sub16(cpu, STRIP_W, cpu->si);
        set_local(cpu, COLUMN, flags_add16(cpu, local(cpu, COLUMN), cpu->ax));
        flags_logic16(cpu, 0);                  /* xor di, di */
        cpu->di = 0;
    } else {
        cpu->ax = flags_add16(cpu, cpu->di, cpu->si);
        flags_cmp16(cpu, cpu->ax, SCREEN_W);    /* right edge of the screen */
        if (!cc_l(cpu)) {
            flags_cmp16(cpu, cpu->di, SCREEN_W);
            if (!cc_l(cpu)) {
                cpu->si = 0xFFFF;               /* fully off the right edge */
            } else {
                cpu->ax = flags_sub16(cpu, SCREEN_W, cpu->di);
                cpu->si = cpu->ax;              /* remaining width to the right edge */
            }
            for (;;) {                          /* round down to a multiple of 4 */
                flags_logic16(cpu, cpu->si & 0x3);
                RECOMP_TICK(cpu);
                if (zf(cpu))
                    break;
                cpu->si = step(cpu, cpu->si, 0);
            }
        }
    }

    flags_logic16(cpu, cpu->si);                /* or si, si */
    if (!cc_le(cpu)) {
        flags_cmp16(cpu, g(cpu, MODE_X), 0);
        if (!zf(cpu)) {
            cpu->al = mem_read8(cpu, cpu->ds, PAGE_FLAG);
            cpu->ah = 0;
            cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg ax */
            cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);     /* sbb ax, ax */
            cpu->ax = step(cpu, cpu->ax, 1);                    /* inc ax: page flag ? 0 : 1 */
            push16(cpu, cpu->ax);
            push_imm(cpu, 0x8);
            push16(cpu, cpu->si);
            les_local(cpu, REC_PTR);
            cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), 0x4);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->di);
            zero_ax(cpu);
            push16(cpu, cpu->ax);
            push16(cpu, g(cpu, COLUMN_POS));
            push16(cpu, g(cpu, STRIP_SRC + 2));
            push16(cpu, g(cpu, STRIP_SRC));
            call(cpu, fn_09729, 0x12);          /* blit_transparent_to_mode_x */
        } else {
            push_imm(cpu, 0x8);
            push16(cpu, cpu->si);
            les_local(cpu, REC_PTR);
            cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), 0x4);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->di);
            push16(cpu, g(cpu, BITMAP + 2));
            push16(cpu, g(cpu, BITMAP));
            zero_ax(cpu);
            push16(cpu, cpu->ax);
            push16(cpu, g(cpu, COLUMN_POS));
            push16(cpu, g(cpu, STRIP_SRC + 2));
            push16(cpu, g(cpu, STRIP_SRC));
            call(cpu, fn_0B198, 0x14);          /* blit_transparent_to_bitmap_clipped */
        }
    }

    cpu->ax = g(cpu, TICKS) & 0x1;
    flags_logic16(cpu, cpu->ax);                /* and ax, 1 */
    flags_logic16(cpu, cpu->ax);                /* or ax, 0 */
    if (!zf(cpu))
        s(cpu, COLUMN_POS, flags_add16(cpu, g(cpu, COLUMN_POS), 0x2));
    cpu->ax = g(cpu, COLUMN_POS);
    flags_cmp16(cpu, cpu->ax, g(cpu, COLUMN_END));
    if (!cc_l(cpu))
        call(cpu, fn_1B677, 0);                 /* push cs + near call */
}

static void id_103(CPU *cpu)
{
    set_local(cpu, COUNT, 0);
    set_local(cpu, INDEX, 0);
    set_local(cpu, ENTRY_PTR + 2, cpu->ds);
    set_local(cpu, ENTRY_PTR, TABLE);
    for (;;) {
        flags_cmp16(cpu, local(cpu, INDEX), 0xA);
        if (!cc_l(cpu))
            break;
        les_local(cpu, ENTRY_PTR);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE);
        if (!cc_le(cpu))
            set_local(cpu, COUNT, step(cpu, local(cpu, COUNT), 1));
        set_local(cpu, INDEX, step(cpu, local(cpu, INDEX), 1));
        set_local(cpu, ENTRY_PTR, flags_add16(cpu, local(cpu, ENTRY_PTR), 0x14));
    }
    flags_cmp16(cpu, local(cpu, COUNT), 0xA);
    if (zf(cpu))
        message(cpu, MSG_TABLE_FULL, 0);        /* message 199, not a screen edge */
    else
        s(cpu, STATE, 0x2);
}

static void id_3(CPU *cpu)
{
    message(cpu, MSG_ASK_1, 1);
    set_local(cpu, RESULT, cpu->ax);
    flags_cmp16(cpu, local(cpu, RESULT), 0x2);
    if (zf(cpu)) {
        push_imm(cpu, 0x1);
        call(cpu, fn_29A05, 0x2);
    }
    message(cpu, MSG_ASK_2, 1);
    set_local(cpu, RESULT, cpu->ax);
    flags_cmp16(cpu, local(cpu, RESULT), 0x2);
    if (zf(cpu)) {
        call(cpu, fn_290BC, 0);                 /* reset_park_session_state */
        mem_write8(cpu, cpu->ds, RESTORE_FLAG, 0);
        s(cpu, STATE, 0x12);
    }
}

static void id_11(CPU *cpu)
{
    flags_cmp16(cpu, g(cpu, BA96), 0xFFFF);
    if (zf(cpu))
        return;
    {
        uint8_t r = (uint8_t)(mem_read8(cpu, cpu->ds, BFBA) | 0x2);
        flags_logic8(cpu, r);
        mem_write8(cpu, cpu->ds, BFBA, r);
    }
    for (;;) {
        call(cpu, fn_0C5D0, 0);
        flags_logic16(cpu, cpu->ax);            /* or ax, ax */
        if (zf(cpu))
            break;
        call(cpu, fn_0C5AC, 0);
    }
    call(cpu, fn_2DC93, 0);
    s(cpu, STATE, 0x0);
}

static void on_click(CPU *cpu, uint16_t id)
{
    { extern int tutorial_mall_block_click(CPU *cpu, uint16_t id);
      if (tutorial_mall_block_click(cpu, id)) return; }
    flags_cmp16(cpu, id, 0x64);
    if (!cc_l(cpu)) {
        flags_cmp16(cpu, id, 0x69);
        if (!cc_g(cpu)) {
            int32_t r = (int32_t)(int16_t)id * 0xA;     /* imul dx (dx = 10) */
            cpu->ax = (uint16_t)r;
            cpu->dx = (uint16_t)((uint32_t)r >> 16);
            cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0);
            cpu->bx = cpu->ax;
            flags_cmp16(cpu, g(cpu, (uint16_t)(cpu->bx + LOCK_TABLE)), 0);
            if (zf(cpu)) {
                message(cpu, MSG_LOCKED, 0);
                return;
            }
        }
    }

    cpu->ax = flags_add16(cpu, id, 0xFF9C);     /* id - 100 */
    s(cpu, SEL_ID, cpu->ax);
    s(cpu, SEL_B, 0);
    s(cpu, SEL_A, 0);
    cpu->bx = id;

    flags_cmp16(cpu, cpu->bx, 0x66);
    if (zf(cpu)) { s(cpu, STATE, 0x3); return; }
    if (!cc_g(cpu)) {
        flags_cmp16(cpu, cpu->bx, 0xB);
        if (zf(cpu)) { id_11(cpu); return; }
        if (cc_g(cpu)) {
            flags_cmp16(cpu, cpu->bx, 0x64);
            if (zf(cpu)) { s(cpu, STATE, 0x4); return; }
            flags_cmp16(cpu, cpu->bx, 0x65);
            if (zf(cpu)) s(cpu, STATE, 0x8);
            return;
        }
        flags_cmp16(cpu, cpu->bx, 0x1);
        if (zf(cpu)) { s(cpu, STATE, 0x5); return; }
        flags_cmp16(cpu, cpu->bx, 0x3);
        if (zf(cpu)) id_3(cpu);
        return;
    }

    cpu->bx = flags_sub16(cpu, cpu->bx, 0x67);
    flags_cmp16(cpu, cpu->bx, 0x3);
    if (!cc_be(cpu))
        return;
    {
        /* shl bx, 1 (the table index), flags as the lift computes them */
        uint16_t v = cpu->bx, r = (uint16_t)(v << 1);
        int c = (v >> 15) & 1;
        cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
        flags_shift16(cpu, r);
        cpu->bx = r;
        switch (v) {                            /* table cs:0x14BB: ids 103..106 */
        case 0: id_103(cpu); break;
        case 1: s(cpu, STATE, 0x6); break;
        case 2: s(cpu, STATE, 0x7); break;
        default: s(cpu, STATE, 0xA); break;     /* 3 */
        }
    }
}

void park_tick_and_click(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("park_tick_and_click");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    set_local(cpu, RESULT, 0);
    pending_marker(cpu);

    flags_cmp16(cpu, g(cpu, DRAW_ON), 0);
    if (!zf(cpu))
        draw_strip(cpu);

    flags_cmp16(cpu, local(cpu, ARG_EVENT), 0x3);
    if (zf(cpu)) {
        flags_cmp16(cpu, local(cpu, ARG_ID), 0);
        if (!zf(cpu)) {
            on_click(cpu, local(cpu, ARG_ID));
        }
    }

    call(cpu, fn_0B4CC, 0);
    flags_logic16(cpu, cpu->ax);                /* or ax, ax (both branches continue) */
    flags_cmp16(cpu, g(cpu, STATE), 0xFFFF);
    if (!zf(cpu)) {
        flags_cmp16(cpu, g(cpu, MARKER), 0xFFFF);
        if (!zf(cpu)) {
            cpu->ax = flags_sub16(cpu, 0, g(cpu, STATE));   /* neg ax */
            cpu->ax = flags_add16(cpu, cpu->ax, 0xFF9C);
            s(cpu, MARKER, cpu->ax);
            s(cpu, STATE, 0xFFFF);
            cpu->bx = g(cpu, REC);
            cpu->es = g(cpu, REC + 2);
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64B), 0);
        }
    }

    cpu->ax = local(cpu, RESULT);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_1C6F8(CPU *cpu) { park_tick_and_click(cpu); }
