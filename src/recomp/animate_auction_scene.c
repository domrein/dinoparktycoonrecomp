/*
 * animate_auction_scene.c - cleaned body of fn_28063 (linear 0x28063).
 *
 * Far, entry 37B0:0563. No arguments. Frame of 0x6C bytes: message buffer
 * (bp-0x6C), sprite position (bp-4/bp-2), 32-bit seller proceeds
 * (bp-8/bp-6). SI and DI saved.
 *
 * Per-frame animation of the auction scene (inferred role):
 *   ds:STORE_BUSY != 0: fn_1D11F(); fn_24D83(); return
 *   mouse buttons down: for 3 counters ds:AUCTION_RAND, decrement, reload
 *       with rand % 20 + 5 at 0, draw sprite 0x6C (> 4) or 0x6B (4 or 0)
 *   crowd ds:0xBF28: active -> draw frame 0x46 + n, n++; 0xF: sound;
 *       0x23: reset, ds:0xBF26 = rand % 500; idle: buttons down and
 *       ds:0xBF26-- == 0 starts it
 *   draw pen sprites 0x3E / 0x3F unless AUCTION_PEN is 1 / 3
 *   auctioneer ds:0xBF2E bounces 1..3 by ds:0xBF2C
 *   bidder ds:AUCTION_PEN != -1: pen 7 slides down; others raise/lower
 *   phase ds:0xBEF4:
 *     0 bidding: sounds, bidder sprite, timer ds:0xBEF6--; 0 -> phase 1;
 *       5 -> no report pending: game state 0; else maybe pick bidder pen
 *     1 settlement: delay ds:0xBEF8; rounds ds:0xBEFA; after 3 rounds:
 *       LOTS_TAKEN == 7: pay final bid; phase 2; owned species: pay 90%
 *       of the final bid (10% fee); else next bid message
 *     2 closing: sounds, animation; frame 0x11 and delay over:
 *       LOTS_TAKEN == 7: scroll 0x140, store busy, disable icons,
 *       fn_24DF9(5, name); else setup_auction_scene()
 *   fn_1E440()
 *
 * The name animate_auction_scene is inferred from behavior. fn_28063 is a
 * one-line shim.
 *
 * src/recomp/fn_28063_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "screen.h"

#define STORE_BUSY             0x685E
#define MOUSE_BUTTONS          0x3DFE
#define AUCTION_RAND           0x6C2E
#define AUC_SPRITE_POS_X       0x6C22
#define AUC_SPRITE_POS_Y       0x6C24
#define AUC_BF28               0xBF28
#define AUC_BF26               0xBF26
#define CROWD_POS_X            0x6C1A
#define CROWD_POS_Y            0x6C1C
#define AUCTION_PEN            0x6BFA
#define AUC_BF2E               0xBF2E
#define AUC_BF2C               0xBF2C
#define AUC_BF30               0xBF30
#define AUC_BF32               0xBF32
#define LOT_BUTTONS_X          0x6C02
#define LOT_BUTTONS_Y          0x6C04
#define DG_FONT                0x97F9
#define BIDDER_SPRITE          0x6C34
#define AUC_BEF4               0xBEF4
#define AUC_BEF6               0xBEF6
#define AUC_BEF8               0xBEF8
#define AUC_BEFA               0xBEFA
#define AUC_6BFC               0x6BFC
#define BIDDER_FRAME_BASE      0x6CBC
#define AUC_BE64               0xBE64
#define AUCTION_BID_LO         0xBE68
#define AUCTION_BID_HI         0xBE6A
#define AUCTION_FINAL_BID_LO   0xBE6C
#define AUCTION_FINAL_BID_HI   0xBE6E
#define LOTS_TAKEN             0x6C42
#define AUCTION_6FB6           0x6FB6
#define AUCTION_SPECIES        0x6BFE
#define AUC_BF2A               0xBF2A
#define WORKING_CASH_LO        0xBAD4
#define WORKING_CASH_HI        0xBAD6
#define COMMITTED_CASH_LO      0x5C3A
#define COMMITTED_CASH_HI      0x5C3C
#define SALE_TOTAL_LO          0x585A
#define SALE_TOTAL_HI          0x585C
#define MONTH                  0xCCFE
#define GAME_STATE             0x3C5C
#define SCROLL_X               0x3C58
#define SCROLL_TARGET          0x3DEE
#define SPECIES_NAME_LO        0x453A
#define SPECIES_NAME_HI        0x453C
#define BRUSH_BA98             0xBA98
#define BRUSH_BA9A             0xBA9A
#define BRUSH_BAA4             0xBAA4
#define BRUSH_BAA6             0xBAA6
#define BRUSH_BAA8             0xBAA8
#define BRUSH_BAAA             0xBAAA
#define OWNED_SPECIES_NEG      0x40F0
#define LEDGER_SALE_LO_NEG     0x3B15
#define LEDGER_SALE_HI_NEG     0x3B13
#define SOUND_PTR_HI_NEG       0x4566   /* negative displacement ds:[bx+-0x4566] */
#define SOUND_PTR_LO_NEG       0x4568   /* negative displacement ds:[bx+-0x4568] */
#define SPRITE_Y               (-0x2)
#define SPRITE_X               (-0x4)
#define PROCEEDS_HI            (-0x6)
#define PROCEEDS_LO            (-0x8)
#define MSG_BUF                (-0x6C)

