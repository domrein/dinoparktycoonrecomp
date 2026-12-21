/*
 * title_button_handler.c - cleaned body of fn_18E69 (linear 0x18E69).
 *
 * Far, entry 17E5:1019. Arguments: button id ss:[bp+6] (0x64 New Game,
 * 0x65 Old Game, 0x66 Exit) and event ss:[bp+8] (1 pointer over, 2 pointer
 * left, 3 click). SI and DI are saved. Installed as the hotspot handler at
 * ds:[0x97EB] by the title setup (recomp_010.c:697).
 *
 *   save highlight ds:[0xBA92] in [bp-2]
 *   event 1: ds:[0xBA92] = 6 / 8 / 0xA for button 0x64 / 0x65 / 0x66
 *   event 2: ds:[0xBA92] = 0
 *   event 3: ds:[0xBA92] = 0; draw the pressed button shape:
 *     0x64: fn_10224(5, 0, 0x32, 0x8E, 0), reset_park_session_state,
 *           state = 0xF, byte ds:[0x3E02] = 1
 *     0x65: fn_10224(7, 0, 0x88, 0x8E, 0), fn_29A05(0), ds:[0xBB42] = 0xB4,
 *           byte ds:[0x3E02] = 1
 *     0x66: fn_10224(9, 0, 0xDB, 0x8E, 0), state = 0x13
 *   if ds:[0xBA92] != 0: SI/DI = (0x32|0x88|0xDB, 0x8E); if the saved
 *     highlight was 0 draw the shape under the cursor first;
 *     fn_0C392(highlight, 3, SI, DI, 0)
 *   ds:[0xBB42] > 0x140: at 0x15E play ds:[0xBA98]; if <= 0x15E draw
 *     fn_0C392(0, 3, ds:[0xBE54], ds:[0xBE52], 0)
 *   else if slide ds:[0xBE58] < 2:
 *     logo x ds:[0x5850] > target ds:[0xBE54]: at 0x140 play ds:[0xBA9C];
 *       x -= 0x14, clamped to the target
 *     otherwise y ds:[0xBE52] -= 2, countdown ds:[0xBE4E] -= 2; at <= 0
 *       next slide: target x = (SCREEN_W - width) / 2 from the 0x19-byte
 *       shape record, y = 0x8B, countdown = height + 0x5E, x = 0x140
 *     if still slide < 2: draw fn_0C392(slide + 1, 3, x, 0x1A, 0); when x
 *       reached the target: clip rect (0x2D, 0, 0x8B, SCREEN_RIGHT),
 *       fn_0C392(slide + 3, 3, x, y, 0), full rect (0, 0, 0xC8, SCREEN_RIGHT)
 *   AX = 0
 *
 * Widescreen: button x positions 0x32 / 0x88 / 0xDB, logo start x 0x140,
 * centering on SCREEN_W 0x140 and the clip rect right edge SCREEN_RIGHT
 * 0x13F are 320-wide layout constants (todo.md title scene notes).
 *
 * Unreachable duplicate "jmp" instructions in the lifted code (after the
 * Exit click, after event 1, after the 0xBB42 draw, after the clamp) are
 * not represented.
 *
 * The name title_button_handler is inferred from behavior. fn_18E69 is a
 * one-line shim.
 *
 * src/recomp/fn_18E69_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

#define ARG_BUTTON     0x6
#define ARG_EVENT      0x8
#define SAVED_HILITE   (-0x2)
#define HIGHLIGHT      0xBA92  /* 0 none, 6 / 8 / 0xA button highlighted */
#define STATE          0x3C5C
#define FLAG_3E02      0x3E02  /* byte */
#define LOGO_PROGRESS  0xBB42
#define SLIDE_INDEX    0xBE58
#define LOGO_X         0x5850
#define LOGO_Y         0xBE52
#define TARGET_X       0xBE54
#define SLIDE_COUNT    0xBE4E
#define SHAPE_W        0x19    /* word: shape width in a 0x19-byte record */
#define SHAPE_H        0x4D    /* byte: shape height in the next record */

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18E69(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18E69");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18E69_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18E69_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_18E69_000024;  /* jne 0x0024 */
//     goto L_fn_18E69_0000F2;                  /* jmp 0x00F2 */
// L_fn_18E69_000024:;
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_18E69_00002C;  /* jne 0x002C */
//     goto L_fn_18E69_000120;                  /* jmp 0x0120 */
// L_fn_18E69_00002C:;
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_18E69_000034;   /* je 0x0034 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_000034:;
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_18E69_00004F;   /* je 0x004F */
//     flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
//     if (cc_e(cpu)) goto L_fn_18E69_000086;   /* je 0x0086 */
//     flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
//     if (cc_e(cpu)) goto L_fn_18E69_0000C2;   /* je 0x00C2 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_00004F:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_290BC(cpu);                           /* call 28FF:00CC */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_000086:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_29A05(cpu);                           /* call 28FF:0A15 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0xB4)); /* mov word ds:[0xBB42], 0xB4 */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_0000C2:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x13)); /* mov word ds:[0x3C5C], 0x13 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_0000F2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_18E69_000106;   /* je 0x0106 */
//     flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
//     if (cc_e(cpu)) goto L_fn_18E69_00010E;   /* je 0x010E */
//     flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
//     if (cc_e(cpu)) goto L_fn_18E69_000116;   /* je 0x0116 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_000106:;
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x6)); /* mov word ds:[0xBA92], 0x6 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_00010E:;
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x8)); /* mov word ds:[0xBA92], 0x8 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_000116:;
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0xA)); /* mov word ds:[0xBA92], 0xA */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
//     goto L_fn_18E69_000126;                  /* jmp 0x0126 */
// L_fn_18E69_000120:;
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
// L_fn_18E69_000126:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_18E69_00018D;   /* je 0x018D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_18E69_000141;   /* je 0x0141 */
//     flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
//     if (cc_e(cpu)) goto L_fn_18E69_000149;   /* je 0x0149 */
//     flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
//     if (cc_e(cpu)) goto L_fn_18E69_000151;   /* je 0x0151 */
//     goto L_fn_18E69_000157;                  /* jmp 0x0157 */
// L_fn_18E69_000141:;
//     cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
//     cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
//     goto L_fn_18E69_000157;                  /* jmp 0x0157 */
// L_fn_18E69_000149:;
//     cpu->si = (uint16_t)(0x88);              /* mov si, 0x88 */
//     cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
//     goto L_fn_18E69_000157;                  /* jmp 0x0157 */
// L_fn_18E69_000151:;
//     cpu->si = (uint16_t)(0xDB);              /* mov si, 0xDB */
//     cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
// L_fn_18E69_000157:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_18E69_000179;  /* jne 0x0179 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
// L_fn_18E69_000179:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_18E69_00018D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x140); /* cmp word ds:[0xBB42], 0x140 */
//     if (cc_le(cpu)) goto L_fn_18E69_0001D7;  /* jle 0x01D7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
//     if (cc_ne(cpu)) goto L_fn_18E69_0001AD;  /* jne 0x01AD */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_18E69_0001AD:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
//     if (cc_le(cpu)) goto L_fn_18E69_0001B8;  /* jle 0x01B8 */
//     goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
// L_fn_18E69_0001B8:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
//     goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
// L_fn_18E69_0001D7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
//     if (cc_l(cpu)) goto L_fn_18E69_0001E1;   /* jl 0x01E1 */
//     goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
// L_fn_18E69_0001E1:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
//     if (cc_le(cpu)) goto L_fn_18E69_00021A;  /* jle 0x021A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x140); /* cmp word ds:[0x5850], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_18E69_000202;  /* jne 0x0202 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_18E69_000202:;
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x14))); /* sub word ds:[0x5850], 0x14 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
//     if (cc_ge(cpu)) goto L_fn_18E69_000274;  /* jge 0x0274 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE54)); /* mov ax, word ds:[0xBE54] */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
//     goto L_fn_18E69_000274;                  /* jmp 0x0274 */
//     goto L_fn_18E69_000274;                  /* jmp 0x0274 */
// L_fn_18E69_00021A:;
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE52), 0x2))); /* sub word ds:[0xBE52], 0x2 */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x2))); /* sub word ds:[0xBE4E], 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x0); /* cmp word ds:[0xBE4E], 0x0 */
//     if (cc_g(cpu)) goto L_fn_18E69_000274;   /* jg 0x0274 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov es, word ds:[0x97FB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(SCREEN_W);             /* mov dx, 0x140 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x19)))); /* sub dx, word es:[bx+0x19] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE54], dx */
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x8B)); /* mov word ds:[0xBE52], 0x8B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4D))); /* mov al, byte es:[bx+0x4D] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5E)); /* add ax, 0x5E */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE4E], ax */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x140)); /* mov word ds:[0x5850], 0x140 */
// L_fn_18E69_000274:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_18E69_0002E7;  /* jge 0x02E7 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
//     if (cc_ne(cpu)) goto L_fn_18E69_0002E7;  /* jne 0x02E7 */
//     cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8B);              /* mov ax, 0x8B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_18E69_0002E7:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void title_button_handler(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18E69");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_17E5);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    set_bp16(cpu, -0x2, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    /* event 1 (hover), 2 (leave), 3 (click); other events do nothing here */
    if (cc_e(cpu)) {
        /* event 1: pointer over a button: highlight it (6 / 8 / 0xA) */
        cpu->ax = (uint16_t)(bp16(cpu, 0x6)); /* mov ax, word ss:[bp+0x6] */
        flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x6)); /* mov word ds:[0xBA92], 0x6 */
        } else {
            flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
            if (cc_e(cpu)) {
                mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x8)); /* mov word ds:[0xBA92], 0x8 */
            } else {
                flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
                if (cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0xA)); /* mov word ds:[0xBA92], 0xA */
                }
            }
        }
    } else {
        flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
        if (cc_e(cpu)) {
            /* event 2: pointer left the button: no highlight */
            mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
        } else {
            flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
            if (cc_e(cpu)) {
                /* event 3: click */
                mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
                cpu->ax = (uint16_t)(bp16(cpu, 0x6)); /* mov ax, word ss:[bp+0x6] */
                flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
                if (cc_e(cpu)) {
                    /* button 0x64 (New Game) */
                    far_call(cpu, SEG_17E5, fn_06A12); /* call 0693:00E2 */
                    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_17E5, fn_10224); /* call 0F0B:1174 */
                    pop_args(cpu, 0xA); /* add sp, 0xA */
                    far_call(cpu, SEG_17E5, fn_06939); /* call 0693:0009 */
                    far_call(cpu, SEG_17E5, fn_290BC); /* call 28FF:00CC */
                    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
                    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
                    if (cc_e(cpu)) {
                        /* button 0x65 (Old Game) */
                        far_call(cpu, SEG_17E5, fn_06A12); /* call 0693:00E2 */
                        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_17E5, fn_10224); /* call 0F0B:1174 */
                        pop_args(cpu, 0xA); /* add sp, 0xA */
                        far_call(cpu, SEG_17E5, fn_06939); /* call 0693:0009 */
                        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_17E5, fn_29A05); /* call 28FF:0A15 */
                        pop_args(cpu, 0x2); /* add sp, 0x2 */
                        mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0xB4)); /* mov word ds:[0xBB42], 0xB4 */
                        mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
                    } else {
                        flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
                        if (cc_e(cpu)) {
                            /* button 0x66 (Exit) */
                            far_call(cpu, SEG_17E5, fn_06A12); /* call 0693:00E2 */
                            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
                            push16(cpu, cpu->ax);                    /* push ax */
                            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_17E5, fn_10224); /* call 0F0B:1174 */
                            pop_args(cpu, 0xA); /* add sp, 0xA */
                            far_call(cpu, SEG_17E5, fn_06939); /* call 0693:0009 */
                            mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x13)); /* mov word ds:[0x3C5C], 0x13 */
                        }
                    }
                }
            }
        }
    }

    /* a highlighted button: draw its highlight shape at (SI, DI) */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
        flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
        if (cc_e(cpu)) {
            cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
            cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
        } else {
            flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
            if (cc_e(cpu)) {
                cpu->si = (uint16_t)(0x88);              /* mov si, 0x88 */
                cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
            } else {
                flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
                if (cc_e(cpu)) {
                    cpu->si = (uint16_t)(0xDB);              /* mov si, 0xDB */
                    cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
                }
            }
        }
        flags_cmp16(cpu, bp16(cpu, -0x2), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
        if (cc_e(cpu)) {
            /* first highlight: draw the button shape under the cursor first */
            far_call(cpu, SEG_17E5, fn_06A12); /* call 0693:00E2 */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->di);                    /* push di */
            push16(cpu, cpu->si);                    /* push si */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
            far_call(cpu, SEG_17E5, fn_10224); /* call 0F0B:1174 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            far_call(cpu, SEG_17E5, fn_06939); /* call 0693:0009 */
        }
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->si);                    /* push si */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
        far_call(cpu, SEG_17E5, fn_0C392); /* call 0B29:1102 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
    }

    /* ds:[0xBB42]: title logo position / credits progress */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x140); /* cmp word ds:[0xBB42], 0x140 */
    if (cc_g(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
        if (cc_e(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
            far_call(cpu, SEG_17E5, fn_08AB8); /* call 0862:0498 */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
        }
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
        if (cc_le(cpu)) {
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_17E5, fn_0C392); /* call 0B29:1102 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
        }
    } else {
        /* logo sliding in / credits slides */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
        if (cc_l(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
            if (cc_g(cpu)) {
                /* slide the logo left by 0x14, not past its target */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x140); /* cmp word ds:[0x5850], 0x140 */
                if (cc_e(cpu)) {
                    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
                    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
                    far_call(cpu, SEG_17E5, fn_08AB8); /* call 0862:0498 */
                    pop_args(cpu, 0x4); /* add sp, 0x4 */
                }
                mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x14))); /* sub word ds:[0x5850], 0x14 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
                if (!cc_ge(cpu)) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE54)); /* mov ax, word ds:[0xBE54] */
                    mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
                }
            } else {
                /* logo in place: raise it 2 rows; when done, start the next slide */
                mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE52), 0x2))); /* sub word ds:[0xBE52], 0x2 */
                mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x2))); /* sub word ds:[0xBE4E], 0x2 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x0); /* cmp word ds:[0xBE4E], 0x0 */
                if (!cc_g(cpu)) {
                    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
                    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
                    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov es, word ds:[0x97FB] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
                    cpu->dx = (uint16_t)(SCREEN_W);             /* mov dx, 0x140 */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x19)))); /* sub dx, word es:[bx+0x19] */
                    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
                    mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE54], dx */
                    mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x8B)); /* mov word ds:[0xBE52], 0x8B */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
                    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
                    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4D))); /* mov al, byte es:[bx+0x4D] */
                    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5E)); /* add ax, 0x5E */
                    mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE4E], ax */
                    mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x140)); /* mov word ds:[0x5850], 0x140 */
                }
            }
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
            if (cc_l(cpu)) {
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
                cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
                { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_17E5, fn_0C392); /* call 0B29:1102 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
                if (cc_e(cpu)) {
            cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x8B);              /* mov ax, 0x8B */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_17E5, fn_10032); /* call 0F0B:0F82 */
            pop_args(cpu, 0x8); /* add sp, 0x8 */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_17E5, fn_0C392); /* call 0B29:1102 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_17E5, fn_10032); /* call 0F0B:0F82 */
            pop_args(cpu, 0x8); /* add sp, 0x8 */
                }
            }
        }
    }
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}


void fn_18E69(CPU *cpu) { title_button_handler(cpu); }
