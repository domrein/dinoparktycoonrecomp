/*
 * setup_auction_scene.c - cleaned body of fn_2873B (linear 0x2873B).
 *
 * Far, entry 27B0:0C3B. No arguments. Frame of 0xCE bytes: local species
 * flag array (bp-0xCE), message buffer (bp-0xA6), picked species list
 * (bp-0x10), 32-bit species count (bp-8/bp-6) and a species name far
 * pointer (bp-4/bp-2). SI and DI saved.
 *
 * Sets up one auction (called from the auction screen, inferred role):
 *   ds:AUCTION_PEN = -1; clear the species flags; mark species kept in pens
 *   count the marked species; ds:AUCTION_PRICE =
 *       7500 * (2000 - count * 100) / 100 + 25
 *   count candidates: not owned ds:0xBF10[si], fn_25019(si) != 0 and not
 *       auctioned ds:0xBEFC[si]; at most ds:AUCTIONS_LEFT; draw that many
 *       with fn_2D79A into the list and put them in the pool (fn_2D772);
 *       put every owned species in the pool
 *   timer ds:0xBEF6 = 0x1E, phase ds:0xBEF4 = 0, ds:0x6BFC = 0,
 *       ds:AUCTIONS_LEFT--
 *   if fn_2D808() != 0 and the picked ds:AUCTION_SPECIES is in range:
 *       mark it auctioned; starting bid ds:0xBE60 = price * (rand % 50 + 75) / 100;
 *       current bid ds:AUCTION_BID = price / 2, copied to ds:0xBE6C;
 *       format the message; icon 8 enabled if current bid < working cash;
 *       enable icons 5 and 1
 *   else message string 1, disable icon 1, fn_28025(), ds:0x6FB6 = 0,
 *       timer 0x32
 *   show the message (fn_27C84)
 *
 * The code after the retf (the auction screen setup routine) is
 * unreachable and kept verbatim. The name setup_auction_scene is inferred
 * from behavior. fn_2873B is a one-line shim.
 *
 * src/recomp/fn_2873B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define AUCTION_PEN           0x6BFA   /* auction source pen, -1 = none (inferred) */
#define AUCTION_SPECIES       0x6BFE   /* auction species, -1 = none (inferred) */
#define AUC_6BFC              0x6BFC
#define AUCTION_6FB6          0x6FB6
#define AUC_BEF4              0xBEF4
#define AUC_BEF6              0xBEF6
#define AUCTIONS_LEFT         0xBF24   /* caps the candidate count (inferred) */
#define AUC_BF26              0xBF26
#define AUC_BF28              0xBF28
#define AUC_BF2C              0xBF2C
#define AUC_BF2E              0xBF2E
#define AUC_BF30              0xBF30
#define AUC_BF32              0xBF32
#define PEN_COUNT             0x444C   /* number of pen records */
#define SPECIES_COUNT         0x4742
#define PEN_SPECIES           0x4392   /* pen[i] + 0x0E, stride 0x14 */
#define OWNED_SPECIES_NEG     0x40F0   /* byte ds:0xBF10[i] (inferred) */
#define AUCTIONED_SPECIES_NEG 0x4104   /* byte ds:0xBEFC[i] (inferred) */
#define SPECIES_NAME_LO       0x453A   /* species record + 0x00, stride 0x1A */
#define SPECIES_NAME_HI       0x453C
#define SPECIES_PRICE_LO      0x4550   /* species record + 0x16 */
#define SPECIES_PRICE_HI      0x4552
#define WORKING_CASH_LO       0xBAD4
#define WORKING_CASH_HI       0xBAD6
#define AUCTION_START_BID_LO  0xBE60
#define AUCTION_START_BID_HI  0xBE62
#define AUCTION_PRICE         0xBE66
#define AUCTION_BID_LO        0xBE68   /* int32 current bid (inferred) */
#define AUCTION_BID_HI        0xBE6A
#define AUCTION_FINAL_BID_LO  0xBE6C
#define AUCTION_FINAL_BID_HI  0xBE6E
#define LOTS_TAKEN            0x6C42

#define NAME_HI               (-0x2)
#define NAME_LO               (-0x4)
#define COUNT_HI              (-0x6)
#define COUNT_LO              (-0x8)
#define PICK_LIST             (-0x10)
#define MSG_BUF               (-0xA6)
#define SPECIES_FLAGS         (-0xCE)

