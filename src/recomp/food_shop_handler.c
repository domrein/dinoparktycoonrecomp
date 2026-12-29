/*
 * food_shop_handler.c - cleaned body of fn_1F773 (linear 0x1F773).
 *
 * Far, entry 1D0A:26D3. Arguments: ss:[bp+6] control id, ss:[bp+8] event
 * type. Frame of 0xA bytes: amount (bp-6, 1 or 5 on auto-repeat), object
 * record pointer (bp-4/bp-2), 32-bit cost (bp-0xA/bp-8). SI and DI saved.
 *
 * Control handler of the food shop (inferred role):
 *   auto-repeat: ds:HELD_BUTTON != 0 and event 0: count down ds:REPEAT_DELAY,
 *       or when it is 0 act on the held button with amount 5
 *   event 1 (press) on 0x67/0x68: ds:REPEAT_DELAY = 0xA, hold the button
 *   event 2 (release): ds:HELD_BUTTON = 0
 *   only event 3 (click) is dispatched otherwise:
 *   1: game state 5
 *   2 (done): warn_cart_overspent(); if nonzero, for each 3x3 stock cell
 *       ds:0x6F94 that is below the saved stock ds:0xB9E4 add the
 *       difference * price to the sale total ds:0x585A; copy saved stock
 *       to stock; add sale total to the month ledger; committed cash =
 *       working cash; game state 1
 *   4 (cancel): confirm_cancel_purchases(); if nonzero game state 1
 *   0x71, 0x72: food page ds:FOOD_PAGE = id - 0x71; fn_1FE28(); fn_1F47F()
 *   0x73..0x76 (jump table): food item ds:FOOD_ITEM = id - 0x74; object
 *       record fn_0BACC(id); position buttons 0x68 and 0x67
 *   0x67 (-): if an item is selected, amount = min(amount, saved - stock);
 *       saved -= amount; cart count ds:0x5C2E -= amount (0: disable icon
 *       2); working cash += price * amount; redraw fn_1FB8B()
 *   0x68 (+): amount = min(amount, 999 - saved); cost = price * amount;
 *       if working cash - cost >= 0: if cart count > working cash then
 *       amount = 1 and cost = price; working cash -= cost; saved += amount;
 *       cart count += amount; enable icon 2; redraw
 *   every event: if byte ds:SHOP_DIRTY redraw; return 0
 *
 * The code after the retf (data and the food shop stock drawing routine)
 * is unreachable and kept verbatim. The name food_shop_handler is inferred
 * from behavior. fn_1F773 is a one-line shim.
 *
 * src/recomp/fn_1F773_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define HELD_BUTTON          0xBA90   /* held +/- button id, 0 = none (inferred) */
#define REPEAT_DELAY         0xBB42   /* auto-repeat delay counter (inferred) */
#define GAME_STATE           0x3C5C
#define FOOD_STOCK           0x6F94   /* int16[3][3] stock */
#define FOOD_SAVED_NEG       0x461C   /* int16[3][3] saved stock at ds:0xB9E4 */
#define FOOD_PRICE           0x5EB9   /* int16[3][3] price */
#define SALE_TOTAL_LO        0x585A
#define SALE_TOTAL_HI        0x585C
#define LEDGER_FOOD_LO_NEG   0x3FC5   /* monthly ledger at ds:0xC03B, low */
#define LEDGER_FOOD_HI_NEG   0x3FC3
#define MONTH                0xCCFE
#define WORKING_CASH_LO      0xBAD4
#define WORKING_CASH_HI      0xBAD6
#define COMMITTED_CASH_LO    0x5C3A
#define COMMITTED_CASH_HI    0x5C3C
#define FOOD_PAGE            0x5EE1
#define FOOD_ITEM            0x5EDF
#define HOVER_X              0xBA4C
#define HOVER_Y              0xBA4E
#define CART_COUNT           0x5C2E
#define SHOP_DIRTY           0x6FC8   /* byte */

