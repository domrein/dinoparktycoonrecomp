/*
 * setup_auction_hotspots.c - cleaned body of fn_28A6E (linear 0x28A6E).
 *
 * Far, entry 27B0:0F6E. No arguments. No frame; SI (loop index) is saved.
 * Installed in the auction scene's handler slot ds:0x97EF by
 * run_auction_scene (fn_28DF1). Returns 0.
 *
 *   ds:0x3C69 = 2; ds:0x685E = 0; fn_0BB0B()
 *   for si = 0 .. 9: pen button record ds:0x5B04 + si*0x10 -> fn_0B977;
 *       if pen state ds:0x438E[si*0x14] == -2 (under construction):
 *       fn_0BA53(5000 + si, -1, -1, 0)
 *   for si = 0 .. 6: lot button from ds:0x6C02/0x6C04 (x, y), x + 0x1E,
 *       y 0xB4, id 100 + si -> fn_0B977
 *   layout_bottom_icon_bar(1, 5, 8, 2, -1)
 *   if ds:0x6C42 == 7 or the int32 bid ds:0xBE68 > working cash ds:0xBAD4
 *       (unsigned compare): fn_0BF31(8, 0)
 *   for si = 0 .. 2: ds:0x6C2E[si] = rand() % 20 + 5
 *   fn_1D591(); ds:0xBF2E = 1; ds:0xBF2C = 1; ds:0xBF28 = -1
 *   ds:0xBF26 = rand() % 10 + 1
 *   if ds:0x6BFA == -1: ds:0xBF32 = 0; ds:0xBF30 = 1
 *   fn_27B39(0xB6)
 *   if ds:0x6BFE == -1: ds:0xBEF4 = 0; ds:0x6BFC = 0; ds:0xBEF6 = 0x1E;
 *       fn_2873B()
 *
 * The name setup_auction_hotspots is inferred from behavior. fn_28A6E is a
 * one-line shim.
 *
 * src/recomp/fn_28A6E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define VIEW_MODE            0x3C69   /* hotspot view mode (inferred) */
#define STORE_BUSY           0x685E
#define PEN_BUTTONS          0x5B04   /* 16-byte pen button records (inferred) */
#define PEN_STATE            0x438E   /* pen +0x0A: -2 = under construction (inferred) */
#define LOT_BUTTONS          0x6C02   /* int16 x, y per auction lot button (inferred) */
#define LOTS_TAKEN           0x6C42   /* auction lots taken (inferred) */
#define AUCTION_BID_LO       0xBE68   /* int32 current bid (inferred) */
#define AUCTION_BID_HI       0xBE6A
#define WORKING_CASH_LO      0xBAD4   /* int32 working cash */
#define WORKING_CASH_HI      0xBAD6
#define AUCTION_RAND         0x6C2E   /* int16[3] (inferred) */
#define AUC_BF2E             0xBF2E
#define AUC_BF2C             0xBF2C
#define AUC_BF28             0xBF28
#define AUC_BF26             0xBF26
#define AUCTION_PEN          0x6BFA   /* auction source pen, -1 = none (inferred) */
#define AUC_BF32             0xBF32
#define AUC_BF30             0xBF30
#define AUCTION_SPECIES      0x6BFE   /* auction species, -1 = none (inferred) */
#define AUC_BEF4             0xBEF4
#define AUC_6BFC             0x6BFC
#define AUC_BEF6             0xBEF6

#define PEN_BUTTON_ID0       0x1388   /* first pen button id (5000) */