// Old lifted code, kept for review:
//
// void fn_28063(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_28063");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6C)); /* sub sp, 0x6C */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28063_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28063_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_28063_00002A;   /* je 0x002A */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D11F(cpu);                           /* call 1D0A:007F */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24D83(cpu);                           /* call 234B:18D3 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_28063_00002A:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_28063_0000A4;   /* je 0x00A4 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_28063_00009F;                  /* jmp 0x009F */
// L_fn_28063_000035:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6C2E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E))); /* mov ax, word ds:[bx+0x6C2E] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_28063_00005D;  /* jne 0x005D */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0050; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
// L_fn_28063_00005D:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_le(cpu)) goto L_fn_28063_000067;  /* jle 0x0067 */
//     cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
//     goto L_fn_28063_000078;                  /* jmp 0x0078 */
// L_fn_28063_000067:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_e(cpu)) goto L_fn_28063_000070;   /* je 0x0070 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_28063_000075;  /* jne 0x0075 */
// L_fn_28063_000070:;
//     cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
//     goto L_fn_28063_000078;                  /* jmp 0x0078 */
// L_fn_28063_000075:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_28063_000078:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_28063_00009E;   /* je 0x009E */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C24))); /* push word ds:[bx+0x6C24] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C22))); /* push word ds:[bx+0x6C22] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_28063_00009E:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_28063_00009F:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_28063_000035;   /* jl 0x0035 */
// L_fn_28063_0000A4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xFFFF); /* cmp word ds:[0xBF28], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_28063_000103;   /* je 0x0103 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x57);              /* mov ax, 0x57 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF28)); /* mov ax, word ds:[0xBF28] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF28] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xF); /* cmp word ds:[0xBF28], 0xF */
//     if (cc_ne(cpu)) goto L_fn_28063_0000E3;  /* jne 0x00E3 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28063_0000E3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0x23); /* cmp word ds:[0xBF28], 0x23 */
//     if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
//     mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00F9; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
//     goto L_fn_28063_00011B;                  /* jmp 0x011B */
//     goto L_fn_28063_00011B;                  /* jmp 0x011B */
// L_fn_28063_000103:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_28063_00011B;   /* je 0x011B */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF26] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 0x0); /* cmp word ds:[0xBF26], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
//     mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0x0)); /* mov word ds:[0xBF28], 0x0 */
// L_fn_28063_00011B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x1); /* cmp word ds:[0x6BFA], 0x1 */
//     if (cc_e(cpu)) goto L_fn_28063_00013C;   /* je 0x013C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_28063_00013C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x3); /* cmp word ds:[0x6BFA], 0x3 */
//     if (cc_e(cpu)) goto L_fn_28063_00015D;   /* je 0x015D */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x80);              /* mov ax, 0x80 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7A);              /* mov ax, 0x7A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_28063_00015D:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1C)); /* push word ds:[0x6C1C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1A)); /* push word ds:[0x6C1A] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2E)); /* mov ax, word ds:[0xBF2E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x40)); /* add ax, 0x40 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2C)); /* mov ax, word ds:[0xBF2C] */
//     mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), cpu->ax))); /* add word ds:[0xBF2E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x3); /* cmp word ds:[0xBF2E], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_28063_000190;  /* jne 0x0190 */
//     mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF2C], 0xFFFF */
//     goto L_fn_28063_00019D;                  /* jmp 0x019D */
// L_fn_28063_000190:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x1); /* cmp word ds:[0xBF2E], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_28063_00019D;  /* jne 0x019D */
//     mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
// L_fn_28063_00019D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_28063_0001A7;  /* jne 0x01A7 */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
// L_fn_28063_0001A7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
//     if (cc_e(cpu)) goto L_fn_28063_000222;   /* je 0x0222 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C34))); /* mov si, word ds:[bx+0x6C34] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_28063_0001C6;  /* jne 0x01C6 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
//     goto L_fn_28063_0001CA;                  /* jmp 0x01CA */
// L_fn_28063_0001C6:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xBF32))); /* add si, word ds:[0xBF32] */
// L_fn_28063_0001CA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), cpu->ax))); /* add word ds:[0xBF32], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
//     if (cc_l(cpu)) goto L_fn_28063_000206;   /* jl 0x0206 */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF30], 0xFFFF */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
// L_fn_28063_000206:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x0); /* cmp word ds:[0xBF32], 0x0 */
//     if (cc_le(cpu)) goto L_fn_28063_000210;  /* jle 0x0210 */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
// L_fn_28063_000210:;
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
// L_fn_28063_000222:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), cpu->ax))); /* add word ds:[bx+0x6C04], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* cmp dx, word ds:[bx+0x6C04] */
//     if (cc_le(cpu)) goto L_fn_28063_00029F;  /* jle 0x029F */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C04], dx */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27ECA(cpu);                           /* call 0xFE67 */
//     goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
// L_fn_28063_00029F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), 0xC8); /* cmp word ds:[bx+0x6C04], 0xC8 */
//     if (cc_l(cpu)) goto L_fn_28063_0002C1;   /* jl 0x02C1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(0xC8)); /* mov word ds:[bx+0x6C04], 0xC8 */
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
// L_fn_28063_0002C1:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBEF4)); /* mov ax, word ds:[0xBEF4] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_28063_0002DB;   /* je 0x02DB */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_28063_0002D0;  /* jne 0x02D0 */
//     goto L_fn_28063_00041C;                  /* jmp 0x041C */
// L_fn_28063_0002D0:;
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_28063_0002D8;  /* jne 0x02D8 */
//     goto L_fn_28063_0005C9;                  /* jmp 0x05C9 */
// L_fn_28063_0002D8:;
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0002DB:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_28063_000308;  /* jne 0x0308 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566))); /* push word ds:[bx+-0x4566] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568))); /* push word ds:[bx+-0x4568] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28063_000308:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_28063_000323;  /* jne 0x0323 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x031A; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x12)); /* add dx, 0x12 */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     goto L_fn_28063_000332;                  /* jmp 0x0332 */
// L_fn_28063_000323:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov bx, word ds:[0x6BFC] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CBC))); /* mov al, byte ds:[bx+0x6CBC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_28063_000332:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27D79(cpu);                           /* call 0xFD16 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x14); /* cmp word ds:[0x6BFC], 0x14 */
//     if (cc_ne(cpu)) goto L_fn_28063_000383;  /* jne 0x0383 */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
// L_fn_28063_000383:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x0); /* cmp word ds:[0xBEF6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_0003AD;  /* jne 0x03AD */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x1)); /* mov word ds:[0xBEF4], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x0)); /* mov word ds:[0xBEF8], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(0x0)); /* mov word ds:[0xBEFA], 0x0 */
//     goto L_fn_28063_000408;                  /* jmp 0x0408 */
// L_fn_28063_0003AD:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x5); /* cmp word ds:[0xBEF6], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_0003C4;  /* jne 0x03C4 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0003C4:;
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27E7E(cpu);                           /* call 0xFE1B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE64), 0x0); /* cmp word ds:[0xBE64], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_0003E2;  /* jne 0x03E2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
//     if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
//     if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
// L_fn_28063_0003E2:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03EB; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6C42)); /* cmp ax, word ds:[0x6C42] */
//     if (cc_ne(cpu)) goto L_fn_28063_000402;  /* jne 0x0402 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03FC; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
// L_fn_28063_000402:;
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
// L_fn_28063_000408:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
//     if (cc_e(cpu)) goto L_fn_28063_000412;   /* je 0x0412 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_000412:;
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27ECA(cpu);                           /* call 0xFE67 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_00041C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov ax, word ds:[0x6BFC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27D79(cpu);                           /* call 0xFD16 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_28063_000470;  /* jne 0x0470 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27ECA(cpu);                           /* call 0xFE67 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_000470:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_28063_00047A;   /* je 0x047A */
//     goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
// L_fn_28063_00047A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_28063_000484;   /* je 0x0484 */
//     goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
// L_fn_28063_000484:;
//     mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBEFA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x3); /* cmp word ds:[0xBEFA], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_28063_000498;  /* jge 0x0498 */
//     goto L_fn_28063_00056F;                  /* jmp 0x056F */
// L_fn_28063_000498:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_28063_0004E8;  /* jne 0x04E8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* sub dx, word ds:[0xBE6C] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* sbb ax, word ds:[0xBE6E] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* add dx, word ds:[0xBE6C] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* adc ax, word ds:[0xBE6E] */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(cpu->ax)); /* mov word ds:[0x585C], ax */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(cpu->dx)); /* mov word ds:[0x585A], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28063_0004E8:;
//     mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x2)); /* mov word ds:[0xBEF4], 0x2 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_28025(cpu);                           /* call 0xFFC2 */
//     mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov bx, word ds:[0x6BFE] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0)), 0x0); /* cmp byte ds:[bx+-0x40F0], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_00050C;  /* jne 0x050C */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_00050C:;
//     /* Auction seller cash settlement: pays out 90% of final bid (amount * 90 / 100,
//      * 10% auction fee) into the 32-bit cash long at ds:0xBAD4 (low) / ds:0xBAD6 (high),
//      * mirrored to ds:0x5C3A/0x5C3C and the quarter ledger slot. */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x40F0], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6E)); /* mov cx, word ds:[0xBE6E] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6C)); /* mov bx, word ds:[0xBE6C] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15)), cpu->dx))); /* add word ds:[bx+-0x3B15], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13)), cpu->ax, 16))); /* adc word ds:[bx+-0x3B13], ax */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_00056F:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0578; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFC], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x1); /* cmp word ds:[0xBEFA], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_28063_00058C;  /* jne 0x058C */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x6EFE);            /* mov ax, 0x6EFE */
//     goto L_fn_28063_000591;                  /* jmp 0x0591 */
// L_fn_28063_00058C:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x6F06);            /* mov ax, 0x6F06 */
// L_fn_28063_000591:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6EF6);            /* mov ax, 0x6EF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27C84(cpu);                           /* call 0xFC21 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0005BF:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0005C9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x0); /* cmp word ds:[0x6BFC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_0005E0;  /* jne 0x05E0 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28063_0005E0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x5); /* cmp word ds:[0x6BFC], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_28063_0005F7;  /* jne 0x05F7 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28063_0005F7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x7); /* cmp word ds:[0x6BFC], 0x7 */
//     if (cc_ge(cpu)) goto L_fn_28063_00060A;  /* jge 0x060A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xF0)); /* mov word ss:[bp+-0x2], 0xF0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x35)); /* mov word ss:[bp+-0x4], 0x35 */
//     goto L_fn_28063_000614;                  /* jmp 0x0614 */
// L_fn_28063_00060A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xE8)); /* mov word ss:[bp+-0x2], 0xE8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x34)); /* mov word ss:[bp+-0x4], 0x34 */
// L_fn_28063_000614:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC)); /* push word ds:[0x6BFC] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEA);              /* mov ax, 0xEA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x11); /* cmp word ds:[0x6BFC], 0x11 */
//     if (cc_ne(cpu)) goto L_fn_28063_0006C7;  /* jne 0x06C7 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_28063_0006CD;  /* jne 0x06CD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_28063_0006BE;  /* jne 0x06BE */
//     cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
//     mem_write16(cpu, cpu->ds, 0xBF2A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF2A], ax */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24DF9(cpu);                           /* call 234B:1949 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0006BE:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2873B(cpu);                           /* call 0x06D8 */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0006C7:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
//     goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
// L_fn_28063_0006CD:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E440(cpu);                           /* call 1D0A:13A0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void animate_auction_scene(CPU *cpu)
{
    /* Prologue: frame of 0x6C bytes (message buffer bp-0x6C), SI and DI
     * saved, stack check. */
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28063");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6C)); /* sub sp, 0x6C */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_27B0);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
    if (!cc_e(cpu)) {
        /* Sell mode (ds:STORE_BUSY): fn_1D11F(); fn_24D83(); return. */
    far_call(cpu, SEG_27B0, fn_1D11F);       /* call 1D0A:007F */
    far_call(cpu, SEG_27B0, fn_24D83);       /* call 234B:18D3 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
        return;
    }
    /* Mouse buttons down: animate the three random counters ds:AUCTION_RAND. */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, MOUSE_BUTTONS), 0x0); /* cmp byte ds:[MOUSE_BUTTONS], 0x0 */
    if (!cc_e(cpu)) {
    cpu->di = logic16(cpu, 0); /* xor di, di */
        for (;;) {
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
            if (!cc_l(cpu)) {
                break;
            }
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUCTION_RAND), dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUCTION_RAND)))); /* dec word ds:[bx+AUCTION_RAND] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUCTION_RAND))); /* mov ax, word ds:[bx+AUCTION_RAND] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
            if (cc_e(cpu)) {
                /* Counter reached 0: reload with rand % 20 + 5. */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0050; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUCTION_RAND), (uint16_t)(cpu->dx)); /* mov word ds:[bx+AUCTION_RAND], dx */
            }
            /* Sprite: > 4 -> 0x6C; 4 or 0 -> 0x6B; otherwise none (-1). */
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
            if (!cc_le(cpu)) {
    cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
            } else {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
                if (cc_e(cpu)) {
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
                } else {
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
                    if (cc_e(cpu)) {
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
                    } else {
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
                    }
                }
            }
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
            if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUC_SPRITE_POS_Y))); /* push word ds:[bx+AUC_SPRITE_POS_Y] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUC_SPRITE_POS_X))); /* push word ds:[bx+AUC_SPRITE_POS_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
            }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
        }
    }
    /* Crowd animation ds:AUC_BF28. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF28), 0xFFFF); /* cmp word ds:[AUC_BF28], 0xFFFF */
    if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x57);              /* mov ax, 0x57 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BF28)); /* mov ax, word ds:[AUC_BF28] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, AUC_BF28, inc16(cpu, mem_read16(cpu, cpu->ds, AUC_BF28))); /* inc word ds:[AUC_BF28] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF28), 0xF); /* cmp word ds:[AUC_BF28], 0xF */
        if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BA9A)); /* push word ds:[BRUSH_BA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BA98)); /* push word ds:[BRUSH_BA98] */
    far_call(cpu, SEG_27B0, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF28), 0x23); /* cmp word ds:[AUC_BF28], 0x23 */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BF28, (uint16_t)(0xFFFF)); /* mov word ds:[AUC_BF28], 0xFFFF */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00F9; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, AUC_BF26, (uint16_t)(cpu->dx)); /* mov word ds:[AUC_BF26], dx */
        }
    } else {
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, MOUSE_BUTTONS), 0x0); /* cmp byte ds:[MOUSE_BUTTONS], 0x0 */
        if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BF26, dec16(cpu, mem_read16(cpu, cpu->ds, AUC_BF26))); /* dec word ds:[AUC_BF26] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF26), 0x0); /* cmp word ds:[AUC_BF26], 0x0 */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BF28, (uint16_t)(0x0)); /* mov word ds:[AUC_BF28], 0x0 */
            }
        }
    }
    /* Draw the pen sprites unless the pen is the active bidder. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0x1); /* cmp word ds:[AUCTION_PEN], 0x1 */
    if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0x3); /* cmp word ds:[AUCTION_PEN], 0x3 */
    if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x80);              /* mov ax, 0x80 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7A);              /* mov ax, 0x7A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    }
    /* Auctioneer animation ds:AUC_BF2E, bouncing between 1 and 3. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, CROWD_POS_Y)); /* push word ds:[CROWD_POS_Y] */
    push16(cpu, mem_read16(cpu, cpu->ds, CROWD_POS_X)); /* push word ds:[CROWD_POS_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BF2E)); /* mov ax, word ds:[AUC_BF2E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x40)); /* add ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BF2C)); /* mov ax, word ds:[AUC_BF2C] */
    mem_write16(cpu, cpu->ds, AUC_BF2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, AUC_BF2E), cpu->ax))); /* add word ds:[AUC_BF2E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF2E), 0x3); /* cmp word ds:[AUC_BF2E], 0x3 */
    if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BF2C, (uint16_t)(0xFFFF)); /* mov word ds:[AUC_BF2C], 0xFFFF */
    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF2E), 0x1); /* cmp word ds:[AUC_BF2E], 0x1 */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BF2C, (uint16_t)(0x1)); /* mov word ds:[AUC_BF2C], 0x1 */
        }
    }
    /* Bidder animation, unless no pen is bidding (ds:AUCTION_PEN == -1). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0xFFFF); /* cmp word ds:[AUCTION_PEN], 0xFFFF */
    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0x7); /* cmp word ds:[AUCTION_PEN], 0x7 */
        if (cc_e(cpu)) {
            /* Pen 7: slide the lot sprite down. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y))); /* push word ds:[bx+LOT_BUTTONS_Y] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_X))); /* push word ds:[bx+LOT_BUTTONS_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BF30)); /* mov ax, word ds:[AUC_BF30] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y)), cpu->ax))); /* add word ds:[bx+LOT_BUTTONS_Y], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y))); /* cmp dx, word ds:[bx+LOT_BUTTONS_Y] */
            if (cc_le(cpu)) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y)), 0xC8); /* cmp word ds:[bx+LOT_BUTTONS_Y], 0xC8 */
                if (!cc_l(cpu)) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y), (uint16_t)(0xC8)); /* mov word ds:[bx+LOT_BUTTONS_Y], 0xC8 */
    mem_write16(cpu, cpu->ds, AUCTION_PEN, (uint16_t)(0xFFFF)); /* mov word ds:[AUCTION_PEN], 0xFFFF */
                }
            } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_FONT)); /* mov bx, word ds:[DG_FONT] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y), (uint16_t)(cpu->dx)); /* mov word ds:[bx+LOT_BUTTONS_Y], dx */
    mem_write16(cpu, cpu->ds, AUC_BF30, (uint16_t)(0x1)); /* mov word ds:[AUC_BF30], 0x1 */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27ECA);            /* call 0xFE67 */
            }
        } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BIDDER_SPRITE))); /* mov si, word ds:[bx+BIDDER_SPRITE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (cc_ne(cpu)) {
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, AUC_BF32))); /* add si, word ds:[AUC_BF32] */
            } else {
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
            }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_Y))); /* push word ds:[bx+LOT_BUTTONS_Y] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov bx, word ds:[AUCTION_PEN] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS_X))); /* push word ds:[bx+LOT_BUTTONS_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BF30)); /* mov ax, word ds:[AUC_BF30] */
    mem_write16(cpu, cpu->ds, AUC_BF32, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, AUC_BF32), cpu->ax))); /* add word ds:[AUC_BF32], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF32), 0x4); /* cmp word ds:[AUC_BF32], 0x4 */
            if (cc_l(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF32), 0x0); /* cmp word ds:[AUC_BF32], 0x0 */
                if (cc_le(cpu)) {
                    /* Animation finished going back: clear the bidding pen. */
    mem_write16(cpu, cpu->ds, AUCTION_PEN, (uint16_t)(0xFFFF)); /* mov word ds:[AUCTION_PEN], 0xFFFF */
    mem_write16(cpu, cpu->ds, AUC_BF32, (uint16_t)(0x0)); /* mov word ds:[AUC_BF32], 0x0 */
                }
            } else {
                /* Fully raised. */
    mem_write16(cpu, cpu->ds, AUC_BF30, (uint16_t)(0xFFFF)); /* mov word ds:[AUC_BF30], 0xFFFF */
            }
        }
    }
    /* Auction phase ds:AUC_BEF4. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_BEF4)); /* mov ax, word ds:[AUC_BEF4] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) {
        /* Phase 0: bidding. */
    far_call(cpu, SEG_27B0, fn_09054);       /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) {
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SOUND_PTR_HI_NEG))); /* push word ds:[bx+SOUND_PTR_HI_NEG] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SOUND_PTR_LO_NEG))); /* push word ds:[bx+SOUND_PTR_LO_NEG] */
    far_call(cpu, SEG_27B0, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (!cc_e(cpu)) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_6BFC)); /* mov bx, word ds:[AUC_6BFC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + BIDDER_FRAME_BASE))); /* mov al, byte ds:[bx+BIDDER_FRAME_BASE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        } else {
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x031A; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x12)); /* add dx, 0x12 */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
        }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27D79);            /* call 0xFD16 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, AUC_6BFC, inc16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC))); /* inc word ds:[AUC_6BFC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC), 0x14); /* cmp word ds:[AUC_6BFC], 0x14 */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(0x0)); /* mov word ds:[AUC_6BFC], 0x0 */
        }
    mem_write16(cpu, cpu->ds, AUC_BEF6, dec16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF6))); /* dec word ds:[AUC_BEF6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF6), 0x0); /* cmp word ds:[AUC_BEF6], 0x0 */
        if (cc_e(cpu)) {
            /* Timer expired: next phase. */
    far_call(cpu, SEG_27B0, fn_08C17);       /* call 0862:05F7 */
    mem_write16(cpu, cpu->ds, AUC_BEF4, (uint16_t)(0x1)); /* mov word ds:[AUC_BEF4], 0x1 */
    mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(0x0)); /* mov word ds:[AUC_6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, AUC_BEF8, (uint16_t)(0x0)); /* mov word ds:[AUC_BEF8], 0x0 */
    mem_write16(cpu, cpu->ds, AUC_BEFA, (uint16_t)(0x0)); /* mov word ds:[AUC_BEFA], 0x0 */
        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF6), 0x5); /* cmp word ds:[AUC_BEF6], 0x5 */
            if (cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_6FB6), 0x0); /* cmp word ds:[AUCTION_6FB6], 0x0 */
                if (cc_e(cpu)) {
                    /* No report pending: leave to game state 0. */
    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x0)); /* mov word ds:[GAME_STATE], 0x0 */
                } else {
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27E7E);            /* call 0xFE1B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BE64), 0x0); /* cmp word ds:[AUC_BE64], 0x0 */
                    int pick_bidder;
                    if (!cc_e(cpu)) {
                        pick_bidder = 1;
                    } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_HI)); /* mov ax, word ds:[AUCTION_BID_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_LO)); /* mov dx, word ds:[AUCTION_BID_LO] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_HI)); /* cmp ax, word ds:[AUCTION_FINAL_BID_HI] */
                        if (cc_ne(cpu)) {
                            pick_bidder = 0;
                        } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_LO)); /* cmp dx, word ds:[AUCTION_FINAL_BID_LO] */
                            pick_bidder = cc_e(cpu);
                        }
                    }
                    if (pick_bidder) {
                        /* Pick a random bidding pen, not LOTS_TAKEN. */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03EB; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, AUCTION_PEN, (uint16_t)(cpu->dx)); /* mov word ds:[AUCTION_PEN], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_PEN)); /* mov ax, word ds:[AUCTION_PEN] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LOTS_TAKEN)); /* cmp ax, word ds:[LOTS_TAKEN] */
                        if (cc_e(cpu)) {
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03FC; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, AUCTION_PEN, (uint16_t)(cpu->dx)); /* mov word ds:[AUCTION_PEN], dx */
                        }
    mem_write16(cpu, cpu->ds, AUC_BF30, (uint16_t)(0x1)); /* mov word ds:[AUC_BF30], 0x1 */
                    }
                }
            }
        }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF32), 0x4); /* cmp word ds:[AUC_BF32], 0x4 */
        if (cc_e(cpu)) {
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27ECA);            /* call 0xFE67 */
        }
    } else {
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            /* Phase 1: sold / bid settlement. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUC_6BFC)); /* mov ax, word ds:[AUC_6BFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27D79);            /* call 0xFD16 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BF32), 0x4); /* cmp word ds:[AUC_BF32], 0x4 */
            if (cc_e(cpu)) {
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27ECA);            /* call 0xFE67 */
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF8), 0x0); /* cmp word ds:[AUC_BEF8], 0x0 */
                if (cc_e(cpu) && (flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0xFFFF), cc_e(cpu))) {
    mem_write16(cpu, cpu->ds, AUC_BEF8, (uint16_t)(0x14)); /* mov word ds:[AUC_BEF8], 0x14 */
    mem_write16(cpu, cpu->ds, AUC_BEFA, inc16(cpu, mem_read16(cpu, cpu->ds, AUC_BEFA))); /* inc word ds:[AUC_BEFA] */
                        /* Delay 0x14, next round. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEFA), 0x3); /* cmp word ds:[AUC_BEFA], 0x3 */
                        if (cc_ge(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOTS_TAKEN), 0x7); /* cmp word ds:[LOTS_TAKEN], 0x7 */
                            if (cc_e(cpu)) {
                                /* Player bought the lot: pay the final bid, add it to the sale
                                 * total, committed cash = working cash, disable icon 2. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_LO))); /* sub dx, word ds:[AUCTION_FINAL_BID_LO] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_HI), 16)); /* sbb ax, word ds:[AUCTION_FINAL_BID_HI] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[WORKING_CASH_LO], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SALE_TOTAL_HI)); /* mov ax, word ds:[SALE_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SALE_TOTAL_LO)); /* mov dx, word ds:[SALE_TOTAL_LO] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_LO))); /* add dx, word ds:[AUCTION_FINAL_BID_LO] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_HI), 16)); /* adc ax, word ds:[AUCTION_FINAL_BID_HI] */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_HI, (uint16_t)(cpu->ax)); /* mov word ds:[SALE_TOTAL_HI], ax */
    mem_write16(cpu, cpu->ds, SALE_TOTAL_LO, (uint16_t)(cpu->dx)); /* mov word ds:[SALE_TOTAL_LO], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[COMMITTED_CASH_LO], dx */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                            }
                            /* Phase 2, delay 0x14, frame 0. */
    mem_write16(cpu, cpu->ds, AUC_BEF4, (uint16_t)(0x2)); /* mov word ds:[AUC_BEF4], 0x2 */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_28025);            /* call 0xFFC2 */
    mem_write16(cpu, cpu->ds, AUC_BEF8, (uint16_t)(0x14)); /* mov word ds:[AUC_BEF8], 0x14 */
    mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(0x0)); /* mov word ds:[AUC_6BFC], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov bx, word ds:[AUCTION_SPECIES] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - OWNED_SPECIES_NEG)), 0x0); /* cmp byte ds:[bx+-OWNED_SPECIES_NEG], 0x0 */
                            if (!cc_e(cpu)) {
                                /* Auction seller cash settlement: pay 90% of the final bid
                                 * (10% auction fee) into working cash, mirrored to committed
                                 * cash and the month's ledger. */
    /* Auction seller cash settlement: pays out 90% of final bid (amount * 90 / 100,
     * 10% auction fee) into the 32-bit cash long at ds:WORKING_CASH_LO (low) / ds:WORKING_CASH_HI (high),
     * mirrored to ds:COMMITTED_CASH_LO/COMMITTED_CASH_HI and the quarter ledger slot. */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - OWNED_SPECIES_NEG), (uint8_t)(0x0)); /* mov byte ds:[bx+-OWNED_SPECIES_NEG], 0x0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_HI)); /* mov cx, word ds:[AUCTION_FINAL_BID_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_LO)); /* mov bx, word ds:[AUCTION_FINAL_BID_LO] */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
    far_call(cpu, SEG_27B0, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+PROCEEDS_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PROCEEDS_LO], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_HI))); /* mov ax, word ss:[bp+PROCEEDS_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_LO))); /* mov dx, word ss:[bp+PROCEEDS_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* add word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* adc word ds:[WORKING_CASH_HI], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[COMMITTED_CASH_LO], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_HI))); /* mov ax, word ss:[bp+PROCEEDS_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROCEEDS_LO))); /* mov dx, word ss:[bp+PROCEEDS_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SALE_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SALE_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_SALE_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SALE_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SALE_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_SALE_HI_NEG], ax */
                            }
                        } else {
                            /* Next bid message. */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0578; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(cpu->dx)); /* mov word ds:[AUC_6BFC], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEFA), 0x1); /* cmp word ds:[AUC_BEFA], 0x1 */
                            if (cc_e(cpu)) {
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6EFE);            /* mov ax, 0x6EFE */
                            } else {
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6F06);            /* mov ax, 0x6F06 */
                            }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_HI)); /* push word ds:[AUCTION_FINAL_BID_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, AUCTION_FINAL_BID_LO)); /* push word ds:[AUCTION_FINAL_BID_LO] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6EF6);            /* mov ax, 0x6EF6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0x10);                          /* add sp, 0x10 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27C84);            /* call 0xFC21 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                        }
                } else {
                    /* Count down the delay. */
    mem_write16(cpu, cpu->ds, AUC_BEF8, dec16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF8))); /* dec word ds:[AUC_BEF8] */
                }
            }
        } else {
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
            if (cc_e(cpu)) {
                /* Phase 2: closing animation. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC), 0x0); /* cmp word ds:[AUC_6BFC], 0x0 */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BAAA)); /* push word ds:[BRUSH_BAAA] */
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BAA8)); /* push word ds:[BRUSH_BAA8] */
    far_call(cpu, SEG_27B0, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC), 0x5); /* cmp word ds:[AUC_6BFC], 0x5 */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BAA6)); /* push word ds:[BRUSH_BAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, BRUSH_BAA4)); /* push word ds:[BRUSH_BAA4] */
    far_call(cpu, SEG_27B0, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC), 0x7); /* cmp word ds:[AUC_6BFC], 0x7 */
                if (cc_ge(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_Y), (uint16_t)(0xE8)); /* mov word ss:[bp+SPRITE_Y], 0xE8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_X), (uint16_t)(0x34)); /* mov word ss:[bp+SPRITE_X], 0x34 */
                } else {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_Y), (uint16_t)(0xF0)); /* mov word ss:[bp+SPRITE_Y], 0xF0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_X), (uint16_t)(0x35)); /* mov word ss:[bp+SPRITE_X], 0x35 */
                }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_X))); /* push word ss:[bp+SPRITE_X] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPRITE_Y))); /* push word ss:[bp+SPRITE_Y] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC)); /* push word ds:[AUC_6BFC] */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEA);              /* mov ax, 0xEA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC), 0x11); /* cmp word ds:[AUC_6BFC], 0x11 */
                if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUC_BEF8, dec16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF8))); /* dec word ds:[AUC_BEF8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUC_BEF8), 0x0); /* cmp word ds:[AUC_BEF8], 0x0 */
                    if (cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOTS_TAKEN), 0x7); /* cmp word ds:[LOTS_TAKEN], 0x7 */
                        if (cc_e(cpu)) {
                            /* Sold to the player from the land screen: return there. */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, SCROLL_X, (uint16_t)(cpu->ax)); /* mov word ds:[SCROLL_X], ax */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(cpu->ax)); /* mov word ds:[SCROLL_TARGET], ax */
    mem_write16(cpu, cpu->ds, STORE_BUSY, (uint16_t)(0x1)); /* mov word ds:[STORE_BUSY], 0x1 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov ax, word ds:[AUCTION_SPECIES] */
    mem_write16(cpu, cpu->ds, AUC_BF2A, (uint16_t)(cpu->ax)); /* mov word ds:[AUC_BF2A], ax */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* push word ds:[bx+SPECIES_NAME_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* push word ds:[bx+SPECIES_NAME_LO] */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_24DF9);       /* call 234B:1949 */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
                        } else {
                            /* Start the next auction. */
    /* nop */                                /* nop */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_2873B);            /* call 0x06D8 */
                        }
                    }
                } else {
    mem_write16(cpu, cpu->ds, AUC_6BFC, inc16(cpu, mem_read16(cpu, cpu->ds, AUC_6BFC))); /* inc word ds:[AUC_6BFC] */
                }
            }
        }
    }
    /* End of frame: fn_1E440(). */
    far_call(cpu, SEG_27B0, fn_1E440);       /* call 1D0A:13A0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}




void fn_28063(CPU *cpu) { animate_auction_scene(cpu); }