#define AMOUNT               (-0x6)
#define OBJ_HI               (-0x2)
#define OBJ_LO               (-0x4)
#define COST_HI              (-0x8)
#define COST_LO              (-0xA)
#define ARG_ID               0x6
#define ARG_EVENT            0x8

// Old lifted code, kept for review:
//
// void fn_1F773(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1F773");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F773_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F773_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0); /* cmp word ds:[0xBA90], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1F773_00003F;   /* je 0x003F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1F773_00003F;  /* jne 0x003F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x0); /* cmp word ds:[0xBB42], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1F773_000032;   /* je 0x0032 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB42] */
//     goto L_fn_1F773_00003F;                  /* jmp 0x003F */
// L_fn_1F773_000032:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA90)); /* mov ax, word ds:[0xBA90] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x5)); /* mov word ss:[bp+-0x6], 0x5 */
//     goto L_fn_1F773_00004E;                  /* jmp 0x004E */
// L_fn_1F773_00003F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1F773_000048;   /* je 0x0048 */
//     goto L_fn_1F773_0003CC;                  /* jmp 0x03CC */
// L_fn_1F773_000048:;
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
// L_fn_1F773_00004E:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x71);         /* cmp bx, 0x71 */
//     if (cc_ne(cpu)) goto L_fn_1F773_000059;  /* jne 0x0059 */
//     goto L_fn_1F773_000187;                  /* jmp 0x0187 */
// L_fn_1F773_000059:;
//     if (cc_g(cpu)) goto L_fn_1F773_000085;   /* jg 0x0085 */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1F773_000063;  /* jne 0x0063 */
//     goto L_fn_1F773_000173;                  /* jmp 0x0173 */
// L_fn_1F773_000063:;
//     if (cc_g(cpu)) goto L_fn_1F773_000072;   /* jg 0x0072 */
//     flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1F773_000097;   /* je 0x0097 */
//     flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1F773_0000A0;   /* je 0x00A0 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000072:;
//     flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
//     if (cc_ne(cpu)) goto L_fn_1F773_00007A;  /* jne 0x007A */
//     goto L_fn_1F773_0001FF;                  /* jmp 0x01FF */
// L_fn_1F773_00007A:;
//     flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
//     if (cc_ne(cpu)) goto L_fn_1F773_000082;  /* jne 0x0082 */
//     goto L_fn_1F773_0002D2;                  /* jmp 0x02D2 */
// L_fn_1F773_000082:;
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000085:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x72)); /* sub bx, 0x72 */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_be(cpu)) goto L_fn_1F773_000090;  /* jbe 0x0090 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000090:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x2AE1)); /* jmp word cs:[bx+0x2AE1] */
//       switch (_t) {
//         case 0x285A: goto L_fn_1F773_000187;
//         case 0x286F: goto L_fn_1F773_00019C;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1F773_000097:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0000A0:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D5B1(cpu);                           /* call 0xDE3E */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1F773_0000AB;  /* jne 0x00AB */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0000AB:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1F773_00012A;                  /* jmp 0x012A */
// L_fn_1F773_0000AF:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1F773_000124;                  /* jmp 0x0124 */
// L_fn_1F773_0000B3:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* cmp ax, word ds:[bx+-0x461C] */
//     if (cc_ge(cpu)) goto L_fn_1F773_000123;  /* jge 0x0123 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* sub ax, word ds:[bx+0x6F94] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5EB9)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+0x5EB9] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->ax))); /* add word ds:[0x585A], ax */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->dx, 16))); /* adc word ds:[0x585C], dx */
// L_fn_1F773_000123:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1F773_000124:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1F773_0000B3;   /* jl 0x00B3 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1F773_00012A:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1F773_0000AF;   /* jl 0x00AF */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC5)), cpu->dx))); /* add word ds:[bx+-0x3FC5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3FC3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3FC3], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000173:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D600(cpu);                           /* call 0xDE8D */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1F773_00017E;  /* jne 0x017E */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_00017E:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000187:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF8F)); /* add ax, 0xFF8F */
//     mem_write16(cpu, cpu->ds, 0x5EE1, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE1], ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FE28(cpu);                           /* call 0x06B5 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1F47F(cpu);                           /* call 0xFD0C */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_00019C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF8C)); /* add ax, 0xFF8C */
//     mem_write16(cpu, cpu->ds, 0x5EDF, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EDF], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ds, 0xBA4C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA4C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA4E], ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA4E)); /* mov ax, word ds:[0xBA4E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA4E)); /* mov ax, word ds:[0xBA4E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0001FF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDF), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F773_000209;  /* jne 0x0209 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000209:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* sub ax, word ds:[bx+0x6F94] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_le(cpu)) goto L_fn_1F773_000241;  /* jle 0x0241 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     goto L_fn_1F773_00026F;                  /* jmp 0x026F */
// L_fn_1F773_000241:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* sub ax, word ds:[bx+0x6F94] */
// L_fn_1F773_00026F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->dx))); /* sub word ds:[bx+-0x461C], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, 0x5C2E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C2E), cpu->ax))); /* sub word ds:[0x5C2E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2E), 0x0); /* cmp word ds:[0x5C2E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1F773_0002A8;  /* jne 0x02A8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1F773_0002A8:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5EB9))); /* mov ax, word ds:[bx+0x5EB9] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FB8B(cpu);                           /* call 0x0418 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0002D2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(0x3E7);             /* mov dx, 0x3E7 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)))); /* sub dx, word ds:[bx+-0x461C] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
//     if (cc_le(cpu)) goto L_fn_1F773_0002F5;  /* jle 0x02F5 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     goto L_fn_1F773_00030E;                  /* jmp 0x030E */
// L_fn_1F773_0002F5:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E7);             /* mov ax, 0x3E7 */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)))); /* sub ax, word ds:[bx+-0x461C] */
// L_fn_1F773_00030E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5EB9))); /* mov ax, word ds:[bx+0x5EB9] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* sub dx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 16)); /* sbb ax, word ss:[bp+-0x8] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_g(cpu)) goto L_fn_1F773_00034E;   /* jg 0x034E */
//     if (cc_ge(cpu)) goto L_fn_1F773_000347;  /* jge 0x0347 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_000347:;
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ae(cpu)) goto L_fn_1F773_00034E;  /* jae 0x034E */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_00034E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2E)); /* mov ax, word ds:[0x5C2E] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
//     if (cc_l(cpu)) goto L_fn_1F773_000383;   /* jl 0x0383 */
//     if (cc_g(cpu)) goto L_fn_1F773_000361;   /* jg 0x0361 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_1F773_000383;  /* jbe 0x0383 */
// L_fn_1F773_000361:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5EB9))); /* mov ax, word ds:[bx+0x5EB9] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_1F773_000383:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->dx))); /* add word ds:[bx+-0x461C], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, 0x5C2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C2E), cpu->ax))); /* add word ds:[0x5C2E], ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FB8B(cpu);                           /* call 0x0418 */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0003CC:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x1); /* cmp word ss:[bp+0x8], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1F773_0003EE;  /* jne 0x03EE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x68); /* cmp word ss:[bp+0x6], 0x68 */
//     if (cc_e(cpu)) goto L_fn_1F773_0003DE;   /* je 0x03DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x67); /* cmp word ss:[bp+0x6], 0x67 */
//     if (cc_ne(cpu)) goto L_fn_1F773_0003FA;  /* jne 0x03FA */
// L_fn_1F773_0003DE:;
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0xA)); /* mov word ds:[0xBB42], 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA90], ax */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
//     goto L_fn_1F773_0003FA;                  /* jmp 0x03FA */
// L_fn_1F773_0003EE:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x2); /* cmp word ss:[bp+0x8], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1F773_0003FA;  /* jne 0x03FA */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
// L_fn_1F773_0003FA:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6FC8), 0x0); /* cmp byte ds:[0x6FC8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1F773_000406;   /* je 0x0406 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FB8B(cpu);                           /* call 0x0418 */
// L_fn_1F773_000406:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x28)), cpu->bl))); /* sub byte ss:[bp+si+0x28], bl */
//     port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x28)), cpu->ch))); /* sub byte ds:[bx+0x28], ch */
//     port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* sub byte ds:[di+-0x75], dl */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F773_00042B;   /* ja 0x042B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F773_00042B:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6153);            /* mov ax, 0x6153 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x0); /* cmp word ds:[0x5EE1], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_1F773_00044F;  /* jge 0x044F */
//     goto L_fn_1F773_00052A;                  /* jmp 0x052A */
// L_fn_1F773_00044F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x2); /* cmp word ds:[0x5EE1], 0x2 */
//     if (cc_le(cpu)) goto L_fn_1F773_000459;  /* jle 0x0459 */
//     goto L_fn_1F773_00052A;                  /* jmp 0x052A */
// L_fn_1F773_000459:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov bx, word ds:[0x5EE1] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5ED7))); /* mov ax, word ds:[bx+0x5ED7] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1F773_000522;                  /* jmp 0x0522 */
// L_fn_1F773_000476:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5ECB)); /* add ax, 0x5ECB */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* push word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1F773_000522:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_ge(cpu)) goto L_fn_1F773_00052A;  /* jge 0x052A */
//     RECOMP_TICK(cpu);
//     goto L_fn_1F773_000476;                  /* jmp 0x0476 */
// L_fn_1F773_00052A:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void food_shop_handler(CPU *cpu)
{
    /* Prologue: frame of 0xA bytes, SI and DI saved, stack check.
     * Arguments: ss:[bp+6] control id, ss:[bp+8] event type. */
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F773");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT), (uint16_t)(0x1)); /* mov word ss:[bp+AMOUNT], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HELD_BUTTON), 0x0); /* cmp word ds:[HELD_BUTTON], 0x0 */
    int repeat_click = 0;
    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x0); /* cmp word ss:[bp+ARG_EVENT], 0x0 */
        if (cc_e(cpu)) {
            /* Auto-repeat while the +/- button is held (event 0). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REPEAT_DELAY), 0x0); /* cmp word ds:[REPEAT_DELAY], 0x0 */
            if (cc_e(cpu)) {
                /* Repeat delay over: act on the held button, 5 units. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, HELD_BUTTON)); /* mov ax, word ds:[HELD_BUTTON] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID), (uint16_t)(cpu->ax)); /* mov word ss:[bp+ARG_ID], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT), (uint16_t)(0x5)); /* mov word ss:[bp+AMOUNT], 0x5 */
                repeat_click = 1;
            } else {
    mem_write16(cpu, cpu->ds, REPEAT_DELAY, dec16(cpu, mem_read16(cpu, cpu->ds, REPEAT_DELAY))); /* dec word ds:[REPEAT_DELAY] */
            }
        }
    }
    int dispatch = repeat_click;
    if (!repeat_click) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x3); /* cmp word ss:[bp+ARG_EVENT], 0x3 */
        if (cc_e(cpu)) {
            /* Click event: clear the held button. */
    mem_write16(cpu, cpu->ds, HELD_BUTTON, (uint16_t)(0x0)); /* mov word ds:[HELD_BUTTON], 0x0 */
            dispatch = 1;
        } else {
            /* Not a click: button press / release tracking. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x1); /* cmp word ss:[bp+ARG_EVENT], 0x1 */
            if (cc_e(cpu)) {
                /* Event 1 (press) on the + (0x68) or - (0x67) button: arm auto-repeat. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID)), 0x68); /* cmp word ss:[bp+ARG_ID], 0x68 */
                if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, REPEAT_DELAY, (uint16_t)(0xA)); /* mov word ds:[REPEAT_DELAY], 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov ax, word ss:[bp+ARG_ID] */
    mem_write16(cpu, cpu->ds, HELD_BUTTON, (uint16_t)(cpu->ax)); /* mov word ds:[HELD_BUTTON], ax */
                } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID)), 0x67); /* cmp word ss:[bp+ARG_ID], 0x67 */
                    if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, REPEAT_DELAY, (uint16_t)(0xA)); /* mov word ds:[REPEAT_DELAY], 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov ax, word ss:[bp+ARG_ID] */
    mem_write16(cpu, cpu->ds, HELD_BUTTON, (uint16_t)(cpu->ax)); /* mov word ds:[HELD_BUTTON], ax */
                    }
                }
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x2); /* cmp word ss:[bp+ARG_EVENT], 0x2 */
                if (cc_e(cpu)) {
                    /* Event 2 (release): stop auto-repeat. */
    mem_write16(cpu, cpu->ds, HELD_BUTTON, (uint16_t)(0x0)); /* mov word ds:[HELD_BUTTON], 0x0 */
                }
            }
        }
    }
    if (dispatch) {
        { extern int tutorial_food_block_click(CPU *cpu, uint16_t id);
          if (tutorial_food_block_click(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID)))) goto tutorial_blocked; }
    /* Dispatch on the control id. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov bx, word ss:[bp+ARG_ID] */
    flags_cmp16(cpu, cpu->bx, 0x71);         /* cmp bx, 0x71 */
    if (cc_e(cpu)) {
        /* Button 0x71: select food category id - 0x71. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov ax, word ss:[bp+ARG_ID] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF8F)); /* add ax, 0xFF8F */
    mem_write16(cpu, cpu->ds, FOOD_PAGE, (uint16_t)(cpu->ax)); /* mov word ds:[FOOD_PAGE], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1FE28);            /* call 0x06B5 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1F47F);            /* call 0xFD0C */
    } else {
        if (cc_g(cpu)) {
            /* Buttons 0x72..0x76 (jump table). */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x72)); /* sub bx, 0x72 */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
            if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x2AE1)); /* jmp word cs:[bx+0x2AE1] */
      switch (_t) {
        case 0x285A:
            /* Button 0x72: select food category id - 0x71. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov ax, word ss:[bp+ARG_ID] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF8F)); /* add ax, 0xFF8F */
    mem_write16(cpu, cpu->ds, FOOD_PAGE, (uint16_t)(cpu->ax)); /* mov word ds:[FOOD_PAGE], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1FE28);            /* call 0x06B5 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1F47F);            /* call 0xFD0C */
            break;
        case 0x286F:
            /* Buttons 0x73..: select food item id - 0x74; place the +/- buttons. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov ax, word ss:[bp+ARG_ID] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF8C)); /* add ax, 0xFF8C */
    mem_write16(cpu, cpu->ds, FOOD_ITEM, (uint16_t)(cpu->ax)); /* mov word ds:[FOOD_ITEM], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* push word ss:[bp+ARG_ID] */
    far_call(cpu, SEG_1D0A, fn_0BACC);       /* call 0B29:083C */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+OBJ_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+OBJ_LO], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OBJ_LO)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + OBJ_LO) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+OBJ_LO] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ds, HOVER_X, (uint16_t)(cpu->ax)); /* mov word ds:[HOVER_X], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ds, HOVER_Y, (uint16_t)(cpu->ax)); /* mov word ds:[HOVER_Y], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, HOVER_Y)); /* mov ax, word ds:[HOVER_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, HOVER_Y)); /* mov ax, word ds:[HOVER_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
            break;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
            }
        } else {
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
            if (cc_e(cpu)) {
                /* Button 4 (cancel): confirm_cancel_purchases(); if confirmed leave. */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1D600);            /* call 0xDE8D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
                }
            } else {
                if (cc_g(cpu)) {
    flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
                    if (cc_e(cpu)) {
                        /* Button 0x67 (-): return up to amount units of the selected item. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_ITEM), 0xFFFF); /* cmp word ds:[FOOD_ITEM], 0xFFFF */
                        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG))); /* mov ax, word ds:[bx+-FOOD_SAVED_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK)))); /* sub ax, word ds:[bx+FOOD_STOCK] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* cmp ax, word ss:[bp+AMOUNT] */
                            if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG))); /* mov ax, word ds:[bx+-FOOD_SAVED_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK)))); /* sub ax, word ds:[bx+FOOD_STOCK] */
                            } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov ax, word ss:[bp+AMOUNT] */
                            }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT), (uint16_t)(cpu->ax)); /* mov word ss:[bp+AMOUNT], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov dx, word ss:[bp+AMOUNT] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG)), cpu->dx))); /* sub word ds:[bx+-FOOD_SAVED_NEG], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov ax, word ss:[bp+AMOUNT] */
    mem_write16(cpu, cpu->ds, CART_COUNT, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, CART_COUNT), cpu->ax))); /* sub word ds:[CART_COUNT], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CART_COUNT), 0x0); /* cmp word ds:[CART_COUNT], 0x0 */
                            if (cc_e(cpu)) {
                                /* Cart empty: disable icon 2. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                            }
                            /* Refund price * amount, redraw. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_PRICE))); /* mov ax, word ds:[bx+FOOD_PRICE] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+AMOUNT] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1FB8B);            /* call 0x0418 */
                        }
                    } else {
    flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
                        if (cc_e(cpu)) {
                            /* Button 0x68 (+): buy up to amount units of the selected item (max 999). */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(0x3E7);             /* mov dx, 0x3E7 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG)))); /* sub dx, word ds:[bx+-FOOD_SAVED_NEG] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* cmp dx, word ss:[bp+AMOUNT] */
                            if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3E7);             /* mov ax, 0x3E7 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG)))); /* sub ax, word ds:[bx+-FOOD_SAVED_NEG] */
                            } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov ax, word ss:[bp+AMOUNT] */
                            }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT), (uint16_t)(cpu->ax)); /* mov word ss:[bp+AMOUNT], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_PRICE))); /* mov ax, word ds:[bx+FOOD_PRICE] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+AMOUNT] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+COST_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COST_LO], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO)))); /* sub dx, word ss:[bp+COST_LO] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI)), 16)); /* sbb ax, word ss:[bp+COST_HI] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                            int affordable;
                            if (cc_g(cpu)) {
                                affordable = 1;
                            } else {
                                if (!cc_ge(cpu)) {
                                    affordable = 0;
                                } else {
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
                                    affordable = cc_ae(cpu);
                                }
                            }
                            if (affordable) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CART_COUNT)); /* mov ax, word ds:[CART_COUNT] */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp dx, word ds:[WORKING_CASH_HI] */
                                int partial;
                                if (cc_l(cpu)) {
                                    partial = 0;
                                } else {
                                    if (cc_g(cpu)) {
                                        partial = 1;
                                    } else {
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp ax, word ds:[WORKING_CASH_LO] */
                                        partial = !cc_be(cpu);
                                    }
                                }
                                if (partial) {
                                    /* Cannot afford the cart: buy a single unit. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT), (uint16_t)(0x1)); /* mov word ss:[bp+AMOUNT], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_PRICE))); /* mov ax, word ds:[bx+FOOD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+COST_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COST_LO], ax */
                                }
                                /* Pay, add to the cart, enable icon 2, redraw. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI))); /* mov ax, word ss:[bp+COST_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO))); /* mov dx, word ss:[bp+COST_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* sub word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* sbb word ds:[WORKING_CASH_HI], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_PAGE)); /* mov ax, word ds:[FOOD_PAGE] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_ITEM)); /* mov dx, word ds:[FOOD_ITEM] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov dx, word ss:[bp+AMOUNT] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG)), cpu->dx))); /* add word ds:[bx+-FOOD_SAVED_NEG], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + AMOUNT))); /* mov ax, word ss:[bp+AMOUNT] */
    mem_write16(cpu, cpu->ds, CART_COUNT, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, CART_COUNT), cpu->ax))); /* add word ds:[CART_COUNT], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1FB8B);            /* call 0x0418 */
                            }
                        }
                    }
                } else {
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
                    if (cc_e(cpu)) {
                        /* Button 1: game state 5. */
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x5)); /* mov word ds:[GAME_STATE], 0x5 */
                    } else {
    flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
                        if (cc_e(cpu)) {
                            /* Button 2 (done): warn_cart_overspent(); if accepted, settle the cart. */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1D5B1);            /* call 0xDE3E */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                            if (!cc_e(cpu)) {
    cpu->di = logic16(cpu, 0); /* xor di, di */
                                /* For each of 3x3 stock cells that grew: sale total += growth * price. */
                                for (;;) {
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
                                    if (!cc_l(cpu)) {
                                        break;
                                    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
                                    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
                                        if (!cc_l(cpu)) {
                                            break;
                                        }
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK))); /* mov ax, word ds:[bx+FOOD_STOCK] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG))); /* cmp ax, word ds:[bx+-FOOD_SAVED_NEG] */
                                        if (!cc_ge(cpu)) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_SAVED_NEG))); /* mov ax, word ds:[bx+-FOOD_SAVED_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK)))); /* sub ax, word ds:[bx+FOOD_STOCK] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_PRICE)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+FOOD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SALE_TOTAL_LO), cpu->ax))); /* add word ds:[SALE_TOTAL_LO], ax */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, SALE_TOTAL_HI), cpu->dx, 16))); /* adc word ds:[SALE_TOTAL_HI], dx */
                                        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                                    }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
                                }
                                /* Copy saved stock to stock, add sale total to the month ledger,
                                 * committed cash = working cash, game state 1. */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(FOOD_STOCK);            /* mov ax, FOOD_STOCK */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SALE_TOTAL_HI)); /* mov ax, word ds:[SALE_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SALE_TOTAL_LO)); /* mov dx, word ds:[SALE_TOTAL_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FOOD_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FOOD_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_FOOD_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FOOD_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FOOD_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_FOOD_HI_NEG], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
                            }
                        }
                    }
                }
            }
        }
    }
    }
    /* Every event: redraw the shop if ds:SHOP_DIRTY. */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, SHOP_DIRTY), 0x0); /* cmp byte ds:[SHOP_DIRTY], 0x0 */
    if (!cc_e(cpu)) {
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_1FB8B);            /* call 0x0418 */
    }
    /* Return 0. */
