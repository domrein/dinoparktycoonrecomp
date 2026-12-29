/*
 * dinomart_screen_handler.c - cleaned body of fn_25216 (linear 0x25216).
 *
 * Far, entry 234B:1D66. Arguments: ss:[bp+6] control id (DI), ss:[bp+8]
 * event type. Frame of 4 bytes: bp-4/bp-2 = far pointer returned by
 * fn_0BACC. SI (loop index) and DI saved. Control handler of the DinoMart
 * dino shop (inferred role); ds:0x685E != 0 is sell mode.
 *
 *   buy mode: fn_1E440()
 *   only event 3 (click) is handled:
 *   buy mode, species buttons 100..119:
 *     no animation (ds:0xBB1A == -1): select species id - 100, object
 *         record fn_0BACC(id) gives sprite x/y ds:0xBB1E/0xBB1C, show the
 *         species price; double click (ds:0x9ABB == 2) and fn_0BEB6(9) != 0:
 *         buy (below)
 *     animation running: refund_vegasaurus_selection()
 *   sell mode, slot buttons >= 5000: fn_24ECF(id - 5000, selected species)
 *     gives the sold species; icon 2 enabled if none, else disabled
 *   otherwise bottom icon bar buttons 1..9 (jump table, ids 1..9):
 *     if animation running: refund_vegasaurus_selection()
 *     1: game state ds:0x3C5C = 5
 *     2 (done): save working cash to committed cash;
 *         sell mode: fn_0C5AC(); fn_1A4A6(-1, 0); sold item flag = 0; add
 *             sold species price to sale total ds:0x585A/0x585C;
 *             setup_dinomart_screen(); for each of 10 pens that is occupied
 *             and whose saved species differs: clear saved pen flag;
 *             copy pen table to saved table; fn_0C1E1()
 *         buy mode: clear selection, shop scroll = DG_SCROLL, copy pen
 *             table to saved table, game state 1
 *     4 (cancel), sell mode: restore working cash from committed cash,
 *         subtract sold species price from the month's ledger fees, fn_0C5AC,
 *         setup_dinomart_screen, fn_0C1E1, copy saved table back to pen
 *         table, sold item flag = 1
 *     5: species selected: shop scroll = DG_SCROLL, scene flag 0, fn_271F1
 *         (species), scene flag 1; else message 0x69
 *     9: buy (below)
 *     3, 6, 7, 8: nothing
 *   buy (button 9 or double click):
 *     species == SPECIES_COUNT - 1 or fn_25019(species) != 0:
 *         animation step 0; sprite pos = DG_SCROLL - font width - 1;
 *         target = sprite x + 8; draw y 0x95 if species odd, else 0x5E;
 *         speed 0xA, frame 0; Vegasaurus: target -= 0xF;
 *         working cash -= species price; bought species = species; add
 *         price to the month's ledger fees; disable icons 9, 5, 2, 1;
 *         mouse buttons down: sound ds:0xBAA8/A, else
 *         refund_vegasaurus_selection()
 *     else message 0x6A, clear selection, disable icon 9
 *   exit: buy mode fn_17C46(id, event), return 1; sell mode return 0
 *
 * The code after the retf (data, a tail jump and the help-string routine)
 * is unreachable and kept verbatim. The name dinomart_screen_handler is
 * inferred from behavior. fn_25216 is a one-line shim.
 *
 * src/recomp/fn_25216_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STORE_BUSY            0x685E
#define ANIM_STEP             0xBB1A
#define SELECTED_SPECIES      0x68A5
#define BOUGHT_SPECIES        0x68A9
#define SPRITE_X              0xBB1E
#define SPRITE_Y              0xBB1C
#define SPECIES_PRICE_LO      0x4550   /* species[i].price, int32; stride 0x1A */
#define SPECIES_PRICE_HI      0x4552
#define CLICK_COUNT           0x9ABB
#define WORKING_CASH_LO       0xBAD4
#define WORKING_CASH_HI       0xBAD6
#define COMMITTED_CASH_LO     0x5C3A
#define COMMITTED_CASH_HI     0x5C3C
#define SALE_TOTAL_LO         0x585A
#define SALE_TOTAL_HI         0x585C
#define PEN_TABLE             0x4384
#define SAVED_PEN_TABLE       0xB91C
#define PEN_OCCUPIED          0x4396   /* pen[i] + 0x12, stride 0x14 */
#define PEN_SPECIES           0x4392
#define DG_SCROLL             0x3DEE
#define SHOP_SCROLL           0x6870
#define GAME_STATE            0x3C5C
#define SCENE_FLAG_3C62       0x3C62
#define SPECIES_COUNT         0x4742
#define MONTH                 0xCCFE
#define MOUSE_BUTTONS         0x3DFE   /* byte */
#define SOUND_BAA8_LO         0xBAA8
#define SOUND_BAA8_HI         0xBAAA
#define SPRITE_POS            0xBB18
#define TARGET_POS            0xBB14
#define SPRITE_DRAW_Y         0xBB16
#define MOVE_SPEED            0xBB10
#define SPRITE_FRAME          0xBB12
#define ITEM_FLAGS_NEG        (-0x44DC) /* byte ds:0xBB24[i] */
#define SAVED_PEN_SPECIES_NEG (-0x46D6) /* saved pen[i] + 0x0E at ds:0xB92A */
#define SAVED_PEN_FLAG_NEG    (-0x46D2) /* saved pen[i] + 0x12 at ds:0xB92E */
#define LEDGER_FEES_LO_NEG    (-0x3CF5) /* monthly ledger ds:0xC30B, low */
#define LEDGER_FEES_HI_NEG    (-0x3CF3) /* monthly ledger ds:0xC30B, high */
#define OBJ_PTR_SEG           (-0x2)
#define OBJ_PTR_OFF           (-0x4)

