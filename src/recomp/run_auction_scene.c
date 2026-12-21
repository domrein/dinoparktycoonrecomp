/*
 * run_auction_scene.c - cleaned body of fn_28DF1 (linear 0x28DF1).
 *
 * Far, entry 27B0:12F1. No arguments. Frame of 2 bytes: ss:[bp-0x2] saved
 * game state ds:0x3C5C. Game state 10 handler in run_game_state_machine.
 * Returns 0.
 *
 *   save ds:0x3C5C; ds:0xBE5C = 0
 *   if ds:0x6C00 == -1: ds:0x6C00 = ds:0x3C5E (remember where the auction
 *       was entered from)
 *   ds:0x3C62 = 1; ds:0x685E = 0; draw_centred_image3(); load "auction.act"
 *   fn_071EF(1, 0); ds:0x685E = 0; scroll ds:0x3C58 = ds:0x3DEE = 0
 *   install the scene handlers ds:0x97DF..0x97F5
 *   load "blueprnt.pic" (slot 1) and "auction.pic" (slot 0); ds:0x3DEE = 0
 *   fn_08F75(); load brushes chainrtl, auctiona, auctionb, mallet2, sold
 *       (.abt) into ds:0xBA98..0xBAAA
 *   fn_0C596(); ds:0x5858 = 6; ds:0x585A/0x585C = 0
 *   fn_0B73A(10, ds:0x3F60 - 1)   (run the scene)
 *   fn_0172F(scroll, working cash <= 0 ? cash : 1); if result > 0 save the
 *       scroll position ds:0x5852..0x5856
 *   fn_0C5AC()
 *   if ds:0xBE5C == 0 and ds:0x3C5C != 5:
 *       ds:0x6FB6 = 0; auction_removed_proceeds(); if byte ds:0x3E02 == 1:
 *       ds:0x3C5C = ds:0x6C00; fn_27B0F(); ds:0x6C00 = -1
 *   fn_08F75(); fn_0E659(ds:0x3F60 - 1)
 *
 * The name run_auction_scene is inferred from behavior. fn_28DF1 is a
 * one-line shim.
 *
 * src/recomp/fn_28DF1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define GAME_STATE           0x3C5C
#define PREV_STATE           0x3C5E   /* state the auction was entered from (inferred) */
#define SCENE_FLAG_3C62      0x3C62
#define STORE_BUSY           0x685E
#define SCROLL_X             0x3C58
#define SCROLL_TARGET        0x3DEE
#define HANDLER_97DF         0x97DF
#define HANDLER_97E1         0x97E1
#define HANDLER_97E3         0x97E3
#define HANDLER_97E5         0x97E5
#define HANDLER_97E7         0x97E7
#define HANDLER_97E9         0x97E9
#define HANDLER_97EB         0x97EB
#define HANDLER_97ED         0x97ED
#define HANDLER_97EF         0x97EF
#define HANDLER_97F1         0x97F1
#define HANDLER_97F3         0x97F3
#define HANDLER_97F5         0x97F5
#define BRUSH_BA98           0xBA98
#define BRUSH_BA9A           0xBA9A
#define BRUSH_BA9C           0xBA9C
#define BRUSH_BA9E           0xBA9E
#define BRUSH_BAA0           0xBAA0
#define BRUSH_BAA2           0xBAA2
#define BRUSH_BAA4           0xBAA4
#define BRUSH_BAA6           0xBAA6
#define BRUSH_BAA8           0xBAA8
#define BRUSH_BAAA           0xBAAA
#define SCROLL_5858          0x5858
#define SCROLL_POS_LO        0x585A
#define SCROLL_POS_HI        0x585C
#define SCROLL_SAVED_5852    0x5852
#define SCROLL_SAVED_LO      0x5854
#define SCROLL_SAVED_HI      0x5856
#define SCENE_COUNT          0x3F60
#define WORKING_CASH_LO      0xBAD4
#define WORKING_CASH_HI      0xBAD6
#define AUCTION_DONE         0xBE5C   /* nonzero skips the auction settlement (inferred) */
#define AUCTION_RETURN       0x6C00   /* state to return to, -1 = unset (inferred) */
#define AUCTION_6FB6         0x6FB6
#define AUCTION_EXIT_FLAG    0x3E02   /* byte */

/* strings (DGROUP offsets) */
#define STR_AUCTION_ACT      0x6F26   /* "auction.act" */
#define STR_BLUEPRNT_PIC     0x6F32   /* "blueprnt.pic" */
#define STR_AUCTION_PIC      0x6F3F   /* "auction.pic" */
#define STR_CHAINRTL_ABT     0x6F4B   /* "chainrtl.abt" */
#define STR_AUCTIONA_ABT     0x6F58   /* "auctiona.abt" */
#define STR_AUCTIONB_ABT     0x6F65   /* "auctionb.abt" */
#define STR_MALLET2_ABT      0x6F72   /* "mallet2.abt" */
#define STR_SOLD_ABT         0x6F7E   /* "sold.abt" */

