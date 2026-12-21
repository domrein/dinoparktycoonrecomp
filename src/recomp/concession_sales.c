/*
 * concession_sales.c - cleaned body of fn_2BB56 (linear 0x2BB56).
 *
 * Far, entry 28FF:2B66. No arguments. Frame of 0x48 bytes. SI and DI saved.
 *
 * Daily concession sales (balance survey rank 5, inferred role):
 *   bp-0x34 = max(vars+0xB0 / 4, 1); bp-0x38 = vars+0xAC / 4
 *   concession staff ds:CONCESSION_STAFF == 0: gross, cost and profit of both
 *     stand kinds and the profit total are 0
 *   otherwise for each stand kind 0..1:
 *     staff share bp-0x44[kind] = concession_staff_share(kind)
 *     customers bp-0x10[kind] = stands ? visitors / stands : 0
 *     demand factor bp-0x8[kind]: customers > vars+0xB0: vars+0xA8;
 *       customers == 0: 0; else vars+0xAC - customers * bp-0x38 / bp-0x34
 *     stands != 0: interpolate the factor by staff per stand and remainder
 *     nonzero factor: += rand % 100 - rand % 100
 *     clamp the factor to 0 .. vars+0xAC
 *     gross = visitors * factor / 100; cost = gross * vars+0xB4[kind] / 100
 *     profit = gross - cost; profit total += profit
 *   stand levels ds:STAND_LEVEL_A / ds:STAND_LEVEL_B =
 *     staff share ? min(visitors / (share * bp-0x34), 5) : 0; a stand with
 *     buildings and level 0 gets 1
 *   unless an event runs (timer set, flag 1): add the gross of both kinds to
 *     the month's ledgers
 *   add the cost of both kinds to their month ledgers; ledger staff = staff
 *   add the profit total to working cash and committed cash
 *   ds:PARK_LEVEL = ds:0x6FA8 ? min(visitors / (ds:0x6FA8 * 50), 5) : 0
 *
 * The code after the second retf (concession_stock_decay, fn_2C1BE) is
 * unreachable and kept verbatim. The name concession_sales is inferred from
 * behavior. fn_2BB56 is a one-line shim.
 *
 * src/recomp/fn_2BB56_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define COMMITTED_CASH_LO        0x5C3A
#define COMMITTED_CASH_HI        0x5C3C
#define CONCESSION_STAFF         0x6F90
#define BUILDING_COUNTS          0x6FA6
#define PARK_LEVEL_COUNT         0x6FA8
#define SHOP_COUNT_B             0x6FAA
#define LAND_TYPE                0x6FAE
#define WORKING_CASH_LO          0xBAD4
#define WORKING_CASH_HI          0xBAD6
#define EVENT_FLAG               0xBF9B
#define EVENT_TIMER              0xBF9D
#define PARK_LEVEL               0xBFC1
#define STAND_LEVEL_B            0xBFC3
#define STAND_LEVEL_A            0xBFC5
#define VARS_PTR                 0xBFC7
#define VARS_SEG                 0xBFC9
#define VISITORS_LO              0xBFDF
#define VISITORS_HI              0xBFE1
#define MONTH                    0xCCFE
#define FOOD_STOCK               0x6F94
#define STOCK_6F9A               0x6F9A
#define STOCK_6FA0               0x6FA0
#define PROFIT_TOTAL_LO          (-0x48)
#define PROFIT_TOTAL_HI          (-0x46)
#define STAFF_SHARE              (-0x44)
#define STAFF_SHARE_B            (-0x42)
#define STAFF_SAVED              (-0x40)
#define STAFF_REMAINDER          (-0x3E)
#define STAFF_PER_STAND          (-0x3C)
#define STANDS                   (-0x3A)
#define VAR_AC_QUARTER_LO        (-0x38)
#define VAR_AC_QUARTER_HI        (-0x36)
#define VAR_B0_QUARTER_LO        (-0x34)
#define VAR_B0_QUARTER_HI        (-0x32)
#define FACTOR_NEXT_LO           (-0x30)
#define FACTOR_NEXT_HI           (-0x2E)
#define FACTOR_CUR_LO            (-0x2C)
#define FACTOR_CUR_HI            (-0x2A)
#define PROFIT                   (-0x28)
#define COST                     (-0x20)
#define GROSS                    (-0x18)
#define CUSTOMERS                (-0x10)
#define FACTOR                   (-0x8)
#define PROFIT_A_LO              (-0x28)
#define PROFIT_A_HI              (-0x26)
#define PROFIT_B_LO              (-0x24)
#define PROFIT_B_HI              (-0x22)
#define COST_A_LO                (-0x20)
#define COST_A_HI                (-0x1E)
#define COST_B_LO                (-0x1C)
#define COST_B_HI                (-0x1A)
#define GROSS_A_LO               (-0x18)
#define GROSS_A_HI               (-0x16)
#define GROSS_B_LO               (-0x14)
#define GROSS_B_HI               (-0x12)
#define LEDGER_COST_B_LO_NEG     0x3A25
#define LEDGER_COST_B_HI_NEG     0x3A23
#define LEDGER_GROSS_B_LO_NEG    0x3935
#define LEDGER_GROSS_B_HI_NEG    0x3933
#define LEDGER_COST_A_LO_NEG     0x3845
#define LEDGER_COST_A_HI_NEG     0x3843
#define LEDGER_GROSS_A_LO_NEG    0x3755
#define LEDGER_GROSS_A_HI_NEG    0x3753
#define LEDGER_STAFF_NEG         0x3575

// Old lifted code, kept for review:
//
// void fn_2BB56(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2BB56");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2BB56_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2BB56_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(0x0)); /* mov word ss:[bp+-0x46], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(0x0)); /* mov word ss:[bp+-0x48], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(0x0)); /* mov word ss:[bp+-0x46], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(0x0)); /* mov word ss:[bp+-0x48], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* push word es:[bx+0xB2] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* push word es:[bx+0xB0] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x32], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x34], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x32] */
//     if (cc_ne(cpu)) goto L_fn_2BB56_000056;  /* jne 0x0056 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(0x0)); /* mov word ss:[bp+-0x32], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(0x1)); /* mov word ss:[bp+-0x34], 0x1 */
// L_fn_2BB56_000056:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* push word es:[bx+0xAE] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* push word es:[bx+0xAC] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x36], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x38], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F90)); /* mov ax, word ds:[0x6F90] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x40], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40)), 0x0); /* cmp word ss:[bp+-0x40], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BB56_000085;  /* jne 0x0085 */
//     goto L_fn_2BB56_000475;                  /* jmp 0x0475 */
// L_fn_2BB56_000085:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2BB56_00046B;                  /* jmp 0x046B */
// L_fn_2BB56_00008A:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2BAE7(cpu);                           /* call 0xFF91 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea dx, word ss:[bp+-0x44] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6)), 0x0); /* cmp word ds:[bx+0x6FA6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_0000D9;   /* je 0x00D9 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea cx, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     goto L_fn_2BB56_0000EF;                  /* jmp 0x00EF */
// L_fn_2BB56_0000D9:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
// L_fn_2BB56_0000EF:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* cmp ax, word es:[bx+0xB2] */
//     if (cc_l(cpu)) goto L_fn_2BB56_000137;   /* jl 0x0137 */
//     if (cc_g(cpu)) goto L_fn_2BB56_000115;   /* jg 0x0115 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* cmp dx, word es:[bx+0xB0] */
//     if (cc_be(cpu)) goto L_fn_2BB56_000137;  /* jbe 0x0137 */
// L_fn_2BB56_000115:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAA))); /* mov ax, word es:[si+0xAA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xA8))); /* mov dx, word es:[si+0xA8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
//     goto L_fn_2BB56_0001B5;                  /* jmp 0x01B5 */
// L_fn_2BB56_000137:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
//     if (cc_e(cpu)) goto L_fn_2BB56_00019F;   /* je 0x019F */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* push word ss:[bp+-0x32] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* push word ss:[bp+-0x34] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* push word ss:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* mov cx, word es:[bx+0xAE] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov bx, word es:[bx+0xAC] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
//     cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, cpu->dx, 16)); /* sbb cx, dx */
//     cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->si; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[si+0x2], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ss, cpu->si, (uint16_t)(cpu->ax)); /* mov word ss:[si], ax */
//     goto L_fn_2BB56_0001B5;                  /* jmp 0x01B5 */
// L_fn_2BB56_00019F:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
// L_fn_2BB56_0001B5:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3A], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)), 0x0); /* cmp word ss:[bp+-0x3A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BB56_0001CB;  /* jne 0x01CB */
//     goto L_fn_2BB56_0002BA;                  /* jmp 0x02BA */
// L_fn_2BB56_0001CB:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01D8; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x3A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3C], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01EB; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x3A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x3E], dx */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x30], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2A], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2C], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C)), 0x0); /* cmp word ss:[bp+-0x3C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_000231;   /* je 0x0231 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C))); /* mov ax, word ss:[bp+-0x3C] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C)), cpu->ax))); /* add word ss:[bp+-0x2C], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)), cpu->dx, 16))); /* adc word ss:[bp+-0x2A], dx */
//     goto L_fn_2BB56_00023B;                  /* jmp 0x023B */
// L_fn_2BB56_000231:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2A], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2C], 0x0 */
// L_fn_2BB56_00023B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E)), 0x0); /* cmp word ss:[bp+-0x3E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_00025C;   /* je 0x025C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C))); /* mov ax, word ss:[bp+-0x3C] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30)), cpu->ax))); /* add word ss:[bp+-0x30], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E)), cpu->dx, 16))); /* adc word ss:[bp+-0x2E], dx */
//     goto L_fn_2BB56_000268;                  /* jmp 0x0268 */
// L_fn_2BB56_00025C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* mov ax, word ss:[bp+-0x2A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov dx, word ss:[bp+-0x2C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x30], dx */
// L_fn_2BB56_000268:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A))); /* mov ax, word ss:[bp+-0x3A] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A))); /* mov ax, word ss:[bp+-0x3A] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E)))); /* sub ax, word ss:[bp+-0x3E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* mov dx, word ss:[bp+-0x2A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E))); /* mov ax, word ss:[bp+-0x3E] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E))); /* mov dx, word ss:[bp+-0x2E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30))); /* mov ax, word ss:[bp+-0x30] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->cx);                    /* push cx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea cx, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     goto L_fn_2BB56_0002D0;                  /* jmp 0x02D0 */
// L_fn_2BB56_0002BA:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
// L_fn_2BB56_0002D0:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
//     if (cc_e(cpu)) goto L_fn_2BB56_000311;   /* je 0x0311 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02F9; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea cx, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), cpu->dx, 16))); /* adc word ss:[bx+0x2], dx */
// L_fn_2BB56_000311:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* cmp ax, word es:[bx+0xAE] */
//     if (cc_l(cpu)) goto L_fn_2BB56_000359;   /* jl 0x0359 */
//     if (cc_g(cpu)) goto L_fn_2BB56_000337;   /* jg 0x0337 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* cmp dx, word es:[bx+0xAC] */
//     if (cc_be(cpu)) goto L_fn_2BB56_000359;  /* jbe 0x0359 */
// L_fn_2BB56_000337:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAE))); /* mov ax, word es:[si+0xAE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAC))); /* mov dx, word es:[si+0xAC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
//     goto L_fn_2BB56_000389;                  /* jmp 0x0389 */
// L_fn_2BB56_000359:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 0x0); /* cmp word ss:[bx+0x2], 0x0 */
//     if (cc_g(cpu)) goto L_fn_2BB56_000389;   /* jg 0x0389 */
//     if (cc_ne(cpu)) goto L_fn_2BB56_000373;  /* jne 0x0373 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_a(cpu)) goto L_fn_2BB56_000389;   /* ja 0x0389 */
// L_fn_2BB56_000373:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
// L_fn_2BB56_000389:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea cx, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
//     cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->si; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add si, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB6))); /* mov dx, word es:[si+0xB6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB4))); /* mov ax, word es:[si+0xB4] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea cx, word ss:[bp+-0x20] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea cx, word ss:[bp+-0x20] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub dx, word ss:[bx] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* sbb ax, word ss:[bx+0x2] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea cx, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* add dx, word ss:[bx] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* adc ax, word ss:[bx+0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x46], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x48], dx */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2BB56_00046B:;
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ge(cpu)) goto L_fn_2BB56_000473;  /* jge 0x0473 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2BB56_00008A;                  /* jmp 0x008A */
// L_fn_2BB56_000473:;
//     goto L_fn_2BB56_0004A3;                  /* jmp 0x04A3 */
// L_fn_2BB56_000475:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x22], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x24], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x28], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x46], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x48], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1C], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
// L_fn_2BB56_0004A3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44)), 0x0); /* cmp word ss:[bp+-0x44], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_000512;   /* je 0x0512 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* mov ax, word ss:[bp+-0x44] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_le(cpu)) goto L_fn_2BB56_0004D5;  /* jle 0x04D5 */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     goto L_fn_2BB56_0004F7;                  /* jmp 0x04F7 */
// L_fn_2BB56_0004D5:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* mov ax, word ss:[bp+-0x44] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
// L_fn_2BB56_0004F7:;
//     mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_000518;   /* je 0x0518 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC5), 0x0); /* cmp word ds:[0xBFC5], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BB56_000518;  /* jne 0x0518 */
//     mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(0x1)); /* mov word ds:[0xBFC5], 0x1 */
//     goto L_fn_2BB56_000518;                  /* jmp 0x0518 */
//     goto L_fn_2BB56_000518;                  /* jmp 0x0518 */
// L_fn_2BB56_000512:;
//     mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(0x0)); /* mov word ds:[0xBFC5], 0x0 */
// L_fn_2BB56_000518:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42)), 0x0); /* cmp word ss:[bp+-0x42], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_000587;   /* je 0x0587 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_le(cpu)) goto L_fn_2BB56_00054A;  /* jle 0x054A */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     goto L_fn_2BB56_00056C;                  /* jmp 0x056C */
// L_fn_2BB56_00054A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
// L_fn_2BB56_00056C:;
//     mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x0); /* cmp word ds:[0x6FAA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_00058D;   /* je 0x058D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC3), 0x0); /* cmp word ds:[0xBFC3], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BB56_00058D;  /* jne 0x058D */
//     mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(0x1)); /* mov word ds:[0xBFC3], 0x1 */
//     goto L_fn_2BB56_00058D;                  /* jmp 0x058D */
//     goto L_fn_2BB56_00058D;                  /* jmp 0x058D */
// L_fn_2BB56_000587:;
//     mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(0x0)); /* mov word ds:[0xBFC3], 0x0 */
// L_fn_2BB56_00058D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_00059B;   /* je 0x059B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x1); /* cmp word ds:[0xBF9B], 0x1 */
//     if (cc_e(cpu)) goto L_fn_2BB56_0005C5;   /* je 0x05C5 */
// L_fn_2BB56_00059B:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov dx, word ss:[bp+-0x18] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755)), cpu->dx))); /* add word ds:[bx+-0x3755], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753)), cpu->ax, 16))); /* adc word ds:[bx+-0x3753], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov ax, word ss:[bp+-0x1E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov dx, word ss:[bp+-0x20] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935)), cpu->dx))); /* add word ds:[bx+-0x3935], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933)), cpu->ax, 16))); /* adc word ds:[bx+-0x3933], ax */
// L_fn_2BB56_0005C5:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845)), cpu->dx))); /* add word ds:[bx+-0x3845], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843)), cpu->ax, 16))); /* adc word ds:[bx+-0x3843], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov ax, word ss:[bp+-0x1A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov dx, word ss:[bp+-0x1C] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25)), cpu->dx))); /* add word ds:[bx+-0x3A25], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23)), cpu->ax, 16))); /* adc word ds:[bx+-0x3A23], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* mov ax, word ss:[bp+-0x40] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3575), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x3575], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* add word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* adc word ds:[0x5C3C], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA8), 0x0); /* cmp word ds:[0x6FA8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BB56_00065C;   /* je 0x065C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
//     cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_le(cpu)) goto L_fn_2BB56_00063B;  /* jle 0x063B */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     goto L_fn_2BB56_000653;                  /* jmp 0x0653 */
// L_fn_2BB56_00063B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
//     cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
// L_fn_2BB56_000653:;
//     mem_write16(cpu, cpu->ds, 0xBFC1, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC1], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2BB56_00065C:;
//     mem_write16(cpu, cpu->ds, 0xBFC1, (uint16_t)(0x0)); /* mov word ds:[0xBFC1], 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2BB56_000675;   /* ja 0x0675 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2BB56_000675:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2BB56_0007D4;                  /* jmp 0x07D4 */
// L_fn_2BB56_00067A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBE))); /* mov dx, word es:[bx+0xBE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBC))); /* mov ax, word es:[bx+0xBC] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->di))); /* sub word ds:[bx+0x6F94], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->di))); /* sub word ds:[bx+-0x461C], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEE))); /* mov dx, word es:[bx+0xEE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEC))); /* mov ax, word es:[bx+0xEC] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* add word ds:[bx+0x6F9A], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), 0x3E7); /* cmp word ds:[bx+0x6F9A], 0x3E7 */
//     if (cc_le(cpu)) goto L_fn_2BB56_000723;  /* jle 0x0723 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC19)); /* add ax, 0xFC19 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(0x3E7)); /* mov word ds:[bx+0x6F9A], 0x3E7 */
// L_fn_2BB56_000723:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* add word ds:[bx+-0x4616], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), 0x3E7); /* cmp word ds:[bx+-0x4616], 0x3E7 */
//     if (cc_le(cpu)) goto L_fn_2BB56_000741;  /* jle 0x0741 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(0x3E7)); /* mov word ds:[bx+-0x4616], 0x3E7 */
// L_fn_2BB56_000741:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCA))); /* mov dx, word es:[bx+0xCA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC8))); /* mov ax, word es:[bx+0xC8] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* sub word ds:[bx+0x6F9A], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* sub word ds:[bx+-0x4616], di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x146))); /* mov dx, word es:[bx+0x146] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x144))); /* mov ax, word es:[bx+0x144] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0)), cpu->di))); /* sub word ds:[bx+0x6FA0], di */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610)), cpu->di))); /* sub word ds:[bx+-0x4610], di */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2BB56_0007D4:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     if (cc_ge(cpu)) goto L_fn_2BB56_0007DC;  /* jge 0x07DC */
//     RECOMP_TICK(cpu);
//     goto L_fn_2BB56_00067A;                  /* jmp 0x067A */
// L_fn_2BB56_0007DC:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void concession_sales(CPU *cpu)
{
    /* Prologue: frame of 0x48 bytes, SI and DI saved, stack check. */
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2BB56");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    /* Totals bp-0x48/bp-0x46 = 0 (set twice). */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI), (uint16_t)(0x0)); /* mov word ss:[bp+PROFIT_TOTAL_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO), (uint16_t)(0x0)); /* mov word ss:[bp+PROFIT_TOTAL_LO], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI), (uint16_t)(0x0)); /* mov word ss:[bp+PROFIT_TOTAL_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO), (uint16_t)(0x0)); /* mov word ss:[bp+PROFIT_TOTAL_LO], 0x0 */
    /* bp-0x34/bp-0x32 = vars+0xB0 / 4, at least 1. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* push word es:[bx+0xB2] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* push word es:[bx+0xB0] */
    far_call(cpu, SEG_28FF, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+VAR_B0_QUARTER_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+VAR_B0_QUARTER_LO], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+VAR_B0_QUARTER_HI] */
    if (!cc_ne(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI), (uint16_t)(0x0)); /* mov word ss:[bp+VAR_B0_QUARTER_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO), (uint16_t)(0x1)); /* mov word ss:[bp+VAR_B0_QUARTER_LO], 0x1 */
    }
    /* bp-0x38/bp-0x36 = vars+0xAC / 4. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* push word es:[bx+0xAE] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* push word es:[bx+0xAC] */
    far_call(cpu, SEG_28FF, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+VAR_AC_QUARTER_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+VAR_AC_QUARTER_LO], ax */
    /* bp-0x40 = concession staff ds:CONCESSION_STAFF. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CONCESSION_STAFF)); /* mov ax, word ds:[CONCESSION_STAFF] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SAVED), (uint16_t)(cpu->ax)); /* mov word ss:[bp+STAFF_SAVED], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SAVED)), 0x0); /* cmp word ss:[bp+STAFF_SAVED], 0x0 */
    if (cc_ne(cpu)) {
        /* Concession staff present: for each of the 2 stand kinds (DI). */
    cpu->di = logic16(cpu, 0); /* xor di, di */
        for (;;) {
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
            RECOMP_TICK(cpu);
            if (cc_ge(cpu)) {
                break;
            }
            /* Staff share of this kind (concession_staff_share), bp-0x44[kind]. */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2BAE7);            /* call 0xFF91 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp + STAFF_SHARE)); /* lea dx, word ss:[bp+STAFF_SHARE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            /* Customers of this kind bp-0x10[kind] = stands ? visitors / stands : 0. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)), 0x0); /* cmp word ds:[bx+BUILDING_COUNTS], 0x0 */
            if (!cc_e(cpu)) {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS))); /* mov ax, word ds:[bx+BUILDING_COUNTS] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + CUSTOMERS)); /* lea cx, word ss:[bp+CUSTOMERS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
            } else {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + CUSTOMERS)); /* lea ax, word ss:[bp+CUSTOMERS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
            }
            /* Demand factor bp-0x8[kind]: customers > vars+0xB0: vars+0xA8;
             * customers == 0: 0; else vars+0xAC - customers / bp-0x34. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + CUSTOMERS)); /* lea ax, word ss:[bp+CUSTOMERS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* cmp ax, word es:[bx+0xB2] */
            int above;
            if (cc_l(cpu)) {
                above = 0;
            } else if (cc_g(cpu)) {
                above = 1;
            } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* cmp dx, word es:[bx+0xB0] */
                above = !cc_be(cpu);
            }
            if (above) {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAA))); /* mov ax, word es:[si+0xAA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xA8))); /* mov dx, word es:[si+0xA8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
            } else {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + CUSTOMERS)); /* lea ax, word ss:[bp+CUSTOMERS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
                if (!cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI))); /* push word ss:[bp+VAR_B0_QUARTER_HI] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO))); /* push word ss:[bp+VAR_B0_QUARTER_LO] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + CUSTOMERS)); /* lea ax, word ss:[bp+CUSTOMERS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* push word ss:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_AC_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_AC_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* mov cx, word es:[bx+0xAE] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov bx, word es:[bx+0xAC] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, cpu->dx, 16)); /* sbb cx, dx */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->si = shl16(cpu, cpu->si, (uint8_t)(cpu->cl)); /* shl si, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[si+0x2], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, cpu->si, (uint16_t)(cpu->ax)); /* mov word ss:[si], ax */
                } else {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
                }
            }
            /* Stands of this kind bp-0x3A = ds:BUILDING_COUNTS[kind]. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS))); /* mov ax, word ds:[bx+BUILDING_COUNTS] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS), (uint16_t)(cpu->ax)); /* mov word ss:[bp+STANDS], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS)), 0x0); /* cmp word ss:[bp+STANDS], 0x0 */
            if (cc_ne(cpu)) {
                /* Staff per stand and remainder; interpolate the demand factor
                 * between quotient and quotient + 1 shares. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + STAFF_SHARE)); /* lea ax, word ss:[bp+STAFF_SHARE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01D8; recomp_div0("idiv16"); } } /* idiv word ss:[bp+STANDS] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_PER_STAND), (uint16_t)(cpu->ax)); /* mov word ss:[bp+STAFF_PER_STAND], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + STAFF_SHARE)); /* lea ax, word ss:[bp+STAFF_SHARE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01EB; recomp_div0("idiv16"); } } /* idiv word ss:[bp+STANDS] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_REMAINDER), (uint16_t)(cpu->dx)); /* mov word ss:[bp+STAFF_REMAINDER], dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+FACTOR_NEXT_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+FACTOR_NEXT_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+FACTOR_CUR_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+FACTOR_CUR_LO], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_PER_STAND)), 0x0); /* cmp word ss:[bp+STAFF_PER_STAND], 0x0 */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_PER_STAND))); /* mov ax, word ss:[bp+STAFF_PER_STAND] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_AC_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_AC_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO)), cpu->ax))); /* add word ss:[bp+FACTOR_CUR_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI)), cpu->dx, 16))); /* adc word ss:[bp+FACTOR_CUR_HI], dx */
                } else {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI), (uint16_t)(0x0)); /* mov word ss:[bp+FACTOR_CUR_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO), (uint16_t)(0x0)); /* mov word ss:[bp+FACTOR_CUR_LO], 0x0 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_REMAINDER)), 0x0); /* cmp word ss:[bp+STAFF_REMAINDER], 0x0 */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_PER_STAND))); /* mov ax, word ss:[bp+STAFF_PER_STAND] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_AC_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_AC_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_AC_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_LO)), cpu->ax))); /* add word ss:[bp+FACTOR_NEXT_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_HI)), cpu->dx, 16))); /* adc word ss:[bp+FACTOR_NEXT_HI], dx */
                } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI))); /* mov ax, word ss:[bp+FACTOR_CUR_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO))); /* mov dx, word ss:[bp+FACTOR_CUR_LO] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+FACTOR_NEXT_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+FACTOR_NEXT_LO], dx */
                }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS))); /* mov ax, word ss:[bp+STANDS] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STANDS))); /* mov ax, word ss:[bp+STANDS] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_REMAINDER)))); /* sub ax, word ss:[bp+STAFF_REMAINDER] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_HI))); /* mov dx, word ss:[bp+FACTOR_CUR_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_CUR_LO))); /* mov ax, word ss:[bp+FACTOR_CUR_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_REMAINDER))); /* mov ax, word ss:[bp+STAFF_REMAINDER] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_HI))); /* mov dx, word ss:[bp+FACTOR_NEXT_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_NEXT_LO))); /* mov ax, word ss:[bp+FACTOR_NEXT_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea cx, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
            } else {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
            }
            /* Nonzero factor: add rand % 100 - rand % 100. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
            if (!cc_e(cpu)) {
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02F9; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea cx, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), cpu->dx, 16))); /* adc word ss:[bx+0x2], dx */
            }
            /* Clamp the factor to 0 .. vars+0xAC. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* cmp ax, word es:[bx+0xAE] */
            if (cc_l(cpu)) {
                above = 0;
            } else if (cc_g(cpu)) {
                above = 1;
            } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* cmp dx, word es:[bx+0xAC] */
                above = !cc_be(cpu);
            }
            if (above) {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAE))); /* mov ax, word es:[si+0xAE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAC))); /* mov dx, word es:[si+0xAC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
            } else {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 0x0); /* cmp word ss:[bx+0x2], 0x0 */
                if (!cc_g(cpu)) {
                    int nonpos;
                    if (cc_ne(cpu)) {
                        nonpos = 1;
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
                        nonpos = !cc_a(cpu);
                    }
                    if (nonpos) {
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
                    }
                }
            }
            /* Gross bp-0x18[kind] = visitors * factor / 100;
             * cost bp-0x20[kind] = gross * vars+0xB4[kind] / 100;
             * profit bp-0x28[kind] = gross - cost; total += profit. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + FACTOR)); /* lea ax, word ss:[bp+FACTOR] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + GROSS)); /* lea cx, word ss:[bp+GROSS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + GROSS)); /* lea ax, word ss:[bp+GROSS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->si = shl16(cpu, cpu->si, (uint8_t)(cpu->cl)); /* shl si, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[VARS_SEG] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, VARS_PTR))); /* add si, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB6))); /* mov dx, word es:[si+0xB6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB4))); /* mov ax, word es:[si+0xB4] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + COST)); /* lea cx, word ss:[bp+COST] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + GROSS)); /* lea ax, word ss:[bp+GROSS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + COST)); /* lea cx, word ss:[bp+COST] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub dx, word ss:[bx] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* sbb ax, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + PROFIT)); /* lea cx, word ss:[bp+PROFIT] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + PROFIT)); /* lea ax, word ss:[bp+PROFIT] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI))); /* mov ax, word ss:[bp+PROFIT_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO))); /* mov dx, word ss:[bp+PROFIT_TOTAL_LO] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* add dx, word ss:[bx] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* adc ax, word ss:[bx+0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PROFIT_TOTAL_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+PROFIT_TOTAL_LO], dx */
    cpu->di = inc16(cpu, cpu->di); /* inc di */
        }
    } else {
        /* No concession staff: gross, cost and profit of both kinds and the total are 0. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_B_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PROFIT_B_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_B_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+PROFIT_B_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_A_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PROFIT_A_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT), (uint16_t)(cpu->dx)); /* mov word ss:[bp+PROFIT], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PROFIT_TOTAL_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+PROFIT_TOTAL_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_B_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COST_B_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_B_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+COST_B_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_A_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COST_A_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST), (uint16_t)(cpu->dx)); /* mov word ss:[bp+COST], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_B_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+GROSS_B_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_B_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+GROSS_B_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_A_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+GROSS_A_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS), (uint16_t)(cpu->dx)); /* mov word ss:[bp+GROSS], dx */
    }
    /* Stand level ds:STAND_LEVEL_A (0..5) = min(visitors / (staff0 * bp-0x34), 5). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE)), 0x0); /* cmp word ss:[bp+STAFF_SHARE], 0x0 */
    if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE))); /* mov ax, word ss:[bp+STAFF_SHARE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_B0_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_B0_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
        if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE))); /* mov ax, word ss:[bp+STAFF_SHARE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_B0_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_B0_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
        } else {
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
        }
    mem_write16(cpu, cpu->ds, STAND_LEVEL_A, (uint16_t)(cpu->ax)); /* mov word ds:[STAND_LEVEL_A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, BUILDING_COUNTS), 0x0); /* cmp word ds:[BUILDING_COUNTS], 0x0 */
        if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STAND_LEVEL_A), 0x0); /* cmp word ds:[STAND_LEVEL_A], 0x0 */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, STAND_LEVEL_A, (uint16_t)(0x1)); /* mov word ds:[STAND_LEVEL_A], 0x1 */
            }
        }
    } else {
    mem_write16(cpu, cpu->ds, STAND_LEVEL_A, (uint16_t)(0x0)); /* mov word ds:[STAND_LEVEL_A], 0x0 */
    }
    /* Stand level ds:STAND_LEVEL_B for kind 1. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE_B)), 0x0); /* cmp word ss:[bp+STAFF_SHARE_B], 0x0 */
    if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE_B))); /* mov ax, word ss:[bp+STAFF_SHARE_B] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_B0_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_B0_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
        if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SHARE_B))); /* mov ax, word ss:[bp+STAFF_SHARE_B] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_HI))); /* mov dx, word ss:[bp+VAR_B0_QUARTER_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VAR_B0_QUARTER_LO))); /* mov ax, word ss:[bp+VAR_B0_QUARTER_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
        } else {
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
        }
    mem_write16(cpu, cpu->ds, STAND_LEVEL_B, (uint16_t)(cpu->ax)); /* mov word ds:[STAND_LEVEL_B], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SHOP_COUNT_B), 0x0); /* cmp word ds:[SHOP_COUNT_B], 0x0 */
        if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STAND_LEVEL_B), 0x0); /* cmp word ds:[STAND_LEVEL_B], 0x0 */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, STAND_LEVEL_B, (uint16_t)(0x1)); /* mov word ds:[STAND_LEVEL_B], 0x1 */
            }
        }
    } else {
    mem_write16(cpu, cpu->ds, STAND_LEVEL_B, (uint16_t)(0x0)); /* mov word ds:[STAND_LEVEL_B], 0x0 */
    }
    /* Unless an event is running (timer set, flag 1): add the gross of kind 0
     * and kind 1 to the month's ledgers. */
    int add_gross;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EVENT_TIMER), 0x0); /* cmp word ds:[EVENT_TIMER], 0x0 */
    if (cc_e(cpu)) {
        add_gross = 1;
    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EVENT_FLAG), 0x1); /* cmp word ds:[EVENT_FLAG], 0x1 */
        add_gross = !cc_e(cpu);
    }
    if (add_gross) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_A_HI))); /* mov ax, word ss:[bp+GROSS_A_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS))); /* mov dx, word ss:[bp+GROSS] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_A_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_A_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_GROSS_A_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_A_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_A_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_GROSS_A_HI_NEG], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_A_HI))); /* mov ax, word ss:[bp+COST_A_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST))); /* mov dx, word ss:[bp+COST] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_B_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_B_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_GROSS_B_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_B_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_GROSS_B_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_GROSS_B_HI_NEG], ax */
    }
    /* Add the cost of both kinds to their month ledgers; save staff count;
     * add the profit total to working cash and committed cash. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_B_HI))); /* mov ax, word ss:[bp+GROSS_B_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + GROSS_B_LO))); /* mov dx, word ss:[bp+GROSS_B_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_A_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_A_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_COST_A_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_A_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_A_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_COST_A_HI_NEG], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_B_HI))); /* mov ax, word ss:[bp+COST_B_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_B_LO))); /* mov dx, word ss:[bp+COST_B_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_B_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_B_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_COST_B_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_B_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_COST_B_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_COST_B_HI_NEG], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SAVED))); /* mov ax, word ss:[bp+STAFF_SAVED] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_STAFF_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_STAFF_NEG], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_HI))); /* mov ax, word ss:[bp+PROFIT_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PROFIT_TOTAL_LO))); /* mov dx, word ss:[bp+PROFIT_TOTAL_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* add word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* adc word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), cpu->dx))); /* add word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), cpu->ax, 16))); /* adc word ds:[COMMITTED_CASH_HI], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PARK_LEVEL_COUNT), 0x0); /* cmp word ds:[PARK_LEVEL_COUNT], 0x0 */
    /* Park level ds:PARK_LEVEL = min(visitors / (ds:PARK_LEVEL_COUNT * 50), 5), or 0. */
    if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PARK_LEVEL_COUNT)); /* mov ax, word ds:[PARK_LEVEL_COUNT] */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
        if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PARK_LEVEL_COUNT)); /* mov ax, word ds:[PARK_LEVEL_COUNT] */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
        } else {
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
        }
    mem_write16(cpu, cpu->ds, PARK_LEVEL, (uint16_t)(cpu->ax)); /* mov word ds:[PARK_LEVEL], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
        return;
    }
    mem_write16(cpu, cpu->ds, PARK_LEVEL, (uint16_t)(0x0)); /* mov word ds:[PARK_LEVEL], 0x0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (concession_stock_decay, fn_2C1BE), kept verbatim. */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2BB56_000675;   /* ja 0x0675 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2BB56_000675:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2BB56_0007D4;                  /* jmp 0x07D4 */