// Old lifted code, kept for review:
//
// void fn_28A6E(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_28A6E");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2873B_00033F;   /* ja 0x033F */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2873B_00033F:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_0003B3;                  /* jmp 0x03B3 */
// L_fn_2873B_000354:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0C))); /* push word ds:[bx+0x5B0C] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_ne(cpu)) goto L_fn_2873B_0003B2;  /* jne 0x03B2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_2873B_0003B2:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_0003B3:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_000354;   /* jl 0x0354 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_0003F3;                  /* jmp 0x03F3 */
// L_fn_2873B_0003BC:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* mov ax, word ds:[bx+0x6C02] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_0003F3:;
//     flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_0003BC;   /* jl 0x03BC */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
//     if (cc_e(cpu)) goto L_fn_2873B_000430;   /* je 0x0430 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_b(cpu)) goto L_fn_2873B_00043F;   /* jb 0x043F */
//     if (cc_a(cpu)) goto L_fn_2873B_000430;   /* ja 0x0430 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_2873B_00043F;  /* jbe 0x043F */
// L_fn_2873B_000430:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2873B_00043F:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_00045A;                  /* jmp 0x045A */
// L_fn_2873B_000443:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x044C; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_00045A:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_000443;   /* jl 0x0443 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
//     mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(0x1)); /* mov word ds:[0xBF2E], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x047F; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2873B_000499;  /* jne 0x0499 */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
// L_fn_2873B_000499:;
//     cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27B39(cpu);                           /* call 0xF3FE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2873B_0004C1;  /* jne 0x04C1 */
//     mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2873B(cpu);                           /* call 0x0000 */
// L_fn_2873B_0004C1:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void setup_auction_hotspots(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28A6E");
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_27B0);
    mem_write16(cpu, cpu->ds, VIEW_MODE, (uint16_t)(0x2)); /* mov word ds:[VIEW_MODE], 0x2 */
    mem_write16(cpu, cpu->ds, STORE_BUSY, (uint16_t)(0x0)); /* mov word ds:[STORE_BUSY], 0x0 */
    far_call(cpu, SEG_27B0, fn_0BB0B);       /* call 0B29:087B */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Ten pen buttons; a pen under construction (-2) gets its button disabled. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_BUTTONS + 8))); /* push word ds:[bx+PEN_BUTTONS + 8] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_BUTTONS + 6))); /* push word ds:[bx+PEN_BUTTONS + 6] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_BUTTONS + 4))); /* push word ds:[bx+PEN_BUTTONS + 4] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_BUTTONS + 2))); /* push word ds:[bx+PEN_BUTTONS + 2] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_BUTTONS))); /* push word ds:[bx+PEN_BUTTONS] */
        far_call(cpu, SEG_27B0, fn_0B977);       /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE)), 0xFFFE); /* cmp word ds:[bx+PEN_STATE], 0xFFFE */
        if (cc_e(cpu)) {
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_BUTTON_ID0)); /* add ax, PEN_BUTTON_ID0 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_27B0, fn_0BA53);       /* call 0B29:07C3 */
            pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Seven auction lot buttons. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS))); /* mov ax, word ds:[bx+LOT_BUTTONS] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS + 2))); /* push word ds:[bx+LOT_BUTTONS + 2] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOT_BUTTONS))); /* push word ds:[bx+LOT_BUTTONS] */
        far_call(cpu, SEG_27B0, fn_0B977);       /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BCB4);       /* call 0B29:0A24 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    /* Disable icon 8 when all 7 lots are taken or the bid ds:AUCTION_BID_LO exceeds working cash. */
    {
        int disable_icon = 0;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOTS_TAKEN), 0x7); /* cmp word ds:[LOTS_TAKEN], 0x7 */
        if (cc_e(cpu)) {
            disable_icon = 1;
        } else {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_HI)); /* mov ax, word ds:[AUCTION_BID_HI] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_LO)); /* mov dx, word ds:[AUCTION_BID_LO] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp ax, word ds:[WORKING_CASH_HI] */
            if (!cc_b(cpu)) {
                if (cc_a(cpu)) {
                    disable_icon = 1;
                } else {
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp dx, word ds:[WORKING_CASH_LO] */
                    if (!cc_be(cpu)) {
                        disable_icon = 1;
                    }
                }
            }
        }
        if (disable_icon) {
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
            pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Three random values 5..24. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
        cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x044C; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + AUCTION_RAND), (uint16_t)(cpu->dx)); /* mov word ds:[bx+AUCTION_RAND], dx */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    far_call(cpu, SEG_27B0, fn_1D591);       /* call 1D0A:04F1 */
    mem_write16(cpu, cpu->ds, AUC_BF2E, (uint16_t)(0x1)); /* mov word ds:[AUC_BF2E], 0x1 */
    mem_write16(cpu, cpu->ds, AUC_BF2C, (uint16_t)(0x1)); /* mov word ds:[AUC_BF2C], 0x1 */
    mem_write16(cpu, cpu->ds, AUC_BF28, (uint16_t)(0xFFFF)); /* mov word ds:[AUC_BF28], 0xFFFF */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x047F; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
    mem_write16(cpu, cpu->ds, AUC_BF26, (uint16_t)(cpu->dx)); /* mov word ds:[AUC_BF26], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PEN), 0xFFFF); /* cmp word ds:[AUCTION_PEN], 0xFFFF */
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, AUC_BF32, (uint16_t)(0x0)); /* mov word ds:[AUC_BF32], 0x0 */
        mem_write16(cpu, cpu->ds, AUC_BF30, (uint16_t)(0x1)); /* mov word ds:[AUC_BF30], 0x1 */
    }
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27B39);            /* call 0xF3FE */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_SPECIES), 0xFFFF); /* cmp word ds:[AUCTION_SPECIES], 0xFFFF */
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, AUC_BEF4, (uint16_t)(0x0)); /* mov word ds:[AUC_BEF4], 0x0 */
        mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(0x0)); /* mov word ds:[AUC_6BFC], 0x0 */
        mem_write16(cpu, cpu->ds, AUC_BEF6, (uint16_t)(0x1E)); /* mov word ds:[AUC_BEF6], 0x1E */
        push16(cpu, SEG_27B0);                   /* push cs */
        near_call(cpu, fn_2873B);            /* call 0x0000 */
    }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    far_return(cpu);                         /* retf */
}

void fn_28A6E(CPU *cpu) { setup_auction_hotspots(cpu); }