// Old lifted code, kept for review:
//
// void fn_2873B(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_2873B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xCE)); /* sub sp, 0xCE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2873B_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2873B_000014:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_000068;                  /* jmp 0x0068 */
// L_fn_2873B_00003D:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2873B_000067;   /* je 0x0067 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov bx, word ds:[bx+0x4392] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
// L_fn_2873B_000067:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000068:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_00003D;   /* jl 0x003D */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_000095;                  /* jmp 0x0095 */
// L_fn_2873B_00007C:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2873B_000094;   /* je 0x0094 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x1))); /* add word ss:[bp+-0x8], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0, 16))); /* adc word ss:[bp+-0x6], 0x0 */
// L_fn_2873B_000094:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000095:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_00007C;   /* jl 0x007C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(0x7D0);             /* mov dx, 0x7D0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov cx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     cpu->cx = (uint16_t)(0x7D0);             /* mov cx, 0x7D0 */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x1D4C);            /* mov ax, 0x1D4C */
//     { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0xBE66, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE66], ax */
//     mem_write16(cpu, cpu->ds, 0xBE66, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE66), 0x19))); /* add word ds:[0xBE66], 0x19 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D760(cpu);                           /* call 28FF:4770 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2873B_000119;                  /* jmp 0x0119 */
// L_fn_2873B_0000ED:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0))); /* mov al, byte ds:[si+-0x40F0] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2873B_000118;  /* jne 0x0118 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_25019(cpu);                           /* call 234B:1B69 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2873B_000118;   /* je 0x0118 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x4104))); /* mov al, byte ds:[si+-0x4104] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2873B_000118;  /* jne 0x0118 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D772(cpu);                           /* call 28FF:4782 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2873B_000118:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000119:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_2873B_0000ED;   /* jg 0x00ED */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF24), cpu->di); /* cmp word ds:[0xBF24], di */
//     if (cc_ge(cpu)) goto L_fn_2873B_00012C;  /* jge 0x012C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF24)); /* mov ax, word ds:[0xBF24] */
//     goto L_fn_2873B_00012E;                  /* jmp 0x012E */
// L_fn_2873B_00012C:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
// L_fn_2873B_00012E:;
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_000146;                  /* jmp 0x0146 */
// L_fn_2873B_000134:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D79A(cpu);                           /* call 28FF:47AA */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea dx, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000146:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_000134;   /* jl 0x0134 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D760(cpu);                           /* call 28FF:4770 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_000168;                  /* jmp 0x0168 */
// L_fn_2873B_000153:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D772(cpu);                           /* call 28FF:4782 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000168:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_000153;   /* jl 0x0153 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2873B_000181;                  /* jmp 0x0181 */
// L_fn_2873B_000170:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0)), 0x0); /* cmp byte ds:[si+-0x40F0], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2873B_000180;   /* je 0x0180 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D772(cpu);                           /* call 28FF:4782 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2873B_000180:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2873B_000181:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2873B_000170;   /* jl 0x0170 */
//     mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
//     mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF24), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF24] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D808(cpu);                           /* call 28FF:4818 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2873B_0001A9;  /* jne 0x01A9 */
//     goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
// L_fn_2873B_0001A9:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D79A(cpu);                           /* call 28FF:47AA */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6BFE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0x0); /* cmp word ds:[0x6BFE], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_2873B_0001BB;  /* jge 0x01BB */
//     goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
// L_fn_2873B_0001BB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6BFE)); /* cmp ax, word ds:[0x6BFE] */
//     if (cc_ge(cpu)) goto L_fn_2873B_0001C8;  /* jge 0x01C8 */
//     goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
// L_fn_2873B_0001C8:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov bx, word ds:[0x6BFE] */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4104), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x4104], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x01E1; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4B)); /* add dx, 0x4B */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
//     cpu->bx = (uint16_t)(0x1A);              /* mov bx, 0x1A */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0xBE62, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE62], dx */
//     mem_write16(cpu, cpu->ds, 0xBE60, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE60], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
//     mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17E0D(cpu);                           /* call 13C5:41BD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_a(cpu)) goto L_fn_2873B_0002B7;   /* ja 0x02B7 */
//     if (cc_b(cpu)) goto L_fn_2873B_0002A5;   /* jb 0x02A5 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_ae(cpu)) goto L_fn_2873B_0002B7;  /* jae 0x02B7 */
// L_fn_2873B_0002A5:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2873B_0002C6;                  /* jmp 0x02C6 */
// L_fn_2873B_0002B7:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2873B_0002C6:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2873B_000320;                  /* jmp 0x0320 */
// L_fn_2873B_0002E5:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_28025(cpu);                           /* call 0xF8EA */
//     mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x32)); /* mov word ds:[0xBEF6], 0x32 */
// L_fn_2873B_000320:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27C84(cpu);                           /* call 0xF549 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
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