L_fn_2BB56_00067A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBE))); /* mov dx, word es:[bx+0xBE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBC))); /* mov ax, word es:[bx+0xBC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->di))); /* sub word ds:[bx+0x6F94], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->di))); /* sub word ds:[bx+-0x461C], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEE))); /* mov dx, word es:[bx+0xEE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEC))); /* mov ax, word es:[bx+0xEC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* add word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), 0x3E7); /* cmp word ds:[bx+0x6F9A], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2BB56_000723;  /* jle 0x0723 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC19)); /* add ax, 0xFC19 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(0x3E7)); /* mov word ds:[bx+0x6F9A], 0x3E7 */
L_fn_2BB56_000723:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* add word ds:[bx+-0x4616], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), 0x3E7); /* cmp word ds:[bx+-0x4616], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2BB56_000741;  /* jle 0x0741 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(0x3E7)); /* mov word ds:[bx+-0x4616], 0x3E7 */
L_fn_2BB56_000741:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCA))); /* mov dx, word es:[bx+0xCA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC8))); /* mov ax, word es:[bx+0xC8] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* sub word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* sub word ds:[bx+-0x4616], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x146))); /* mov dx, word es:[bx+0x146] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x144))); /* mov ax, word es:[bx+0x144] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0)), cpu->di))); /* sub word ds:[bx+0x6FA0], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610)), cpu->di))); /* sub word ds:[bx+-0x4610], di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2BB56_0007D4:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    if (cc_ge(cpu)) goto L_fn_2BB56_0007DC;  /* jge 0x07DC */
    RECOMP_TICK(cpu);
    goto L_fn_2BB56_00067A;                  /* jmp 0x067A */
L_fn_2BB56_0007DC:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_2BB56(CPU *cpu) { concession_sales(cpu); }
