/*
 * daily_simulation_step.c - cleaned body of fn_2DC93 (linear 0x2DC93).
 *
 * Far, entry 28FF:4CA3. Arguments unused. Frame of 0x80 bytes (message
 * buffer bp-0x80 and locals). SI and DI saved.
 *
 * Daily simulation step (balance survey):
 *   ds:DAY_COUNTER++; if fn_0C5D0() != 0 return
 *   ds:REDRAW = 0; ds:PERIODS = year * 4 + month / 3; doubled when working
 *     cash > vars+0x158
 *   staff leave: pending leave counts down and the staff member returns;
 *     otherwise after period 8, 1 in 30, a staff type leaves for 7 days
 *   event timer countdown; ds:DAY_IN_MONTH++; attendance (fn_2B10F);
 *     auction removal countdown; concession sales; month building counts
 *   month end (day == days in month):
 *     record visitors and admission; concession stock decay; cash delta
 *     loan: monthly payment; cash negative -> bankruptcy dialog:
 *       answer -1: visitors < 10: no dinos / bad pens / hunger / price;
 *         otherwise no staff or default ending
 *       answer 0..6: jump table sets the ending; fn_2E598(); return
 *     loan <= 0: clear loan, message
 *     month++; every 3rd month quarter pending
 *   every 7 days: payroll, feeding, random events, disasters, escapes;
 *     hungry dinos and periods >= 6: carnivore eats a neighbour;
 *     no maintenance staff: count weeks, maybe a message
 *   mid-month: bills = loan payment (capped at loan) + half payroll;
 *     bills > committed cash: bank credit offer, maybe message
 *     February / August, no vets, dinos, periods >= 4: feed boost
 *   committed cash > 99,999,900: subtract the excess from both cash values
 *
 * The code after the retf (further routines) is unreachable and kept
 * verbatim. The name daily_simulation_step is inferred from behavior.
 * fn_2DC93 is a one-line shim.
 *
 * src/recomp/fn_2DC93_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define INPUT_MODE                 0x3C5A
#define DIALOG_RESULT              0x5852
#define COMMITTED_CASH_LO          0x5C3A
#define COMMITTED_CASH_HI          0x5C3C
#define STAFF_TYPES                0x5E63
#define END_REASON                 0x6873
#define STAFF_COUNT                0x6F88
#define VETS                       0x6F8A
#define FOOD_STOCK                 0x6F94
#define FOOD_STOCK_1               0x6F96
#define FOOD_STOCK_2               0x6F98
#define BUILDING_COUNTS            0x6FA6
#define SHOP_COUNT_B               0x6FAA
#define VISITORS_TOTAL_LO          0x6FB2
#define VISITORS_TOTAL_HI          0x6FB4
#define AUCTION_COUNTDOWN          0x6FB6
#define MONTH_START_CASH_LO        0x6FB8
#define MONTH_START_CASH_HI        0x6FBA
#define MONTH_CASH_DELTA_LO        0x6FBC
#define MONTH_CASH_DELTA_HI        0x6FBE
#define HUNGER_LO                  0x6FC0
#define HUNGER_HI                  0x6FC2
#define REDRAW                     0x6FC8
#define DAY_COUNTER                0x6FC9
#define DAY_IN_MONTH               0x6FCB
#define DAYS_IN_MONTH              0x6FCF
#define WORKING_CASH_LO            0xBAD4
#define WORKING_CASH_HI            0xBAD6
#define ADMISSION_LO               0xBF56
#define ADMISSION_HI               0xBF58
#define PERIOD_DAY                 0xBF61
#define PERIODS                    0xBF63
#define LEAVE_PENDING              0xBF97
#define LEAVE_TYPE                 0xBF99
#define EVENT_TIMER                0xBF9D
#define FEED_BOOST                 0xBFB9
#define LOAN_LO                    0xBFBB
#define LOAN_HI                    0xBFBD
#define VARS_PTR                   0xBFC7
#define QUARTER_PENDING            0xBFDD
#define VISITORS_LO                0xBFDF
#define VISITORS_HI                0xBFE1
#define QUARTER                    0xCCFA
#define YEAR                       0xCCFC
#define MONTH                      0xCCFE
#define PEN_STATE                  0x438E
#define PEN_SPECIES                0x4392
#define PEN_DINOS                  0x4394
#define STAFF_WAGES                0x5D49
#define MSG_BUF                    (-0x80)
#define VALUE_HI                   (-0x2)
#define VALUE_LO                   (-0x4)
#define LEAVE_PICK                 (-0x6)
#define DINO_TOTAL                 (-0x8)
#define PEN_SEG                    (-0xA)
#define PEN_PTR                    (-0xC)
#define EXCESS_HI                  (-0xE)
#define EXCESS_LO                  (-0x10)
#define COUNT_B                    (-0x12)
#define COUNT_A                    (-0x14)
#define DINO_SUM_HI                (-0x1A)
#define DINO_SUM_LO                (-0x1C)
#define LEDGER_VISITORS_HI_NEG     0x340B
#define LEDGER_VISITORS_LO_NEG     0x340D
#define LEDGER_ADMISSION_HI_NEG    0x34FB
#define LEDGER_ADMISSION_LO_NEG    0x34FD
#define LEDGER_SHOPS_A_NEG         0x35ED
#define LEDGER_SHOPS_B_NEG         0x3665
#define LEDGER_LOAN_HI_NEG         0x3DE3
#define LEDGER_LOAN_LO_NEG         0x3DE5
#define QUARTER_ADMISSION_HI_NEG   0x4033
#define QUARTER_ADMISSION_LO_NEG   0x4035
#define SAVED_STAFF_NEG            0x460A
#define STOCK_6F9A                 0x6F9A
#define STOCK_6F9C                 0x6F9C
#define STOCK_6F9E                 0x6F9E
#define NO_STAFF_WEEKS             0xBF9F
#define MONTHS_PLAYED              0xBFA1

// Old lifted code, kept for review:
//
// void fn_2DC93(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2DC93");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x80)); /* sub sp, 0x80 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2DC93_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2DC93_000014:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FC9), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FC9] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2DC93_000024;   /* je 0x0024 */
//     goto L_fn_2DC93_000746;                  /* jmp 0x0746 */
// L_fn_2DC93_000024:;
//     mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x0)); /* mov byte ds:[0x6FC8], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0038; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF63], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15A))); /* mov ax, word es:[bx+0x15A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x158))); /* mov dx, word es:[bx+0x158] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_g(cpu)) goto L_fn_2DC93_000068;   /* jg 0x0068 */
//     if (cc_l(cpu)) goto L_fn_2DC93_00005D;   /* jl 0x005D */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_ae(cpu)) goto L_fn_2DC93_000068;  /* jae 0x0068 */
// L_fn_2DC93_00005D:;
//     cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF63)); /* mov ax, word ds:[0xBF63] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
// L_fn_2DC93_000068:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_00009C;   /* je 0x009C */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF97] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_00007D;   /* je 0x007D */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
// L_fn_2DC93_00007D:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x6F88] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
//     mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
// L_fn_2DC93_00009C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x8); /* cmp word ds:[0xBF63], 0x8 */
//     if (cc_ge(cpu)) goto L_fn_2DC93_0000A6;  /* jge 0x00A6 */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
// L_fn_2DC93_0000A6:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1E);              /* mov bx, 0x1E */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00AF; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_2DC93_0000B8;   /* je 0x00B8 */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
// L_fn_2DC93_0000B8:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x5E63); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00BE; recomp_div0("idiv16"); } } /* idiv word ds:[0x5E63] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2DC93_000166;                  /* jmp 0x0166 */
// L_fn_2DC93_0000CA:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp ax, word ds:[0x5E63] */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0000D8;  /* jne 0x00D8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
// L_fn_2DC93_0000D8:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_000162;   /* je 0x0162 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
//     mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(0x7)); /* mov word ds:[0xBF97], 0x7 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6F88] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_00010E;   /* je 0x010E */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
// L_fn_2DC93_00010E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0129; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xD2)); /* add dx, 0xD2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x80)); /* lea ax, word ss:[bp+-0x80] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x80)); /* lea ax, word ss:[bp+-0x80] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
//     goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
// L_fn_2DC93_000162:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_2DC93_000166:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
//     if (cc_ge(cpu)) goto L_fn_2DC93_00016F;  /* jge 0x016F */
//     RECOMP_TICK(cpu);
//     goto L_fn_2DC93_0000CA;                  /* jmp 0x00CA */
// L_fn_2DC93_00016F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_00017A;   /* je 0x017A */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF9D] */
// L_fn_2DC93_00017A:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FCB] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2B10F(cpu);                           /* call 0xD47C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_000199;   /* je 0x0199 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6FB6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_000199;  /* jne 0x0199 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27B6F(cpu);                           /* call 27B0:006F */
// L_fn_2DC93_000199:;
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2BB56(cpu);                           /* call 0xDEC3 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA6)); /* mov ax, word ds:[0x6FA6] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x35ED), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x35ED], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAA)); /* mov ax, word ds:[0x6FAA] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3665), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x3665], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FCF))); /* mov al, byte ds:[bx+0x6FCF] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FCB)); /* cmp ax, word ds:[0x6FCB] */
//     if (cc_e(cpu)) goto L_fn_2DC93_0001CA;   /* je 0x01CA */
//     goto L_fn_2DC93_000557;                  /* jmp 0x0557 */
// L_fn_2DC93_0001CA:;
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB4)); /* mov ax, word ds:[0x6FB4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB2)); /* mov dx, word ds:[0x6FB2] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x340B], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340D), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x340D], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov ax, word ds:[0xBF58] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov dx, word ds:[0xBF56] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x34FB], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FD), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x34FD], dx */
//     mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033))); /* mov ax, word ds:[bx+-0x4033] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov dx, word ds:[bx+-0x4035] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x34FB], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FD), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x34FD], dx */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C1BE(cpu);                           /* call 0xE52B */
//     mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6FB8))); /* sub dx, word ds:[0x6FB8] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FBA), 16)); /* sbb ax, word ds:[0x6FBA] */
//     mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBE], ax */
//     mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FBC], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
//     mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFBD); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFBD] */
//     if (cc_ne(cpu)) goto L_fn_2DC93_000254;  /* jne 0x0254 */
//     goto L_fn_2DC93_00052B;                  /* jmp 0x052B */
// L_fn_2DC93_000254:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E3ED(cpu);                           /* call 0x075A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp ax, word ds:[0xBFBD] */
//     if (cc_g(cpu)) goto L_fn_2DC93_0002AD;   /* jg 0x02AD */
//     if (cc_l(cpu)) goto L_fn_2DC93_000293;   /* jl 0x0293 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp dx, word ds:[0xBFBB] */
//     if (cc_ae(cpu)) goto L_fn_2DC93_0002AD;  /* jae 0x02AD */
// L_fn_2DC93_000293:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* sub word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* sbb word ss:[bp+-0x2], dx */
// L_fn_2DC93_0002AD:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* sub word ds:[0xBFBB], dx */
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* sbb word ds:[0xBFBD], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
//     if (cc_le(cpu)) goto L_fn_2DC93_0002C5;  /* jle 0x02C5 */
//     goto L_fn_2DC93_0004F2;                  /* jmp 0x04F2 */
// L_fn_2DC93_0002C5:;
//     if (cc_l(cpu)) goto L_fn_2DC93_0002D1;   /* jl 0x02D1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
//     if (cc_b(cpu)) goto L_fn_2DC93_0002D1;   /* jb 0x02D1 */
//     goto L_fn_2DC93_0004F2;                  /* jmp 0x04F2 */
// L_fn_2DC93_0002D1:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5852), 0xFFFF); /* cmp word ds:[0x5852], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0002F8;  /* jne 0x02F8 */
//     goto L_fn_2DC93_00040A;                  /* jmp 0x040A */
// L_fn_2DC93_0002F8:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xFFFF)); /* mov word ds:[0x6873], 0xFFFF */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5852)); /* mov bx, word ds:[0x5852] */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_2DC93_00030A;  /* jbe 0x030A */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_00030A:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x53EF)); /* jmp word cs:[bx+0x53EF] */
//       switch (_t) {
//         case 0x4FB4: goto L_fn_2DC93_000311;
//         case 0x5086: goto L_fn_2DC93_0003E3;
//         case 0x518A: goto L_fn_2DC93_0004E7;
//         case 0x508F: goto L_fn_2DC93_0003EC;
//         case 0x5098: goto L_fn_2DC93_0003F5;
//         case 0x50A1: goto L_fn_2DC93_0003FE;
//         default: recomp_dispatch(cpu, SEG_28FF, _t); return;
//       } }
// L_fn_2DC93_000311:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1A], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1C], 0x0 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2DC93_000386;                  /* jmp 0x0386 */
// L_fn_2DC93_000327:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2DC93_000385;   /* je 0x0385 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x4392))); /* mov ax, word ds:[si+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x454A))); /* mov ax, word ds:[si+0x454A] */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), cpu->ax))); /* add word ss:[bp+-0x1C], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), cpu->dx, 16))); /* adc word ss:[bp+-0x1A], dx */
// L_fn_2DC93_000385:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2DC93_000386:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_000327;   /* jl 0x0327 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F94)); /* mov dx, word ds:[0x6F94] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F96))); /* add dx, word ds:[0x6F96] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F98))); /* add dx, word ds:[0x6F98] */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_l(cpu)) goto L_fn_2DC93_0003B7;   /* jl 0x03B7 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F9A)); /* mov dx, word ds:[0x6F9A] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F9C))); /* add dx, word ds:[0x6F9C] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F9E))); /* add dx, word ds:[0x6F9E] */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_ge(cpu)) goto L_fn_2DC93_0003C0;  /* jge 0x03C0 */
// L_fn_2DC93_0003B7:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEF)); /* mov word ds:[0x6873], 0xEF */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003C0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x0); /* cmp word ss:[bp+-0x1A], 0x0 */
//     if (cc_l(cpu)) goto L_fn_2DC93_0003D7;   /* jl 0x03D7 */
//     if (cc_g(cpu)) goto L_fn_2DC93_0003CE;   /* jg 0x03CE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), 0x2); /* cmp word ss:[bp+-0x1C], 0x2 */
//     if (cc_be(cpu)) goto L_fn_2DC93_0003D7;  /* jbe 0x03D7 */
// L_fn_2DC93_0003CE:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xF0)); /* mov word ds:[0x6873], 0xF0 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003D7:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003E3:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE8)); /* mov word ds:[0x6873], 0xE8 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003EC:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE9)); /* mov word ds:[0x6873], 0xE9 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003F5:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE9)); /* mov word ds:[0x6873], 0xE9 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0003FE:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEA)); /* mov word ds:[0x6873], 0xEA */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_00040A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), 0x0); /* cmp word ds:[0xBFE1], 0x0 */
//     if (cc_be(cpu)) goto L_fn_2DC93_000414;  /* jbe 0x0414 */
//     goto L_fn_2DC93_0004BD;                  /* jmp 0x04BD */
// L_fn_2DC93_000414:;
//     if (cc_b(cpu)) goto L_fn_2DC93_000420;   /* jb 0x0420 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), 0xA); /* cmp word ds:[0xBFDF], 0xA */
//     if (cc_b(cpu)) goto L_fn_2DC93_000420;   /* jb 0x0420 */
//     goto L_fn_2DC93_0004BD;                  /* jmp 0x04BD */
// L_fn_2DC93_000420:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2DC93_000460;                  /* jmp 0x0460 */
// L_fn_2DC93_00042C:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2DC93_00045F;   /* je 0x045F */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax))); /* add word ss:[bp+-0x14], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF); /* cmp word ds:[bx+0x438E], 0xFFFF */
//     if (cc_g(cpu)) goto L_fn_2DC93_00045F;   /* jg 0x045F */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x12] */
// L_fn_2DC93_00045F:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2DC93_000460:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_00042C;   /* jl 0x042C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_000473;  /* jne 0x0473 */
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEB)); /* mov word ds:[0x6873], 0xEB */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_000473:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 0x0); /* cmp word ss:[bp+-0x12], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_000481;   /* je 0x0481 */
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEC)); /* mov word ds:[0x6873], 0xEC */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_000481:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC0)); /* mov ax, word ds:[0x6FC0] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x6FC2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x6FC2] */
//     if (cc_e(cpu)) goto L_fn_2DC93_000492;   /* je 0x0492 */
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xED)); /* mov word ds:[0x6873], 0xED */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_000492:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033)), 0x0); /* cmp word ds:[bx+-0x4033], 0x0 */
//     if (cc_b(cpu)) goto L_fn_2DC93_0004B3;   /* jb 0x04B3 */
//     if (cc_a(cpu)) goto L_fn_2DC93_0004AB;   /* ja 0x04AB */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035)), 0x1F4); /* cmp word ds:[bx+-0x4035], 0x1F4 */
//     if (cc_be(cpu)) goto L_fn_2DC93_0004B3;  /* jbe 0x04B3 */
// L_fn_2DC93_0004AB:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEE)); /* mov word ds:[0x6873], 0xEE */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0004B3:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0004BD:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2DC93_0004CD;                  /* jmp 0x04CD */
// L_fn_2DC93_0004C1:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0004D3;  /* jne 0x04D3 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2DC93_0004CD:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_0004C1;   /* jl 0x04C1 */
// L_fn_2DC93_0004D3:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0004E1;  /* jne 0x04E1 */
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE6)); /* mov word ds:[0x6873], 0xE6 */
//     goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
// L_fn_2DC93_0004E1:;
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
// L_fn_2DC93_0004E7:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E598(cpu);                           /* call 0x0905 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2DC93_0004F2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), 0x0); /* cmp word ds:[0xBFBD], 0x0 */
//     if (cc_g(cpu)) goto L_fn_2DC93_00052B;   /* jg 0x052B */
//     if (cc_ne(cpu)) goto L_fn_2DC93_000502;  /* jne 0x0502 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), 0x0); /* cmp word ds:[0xBFBB], 0x0 */
//     if (cc_a(cpu)) goto L_fn_2DC93_00052B;   /* ja 0x052B */
// L_fn_2DC93_000502:;
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(0x0)); /* mov word ds:[0xBFBD], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(0x0)); /* mov word ds:[0xBFBB], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2DC93_00052B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFA1), 0x18); /* cmp word ds:[0xBFA1], 0x18 */
//     if (cc_ge(cpu)) goto L_fn_2DC93_000536;  /* jge 0x0536 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBFA1, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFA1), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBFA1] */
// L_fn_2DC93_000536:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCCFE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0541; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_2DC93_000552;  /* jne 0x0552 */
//     mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(0x1)); /* mov word ds:[0xBFDD], 0x1 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
// L_fn_2DC93_000552:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B342(cpu);                           /* call 0B29:00B2 */
// L_fn_2DC93_000557:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC9)); /* mov ax, word ds:[0x6FC9] */
//     cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x055E; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0005D8;  /* jne 0x05D8 */
//     mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
//     mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2B864(cpu);                           /* call 0xDBD1 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C335(cpu);                           /* call 0xE6A2 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CA76(cpu);                           /* call 0xEDE3 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD45(cpu);                           /* call 0xF0B2 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D380(cpu);                           /* call 0xF6ED */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2), 0x0); /* cmp word ds:[0x6FC2], 0x0 */
//     if (cc_b(cpu)) goto L_fn_2DC93_00059E;   /* jb 0x059E */
//     if (cc_a(cpu)) goto L_fn_2DC93_000593;   /* ja 0x0593 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0), 0x1C); /* cmp word ds:[0x6FC0], 0x1C */
//     if (cc_be(cpu)) goto L_fn_2DC93_00059E;  /* jbe 0x059E */
// L_fn_2DC93_000593:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x6); /* cmp word ds:[0xBF63], 0x6 */
//     if (cc_l(cpu)) goto L_fn_2DC93_00059E;   /* jl 0x059E */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2DB46(cpu);                           /* call 0xFEB3 */
// L_fn_2DC93_00059E:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF61), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF61] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F88), 0x0); /* cmp word ds:[0x6F88], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0005D2;  /* jne 0x05D2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
//     if (cc_g(cpu)) goto L_fn_2DC93_0005D2;   /* jg 0x05D2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x4); /* cmp word ds:[0xBF63], 0x4 */
//     if (cc_l(cpu)) goto L_fn_2DC93_0005D8;   /* jl 0x05D8 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF9F] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
//     if (cc_le(cpu)) goto L_fn_2DC93_0005D8;  /* jle 0x05D8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0005D8;  /* jne 0x05D8 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17257(cpu);                           /* call 13C5:3607 */
//     goto L_fn_2DC93_0005D8;                  /* jmp 0x05D8 */
//     goto L_fn_2DC93_0005D8;                  /* jmp 0x05D8 */
// L_fn_2DC93_0005D2:;
//     mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
// L_fn_2DC93_0005D8:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FCF))); /* mov al, byte ds:[bx+0x6FCF] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FCB)); /* cmp ax, word ds:[0x6FCB] */
//     if (cc_e(cpu)) goto L_fn_2DC93_0005F0;   /* je 0x05F0 */
//     goto L_fn_2DC93_0006F4;                  /* jmp 0x06F4 */
// L_fn_2DC93_0005F0:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E3ED(cpu);                           /* call 0x075A */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp dx, word ds:[0xBFBD] */
//     if (cc_g(cpu)) goto L_fn_2DC93_00060A;   /* jg 0x060A */
//     if (cc_l(cpu)) goto L_fn_2DC93_000603;   /* jl 0x0603 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp ax, word ds:[0xBFBB] */
//     if (cc_ae(cpu)) goto L_fn_2DC93_00060A;  /* jae 0x060A */
// L_fn_2DC93_000603:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E3ED(cpu);                           /* call 0x075A */
//     goto L_fn_2DC93_000611;                  /* jmp 0x0611 */
// L_fn_2DC93_00060A:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov dx, word ds:[0xBFBD] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
// L_fn_2DC93_000611:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2DC93_00063F;                  /* jmp 0x063F */
// L_fn_2DC93_00061B:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+0x5D49] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2DC93_00063F:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_00061B;   /* jl 0x061B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_l(cpu)) goto L_fn_2DC93_00067F;   /* jl 0x067F */
//     if (cc_g(cpu)) goto L_fn_2DC93_000659;   /* jg 0x0659 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_be(cpu)) goto L_fn_2DC93_00067F;  /* jbe 0x067F */
// L_fn_2DC93_000659:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_25852(cpu);                           /* call 234B:23A2 */
//     { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
//     if (cc_e(cpu)) goto L_fn_2DC93_00067F;   /* je 0x067F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2DC93_00067F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xC], 0x4384 */
//     goto L_fn_2DC93_0006A2;                  /* jmp 0x06A2 */
// L_fn_2DC93_000690:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2DC93_0006A1;   /* je 0x06A1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
// L_fn_2DC93_0006A1:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2DC93_0006A2:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_000690;   /* jl 0x0690 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x1); /* cmp word ds:[0xCCFE], 0x1 */
//     if (cc_e(cpu)) goto L_fn_2DC93_0006B5;   /* je 0x06B5 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x7); /* cmp word ds:[0xCCFE], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
// L_fn_2DC93_0006B5:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2DC93_0006F4;   /* je 0x06F4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x4); /* cmp word ds:[0xBF63], 0x4 */
//     if (cc_l(cpu)) goto L_fn_2DC93_0006F4;   /* jl 0x06F4 */
//     mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x1)); /* mov byte ds:[0xBFB9], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC0)); /* mov ax, word ds:[0x6FC0] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x6FC2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x6FC2] */
//     if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x8A);              /* mov ax, 0x8A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2DC93_0006F4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x5F5); /* cmp word ds:[0x5C3C], 0x5F5 */
//     if (cc_l(cpu)) goto L_fn_2DC93_000746;   /* jl 0x0746 */
//     if (cc_g(cpu)) goto L_fn_2DC93_000706;   /* jg 0x0706 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0xE100); /* cmp word ds:[0x5C3A], 0xE100 */
//     if (cc_be(cpu)) goto L_fn_2DC93_000746;  /* jbe 0x0746 */
// L_fn_2DC93_000706:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1F00)); /* add dx, 0x1F00 */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0xFA0A, 16)); /* adc ax, 0xFA0A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
//     if (cc_g(cpu)) goto L_fn_2DC93_000746;   /* jg 0x0746 */
//     if (cc_l(cpu)) goto L_fn_2DC93_00073A;   /* jl 0x073A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
//     if (cc_ae(cpu)) goto L_fn_2DC93_000746;  /* jae 0x0746 */
// L_fn_2DC93_00073A:;
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(0x0)); /* mov word ds:[0xBAD6], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(0x0)); /* mov word ds:[0xBAD4], 0x0 */
// L_fn_2DC93_000746:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->ah = (uint8_t)(0x4F);               /* mov ah, 0x4F */
//     { uint8_t _t = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76)); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint8_t)(cpu->dl)); cpu->dl = (uint8_t)(_t); } /* xchg byte ds:[bx+si+-0x76], dl */
//     push16(cpu, cpu->cx);                    /* push cx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint16_t)(pop16(cpu))); /* pop word ds:[bx+si+-0x76] */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5550)); /* mov ax, word ds:[0x5550] */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2DC93_00076B;   /* ja 0x076B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2DC93_00076B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0173E(cpu);                           /* call 0000:173E */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_l(cpu)) goto L_fn_2DC93_000792;   /* jl 0x0792 */
//     if (cc_g(cpu)) goto L_fn_2DC93_00078D;   /* jg 0x078D */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_be(cpu)) goto L_fn_2DC93_000792;  /* jbe 0x0792 */
// L_fn_2DC93_00078D:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_2DC93_000794;                  /* jmp 0x0794 */
// L_fn_2DC93_000792:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_2DC93_000794:;
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142))); /* mov cx, word es:[bx+0x142] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140))); /* mov bx, word es:[bx+0x140] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2DC93_0007E8;   /* ja 0x07E8 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2DC93_0007E8:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2DC93_000893;                  /* jmp 0x0893 */
// L_fn_2DC93_0007ED:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_2DC93_00081F;  /* jle 0x081F */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov dx, word ds:[0xCCFC] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0814; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
// L_fn_2DC93_00081F:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2DC93_000892;   /* je 0x0892 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0874; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
// L_fn_2DC93_000892:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2DC93_000893:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2DC93_00089B;  /* jge 0x089B */
//     RECOMP_TICK(cpu);
//     goto L_fn_2DC93_0007ED;                  /* jmp 0x07ED */
// L_fn_2DC93_00089B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2DC93_0008F0;                  /* jmp 0x08F0 */
// L_fn_2DC93_0008AE:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2DC93_0008F0:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2DC93_0008AE;   /* jl 0x08AE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2DC93_000910;   /* ja 0x0910 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2DC93_000910:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2DC93_000928;   /* je 0x0928 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2DC93_000928:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1834F(cpu);                           /* call 17E5:04FF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void daily_simulation_step(CPU *cpu)
{
    /* Prologue: frame of 0x80 bytes (message buffer bp-0x80), SI and DI saved, stack check. */
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2DC93");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x80)); /* sub sp, 0x80 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    /* Day counter ds:DAY_COUNTER++; only when fn_0C5D0() == 0. */
    stack_check(cpu, SEG_28FF);
    mem_write16(cpu, cpu->ds, DAY_COUNTER, inc16(cpu, mem_read16(cpu, cpu->ds, DAY_COUNTER))); /* inc word ds:[DAY_COUNTER] */
    far_call(cpu, SEG_28FF, fn_0C5D0);       /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) {
    mem_write8(cpu, cpu->ds, REDRAW, (uint8_t)(0x0)); /* mov byte ds:[REDRAW], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, YEAR)); /* mov ax, word ds:[YEAR] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov ax, word ds:[MONTH] */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0038; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ds, PERIODS, (uint16_t)(cpu->dx)); /* mov word ds:[PERIODS], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15A))); /* mov ax, word es:[bx+0x15A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x158))); /* mov dx, word es:[bx+0x158] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp ax, word ds:[WORKING_CASH_HI] */
        /* Working cash > vars+0x158: ds:PERIODS *= 2. */
        int rich;
        if (cc_g(cpu)) {
            rich = 0;
        } else if (cc_l(cpu)) {
            rich = 1;
        } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp dx, word ds:[WORKING_CASH_LO] */
            rich = !cc_ae(cpu);
        }
        if (rich) {
    cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PERIODS)); /* mov ax, word ds:[PERIODS] */
    imul16(cpu, cpu->dx); /* imul dx */
    mem_write16(cpu, cpu->ds, PERIODS, (uint16_t)(cpu->ax)); /* mov word ds:[PERIODS], ax */
        }
        /* Staff on leave ds:HIRE_PENDING. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LEAVE_PENDING), 0x0); /* cmp word ds:[LEAVE_PENDING], 0x0 */
        if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, LEAVE_PENDING, dec16(cpu, mem_read16(cpu, cpu->ds, LEAVE_PENDING))); /* dec word ds:[LEAVE_PENDING] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LEAVE_PENDING), 0x0); /* cmp word ds:[LEAVE_PENDING], 0x0 */
            if (cc_e(cpu)) {
                /* Leave over: the staff member returns. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LEAVE_TYPE)); /* mov bx, word ds:[LEAVE_TYPE] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT), inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)))); /* inc word ds:[bx+STAFF_COUNT] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LEAVE_TYPE)); /* mov bx, word ds:[LEAVE_TYPE] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG), inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG)))); /* inc word ds:[bx+-SAVED_STAFF_NEG] */
    mem_write8(cpu, cpu->ds, REDRAW, (uint8_t)(0x1)); /* mov byte ds:[REDRAW], 0x1 */
            }
        } else {
            /* No leave pending: after the first periods, 1 in 30 chance a staff member leaves. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x8); /* cmp word ds:[PERIODS], 0x8 */
            if (cc_ge(cpu)) {
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1E);              /* mov bx, 0x1E */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00AF; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
                if (cc_e(cpu)) {
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, STAFF_TYPES); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00BE; recomp_div0("idiv16"); } } /* idiv word ds:[STAFF_TYPES] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK), (uint16_t)(cpu->dx)); /* mov word ss:[bp+LEAVE_PICK], dx */
    cpu->di = logic16(cpu, 0); /* xor di, di */
                    for (;;) {
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp di, word ds:[STAFF_TYPES] */
                        RECOMP_TICK(cpu);
                        if (cc_ge(cpu)) {
                            break;
                        }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov ax, word ss:[bp+LEAVE_PICK] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp ax, word ds:[STAFF_TYPES] */
                        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK), (uint16_t)(0x0)); /* mov word ss:[bp+LEAVE_PICK], 0x0 */
                        }
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov bx, word ss:[bp+LEAVE_PICK] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)), 0x0); /* cmp word ds:[bx+STAFF_COUNT], 0x0 */
                        if (cc_e(cpu)) {
    cpu->di = inc16(cpu, cpu->di); /* inc di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK), inc16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK)))); /* inc word ss:[bp+LEAVE_PICK] */
                        } else {
                            /* This staff type leaves for 7 days; show the message. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov ax, word ss:[bp+LEAVE_PICK] */
    mem_write16(cpu, cpu->ds, LEAVE_TYPE, (uint16_t)(cpu->ax)); /* mov word ds:[LEAVE_TYPE], ax */
    mem_write16(cpu, cpu->ds, LEAVE_PENDING, (uint16_t)(0x7)); /* mov word ds:[LEAVE_PENDING], 0x7 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov bx, word ss:[bp+LEAVE_PICK] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT), dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)))); /* dec word ds:[bx+STAFF_COUNT] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov bx, word ss:[bp+LEAVE_PICK] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG)), 0x0); /* cmp word ds:[bx+-SAVED_STAFF_NEG], 0x0 */
                            if (!cc_e(cpu)) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov bx, word ss:[bp+LEAVE_PICK] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG), dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG)))); /* dec word ds:[bx+-SAVED_STAFF_NEG] */
                            }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LEAVE_PICK))); /* mov ax, word ss:[bp+LEAVE_PICK] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0129; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xD2)); /* add dx, 0xD2 */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + MSG_BUF)); /* lea ax, word ss:[bp+MSG_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write8(cpu, cpu->ds, REDRAW, (uint8_t)(0x1)); /* mov byte ds:[REDRAW], 0x1 */
                            break;
                        }
                    }
                }
            }
        }
        /* Event timer countdown; day-in-month counter ds:DAY_IN_MONTH++. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EVENT_TIMER), 0x0); /* cmp word ds:[EVENT_TIMER], 0x0 */
        if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, EVENT_TIMER, dec16(cpu, mem_read16(cpu, cpu->ds, EVENT_TIMER))); /* dec word ds:[EVENT_TIMER] */
        }
        /* Attendance and admission revenue; auction removal countdown. */
    mem_write16(cpu, cpu->ds, DAY_IN_MONTH, inc16(cpu, mem_read16(cpu, cpu->ds, DAY_IN_MONTH))); /* inc word ds:[DAY_IN_MONTH] */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2B10F);            /* call 0xD47C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_COUNTDOWN), 0x0); /* cmp word ds:[AUCTION_COUNTDOWN], 0x0 */
        if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, AUCTION_COUNTDOWN, dec16(cpu, mem_read16(cpu, cpu->ds, AUCTION_COUNTDOWN))); /* dec word ds:[AUCTION_COUNTDOWN] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AUCTION_COUNTDOWN), 0x0); /* cmp word ds:[AUCTION_COUNTDOWN], 0x0 */
            if (cc_e(cpu)) {
    far_call(cpu, SEG_28FF, fn_27B6F);       /* call 27B0:006F */
            }
        }
        /* Concession sales; record building counts for the month. */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2BB56);            /* call 0xDEC3 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_COUNTS)); /* mov ax, word ds:[BUILDING_COUNTS] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SHOPS_A_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_SHOPS_A_NEG], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SHOP_COUNT_B)); /* mov ax, word ds:[SHOP_COUNT_B] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_SHOPS_B_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_SHOPS_B_NEG], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DAYS_IN_MONTH))); /* mov al, byte ds:[bx+DAYS_IN_MONTH] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DAY_IN_MONTH)); /* cmp ax, word ds:[DAY_IN_MONTH] */
        if (cc_e(cpu)) {
            /* Month end. */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_TOTAL_HI)); /* mov ax, word ds:[VISITORS_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_TOTAL_LO)); /* mov dx, word ds:[VISITORS_TOTAL_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_VISITORS_HI_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_VISITORS_HI_NEG], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_VISITORS_LO_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-LEDGER_VISITORS_LO_NEG], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* mov ax, word ds:[ADMISSION_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* mov dx, word ds:[ADMISSION_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADMISSION_HI_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_ADMISSION_HI_NEG], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADMISSION_LO_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-LEDGER_ADMISSION_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, VISITORS_TOTAL_HI, (uint16_t)(0x0)); /* mov word ds:[VISITORS_TOTAL_HI], 0x0 */
    mem_write16(cpu, cpu->ds, VISITORS_TOTAL_LO, (uint16_t)(0x0)); /* mov word ds:[VISITORS_TOTAL_LO], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, QUARTER)); /* mov bx, word ds:[QUARTER] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_HI_NEG))); /* mov ax, word ds:[bx+-QUARTER_ADMISSION_HI_NEG] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_LO_NEG))); /* mov dx, word ds:[bx+-QUARTER_ADMISSION_LO_NEG] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADMISSION_HI_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-LEDGER_ADMISSION_HI_NEG], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADMISSION_LO_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-LEDGER_ADMISSION_LO_NEG], dx */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2C1BE);            /* call 0xE52B */
    mem_write16(cpu, cpu->ds, DAY_IN_MONTH, (uint16_t)(0x0)); /* mov word ds:[DAY_IN_MONTH], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, MONTH_START_CASH_LO))); /* sub dx, word ds:[MONTH_START_CASH_LO] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, MONTH_START_CASH_HI), 16)); /* sbb ax, word ds:[MONTH_START_CASH_HI] */
    mem_write16(cpu, cpu->ds, MONTH_CASH_DELTA_HI, (uint16_t)(cpu->ax)); /* mov word ds:[MONTH_CASH_DELTA_HI], ax */
    mem_write16(cpu, cpu->ds, MONTH_CASH_DELTA_LO, (uint16_t)(cpu->dx)); /* mov word ds:[MONTH_CASH_DELTA_LO], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
    mem_write16(cpu, cpu->ds, MONTH_START_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[MONTH_START_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, MONTH_START_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[MONTH_START_CASH_LO], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LOAN_LO)); /* mov ax, word ds:[LOAN_LO] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, LOAN_HI); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[LOAN_HI] */
            if (cc_ne(cpu)) {
                /* Loan outstanding: monthly payment, subtract from cash, add to ledger. */
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2E3ED);            /* call 0x075A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+VALUE_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+VALUE_LO], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI))); /* mov ax, word ss:[bp+VALUE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO))); /* mov dx, word ss:[bp+VALUE_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* sub word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* sbb word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), cpu->dx))); /* sub word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), cpu->ax, 16))); /* sbb word ds:[COMMITTED_CASH_HI], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_LOAN_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_LOAN_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_LOAN_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_LOAN_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_LOAN_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_LOAN_HI_NEG], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LOAN_HI)); /* cmp ax, word ds:[LOAN_HI] */
                int small;
                if (cc_g(cpu)) {
                    small = 0;
                } else if (cc_l(cpu)) {
                    small = 1;
                } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, LOAN_LO)); /* cmp dx, word ds:[LOAN_LO] */
                    small = !cc_ae(cpu);
                }
                if (small) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, LOAN_HI)); /* push word ds:[LOAN_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO)); /* push word ds:[LOAN_LO] */
    far_call(cpu, SEG_28FF, fn_0172F);       /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO)), cpu->ax))); /* sub word ss:[bp+VALUE_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI)), cpu->dx, 16))); /* sbb word ss:[bp+VALUE_HI], dx */
                }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI))); /* mov ax, word ss:[bp+VALUE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO))); /* mov dx, word ss:[bp+VALUE_LO] */
    mem_write16(cpu, cpu->ds, LOAN_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO), cpu->dx))); /* sub word ds:[LOAN_LO], dx */
    mem_write16(cpu, cpu->ds, LOAN_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, LOAN_HI), cpu->ax, 16))); /* sbb word ds:[LOAN_HI], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), 0x0); /* cmp word ds:[COMMITTED_CASH_HI], 0x0 */
                /* Committed cash negative: bankruptcy dialog. */
                int broke;
                if (cc_le(cpu)) {
                    if (cc_l(cpu)) {
                        broke = 1;
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), 0x0); /* cmp word ds:[COMMITTED_CASH_LO], 0x0 */
                        broke = cc_b(cpu);
                    }
                } else {
                    broke = 0;
                }
                if (broke) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DIALOG_RESULT), 0xFFFF); /* cmp word ds:[DIALOG_RESULT], 0xFFFF */
                    if (!cc_ne(cpu)) {
                        /* Visitors decide: few visitors, pens and hunger decide the ending. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI), 0x0); /* cmp word ds:[VISITORS_HI], 0x0 */
                        int few;
                        if (cc_be(cpu)) {
                            if (cc_b(cpu)) {
                                few = 1;
                            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO), 0xA); /* cmp word ds:[VISITORS_LO], 0xA */
                                few = cc_b(cpu);
                            }
                        } else {
                            few = 0;
                        }
                        if (few) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COUNT_B], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COUNT_A], ax */
    cpu->di = logic16(cpu, 0); /* xor di, di */
                            for (;;) {
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
                                RECOMP_TICK(cpu);
                                if (!cc_l(cpu)) {
                                    break;
                                }
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+PEN_SPECIES], 0xFFFF */
                                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* mov ax, word ds:[bx+PEN_DINOS] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A)), cpu->ax))); /* add word ss:[bp+COUNT_A], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE)), 0xFFFF); /* cmp word ds:[bx+PEN_STATE], 0xFFFF */
                                    if (!cc_g(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B), inc16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B)))); /* inc word ss:[bp+COUNT_B] */
                                    }
                                }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
                            }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A)), 0x0); /* cmp word ss:[bp+COUNT_A], 0x0 */
                            if (!cc_ne(cpu)) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xEB)); /* mov word ds:[END_REASON], 0xEB */
                            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B)), 0x0); /* cmp word ss:[bp+COUNT_B], 0x0 */
                                if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xEC)); /* mov word ds:[END_REASON], 0xEC */
                                } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, HUNGER_LO)); /* mov ax, word ds:[HUNGER_LO] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, HUNGER_HI); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[HUNGER_HI] */
                                    if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xED)); /* mov word ds:[END_REASON], 0xED */
                                    } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, QUARTER)); /* mov bx, word ds:[QUARTER] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_HI_NEG)), 0x0); /* cmp word ds:[bx+-QUARTER_ADMISSION_HI_NEG], 0x0 */
                                        int high;
                                        if (cc_b(cpu)) {
                                            high = 0;
                                        } else if (cc_a(cpu)) {
                                            high = 1;
                                        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_LO_NEG)), 0x1F4); /* cmp word ds:[bx+-QUARTER_ADMISSION_LO_NEG], 0x1F4 */
                                            high = !cc_be(cpu);
                                        }
                                        if (high) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xEE)); /* mov word ds:[END_REASON], 0xEE */
                                        } else {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE7)); /* mov word ds:[END_REASON], 0xE7 */
                                        }
                                    }
                                }
                            }
                        } else {
                            /* Find the first staff type with staff. */
    cpu->di = logic16(cpu, 0); /* xor di, di */
                            for (;;) {
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp di, word ds:[STAFF_TYPES] */
                                RECOMP_TICK(cpu);
                                if (!cc_l(cpu)) {
                                    break;
                                }
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)), 0x0); /* cmp word ds:[bx+STAFF_COUNT], 0x0 */
                                if (cc_ne(cpu)) {
                                    break;
                                }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
                            }
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp di, word ds:[STAFF_TYPES] */
                            if (cc_ne(cpu)) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE7)); /* mov word ds:[END_REASON], 0xE7 */
                            } else {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE6)); /* mov word ds:[END_REASON], 0xE6 */
                            }
                        }
                    } else {
                        /* Dialog answer ds:DIALOG_RESULT (jump table 0..6). */
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xFFFF)); /* mov word ds:[END_REASON], 0xFFFF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DIALOG_RESULT)); /* mov bx, word ds:[DIALOG_RESULT] */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
                        if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x53EF)); /* jmp word cs:[bx+0x53EF] */
      switch (_t) {
        case 0x4FB4:
            /* Answer 0: check food and dinos. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COUNT_B], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COUNT_A], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_HI), (uint16_t)(0x0)); /* mov word ss:[bp+DINO_SUM_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_LO), (uint16_t)(0x0)); /* mov word ss:[bp+DINO_SUM_LO], 0x0 */
    cpu->di = logic16(cpu, 0); /* xor di, di */
            for (;;) {
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+PEN_SPECIES], 0xFFFF */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov ax, word ds:[bx+PEN_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + COUNT_A)); /* lea ax, word ss:[bp+COUNT_A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + PEN_SPECIES))); /* mov ax, word ds:[si+PEN_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x454A))); /* mov ax, word ds:[si+0x454A] */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* mov ax, word ds:[bx+PEN_DINOS] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_LO)), cpu->ax))); /* add word ss:[bp+DINO_SUM_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_HI)), cpu->dx, 16))); /* adc word ss:[bp+DINO_SUM_HI], dx */
                }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_A))); /* mov ax, word ss:[bp+COUNT_A] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FOOD_STOCK)); /* mov dx, word ds:[FOOD_STOCK] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, FOOD_STOCK_1))); /* add dx, word ds:[FOOD_STOCK_1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, FOOD_STOCK_2))); /* add dx, word ds:[FOOD_STOCK_2] */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
            int low;
            if (cc_l(cpu)) {
                low = 1;
            } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COUNT_B))); /* mov ax, word ss:[bp+COUNT_B] */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, STOCK_6F9A)); /* mov dx, word ds:[STOCK_6F9A] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, STOCK_6F9C))); /* add dx, word ds:[STOCK_6F9C] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, STOCK_6F9E))); /* add dx, word ds:[STOCK_6F9E] */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
                low = !cc_ge(cpu);
            }
            if (low) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xEF)); /* mov word ds:[END_REASON], 0xEF */
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_HI)), 0x0); /* cmp word ss:[bp+DINO_SUM_HI], 0x0 */
                    int many;
                    if (cc_l(cpu)) {
                        many = 0;
                    } else if (cc_g(cpu)) {
                        many = 1;
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_SUM_LO)), 0x2); /* cmp word ss:[bp+DINO_SUM_LO], 0x2 */
                        many = !cc_be(cpu);
                    }
                    if (many) {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xF0)); /* mov word ds:[END_REASON], 0xF0 */
                    } else {
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE7)); /* mov word ds:[END_REASON], 0xE7 */
                    }
            }
            break;
        case 0x5086:
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE8)); /* mov word ds:[END_REASON], 0xE8 */
            break;
        case 0x508F:
        case 0x5098:
            /* Answers 3 and 5. */
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xE9)); /* mov word ds:[END_REASON], 0xE9 */
            break;
        case 0x50A1:
    mem_write16(cpu, cpu->ds, END_REASON, (uint16_t)(0xEA)); /* mov word ds:[END_REASON], 0xEA */
            break;
        case 0x518A:
            break;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
                        }
                    }
                    /* fn_2E598(); return. */
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2E598);            /* call 0x0905 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
                    return;
                }
                /* Cash not negative: loan paid off? */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOAN_HI), 0x0); /* cmp word ds:[LOAN_HI], 0x0 */
                int nopos;
                if (cc_g(cpu)) {
                    nopos = 0;
                } else if (cc_ne(cpu)) {
                    nopos = 1;
                } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO), 0x0); /* cmp word ds:[LOAN_LO], 0x0 */
                    nopos = !cc_a(cpu);
                }
                if (nopos) {
    mem_write16(cpu, cpu->ds, LOAN_HI, (uint16_t)(0x0)); /* mov word ds:[LOAN_HI], 0x0 */
    mem_write16(cpu, cpu->ds, LOAN_LO, (uint16_t)(0x0)); /* mov word ds:[LOAN_LO], 0x0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                }
            }
            /* Month advances; every 3 months a quarter ends. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTHS_PLAYED), 0x18); /* cmp word ds:[MONTHS_PLAYED], 0x18 */
            if (!cc_ge(cpu)) {
    mem_write16(cpu, cpu->ds, MONTHS_PLAYED, inc16(cpu, mem_read16(cpu, cpu->ds, MONTHS_PLAYED))); /* inc word ds:[MONTHS_PLAYED] */
            }
    mem_write16(cpu, cpu->ds, MONTH, inc16(cpu, mem_read16(cpu, cpu->ds, MONTH))); /* inc word ds:[MONTH] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov ax, word ds:[MONTH] */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0541; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, QUARTER_PENDING, (uint16_t)(0x1)); /* mov word ds:[QUARTER_PENDING], 0x1 */
    far_call(cpu, SEG_28FF, fn_0C596);       /* call 0B29:1306 */
            }
    far_call(cpu, SEG_28FF, fn_0B342);       /* call 0B29:00B2 */
        }
        /* Every 7 days: payroll, feeding, random events, disasters, escapes. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DAY_COUNTER)); /* mov ax, word ds:[DAY_COUNTER] */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x055E; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, DAY_COUNTER, (uint16_t)(0x0)); /* mov word ds:[DAY_COUNTER], 0x0 */
    mem_write8(cpu, cpu->ds, REDRAW, (uint8_t)(0x1)); /* mov byte ds:[REDRAW], 0x1 */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2B864);            /* call 0xDBD1 */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2C335);            /* call 0xE6A2 */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2CA76);            /* call 0xEDE3 */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2CD45);            /* call 0xF0B2 */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2D380);            /* call 0xF6ED */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HUNGER_HI), 0x0); /* cmp word ds:[HUNGER_HI], 0x0 */
            int hungry;
            if (cc_b(cpu)) {
                hungry = 0;
            } else if (cc_a(cpu)) {
                hungry = 1;
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HUNGER_LO), 0x1C); /* cmp word ds:[HUNGER_LO], 0x1C */
                hungry = !cc_be(cpu);
            }
            if (hungry) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x6); /* cmp word ds:[PERIODS], 0x6 */
                if (!cc_l(cpu)) {
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2DB46);            /* call 0xFEB3 */
                }
            }
    mem_write16(cpu, cpu->ds, PERIOD_DAY, inc16(cpu, mem_read16(cpu, cpu->ds, PERIOD_DAY))); /* inc word ds:[PERIOD_DAY] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STAFF_COUNT), 0x0); /* cmp word ds:[STAFF_COUNT], 0x0 */
            if (!cc_ne(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, NO_STAFF_WEEKS), 0x4); /* cmp word ds:[NO_STAFF_WEEKS], 0x4 */
                if (!cc_g(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x4); /* cmp word ds:[PERIODS], 0x4 */
                    if (!cc_l(cpu)) {
    mem_write16(cpu, cpu->ds, NO_STAFF_WEEKS, inc16(cpu, mem_read16(cpu, cpu->ds, NO_STAFF_WEEKS))); /* inc word ds:[NO_STAFF_WEEKS] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, NO_STAFF_WEEKS), 0x4); /* cmp word ds:[NO_STAFF_WEEKS], 0x4 */
                        if (!cc_le(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, INPUT_MODE), 0x0); /* cmp word ds:[INPUT_MODE], 0x0 */
                            if (cc_e(cpu)) {
    far_call(cpu, SEG_28FF, fn_17257);       /* call 13C5:3607 */
                            }
                        }
                    }
                }
            } else {
    mem_write16(cpu, cpu->ds, NO_STAFF_WEEKS, (uint16_t)(0x0)); /* mov word ds:[NO_STAFF_WEEKS], 0x0 */
            }
        }
        /* Mid-month (day == days / 2): bills warning. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DAYS_IN_MONTH))); /* mov al, byte ds:[bx+DAYS_IN_MONTH] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DAY_IN_MONTH)); /* cmp ax, word ds:[DAY_IN_MONTH] */
        if (cc_e(cpu)) {
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2E3ED);            /* call 0x075A */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, LOAN_HI)); /* cmp dx, word ds:[LOAN_HI] */
            int less;
            if (cc_g(cpu)) {
                less = 0;
            } else if (cc_l(cpu)) {
                less = 1;
            } else {
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LOAN_LO)); /* cmp ax, word ds:[LOAN_LO] */
                less = !cc_ae(cpu);
            }
            if (less) {
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_2E3ED);            /* call 0x075A */
            } else {
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, LOAN_HI)); /* mov dx, word ds:[LOAN_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LOAN_LO)); /* mov ax, word ds:[LOAN_LO] */
            }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+VALUE_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+VALUE_LO], ax */
    cpu->di = logic16(cpu, 0); /* xor di, di */
            /* Add half the payroll of each staff type. */
            for (;;) {
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp di, word ds:[STAFF_TYPES] */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+STAFF_COUNT] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_WAGES)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+STAFF_WAGES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO)), cpu->ax))); /* add word ss:[bp+VALUE_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI)), cpu->dx, 16))); /* adc word ss:[bp+VALUE_HI], dx */
    cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_HI))); /* mov ax, word ss:[bp+VALUE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + VALUE_LO))); /* mov dx, word ss:[bp+VALUE_LO] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* cmp ax, word ds:[COMMITTED_CASH_HI] */
            int over;
            if (cc_l(cpu)) {
                over = 0;
            } else if (cc_g(cpu)) {
                over = 1;
            } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* cmp dx, word ds:[COMMITTED_CASH_LO] */
                over = !cc_be(cpu);
            }
            if (over) {
    far_call(cpu, SEG_28FF, fn_25852);       /* call 234B:23A2 */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
                if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                }
            }
            /* Count dinosaurs in the pens. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_TOTAL), (uint16_t)(0x0)); /* mov word ss:[bp+DINO_TOTAL], 0x0 */
    cpu->di = logic16(cpu, 0); /* xor di, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+PEN_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR), (uint16_t)(0x4384)); /* mov word ss:[bp+PEN_PTR], 0x4384 */
            for (;;) {
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_PTR] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_TOTAL), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_TOTAL)), cpu->ax))); /* add word ss:[bp+DINO_TOTAL], ax */
                }
    cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
            /* February or August, no vets, dinos present, later periods: feed boost. */
            int feb_aug;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0x1); /* cmp word ds:[MONTH], 0x1 */
            if (cc_e(cpu)) {
                feb_aug = 1;
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0x7); /* cmp word ds:[MONTH], 0x7 */
                feb_aug = cc_e(cpu);
            }
            if (feb_aug) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VETS), 0x0); /* cmp word ds:[VETS], 0x0 */
                if (cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DINO_TOTAL)), 0x0); /* cmp word ss:[bp+DINO_TOTAL], 0x0 */
                    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x4); /* cmp word ds:[PERIODS], 0x4 */
                        if (!cc_l(cpu)) {
    mem_write8(cpu, cpu->ds, FEED_BOOST, (uint8_t)(0x1)); /* mov byte ds:[FEED_BOOST], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, HUNGER_LO)); /* mov ax, word ds:[HUNGER_LO] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, HUNGER_HI); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[HUNGER_HI] */
                            if (cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x8A);              /* mov ax, 0x8A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            }
                        }
                    }
                }
            }
        /* Committed cash above 99,999,900: subtract cash + 100,000,000 from both cash values. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), 0x5F5); /* cmp word ds:[COMMITTED_CASH_HI], 0x5F5 */
        int big;
        if (cc_l(cpu)) {
            big = 0;
        } else if (cc_g(cpu)) {
            big = 1;
        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), 0xE100); /* cmp word ds:[COMMITTED_CASH_LO], 0xE100 */
            big = !cc_be(cpu);
        }
        if (big) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1F00)); /* add dx, 0x1F00 */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0xFA0A, 16)); /* adc ax, 0xFA0A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + EXCESS_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+EXCESS_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + EXCESS_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+EXCESS_LO], dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), cpu->dx))); /* sub word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), cpu->ax, 16))); /* sbb word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* sub word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* sbb word ds:[WORKING_CASH_HI], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), 0x0); /* cmp word ds:[WORKING_CASH_HI], 0x0 */
            int neg;
            if (cc_g(cpu)) {
                neg = 0;
            } else if (cc_l(cpu)) {
                neg = 1;
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), 0x0); /* cmp word ds:[WORKING_CASH_LO], 0x0 */
                neg = !cc_ae(cpu);
            }
            if (neg) {
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(0x0)); /* mov word ds:[WORKING_CASH_HI], 0x0 */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(0x0)); /* mov word ds:[WORKING_CASH_LO], 0x0 */
            }
        }
    }
    }
    /* Epilogue. */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (further routines), kept verbatim. */
    cpu->ah = (uint8_t)(0x4F);               /* mov ah, 0x4F */
    { uint8_t _t = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76)); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint8_t)(cpu->dl)); cpu->dl = (uint8_t)(_t); } /* xchg byte ds:[bx+si+-0x76], dl */
    push16(cpu, cpu->cx);                    /* push cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint16_t)(pop16(cpu))); /* pop word ds:[bx+si+-0x76] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5550)); /* mov ax, word ds:[0x5550] */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_00076B;   /* ja 0x076B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_00076B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0173E(cpu);                           /* call 0000:173E */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_l(cpu)) goto L_fn_2DC93_000792;   /* jl 0x0792 */
    if (cc_g(cpu)) goto L_fn_2DC93_00078D;   /* jg 0x078D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_2DC93_000792;  /* jbe 0x0792 */