// Old lifted code, kept for review:
//
// void fn_25216(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25216");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25216_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25216_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25216_000022;  /* jne 0x0022 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E440(cpu);                           /* call 1D0A:13A0 */
// L_fn_25216_000022:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_25216_00002B;   /* je 0x002B */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_00002B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25216_0000B0;  /* jne 0x00B0 */
//     flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
//     if (cc_l(cpu)) goto L_fn_25216_0000B0;   /* jl 0x00B0 */
//     flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
//     if (cc_g(cpu)) goto L_fn_25216_0000B0;   /* jg 0x00B0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_25216_0000A6;  /* jne 0x00A6 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A5], ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ds, 0xBB1E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB1E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ds, 0xBB1C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xE2A2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x2); /* cmp word ds:[0x9ABB], 0x2 */
//     if (cc_e(cpu)) goto L_fn_25216_00008D;   /* je 0x008D */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_00008D:;
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BEB6(cpu);                           /* call 0B29:0C26 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_25216_0000A0;  /* jne 0x00A0 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0000A0:;
//     goto L_fn_25216_00024B;                  /* jmp 0x024B */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0000A6:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_251CE(cpu);                           /* call 0xFFB8 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0000B0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25216_000100;   /* je 0x0100 */
//     flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
//     if (cc_l(cpu)) goto L_fn_25216_000100;   /* jl 0x0100 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24ECF(cpu);                           /* call 0xFCB9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A5], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_25216_0000EB;  /* jne 0x00EB */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0000EB:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000100:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_25216_00010B;   /* je 0x010B */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_251CE(cpu);                           /* call 0xFFB8 */
// L_fn_25216_00010B:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
//     if (cc_be(cpu)) goto L_fn_25216_000116;  /* jbe 0x0116 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000116:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0x217D)); /* jmp word cs:[bx+0x217D] */
//       switch (_t) {
//         case 0x20EB: goto L_fn_25216_000385;
//         case 0x1E83: goto L_fn_25216_00011D;
//         case 0x2159: goto L_fn_25216_0003F3;
//         case 0x20F3: goto L_fn_25216_00038D;
//         case 0x1F66: goto L_fn_25216_000200;
//         case 0x1FB1: goto L_fn_25216_00024B;
//         default: recomp_dispatch(cpu, SEG_234B, _t); return;
//       } }
// L_fn_25216_00011D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25216_000135;  /* jne 0x0135 */
//     goto L_fn_25216_0001D5;                  /* jmp 0x01D5 */
// L_fn_25216_000135:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov bx, word ds:[0x68A9] */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x44DC), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x44DC], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov ax, word ds:[0x68A9] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->dx))); /* add word ds:[0x585A], dx */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->ax, 16))); /* adc word ds:[0x585C], ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2508C(cpu);                           /* call 0xFE76 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_25216_0001B2;                  /* jmp 0x01B2 */
// L_fn_25216_000174:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396)), 0x0); /* cmp word ds:[bx+0x4396], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25216_0001B1;   /* je 0x01B1 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D6))); /* mov ax, word ds:[bx+-0x46D6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* cmp ax, word ds:[bx+0x4392] */
//     if (cc_e(cpu)) goto L_fn_25216_0001B1;   /* je 0x01B1 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2), (uint16_t)(0x0)); /* mov word ds:[bx+-0x46D2], 0x0 */
// L_fn_25216_0001B1:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_25216_0001B2:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_25216_000174;   /* jl 0x0174 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0001D5:;
//     mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000200:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_25216_000228;   /* je 0x0228 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_271F1(cpu);                           /* call 2619:1061 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000228:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_00024B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x68A5)); /* cmp ax, word ds:[0x68A5] */
//     if (cc_e(cpu)) goto L_fn_25216_000299;   /* je 0x0299 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_25019(cpu);                           /* call 0xFE03 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_25216_000299;  /* jne 0x0299 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000299:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x02BD; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_25216_0002C8;   /* je 0x02C8 */
//     cpu->ax = (uint16_t)(0x95);              /* mov ax, 0x95 */
//     goto L_fn_25216_0002CB;                  /* jmp 0x02CB */
// L_fn_25216_0002C8:;
//     cpu->ax = (uint16_t)(0x5E);              /* mov ax, 0x5E */
// L_fn_25216_0002CB:;
//     mem_write16(cpu, cpu->ds, 0xBB16, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB16], ax */
//     mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0xA)); /* mov word ds:[0xBB10], 0xA */
//     mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x0)); /* mov word ds:[0xBB12], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_25216_0002E6;  /* jne 0x02E6 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB14), 0xF))); /* sub word ds:[0xBB14], 0xF */
// L_fn_25216_0002E6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     mem_write16(cpu, cpu->ds, 0x68A9, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A9], ax */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_25216_000371;  /* jne 0x0371 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_251CE(cpu);                           /* call 0xFFB8 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000371:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_000385:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_00038D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25216_0003F3;   /* je 0x03F3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov ax, word ds:[0x68A9] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* sub word ds:[bx+-0x3CF5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* sbb word ds:[bx+-0x3CF3], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2508C(cpu);                           /* call 0xFE76 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov bx, word ds:[0x68A9] */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x44DC), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x44DC], 0x1 */
//     goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
// L_fn_25216_0003F3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25216_00040F;  /* jne 0x040F */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17C46(cpu);                           /* call 13C5:3FF6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_25216_00040F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     recomp_dispatch(cpu, 0x2564, 0xF); return; /* tail-jmp 0x02564F */ /* jmp 0x0439 */
//     mem_write16(cpu, cpu->ds, 0x2159, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x2159), 0xFFF3, 16))); /* sbb word ds:[0x2159], 0xFFF3 */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F)) & cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F), (uint8_t)(_r)); } /* and byte ss:[bp+0x1F], ah */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21)) & cpu->bx; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21), (uint16_t)(_r)); } /* and word ds:[bx+di+0x21], bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F)) & cpu->si; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F), (uint16_t)(_r)); } /* and word ds:[bx+di+0x551F], si */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25216_00043C;   /* ja 0x043C */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25216_00043C:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_25216_000444;   /* je 0x0444 */
//     goto L_fn_25216_000457;                  /* jmp 0x0457 */
// L_fn_25216_000444:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25216_000450;  /* jne 0x0450 */
//     cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
// L_fn_25216_000450:;
//     cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
// L_fn_25216_000457:;
//     flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
//     if (cc_l(cpu)) goto L_fn_25216_000466;   /* jl 0x0466 */
//     flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
//     if (cc_g(cpu)) goto L_fn_25216_000466;   /* jg 0x0466 */
//     cpu->si = (uint16_t)(0x6D);              /* mov si, 0x6D */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
// L_fn_25216_000466:;
//     flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
//     if (cc_l(cpu)) goto L_fn_25216_000477;   /* jl 0x0477 */
//     flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
//     if (cc_g(cpu)) goto L_fn_25216_000477;   /* jg 0x0477 */
//     cpu->si = (uint16_t)(0x6E);              /* mov si, 0x6E */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
// L_fn_25216_000477:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
//     goto L_fn_25216_00047C;                  /* jmp 0x047C */
// L_fn_25216_00047C:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_25216_00049B;   /* je 0x049B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_25216_00049B:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void dinomart_screen_handler(CPU *cpu)
{
    int buy = 0;
    /* Prologue: frame of 4 bytes (fn_0BACC result pointer), SI and DI saved,
     * DI = control id ss:[bp+6]. */
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25216");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_234B);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
    if (cc_e(cpu)) {
        /* Not in sell mode: fn_1E440(). */
    far_call(cpu, SEG_234B, fn_1E440);       /* call 1D0A:13A0 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) {
        /* Click event. */
        { extern int tutorial_dinomart_block_click(CPU *cpu, uint16_t id);
          if (tutorial_dinomart_block_click(cpu, cpu->di)) goto tutorial_blocked; }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
        int species_button;
        if (cc_e(cpu)) {
    flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
            if (!cc_l(cpu)) {
    flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
                species_button = !cc_g(cpu);
            } else {
                species_button = 0;
            }
        } else {
            species_button = 0;
        }
        if (species_button) {
            /* Species buttons 100..119. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xFFFF); /* cmp word ds:[ANIM_STEP], 0xFFFF */
            if (cc_e(cpu)) {
                /* No animation running: select species id - 100. */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, SELECTED_SPECIES, (uint16_t)(cpu->ax)); /* mov word ds:[SELECTED_SPECIES], ax */
    push16(cpu, cpu->di);                    /* push di */
    far_call(cpu, SEG_234B, fn_0BACC);       /* call 0B29:083C */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_PTR_SEG), (uint16_t)(cpu->dx)); /* mov word ss:[bp+OBJ_PTR_SEG], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_PTR_OFF), (uint16_t)(cpu->ax)); /* mov word ss:[bp+OBJ_PTR_OFF], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_PTR_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + OBJ_PTR_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+OBJ_PTR_OFF] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ds, SPRITE_X, (uint16_t)(cpu->ax)); /* mov word ds:[SPRITE_X], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ds, SPRITE_Y, (uint16_t)(cpu->ax)); /* mov word ds:[SPRITE_Y], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* push word ds:[bx+SPECIES_PRICE_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* push word ds:[bx+SPECIES_PRICE_LO] */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xE2A2 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CLICK_COUNT), 0x2); /* cmp word ds:[CLICK_COUNT], 0x2 */
                if (cc_e(cpu)) {
                    /* Double click: confirm (fn_0BEB6(9)) and buy. */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BEB6);       /* call 0B29:0C26 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                    if (cc_ne(cpu)) {
                        buy = 1;
                    }
                }
            } else {
                /* Animation running: refund_vegasaurus_selection(). */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_251CE);            /* call 0xFFB8 */
            }
        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
            int sold_slot;
            if (cc_ne(cpu)) {
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
                sold_slot = !cc_l(cpu);
            } else {
                sold_slot = 0;
            }
            if (sold_slot) {
                /* Sell mode, slot buttons 5000..: pick the sold species. */
    push16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* push word ds:[SELECTED_SPECIES] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24ECF);            /* call 0xFCB9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, SELECTED_SPECIES, (uint16_t)(cpu->ax)); /* mov word ds:[SELECTED_SPECIES], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0xFFFF); /* cmp word ds:[SELECTED_SPECIES], 0xFFFF */
                if (cc_ne(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                } else {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
            } else {
                /* Bottom icon bar buttons 1..9. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xFFFF); /* cmp word ds:[ANIM_STEP], 0xFFFF */
                if (!cc_e(cpu)) {
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_251CE);            /* call 0xFFB8 */
                }
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = dec16(cpu, cpu->bx); /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
                if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0x217D)); /* jmp word cs:[bx+0x217D] */
      switch (_t) {
        case 0x20EB:
            /* Button 1: game state 5. */
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x5)); /* mov word ds:[GAME_STATE], 0x5 */
            break;
        case 0x1E83:
            /* Button 2 (done). */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[COMMITTED_CASH_LO], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
            if (cc_ne(cpu)) {
                /* Sell mode: commit the sale. */
    far_call(cpu, SEG_234B, fn_0C5AC);       /* call 0B29:131C */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_1A4A6);       /* call 1984:0C66 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BOUGHT_SPECIES)); /* mov bx, word ds:[BOUGHT_SPECIES] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_FLAGS_NEG), (uint8_t)(0x0)); /* mov byte ds:[bx+ITEM_FLAGS_NEG], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, BOUGHT_SPECIES)); /* mov ax, word ds:[BOUGHT_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+SPECIES_PRICE_LO] */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SALE_TOTAL_LO), cpu->dx))); /* add word ds:[SALE_TOTAL_LO], dx */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, SALE_TOTAL_HI), cpu->ax, 16))); /* adc word ds:[SALE_TOTAL_HI], ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_2508C);            /* call 0xFE76 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                for (;;) {
                    /* Loop test first (si = 0 on entry). */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
                    if (!cc_l(cpu)) break;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_OCCUPIED)), 0x0); /* cmp word ds:[bx+PEN_OCCUPIED], 0x0 */
                    if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_PEN_SPECIES_NEG))); /* mov ax, word ds:[bx+SAVED_PEN_SPECIES_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* cmp ax, word ds:[bx+PEN_SPECIES] */
                        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_PEN_FLAG_NEG), (uint16_t)(0x0)); /* mov word ds:[bx+SAVED_PEN_FLAG_NEG], 0x0 */
                        }
                    }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                }
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_PEN_TABLE);            /* mov ax, SAVED_PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(PEN_TABLE);            /* mov ax, PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    far_call(cpu, SEG_234B, fn_0C1E1);       /* call 0B29:0F51 */
            } else {
                /* Buy mode: leave the shop. */
    mem_write16(cpu, cpu->ds, SELECTED_SPECIES, (uint16_t)(0xFFFF)); /* mov word ds:[SELECTED_SPECIES], 0xFFFF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[DG_SCROLL] */
    mem_write16(cpu, cpu->ds, SHOP_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[SHOP_SCROLL], ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_PEN_TABLE);            /* mov ax, SAVED_PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(PEN_TABLE);            /* mov ax, PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
            }
            break;
        case 0x2159:
            /* Buttons 3, 6, 7, 8: nothing. */
            break;
        case 0x20F3:
            /* Button 4 (cancel) in sell mode: undo the sale. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
            if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[WORKING_CASH_LO], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, BOUGHT_SPECIES)); /* mov ax, word ds:[BOUGHT_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+SPECIES_PRICE_LO] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_LO_NEG), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_LO_NEG)), cpu->dx))); /* sub word ds:[bx+LEDGER_FEES_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_HI_NEG), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_HI_NEG)), cpu->ax, 16))); /* sbb word ds:[bx+LEDGER_FEES_HI_NEG], ax */
    far_call(cpu, SEG_234B, fn_0C5AC);       /* call 0B29:131C */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_2508C);            /* call 0xFE76 */
    far_call(cpu, SEG_234B, fn_0C1E1);       /* call 0B29:0F51 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(PEN_TABLE);            /* mov ax, PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_PEN_TABLE);            /* mov ax, SAVED_PEN_TABLE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BOUGHT_SPECIES)); /* mov bx, word ds:[BOUGHT_SPECIES] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_FLAGS_NEG), (uint8_t)(0x1)); /* mov byte ds:[bx+ITEM_FLAGS_NEG], 0x1 */
            }
            break;
        case 0x1F66:
            /* Button 5: show the selected species. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0xFFFF); /* cmp word ds:[SELECTED_SPECIES], 0xFFFF */
            if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[DG_SCROLL] */
    mem_write16(cpu, cpu->ds, SHOP_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[SHOP_SCROLL], ax */
    mem_write16(cpu, cpu->ds, SCENE_FLAG_3C62, (uint16_t)(0x0)); /* mov word ds:[SCENE_FLAG_3C62], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* push word ds:[SELECTED_SPECIES] */
    far_call(cpu, SEG_234B, fn_271F1);       /* call 2619:1061 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, SCENE_FLAG_3C62, (uint16_t)(0x1)); /* mov word ds:[SCENE_FLAG_3C62], 0x1 */
            } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
            }
            break;
        case 0x1FB1:
            /* Button 9: buy the selected species. */
            buy = 1;
            break;
        default: recomp_dispatch(cpu, SEG_234B, _t); return;
      } }
                }
            }
        }
    }
    if (buy) {
        /* Buy the selected species (button 9 or double click). */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* mov ax, word ds:[SPECIES_COUNT] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* cmp ax, word ds:[SELECTED_SPECIES] */
        int can_buy;
        if (cc_e(cpu)) {
            can_buy = 1;
        } else {
    push16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* push word ds:[SELECTED_SPECIES] */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_25019);            /* call 0xFE03 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            can_buy = cc_ne(cpu);
        }
        if (can_buy) {
            /* Start the purchase animation and charge the price. */
    mem_write16(cpu, cpu->ds, ANIM_STEP, (uint16_t)(0x0)); /* mov word ds:[ANIM_STEP], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[DG_SCROLL] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    mem_write16(cpu, cpu->ds, SPRITE_POS, (uint16_t)(cpu->ax)); /* mov word ds:[SPRITE_POS], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->ds, TARGET_POS, (uint16_t)(cpu->ax)); /* mov word ds:[TARGET_POS], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x02BD; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
            if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x5E);              /* mov ax, 0x5E */
            } else {
    cpu->ax = (uint16_t)(0x95);              /* mov ax, 0x95 */
            }
    mem_write16(cpu, cpu->ds, SPRITE_DRAW_Y, (uint16_t)(cpu->ax)); /* mov word ds:[SPRITE_DRAW_Y], ax */
    mem_write16(cpu, cpu->ds, MOVE_SPEED, (uint16_t)(0xA)); /* mov word ds:[MOVE_SPEED], 0xA */
    mem_write16(cpu, cpu->ds, SPRITE_FRAME, (uint16_t)(0x0)); /* mov word ds:[SPRITE_FRAME], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0x13); /* cmp word ds:[SELECTED_SPECIES], 0x13 */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, TARGET_POS, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, TARGET_POS), 0xF))); /* sub word ds:[TARGET_POS], 0xF */
            }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+SPECIES_PRICE_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* sub word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* sbb word ds:[WORKING_CASH_HI], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    mem_write16(cpu, cpu->ds, BOUGHT_SPECIES, (uint16_t)(cpu->ax)); /* mov word ds:[BOUGHT_SPECIES], ax */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+SPECIES_PRICE_LO] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_LO_NEG)), cpu->dx))); /* add word ds:[bx+LEDGER_FEES_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_FEES_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+LEDGER_FEES_HI_NEG], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (cc_ne(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA8_HI)); /* push word ds:[SOUND_BAA8_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA8_LO)); /* push word ds:[SOUND_BAA8_LO] */
    far_call(cpu, SEG_234B, fn_08B64);       /* call 0862:0544 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            } else {
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_251CE);            /* call 0xFFB8 */
            }
        } else {
            /* Cannot buy: message 0x6A, clear selection, disable icon 9. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, SELECTED_SPECIES, (uint16_t)(0xFFFF)); /* mov word ds:[SELECTED_SPECIES], 0xFFFF */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    }
    /* Exit: buy mode passes the event on to fn_17C46 and returns 1;
     * sell mode returns 0. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
    if (cc_ne(cpu)) {
tutorial_blocked:
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
        return;
    }
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    far_call(cpu, SEG_234B, fn_17C46);       /* call 13C5:3FF6 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf, kept verbatim. */
    recomp_dispatch(cpu, 0x2564, 0xF); return; /* tail-jmp 0x02564F */ /* jmp 0x0439 */
    mem_write16(cpu, cpu->ds, 0x2159, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x2159), 0xFFF3, 16))); /* sbb word ds:[0x2159], 0xFFF3 */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F)) & cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F), (uint8_t)(_r)); } /* and byte ss:[bp+0x1F], ah */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21)) & cpu->bx; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21), (uint16_t)(_r)); } /* and word ds:[bx+di+0x21], bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F)) & cpu->si; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F), (uint16_t)(_r)); } /* and word ds:[bx+di+0x551F], si */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25216_00043C;   /* ja 0x043C */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25216_00043C:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_25216_000444;   /* je 0x0444 */
    goto L_fn_25216_000457;                  /* jmp 0x0457 */
L_fn_25216_000444:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_000450;  /* jne 0x0450 */
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000450:;
    cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000457:;
    flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
    if (cc_l(cpu)) goto L_fn_25216_000466;   /* jl 0x0466 */
    flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
    if (cc_g(cpu)) goto L_fn_25216_000466;   /* jg 0x0466 */
    cpu->si = (uint16_t)(0x6D);              /* mov si, 0x6D */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000466:;
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
    if (cc_l(cpu)) goto L_fn_25216_000477;   /* jl 0x0477 */
    flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
    if (cc_g(cpu)) goto L_fn_25216_000477;   /* jg 0x0477 */
    cpu->si = (uint16_t)(0x6E);              /* mov si, 0x6E */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000477:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_00047C:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_25216_00049B;   /* je 0x049B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_25216_00049B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}



void fn_25216(CPU *cpu) { dinomart_screen_handler(cpu); }