tutorial_blocked:
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (data and the food shop stock drawing routine), kept verbatim. */

    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x28)), cpu->bl))); /* sub byte ss:[bp+si+0x28], bl */
    port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x28)), cpu->ch))); /* sub byte ds:[bx+0x28], ch */
    port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* sub byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1F773_00042B;   /* ja 0x042B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1F773_00042B:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6153);            /* mov ax, 0x6153 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x0); /* cmp word ds:[0x5EE1], 0x0 */
    if (cc_ge(cpu)) goto L_fn_1F773_00044F;  /* jge 0x044F */
    goto L_fn_1F773_00052A;                  /* jmp 0x052A */
L_fn_1F773_00044F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x2); /* cmp word ds:[0x5EE1], 0x2 */
    if (cc_le(cpu)) goto L_fn_1F773_000459;  /* jle 0x0459 */
    goto L_fn_1F773_00052A;                  /* jmp 0x052A */
L_fn_1F773_000459:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov bx, word ds:[0x5EE1] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5ED7))); /* mov ax, word ds:[bx+0x5ED7] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_1F773_000522;                  /* jmp 0x0522 */
L_fn_1F773_000476:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5ECB)); /* add ax, 0x5ECB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* push word ds:[bx+-0x461C] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1F773_000522:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    if (cc_ge(cpu)) goto L_fn_1F773_00052A;  /* jge 0x052A */
    RECOMP_TICK(cpu);
    goto L_fn_1F773_000476;                  /* jmp 0x0476 */
L_fn_1F773_00052A:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}



void fn_1F773(CPU *cpu) { food_shop_handler(cpu); }