/* frame slots */
#define LOCAL_SAVED_STATE    (-0x2)

// Old lifted code, kept for review:
//
// void fn_28DF1(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_28DF1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28DF1_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28DF1_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ds, 0xBE5C, (uint16_t)(0x0)); /* mov word ds:[0xBE5C], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C00), 0xFFFF); /* cmp word ds:[0x6C00], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_28DF1_00002A;  /* jne 0x002A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C00], ax */
// L_fn_28DF1_00002A:;
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C4EE(cpu);                           /* call 0B29:125E */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F26);            /* mov ax, 0x6F26 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x27B0)); /* mov word ds:[0x97E5], 0x27B0 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x563)); /* mov word ds:[0x97E3], 0x563 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x27B0)); /* mov word ds:[0x97ED], 0x27B0 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1100)); /* mov word ds:[0x97EB], 0x1100 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x27B0)); /* mov word ds:[0x97F1], 0x27B0 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF6E)); /* mov word ds:[0x97EF], 0xF6E */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x27B0)); /* mov word ds:[0x97F5], 0x27B0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x126C)); /* mov word ds:[0x97F3], 0x126C */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F32);            /* mov ax, 0x6F32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F3F);            /* mov ax, 0x6F3F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F4B);            /* mov ax, 0x6F4B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F58);            /* mov ax, 0x6F58 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F65);            /* mov ax, 0x6F65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F72);            /* mov ax, 0x6F72 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F7E);            /* mov ax, 0x6F7E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAAA, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAAA], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA8], ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0x6)); /* mov word ds:[0x5858], 0x6 */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
//     if (cc_g(cpu)) goto L_fn_28DF1_000181;   /* jg 0x0181 */
//     if (cc_l(cpu)) goto L_fn_28DF1_000178;   /* jl 0x0178 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x1); /* cmp word ds:[0xBAD4], 0x1 */
//     if (cc_ae(cpu)) goto L_fn_28DF1_000181;  /* jae 0x0181 */
// L_fn_28DF1_000178:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov dx, word ds:[0xBAD6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov ax, word ds:[0xBAD4] */
//     goto L_fn_28DF1_000186;                  /* jmp 0x0186 */
// L_fn_28DF1_000181:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_28DF1_000186:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x585C)); /* push word ds:[0x585C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x585A)); /* push word ds:[0x585A] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_l(cpu)) goto L_fn_28DF1_0001B3;   /* jl 0x01B3 */
//     if (cc_g(cpu)) goto L_fn_28DF1_00019F;   /* jg 0x019F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_be(cpu)) goto L_fn_28DF1_0001B3;  /* jbe 0x01B3 */
// L_fn_28DF1_00019F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5858)); /* mov ax, word ds:[0x5858] */
//     mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
//     mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
//     mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
// L_fn_28DF1_0001B3:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE5C), 0x0); /* cmp word ds:[0xBE5C], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28DF1_0001E7;  /* jne 0x01E7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x5); /* cmp word ds:[0x3C5C], 0x5 */
//     if (cc_e(cpu)) goto L_fn_28DF1_0001E7;   /* je 0x01E7 */
//     mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27B6F(cpu);                           /* call 0xED7E */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x1); /* cmp byte ds:[0x3E02], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_28DF1_0001DD;  /* jne 0x01DD */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6C00)); /* mov ax, word ds:[0x6C00] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
// L_fn_28DF1_0001DD:;
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27B0F(cpu);                           /* call 0xED1E */
//     mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C00], 0xFFFF */
// L_fn_28DF1_0001E7:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void run_auction_scene(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28DF1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    stack_check(cpu, SEG_27B0);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, GAME_STATE)); /* mov ax, word ds:[0x3C5C] */
    set_bp16(cpu, LOCAL_SAVED_STATE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ds, AUCTION_DONE, (uint16_t)(0x0)); /* mov word ds:[0xBE5C], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_RETURN), 0xFFFF); /* cmp word ds:[0x6C00], 0xFFFF */
    if (cc_e(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PREV_STATE)); /* mov ax, word ds:[0x3C5E] */
        mem_write16(cpu, cpu->ds, AUCTION_RETURN, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C00], ax */
    }
    mem_write16(cpu, cpu->ds, SCENE_FLAG_3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, STORE_BUSY, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    far_call(cpu, SEG_27B0, fn_0C4EE);       /* call 0B29:125E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_AUCTION_ACT);            /* mov ax, 0x6F26 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0D885);       /* call 0D88:0005 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_071EF);       /* call 0693:08BF */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, STORE_BUSY, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    mem_write16(cpu, cpu->ds, SCROLL_X, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, HANDLER_97E5, (uint16_t)(0x27B0)); /* mov word ds:[0x97E5], 0x27B0 */
    mem_write16(cpu, cpu->ds, HANDLER_97E3, (uint16_t)(0x563)); /* mov word ds:[0x97E3], 0x563 */
    mem_write16(cpu, cpu->ds, HANDLER_97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, HANDLER_97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, HANDLER_97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, HANDLER_97ED, (uint16_t)(0x27B0)); /* mov word ds:[0x97ED], 0x27B0 */
    mem_write16(cpu, cpu->ds, HANDLER_97EB, (uint16_t)(0x1100)); /* mov word ds:[0x97EB], 0x1100 */
    mem_write16(cpu, cpu->ds, HANDLER_97F1, (uint16_t)(0x27B0)); /* mov word ds:[0x97F1], 0x27B0 */
    mem_write16(cpu, cpu->ds, HANDLER_97EF, (uint16_t)(0xF6E)); /* mov word ds:[0x97EF], 0xF6E */
    mem_write16(cpu, cpu->ds, HANDLER_97F5, (uint16_t)(0x27B0)); /* mov word ds:[0x97F5], 0x27B0 */
    mem_write16(cpu, cpu->ds, HANDLER_97F3, (uint16_t)(0x126C)); /* mov word ds:[0x97F3], 0x126C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_BLUEPRNT_PIC);            /* mov ax, 0x6F32 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0F033);       /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_AUCTION_PIC);            /* mov ax, 0x6F3F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0F033);       /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    far_call(cpu, SEG_27B0, fn_08F75);       /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_CHAINRTL_ABT);            /* mov ax, 0x6F4B */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_AUCTIONA_ABT);            /* mov ax, 0x6F58 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_AUCTIONB_ABT);            /* mov ax, 0x6F65 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_MALLET2_ABT);            /* mov ax, 0x6F72 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_SOLD_ABT);            /* mov ax, 0x6F7E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BAAA, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAAA], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BAA8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA8], ax */
    far_call(cpu, SEG_27B0, fn_0C596);       /* call 0B29:1306 */
    mem_write16(cpu, cpu->ds, SCROLL_5858, (uint16_t)(0x6)); /* mov word ds:[0x5858], 0x6 */
    mem_write16(cpu, cpu->ds, SCROLL_POS_HI, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, SCROLL_POS_LO, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCENE_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0B73A);       /* call 0B29:04AA */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    /* DX:AX = working cash ds:0xBAD4 if it is <= 0 (signed), else 1. */
    if (cc_g(cpu)) {
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    } else if (cc_l(cpu)) {
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov dx, word ds:[0xBAD6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov ax, word ds:[0xBAD4] */
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), 0x1); /* cmp word ds:[0xBAD4], 0x1 */
        if (cc_ae(cpu)) {
            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
            cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
        } else {
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov dx, word ds:[0xBAD6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov ax, word ds:[0xBAD4] */
        }
    }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* push word ds:[0x585C] */
    push16(cpu, mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* push word ds:[0x585A] */
    far_call(cpu, SEG_27B0, fn_0172F);       /* call 0000:172F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    /* If the 32-bit result is > 0, remember the scroll position. */
    if (!cc_l(cpu)) {
        if (cc_g(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_5858)); /* mov ax, word ds:[0x5858] */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* mov ax, word ds:[0x585C] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* mov dx, word ds:[0x585A] */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
        } else {
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_be(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_5858)); /* mov ax, word ds:[0x5858] */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* mov ax, word ds:[0x585C] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* mov dx, word ds:[0x585A] */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
            }
        }
    }
    far_call(cpu, SEG_27B0, fn_0C5AC);       /* call 0B29:131C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_DONE), 0x0); /* cmp word ds:[0xBE5C], 0x0 */
    if (cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, GAME_STATE), 0x5); /* cmp word ds:[0x3C5C], 0x5 */
        if (!cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, AUCTION_6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
            push16(cpu, SEG_27B0);                   /* push cs */
            near_call(cpu, fn_27B6F);            /* call 0xED7E */
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, AUCTION_EXIT_FLAG), 0x1); /* cmp byte ds:[0x3E02], 0x1 */
            if (cc_e(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_RETURN)); /* mov ax, word ds:[0x6C00] */
                mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
            }
            push16(cpu, SEG_27B0);                   /* push cs */
            near_call(cpu, fn_27B0F);            /* call 0xED1E */
            mem_write16(cpu, cpu->ds, AUCTION_RETURN, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C00], 0xFFFF */
        }
    }
    far_call(cpu, SEG_27B0, fn_08F75);       /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCENE_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0E659);       /* call 0D88:0DD9 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_28DF1(CPU *cpu) { run_auction_scene(cpu); }