L_fn_2DC93_00078D:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_2DC93_000794;                  /* jmp 0x0794 */
L_fn_2DC93_000792:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2DC93_000794:;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142))); /* mov cx, word es:[bx+0x142] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140))); /* mov bx, word es:[bx+0x140] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_0007E8;   /* ja 0x07E8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_0007E8:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2DC93_000893;                  /* jmp 0x0893 */
L_fn_2DC93_0007ED:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_le(cpu)) goto L_fn_2DC93_00081F;  /* jle 0x081F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov dx, word ds:[0xCCFC] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0814; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
L_fn_2DC93_00081F:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_000892;   /* je 0x0892 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0874; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
L_fn_2DC93_000892:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2DC93_000893:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ge(cpu)) goto L_fn_2DC93_00089B;  /* jge 0x089B */
    RECOMP_TICK(cpu);
    goto L_fn_2DC93_0007ED;                  /* jmp 0x07ED */
L_fn_2DC93_00089B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2DC93_0008F0;                  /* jmp 0x08F0 */
L_fn_2DC93_0008AE:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2DC93_0008F0:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_0008AE;   /* jl 0x08AE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_000910;   /* ja 0x0910 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_000910:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_000928;   /* je 0x0928 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2DC93_000928:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1834F(cpu);                           /* call 17E5:04FF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_2DC93(CPU *cpu) { daily_simulation_step(cpu); }