void setup_auction_scene(CPU *cpu)
{
    /* Prologue: frame of 0xCE bytes, SI and DI saved, stack check. */
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_2873B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xCE)); /* sub sp, 0xCE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_27B0);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_HI), (uint16_t)(0x0)); /* mov word ss:[bp+NAME_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_LO), (uint16_t)(0x0)); /* mov word ss:[bp+NAME_LO], 0x0 */
    mem_write16(cpu, cpu->ds, AUCTION_PEN, (uint16_t)(0xFFFF)); /* mov word ds:[AUCTION_PEN], 0xFFFF */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + SPECIES_FLAGS)); /* lea ax, word ss:[bp+SPECIES_FLAGS] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Mark every species that is kept in a pen (pen[si].species != -1)
     * in the local species flag array at bp-0xCE. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, PEN_COUNT)); /* cmp si, word ds:[PEN_COUNT] */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+PEN_SPECIES], 0xFFFF */
        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov bx, word ds:[bx+PEN_SPECIES] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + SPECIES_FLAGS)); /* lea ax, word ss:[bp+SPECIES_FLAGS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Count the marked species into a 32-bit local (bp-8 low, bp-6 high). */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_HI), (uint16_t)(0x0)); /* mov word ss:[bp+COUNT_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_LO), (uint16_t)(0x0)); /* mov word ss:[bp+COUNT_LO], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* cmp si, word ds:[SPECIES_COUNT] */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + SPECIES_FLAGS)); /* lea ax, word ss:[bp+SPECIES_FLAGS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
        if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_LO)), 0x1))); /* add word ss:[bp+COUNT_LO], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_HI)), 0x0, 16))); /* adc word ss:[bp+COUNT_HI], 0x0 */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Auction price ds:AUCTION_PRICE = 7500 * (2000 - count * 100) / 100 + 25. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x7D0);             /* mov dx, 0x7D0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_HI))); /* mov cx, word ss:[bp+COUNT_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_LO))); /* mov bx, word ss:[bp+COUNT_LO] */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    far_call(cpu, SEG_27B0, fn_0163F);       /* call 0000:163F */
    cpu->bx = logic16(cpu, 0); /* xor bx, bx */
    cpu->cx = (uint16_t)(0x7D0);             /* mov cx, 0x7D0 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1D4C);            /* mov ax, 0x1D4C */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    far_call(cpu, SEG_27B0, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0172F);       /* call 0000:172F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ds, AUCTION_PRICE, (uint16_t)(cpu->ax)); /* mov word ds:[AUCTION_PRICE], ax */
    mem_write16(cpu, cpu->ds, AUCTION_PRICE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, AUCTION_PRICE), 0x19))); /* add word ds:[AUCTION_PRICE], 0x19 */
    far_call(cpu, SEG_27B0, fn_2D760);       /* call 28FF:4770 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    cpu->di = logic16(cpu, 0); /* xor di, di */
    /* Count the candidate species (not yet owned ds:OWNED_SPECIES[si] == 0,
     * fn_25019(si) != 0, not auctioned ds:AUCTIONED_SPECIES[si] == 0), DI. */
    for (;;) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* mov ax, word ds:[SPECIES_COUNT] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
        if (!cc_g(cpu)) {
            break;
        }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - OWNED_SPECIES_NEG))); /* mov al, byte ds:[si+-OWNED_SPECIES_NEG] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) {
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_25019);       /* call 234B:1B69 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_e(cpu)) {
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - AUCTIONED_SPECIES_NEG))); /* mov al, byte ds:[si+-AUCTIONED_SPECIES_NEG] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_e(cpu)) {
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_2D772);       /* call 28FF:4782 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->di = inc16(cpu, cpu->di); /* inc di */
                }
            }
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* At most ds:AUCTIONS_LEFT candidates. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTIONS_LEFT), cpu->di); /* cmp word ds:[AUCTIONS_LEFT], di */
    if (cc_ge(cpu)) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTIONS_LEFT)); /* mov ax, word ds:[AUCTIONS_LEFT] */
    }
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Draw that many candidate species into the local list at bp-0x10. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    far_call(cpu, SEG_27B0, fn_2D79A);       /* call 28FF:47AA */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp + PICK_LIST)); /* lea dx, word ss:[bp+PICK_LIST] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    far_call(cpu, SEG_27B0, fn_2D760);       /* call 28FF:4770 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Put the drawn candidates into the auction pool. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + PICK_LIST)); /* lea ax, word ss:[bp+PICK_LIST] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    far_call(cpu, SEG_27B0, fn_2D772);       /* call 28FF:4782 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Put every owned species into the auction pool. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* cmp si, word ds:[SPECIES_COUNT] */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - OWNED_SPECIES_NEG)), 0x0); /* cmp byte ds:[si+-OWNED_SPECIES_NEG], 0x0 */
        if (!cc_e(cpu)) {
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_27B0, fn_2D772);       /* call 28FF:4782 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Auction state: timer 0x1E, phase 0, frame counter 0; one auction less. */
    mem_write16(cpu, cpu->ds, AUC_BEF6, (uint16_t)(0x1E)); /* mov word ds:[AUC_BEF6], 0x1E */
    mem_write16(cpu, cpu->ds, AUC_BEF4, (uint16_t)(0x0)); /* mov word ds:[AUC_BEF4], 0x0 */
    mem_write16(cpu, cpu->ds, AUC_6BFC, (uint16_t)(0x0)); /* mov word ds:[AUC_6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, AUCTIONS_LEFT, dec16(cpu, mem_read16(cpu, cpu->ds, AUCTIONS_LEFT))); /* dec word ds:[AUCTIONS_LEFT] */
    far_call(cpu, SEG_27B0, fn_2D808);       /* call 28FF:4818 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    int auction_dino = 0;
    if (cc_ne(cpu)) {
        /* Pick the auctioned species ds:AUCTION_SPECIES = fn_2D79A(). */
    far_call(cpu, SEG_27B0, fn_2D79A);       /* call 28FF:47AA */
    mem_write16(cpu, cpu->ds, AUCTION_SPECIES, (uint16_t)(cpu->ax)); /* mov word ds:[AUCTION_SPECIES], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_SPECIES), 0x0); /* cmp word ds:[AUCTION_SPECIES], 0x0 */
        if (cc_ge(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* mov ax, word ds:[SPECIES_COUNT] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* cmp ax, word ds:[AUCTION_SPECIES] */
            if (cc_ge(cpu)) {
                auction_dino = 1;
            }
        }
    }
    if (auction_dino) {
        /* Mark the species auctioned; starting bid ds:AUCTION_BID = price *
         * (rand % 50 + 75) / 100; species name pointer to bp-2/bp-4;
         * current bid ds:AUCTION_CUR_BID = price / 2, copied to ds:AUCTION_FINAL_BID. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov bx, word ds:[AUCTION_SPECIES] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - AUCTIONED_SPECIES_NEG), (uint8_t)(0x1)); /* mov byte ds:[bx+-AUCTIONED_SPECIES_NEG], 0x1 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_27B0, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x01E1; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4B)); /* add dx, 0x4B */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov ax, word ds:[AUCTION_SPECIES] */
    cpu->bx = (uint16_t)(0x1A);              /* mov bx, 0x1A */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx); /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov dx, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov ax, word ds:[bx+SPECIES_PRICE_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_27B0, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ds, AUCTION_START_BID_HI, (uint16_t)(cpu->dx)); /* mov word ds:[AUCTION_START_BID_HI], dx */
    mem_write16(cpu, cpu->ds, AUCTION_START_BID_LO, (uint16_t)(cpu->ax)); /* mov word ds:[AUCTION_START_BID_LO], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov ax, word ds:[AUCTION_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* mov ax, word ds:[bx+SPECIES_NAME_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* mov dx, word ds:[bx+SPECIES_NAME_LO] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+NAME_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+NAME_LO], dx */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_SPECIES)); /* mov ax, word ds:[AUCTION_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* push word ds:[bx+SPECIES_PRICE_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* push word ds:[bx+SPECIES_PRICE_LO] */
    far_call(cpu, SEG_27B0, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ds, AUCTION_BID_HI, (uint16_t)(cpu->dx)); /* mov word ds:[AUCTION_BID_HI], dx */
    mem_write16(cpu, cpu->ds, AUCTION_BID_LO, (uint16_t)(cpu->ax)); /* mov word ds:[AUCTION_BID_LO], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_HI)); /* mov ax, word ds:[AUCTION_BID_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_LO)); /* mov dx, word ds:[AUCTION_BID_LO] */
    mem_write16(cpu, cpu->ds, AUCTION_FINAL_BID_HI, (uint16_t)(cpu->ax)); /* mov word ds:[AUCTION_FINAL_BID_HI], ax */
    mem_write16(cpu, cpu->ds, AUCTION_FINAL_BID_LO, (uint16_t)(cpu->dx)); /* mov word ds:[AUCTION_FINAL_BID_LO], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_HI))); /* push word ss:[bp+NAME_HI] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_LO))); /* push word ss:[bp+NAME_LO] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_HI))); /* push word ss:[bp+NAME_HI] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NAME_LO))); /* push word ss:[bp+NAME_LO] */
    far_call(cpu, SEG_27B0, fn_17E0D);       /* call 13C5:41BD */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0x14);                          /* add sp, 0x14 */
        /* Enable icon 8 when the current bid is below working cash, else disable it. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_HI)); /* mov ax, word ds:[AUCTION_BID_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, AUCTION_BID_LO)); /* mov dx, word ds:[AUCTION_BID_LO] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp ax, word ds:[WORKING_CASH_HI] */
        int bid_affordable;
        if (cc_a(cpu)) {
            bid_affordable = 0;
        } else {
            if (cc_b(cpu)) {
                bid_affordable = 1;
            } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp dx, word ds:[WORKING_CASH_LO] */
                bid_affordable = !cc_ae(cpu);
            }
        }
        if (bid_affordable) {
            /* Current bid below working cash: enable icon 8. */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        } else {
            /* Otherwise disable icon 8. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
        /* Enable icons 5 and 1. */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    } else {
        /* No auction dino: message string 1, disable icon 1, fn_28025(),
         * ds:AUCTION_ACTIVE = 0, timer 0x32. */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_05E79);       /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_27B0, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_28025);            /* call 0xF8EA */
    mem_write16(cpu, cpu->ds, AUCTION_6FB6, (uint16_t)(0x0)); /* mov word ds:[AUCTION_6FB6], 0x0 */
    mem_write16(cpu, cpu->ds, AUC_BEF6, (uint16_t)(0x32)); /* mov word ds:[AUC_BEF6], 0x32 */
    }
    /* Show the message text and return. */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    near_call(cpu, fn_27C84);            /* call 0xF549 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (the auction screen setup routine), kept verbatim. */

    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2873B_00033F;   /* ja 0x033F */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2873B_00033F:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003B3;                  /* jmp 0x03B3 */
L_fn_2873B_000354:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0C))); /* push word ds:[bx+0x5B0C] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_ne(cpu)) goto L_fn_2873B_0003B2;  /* jne 0x03B2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2873B_0003B2:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003B3:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000354;   /* jl 0x0354 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003F3;                  /* jmp 0x03F3 */
L_fn_2873B_0003BC:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* mov ax, word ds:[bx+0x6C02] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003F3:;
    flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_0003BC;   /* jl 0x03BC */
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
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_e(cpu)) goto L_fn_2873B_000430;   /* je 0x0430 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) goto L_fn_2873B_00043F;   /* jb 0x043F */
    if (cc_a(cpu)) goto L_fn_2873B_000430;   /* ja 0x0430 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_2873B_00043F;  /* jbe 0x043F */
L_fn_2873B_000430:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2873B_00043F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_00045A;                  /* jmp 0x045A */
L_fn_2873B_000443:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x044C; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_00045A:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000443;   /* jl 0x0443 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
    mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(0x1)); /* mov word ds:[0xBF2E], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x047F; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_000499;  /* jne 0x0499 */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
L_fn_2873B_000499:;
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B39(cpu);                           /* call 0xF3FE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_0004C1;  /* jne 0x04C1 */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0x0000 */
L_fn_2873B_0004C1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}



void fn_2873B(CPU *cpu) { setup_auction_scene(cpu); }
