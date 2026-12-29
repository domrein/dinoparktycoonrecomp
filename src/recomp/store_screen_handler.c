/*
 * store_screen_handler.c - cleaned body of fn_23B05 (linear 0x23B05).
 *
 * Far, entry 234B:0540. Arguments: ss:[bp+6] control (also kept in DI),
 * ss:[bp+8] event type. Frame of 0xA bytes. SI and DI saved. Returns 0.
 *
 * Store screen (balance survey: store purchases - buildings, fences,
 * electrifying pens, advertising). Only event type 3 is handled.
 *   0x64..0xC8: fn_23936(control - 0x64)
 *   pen placement mode (ds:PLACING_FENCES) and control >= 0x1388:
 *     pen = control - 0x1388
 *     fence type 3: electrify the pen, or refund it when already electrified;
 *       no electrified pen: message; not enough cash: message
 *     fence types 0..2: remove the pending fence (refund), or buy the new
 *       fence paying the difference from the old one; not enough cash: message
 *     redraw the pen
 *   store buttons:
 *     1..9: jump table cs:[bx+0xEEC]: leave, buy / checkout (commit fence
 *       changes in placement mode, otherwise settle buildings, ads and
 *       refunds), cancel
 *     0xC9..0xCC: select a fence type and show its price
 *     0xCD, 0xCE..0xD0: select a building type and show its price
 *     0xD1..0xD4: select an advertising type and show its price
 *     confirmed selection: by ds:STORE_MODE place fences on pens (mode 1),
 *       buy a building (mode 2) or buy advertising (mode 3)
 *
 * The code after the retf (further routines) is unreachable and kept
 * verbatim. The name store_screen_handler is inferred from behavior.
 * fn_23B05 is a one-line shim.
 *
 * src/recomp/fn_23B05_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "screen.h"

#define SCROLL_MIRROR          0x3C58
#define NEXT_SCREEN            0x3C5C
#define DG_SCROLL              0x3DEE
#define PEN_SLOT_COUNT         0x444C
#define SPENT_LO               0x585A
#define SPENT_HI               0x585C
#define COMMITTED_CASH_LO      0x5C3A
#define COMMITTED_CASH_HI      0x5C3C
#define STORE_MODE             0x685C
#define PLACING_FENCES         0x685E
#define BUILDING_SEL           0x6860
#define FENCE_SEL              0x6862
#define AD_SEL                 0x6864
#define FENCE_COST_LO          0x6867
#define FENCE_COST_HI          0x6869
#define CART_DIRTY             0x686B
#define REFUND_TOTAL_LO        0x686C
#define REFUND_TOTAL_HI        0x686E
#define BUILDING_PRICES        0x6875
#define FENCE_PRICES           0x687D
#define ELECTRIFY_PRICE        0x6883
#define AD_PRICES_LO           0x6885
#define AD_PRICES_HI           0x6887
#define ADS_NEXT               0x6895
#define ADS_ACTIVE             0x689D
#define BUILDING_COUNTS        0x6FA6
#define PRICE_ANSWER           0x9ABB
#define STORE_TIMER            0xBA92
#define WORKING_CASH_LO        0xBAD4
#define WORKING_CASH_HI        0xBAD6
#define REFUND_LEVEL           0xBFB7
#define MONTH                  0xCCFE
#define PEN_STATE              0x438E
#define PEN_ELECTRIFIED        0x4390
#define ARG_CONTROL            0x6
#define ARG_EVENT              0x8
#define PEN_OK                 (-0x2)
#define NEW_PRICE              (-0x4)
#define OLD_PRICE              (-0x6)
#define REFUND_HI              (-0x8)
#define REFUND_LO              (-0xA)
#define LEDGER_REFUND_HI_NEG   0x3DE3
#define LEDGER_REFUND_LO_NEG   0x3DE5
#define LEDGER_ADS_HI_NEG      0x3ED3
#define LEDGER_ADS_LO_NEG      0x3ED5
#define PENSEL_ELECTRIC_NEG    0x46D8
#define PENSEL_FENCE_NEG       0x46DA
#define CART_BUILDINGS_NEG     0x46EC
// Old lifted code, kept for review:
//
// void fn_23B05(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_23B05");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23B05_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23B05_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_00001F;   /* je 0x001F */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00001F:;
//     flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
//     if (cc_l(cpu)) goto L_fn_23B05_00003A;   /* jl 0x003A */
//     flags_cmp16(cpu, cpu->di, 0xC9);         /* cmp di, 0xC9 */
//     if (cc_ge(cpu)) goto L_fn_23B05_00003A;  /* jge 0x003A */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_23936(cpu);                           /* call 0xFE31 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00003A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000044;  /* jne 0x0044 */
//     goto L_fn_23B05_0002F9;                  /* jmp 0x02F9 */
// L_fn_23B05_000044:;
//     flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
//     if (cc_ge(cpu)) goto L_fn_23B05_00004D;  /* jge 0x004D */
//     goto L_fn_23B05_0002F9;                  /* jmp 0x02F9 */
// L_fn_23B05_00004D:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0x3); /* cmp word ds:[0x6862], 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_00005E;   /* je 0x005E */
//     goto L_fn_23B05_000122;                  /* jmp 0x0122 */
// L_fn_23B05_00005E:;
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0x0); /* cmp word ds:[bx+-0x46DA], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_23B05_00008C;  /* jge 0x008C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_00008C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8)), 0x0); /* cmp word ds:[bx+-0x46D8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_0000C1;   /* je 0x00C1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8), (uint16_t)(0x0)); /* mov word ds:[bx+-0x46D8], 0x0 */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_0000C1:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
//     if (cc_l(cpu)) goto L_fn_23B05_0000FA;   /* jl 0x00FA */
//     if (cc_g(cpu)) goto L_fn_23B05_0000DA;   /* jg 0x00DA */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_23B05_0000FA;  /* jbe 0x00FA */
// L_fn_23B05_0000DA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_0000FA:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* sub word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* sbb word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8), (uint16_t)(0x1)); /* mov word ds:[bx+-0x46D8], 0x1 */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_000122:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFF); /* cmp word ds:[bx+-0x46DA], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_23B05_000143;  /* jne 0x0143 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_23B05_000156;                  /* jmp 0x0156 */
// L_fn_23B05_000143:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* mov bx, word ds:[bx+-0x46DA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
// L_fn_23B05_000156:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* mov ax, word ds:[bx+-0x46DA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* cmp ax, word ds:[bx+0x438E] */
//     if (cc_ne(cpu)) goto L_fn_23B05_00017C;  /* jne 0x017C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
// L_fn_23B05_00017C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6862)); /* cmp ax, word ds:[0x6862] */
//     if (cc_ne(cpu)) goto L_fn_23B05_000192;  /* jne 0x0192 */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_000192:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* mov ax, word ds:[bx+-0x46DA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6862)); /* cmp ax, word ds:[0x6862] */
//     if (cc_e(cpu)) goto L_fn_23B05_0001A8;   /* je 0x01A8 */
//     goto L_fn_23B05_00022C;                  /* jmp 0x022C */
// L_fn_23B05_0001A8:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x6867, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6867), cpu->ax))); /* sub word ds:[0x6867], ax */
//     mem_write16(cpu, cpu->ds, 0x6869, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x6869), cpu->dx, 16))); /* sbb word ds:[0x6869], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x46DA], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFF); /* cmp word ds:[bx+-0x46DA], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_0001EF;   /* je 0x01EF */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_0001EF:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8)), 0x0); /* cmp word ds:[bx+-0x46D8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_000217;   /* je 0x0217 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6883)); /* mov ax, word ds:[0x6883] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6883)); /* mov ax, word ds:[0x6883] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x6867, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6867), cpu->ax))); /* sub word ds:[0x6867], ax */
//     mem_write16(cpu, cpu->ds, 0x6869, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x6869), cpu->dx, 16))); /* sbb word ds:[0x6869], dx */
// L_fn_23B05_000217:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8), (uint16_t)(0x0)); /* mov word ds:[bx+-0x46D8], 0x0 */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_00022C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov bx, word ds:[0xBAD6] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov cx, word ds:[0xBAD4] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     if (cc_l(cpu)) goto L_fn_23B05_00026D;   /* jl 0x026D */
//     if (cc_g(cpu)) goto L_fn_23B05_00024E;   /* jg 0x024E */
//     flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
//     if (cc_be(cpu)) goto L_fn_23B05_00026D;  /* jbe 0x026D */
// L_fn_23B05_00024E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_23B05_0002AE;                  /* jmp 0x02AE */
// L_fn_23B05_00026D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* sub word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* sbb word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x6867, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6867), cpu->ax))); /* add word ds:[0x6867], ax */
//     mem_write16(cpu, cpu->ds, 0x6869, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x6869), cpu->dx, 16))); /* adc word ds:[0x6869], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x6867, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6867), cpu->ax))); /* sub word ds:[0x6867], ax */
//     mem_write16(cpu, cpu->ds, 0x6869, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x6869), cpu->dx, 16))); /* sbb word ds:[0x6869], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov dx, word ds:[0x6862] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x46DA], dx */
// L_fn_23B05_0002AE:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D253(cpu);                           /* call 1D0A:01B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_23B05_0002E4;   /* je 0x02E4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0002E4:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0002F9:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     flags_cmp16(cpu, cpu->bx, 0xCD);         /* cmp bx, 0xCD */
//     if (cc_ne(cpu)) goto L_fn_23B05_000304;  /* jne 0x0304 */
//     goto L_fn_23B05_00063B;                  /* jmp 0x063B */
// L_fn_23B05_000304:;
//     if (cc_g(cpu)) goto L_fn_23B05_00033F;   /* jg 0x033F */
//     flags_cmp16(cpu, cpu->bx, 0xC9);         /* cmp bx, 0xC9 */
//     if (cc_ne(cpu)) goto L_fn_23B05_00030F;  /* jne 0x030F */
//     goto L_fn_23B05_0005FD;                  /* jmp 0x05FD */
// L_fn_23B05_00030F:;
//     if (cc_g(cpu)) goto L_fn_23B05_000321;   /* jg 0x0321 */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
//     if (cc_be(cpu)) goto L_fn_23B05_00031A;  /* jbe 0x031A */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00031A:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0xEEC)); /* jmp word cs:[bx+0xEEC] */
//       switch (_t) {
//         case 0x0BA3: goto L_fn_23B05_00054E;
//         case 0x09A7: goto L_fn_23B05_000352;
//         case 0x0ED6: goto L_fn_23B05_000881;
//         case 0x0BAC: goto L_fn_23B05_000557;
//         case 0x0CC9: goto L_fn_23B05_000674;
//         default: recomp_dispatch(cpu, SEG_234B, _t); return;
//       } }
// L_fn_23B05_000321:;
//     flags_cmp16(cpu, cpu->bx, 0xCA);         /* cmp bx, 0xCA */
//     if (cc_ne(cpu)) goto L_fn_23B05_00032A;  /* jne 0x032A */
//     goto L_fn_23B05_0005FD;                  /* jmp 0x05FD */
// L_fn_23B05_00032A:;
//     flags_cmp16(cpu, cpu->bx, 0xCB);         /* cmp bx, 0xCB */
//     if (cc_ne(cpu)) goto L_fn_23B05_000333;  /* jne 0x0333 */
//     goto L_fn_23B05_0005FD;                  /* jmp 0x05FD */
// L_fn_23B05_000333:;
//     flags_cmp16(cpu, cpu->bx, 0xCC);         /* cmp bx, 0xCC */
//     if (cc_ne(cpu)) goto L_fn_23B05_00033C;  /* jne 0x033C */
//     goto L_fn_23B05_0005FD;                  /* jmp 0x05FD */
// L_fn_23B05_00033C:;
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00033F:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xCE)); /* sub bx, 0xCE */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_23B05_00034B;  /* jbe 0x034B */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00034B:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0xEDE)); /* jmp word cs:[bx+0xEDE] */
//       switch (_t) {
//         case 0x0C90: goto L_fn_23B05_00063B;
//         case 0x0E60: goto L_fn_23B05_00080B;
//         default: recomp_dispatch(cpu, SEG_234B, _t); return;
//       } }
// L_fn_23B05_000352:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_00035C;  /* jne 0x035C */
//     goto L_fn_23B05_0003FF;                  /* jmp 0x03FF */
// L_fn_23B05_00035C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6869)); /* mov ax, word ds:[0x6869] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6867)); /* mov dx, word ds:[0x6867] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     mem_write8(cpu, cpu->ds, 0x686B, (uint8_t)(0x1)); /* mov byte ds:[0x686B], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x686C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x686C), cpu->dx))); /* add word ds:[0x686C], dx */
//     mem_write16(cpu, cpu->ds, 0x686E, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x686E), cpu->ax, 16))); /* adc word ds:[0x686E], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23B05_0003CF;                  /* jmp 0x03CF */
// L_fn_23B05_00037C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* mov ax, word ds:[bx+-0x46DA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* cmp ax, word ds:[bx+0x438E] */
//     if (cc_le(cpu)) goto L_fn_23B05_0003CE;  /* jle 0x03CE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFF); /* cmp word ds:[bx+-0x46DA], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_23B05_0003CE;  /* jle 0x03CE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* mov bx, word ds:[bx+-0x46DA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->ax))); /* add word ds:[bx+-0x3DE5], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->dx, 16))); /* adc word ds:[bx+-0x3DE3], dx */
// L_fn_23B05_0003CE:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23B05_0003CF:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23B05_00037C;   /* jl 0x037C */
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
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_236F5(cpu);                           /* call 0xFBF0 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0003FF:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D5B1(cpu);                           /* call 1D0A:0511 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_23B05_00040B;  /* jne 0x040B */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00040B:;
//     mem_write8(cpu, cpu->ds, 0x686B, (uint8_t)(0x0)); /* mov byte ds:[0x686B], 0x0 */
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
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23B05_000484;                  /* jmp 0x0484 */
// L_fn_23B05_00042A:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC))); /* mov ax, word ds:[bx+-0x46EC] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* cmp ax, word ds:[bx+0x6FA6] */
//     if (cc_le(cpu)) goto L_fn_23B05_000483;  /* jle 0x0483 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC))); /* mov ax, word ds:[bx+-0x46EC] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6)))); /* sub ax, word ds:[bx+0x6FA6] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
//     mem_write16(cpu, cpu->ds, 0x686C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x686C), cpu->dx))); /* add word ds:[0x686C], dx */
//     mem_write16(cpu, cpu->ds, 0x686E, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x686E), cpu->ax, 16))); /* adc word ds:[0x686E], ax */
// L_fn_23B05_000483:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23B05_000484:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23B05_00042A;   /* jl 0x042A */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23B05_0004E2;                  /* jmp 0x04E2 */
// L_fn_23B05_0004A3:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x689D)), 0x0); /* cmp word ds:[bx+0x689D], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_0004E1;  /* jne 0x04E1 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6895)), 0x0); /* cmp word ds:[bx+0x6895], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_0004E1;   /* je 0x04E1 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* mov ax, word ds:[bx+0x6887] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* mov dx, word ds:[bx+0x6885] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED5)), cpu->dx))); /* add word ds:[bx+-0x3ED5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3ED3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3ED3], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->dx))); /* add word ds:[0x585A], dx */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->ax, 16))); /* adc word ds:[0x585C], ax */
// L_fn_23B05_0004E1:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23B05_0004E2:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23B05_0004A3;   /* jl 0x04A3 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x686E), 0x0); /* cmp word ds:[0x686E], 0x0 */
//     if (cc_l(cpu)) goto L_fn_23B05_000525;   /* jl 0x0525 */
//     if (cc_ne(cpu)) goto L_fn_23B05_00050E;  /* jne 0x050E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x686C), 0x2710); /* cmp word ds:[0x686C], 0x2710 */
//     if (cc_b(cpu)) goto L_fn_23B05_000525;   /* jb 0x0525 */
// L_fn_23B05_00050E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x6); /* cmp word ds:[0xBFB7], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_23B05_000525;  /* jge 0x0525 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBFB7, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBFB7] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x1); /* cmp word ds:[0xBFB7], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000525;  /* jne 0x0525 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17167(cpu);                           /* call 13C5:3517 */
// L_fn_23B05_000525:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x686E)); /* mov ax, word ds:[0x686E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x686C)); /* mov dx, word ds:[0x686C] */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->dx))); /* add word ds:[0x585A], dx */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->ax, 16))); /* adc word ds:[0x585C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00054E:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000557:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000561;  /* jne 0x0561 */
//     goto L_fn_23B05_0005E3;                  /* jmp 0x05E3 */
// L_fn_23B05_000561:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_23B05_000582;   /* je 0x0582 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_0005A9;   /* je 0x05A9 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_0005C1;   /* je 0x05C1 */
//     goto L_fn_23B05_0005D7;                  /* jmp 0x05D7 */
// L_fn_23B05_000582:;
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
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6869)); /* mov ax, word ds:[0x6869] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6867)); /* mov dx, word ds:[0x6867] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     goto L_fn_23B05_0005D7;                  /* jmp 0x05D7 */
// L_fn_23B05_0005A9:;
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_23B05_0005D7;                  /* jmp 0x05D7 */
// L_fn_23B05_0005C1:;
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_23B05_0005D7:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_236F5(cpu);                           /* call 0xFBF0 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0005E3:;
//     mem_write8(cpu, cpu->ds, 0x686B, (uint8_t)(0x0)); /* mov byte ds:[0x686B], 0x0 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D600(cpu);                           /* call 1D0A:0560 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_23B05_0005F4;  /* jne 0x05F4 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0005F4:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0005FD:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF37)); /* add ax, 0xFF37 */
//     mem_write16(cpu, cpu->ds, 0x6862, (uint16_t)(cpu->ax)); /* mov word ds:[0x6862], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x1); /* cmp word ds:[0x9ABB], 0x1 */
//     if (cc_g(cpu)) goto L_fn_23B05_000623;   /* jg 0x0623 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000623:;
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BEB6(cpu);                           /* call 0B29:0C26 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_23B05_000636;  /* jne 0x0636 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000636:;
//     goto L_fn_23B05_000674;                  /* jmp 0x0674 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00063B:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF33)); /* add ax, 0xFF33 */
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(cpu->ax)); /* mov word ds:[0x6860], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x2); /* cmp word ds:[0x9ABB], 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_000661;   /* je 0x0661 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000661:;
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BEB6(cpu);                           /* call 0B29:0C26 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_23B05_000674;  /* jne 0x0674 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000674:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_00067E;   /* je 0x067E */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00067E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_23B05_000699;   /* je 0x0699 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_23B05_00068E;  /* jne 0x068E */
//     goto L_fn_23B05_000774;                  /* jmp 0x0774 */
// L_fn_23B05_00068E:;
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000696;  /* jne 0x0696 */
//     goto L_fn_23B05_0007BE;                  /* jmp 0x07BE */
// L_fn_23B05_000696:;
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000699:;
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     mem_write16(cpu, cpu->ds, 0x6869, (uint16_t)(0x0)); /* mov word ds:[0x6869], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6867, (uint16_t)(0x0)); /* mov word ds:[0x6867], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23B05_00072B;                  /* jmp 0x072B */
// L_fn_23B05_0006B4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0x3); /* cmp word ds:[0x6862], 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_0006EA;   /* je 0x06EA */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6862)); /* cmp ax, word ds:[0x6862] */
//     if (cc_ge(cpu)) goto L_fn_23B05_0006E3;  /* jge 0x06E3 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_23B05_0006E3;   /* je 0x06E3 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_23B05_0006E5;                  /* jmp 0x06E5 */
// L_fn_23B05_0006E3:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_23B05_0006E5:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     goto L_fn_23B05_000714;                  /* jmp 0x0714 */
// L_fn_23B05_0006EA:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_00070F;  /* jne 0x070F */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFF); /* cmp word ds:[bx+-0x46DA], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_23B05_00070F;  /* jle 0x070F */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_23B05_000711;                  /* jmp 0x0711 */
// L_fn_23B05_00070F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_23B05_000711:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_23B05_000714:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23B05_00072B:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23B05_0006B4;   /* jl 0x06B4 */
//     cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6862)); /* push word ds:[0x6862] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24DF9(cpu);                           /* call 0x12F4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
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
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000774:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* sub word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* sbb word ds:[0xBAD6], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x46EC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x5)); /* mov word ds:[0xBA92], 0x5 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_0007BE:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6895), (uint16_t)(0x1)); /* mov word ds:[bx+0x6895], 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* mov ax, word ds:[bx+0x6887] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* mov dx, word ds:[bx+0x6885] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x5)); /* mov word ds:[0xBA92], 0x5 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_00080B:;
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_23B05_000837;   /* je 0x0837 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_23B05_000846;                  /* jmp 0x0846 */
// L_fn_23B05_000837:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_23B05_000846:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF2F)); /* add ax, 0xFF2F */
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(cpu->ax)); /* mov word ds:[0x6864], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x1); /* cmp word ds:[0x9ABB], 0x1 */
//     if (cc_le(cpu)) goto L_fn_23B05_000881;  /* jle 0x0881 */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BEB6(cpu);                           /* call 0B29:0C26 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_23B05_000881;   /* je 0x0881 */
//     RECOMP_TICK(cpu);
//     goto L_fn_23B05_000674;                  /* jmp 0x0674 */
//     goto L_fn_23B05_000881;                  /* jmp 0x0881 */
// L_fn_23B05_000881:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     /* nop */                                /* nop */
//     { uint8_t _r = cpu->al | 0x90; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x90 */
//     { uint8_t _r = cpu->al | 0x90; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x90 */
//     { uint8_t _r = cpu->al | 0x60; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x60 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
//     push16(cpu, SEG_234B);                   /* push cs */
//     { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
//     push16(cpu, SEG_234B);                   /* push cs */
//     { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
//     push16(cpu, SEG_234B);                   /* push cs */
//     mem_write16(cpu, cpu->ds, 0xA70B, (uint16_t)(cpu->ax)); /* mov word ds:[0xA70B], ax */
//     { uint16_t _r = cpu->si | cpu->dx; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, dx */
//     push16(cpu, SEG_234B);                   /* push cs */
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     { uint16_t _r = cpu->dx | cpu->si; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, si */
//     push16(cpu, SEG_234B);                   /* push cs */
//     /* data byte: 0xD6 */                    /* db 0xD6 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     /* data byte: 0xD6 */                    /* db 0xD6 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     /* data byte: 0xD6 */                    /* db 0xD6 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
//     { uint8_t _r = cpu->al | 0x55; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x55 */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23B05_0008BA;   /* ja 0x08BA */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23B05_0008BA:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_0008DA;   /* je 0x08DA */
//     goto L_fn_23B05_000A1F;                  /* jmp 0x0A1F */
// L_fn_23B05_0008DA:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E440(cpu);                           /* call 1D0A:13A0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_23B05_0008F4;   /* je 0x08F4 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_000932;   /* je 0x0932 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_000966;   /* je 0x0966 */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_0008F4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00090F;   /* je 0x090F */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_23B05_00090F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_23B05_000919;  /* jne 0x0919 */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000919:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov ax, word ds:[0x6862] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC9)); /* add ax, 0xC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000932:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov ax, word ds:[0x6860] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000966:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov ax, word ds:[0x6864] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_00099B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_23B05_0009CD;   /* je 0x09CD */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x09AA; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_23B05_0009CD;  /* jne 0x09CD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_23B05_0009CD:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_000A29;   /* je 0x0A29 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA92] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000A29;  /* jne 0x0A29 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_0009FF;   /* je 0x09FF */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_000A0D;   /* je 0x0A0D */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_0009FF:;
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_235BF(cpu);                           /* call 0xFABA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_000A0D:;
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2366D(cpu);                           /* call 0xFB68 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_000A1F:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D11F(cpu);                           /* call 1D0A:007F */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24D83(cpu);                           /* call 0x127E */
// L_fn_23B05_000A29:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23B05_000A38;   /* ja 0x0A38 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23B05_000A38:;
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68E8);            /* mov ax, 0x68E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x234B)); /* mov word ds:[0x97E5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xEFE)); /* mov word ds:[0x97E3], 0xEFE */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x234B)); /* mov word ds:[0x97ED], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x655)); /* mov word ds:[0x97EB], 0x655 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x234B)); /* mov word ds:[0x97F1], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x5FE)); /* mov word ds:[0x97EF], 0x5FE */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x234B)); /* mov word ds:[0x97F5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x64)); /* mov word ds:[0x97F3], 0x64 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68DE);            /* mov ax, 0x68DE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23B05_000B2C;   /* ja 0x0B2C */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23B05_000B2C:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void store_screen_handler(CPU *cpu)
{
    /* Prologue: frame of 0xA bytes, SI and DI saved, DI = control, stack check. */
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_23B05");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_CONTROL))); /* mov di, word ss:[bp+ARG_CONTROL] */
    stack_check(cpu, SEG_234B);
    int enter_buy = 0;
    /* Only event type 3 (ss:[bp+8]) is handled. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x3); /* cmp word ss:[bp+ARG_EVENT], 0x3 */
    if (cc_e(cpu)) {
        { extern int tutorial_store_block_click(CPU *cpu, uint16_t id);
          if (tutorial_store_block_click(cpu, cpu->di)) goto tutorial_blocked; }
        /* Controls 0x64..0xC8: fn_23936(control - 0x64). */
    flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
        int in_items;
        if (cc_l(cpu)) {
            in_items = 0;
        } else {
    flags_cmp16(cpu, cpu->di, 0xC9);         /* cmp di, 0xC9 */
            in_items = !cc_ge(cpu);
        }
        if (in_items) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_23936);            /* call 0xFE31 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        } else {
            /* Pen placement mode, pen control >= 0x1388: buy / sell / upgrade the fence of pen control - 0x1388. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PLACING_FENCES), 0x0); /* cmp word ds:[PLACING_FENCES], 0x0 */
            int placing;
            if (!cc_ne(cpu)) {
                placing = 0;
            } else {
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
                placing = cc_ge(cpu);
            }
            if (placing) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FENCE_SEL), 0x3); /* cmp word ds:[FENCE_SEL], 0x3 */
                if (cc_e(cpu)) {
                    /* Fence type 3: electrify / de-electrify the pen. */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG)), 0x0); /* cmp word ds:[bx+-PENSEL_FENCE_NEG], 0x0 */
                    if (!cc_ge(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    } else {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_ELECTRIC_NEG)), 0x0); /* cmp word ds:[bx+-PENSEL_ELECTRIC_NEG], 0x0 */
                        if (!cc_e(cpu)) {
                            /* Already electrified: refund. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov bx, word ds:[FENCE_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_ELECTRIC_NEG), (uint16_t)(0x0)); /* mov word ds:[bx+-PENSEL_ELECTRIC_NEG], 0x0 */
                        } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov bx, word ds:[FENCE_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp dx, word ds:[WORKING_CASH_HI] */
                            int poor;
                            if (cc_l(cpu)) {
                                poor = 0;
                            } else if (cc_g(cpu)) {
                                poor = 1;
                            } else {
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp ax, word ds:[WORKING_CASH_LO] */
                                poor = !cc_be(cpu);
                            }
                            if (poor) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            } else {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov bx, word ds:[FENCE_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* sub word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* sbb word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_ELECTRIC_NEG), (uint16_t)(0x1)); /* mov word ds:[bx+-PENSEL_ELECTRIC_NEG], 0x1 */
                            }
                        }
                    }
                } else {
                    /* Fence types 0..2: change the pen's fence. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov bx, word ds:[FENCE_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + NEW_PRICE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+NEW_PRICE], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG)), 0xFFFF); /* cmp word ds:[bx+-PENSEL_FENCE_NEG], 0xFFFF */
                    if (!cc_ne(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    } else {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG))); /* mov bx, word ds:[bx+-PENSEL_FENCE_NEG] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
                    }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+OLD_PRICE], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG))); /* mov ax, word ds:[bx+-PENSEL_FENCE_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* cmp ax, word ds:[bx+PEN_STATE] */
                    if (!cc_ne(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE), (uint16_t)(0x0)); /* mov word ss:[bp+OLD_PRICE], 0x0 */
                    }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* mov ax, word ds:[bx+PEN_STATE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, FENCE_SEL)); /* cmp ax, word ds:[FENCE_SEL] */
                    if (cc_ne(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG))); /* mov ax, word ds:[bx+-PENSEL_FENCE_NEG] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, FENCE_SEL)); /* cmp ax, word ds:[FENCE_SEL] */
                        if (cc_e(cpu)) {
                            /* Remove the pending fence: refund. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE))); /* mov ax, word ss:[bp+OLD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE))); /* mov ax, word ss:[bp+OLD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, FENCE_COST_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_LO), cpu->ax))); /* sub word ds:[FENCE_COST_LO], ax */
    mem_write16(cpu, cpu->ds, FENCE_COST_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_HI), cpu->dx, 16))); /* sbb word ds:[FENCE_COST_HI], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* mov ax, word ds:[bx+PEN_STATE] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-PENSEL_FENCE_NEG], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG)), 0xFFFF); /* cmp word ds:[bx+-PENSEL_FENCE_NEG], 0xFFFF */
                            if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_ELECTRIC_NEG)), 0x0); /* cmp word ds:[bx+-PENSEL_ELECTRIC_NEG], 0x0 */
                                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ELECTRIFY_PRICE)); /* mov ax, word ds:[ELECTRIFY_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ELECTRIFY_PRICE)); /* mov ax, word ds:[ELECTRIFY_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, FENCE_COST_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_LO), cpu->ax))); /* sub word ds:[FENCE_COST_LO], ax */
    mem_write16(cpu, cpu->ds, FENCE_COST_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_HI), cpu->dx, 16))); /* sbb word ds:[FENCE_COST_HI], dx */
                                }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_ELECTRIC_NEG), (uint16_t)(0x0)); /* mov word ds:[bx+-PENSEL_ELECTRIC_NEG], 0x0 */
                            }
                        } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NEW_PRICE))); /* mov ax, word ss:[bp+NEW_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE))); /* mov ax, word ss:[bp+OLD_PRICE] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov bx, word ds:[WORKING_CASH_HI] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov cx, word ds:[WORKING_CASH_LO] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                            int poor;
                            if (cc_l(cpu)) {
                                poor = 0;
                            } else if (cc_g(cpu)) {
                                poor = 1;
                            } else {
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
                                poor = !cc_be(cpu);
                            }
                            if (poor) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_13336);       /* call 10AE:2856 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE))); /* mov ax, word ss:[bp+OLD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NEW_PRICE))); /* mov ax, word ss:[bp+NEW_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* sub word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* sbb word ds:[WORKING_CASH_HI], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + NEW_PRICE))); /* mov ax, word ss:[bp+NEW_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, FENCE_COST_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_LO), cpu->ax))); /* add word ds:[FENCE_COST_LO], ax */
    mem_write16(cpu, cpu->ds, FENCE_COST_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_HI), cpu->dx, 16))); /* adc word ds:[FENCE_COST_HI], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + OLD_PRICE))); /* mov ax, word ss:[bp+OLD_PRICE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, FENCE_COST_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_LO), cpu->ax))); /* sub word ds:[FENCE_COST_LO], ax */
    mem_write16(cpu, cpu->ds, FENCE_COST_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, FENCE_COST_HI), cpu->dx, 16))); /* sbb word ds:[FENCE_COST_HI], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov dx, word ds:[FENCE_SEL] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-PENSEL_FENCE_NEG], dx */
                            }
                        }
                    }
                }
                /* Redraw the pen; sound 2 with 1 or 0 depending on whether pens changed. */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_234B, fn_1D253);       /* call 1D0A:01B3 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04F90);       /* call 0000:4F90 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
            } else {
                /* Store buttons. */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    flags_cmp16(cpu, cpu->bx, 0xCD);         /* cmp bx, 0xCD */
                int building = 0;
                int fence = 0;
                if (!cc_ne(cpu)) {
                    /* 0xCD: building. */
                    building = 1;
                } else {
                    if (!cc_g(cpu)) {
    flags_cmp16(cpu, cpu->bx, 0xC9);         /* cmp bx, 0xC9 */
                        if (!cc_ne(cpu)) {
                            /* 0xC9: fence. */
                            fence = 1;
                        } else {
                            if (!cc_g(cpu)) {
                                /* Buttons 1..9: jump table cs:[bx+0xEEC]. */
    cpu->bx = dec16(cpu, cpu->bx); /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
                                if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0xEEC)); /* jmp word cs:[bx+0xEEC] */

      switch (_t) {
        case 0x0BA3:
            /* Leave the store. */
    mem_write16(cpu, cpu->ds, NEXT_SCREEN, (uint16_t)(0x5)); /* mov word ds:[NEXT_SCREEN], 0x5 */
            break;
        case 0x09A7:
            /* Buy / checkout. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PLACING_FENCES), 0x0); /* cmp word ds:[PLACING_FENCES], 0x0 */
            if (cc_ne(cpu)) {
                /* Pen placement mode: commit fence changes. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_COST_HI)); /* mov ax, word ds:[FENCE_COST_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_COST_LO)); /* mov dx, word ds:[FENCE_COST_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), cpu->dx))); /* sub word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), cpu->ax, 16))); /* sbb word ds:[COMMITTED_CASH_HI], ax */
    mem_write8(cpu, cpu->ds, CART_DIRTY, (uint8_t)(0x1)); /* mov byte ds:[CART_DIRTY], 0x1 */
    mem_write16(cpu, cpu->ds, REFUND_TOTAL_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_LO), cpu->dx))); /* add word ds:[REFUND_TOTAL_LO], dx */
    mem_write16(cpu, cpu->ds, REFUND_TOTAL_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_HI), cpu->ax, 16))); /* adc word ds:[REFUND_TOTAL_HI], ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, PEN_SLOT_COUNT)); /* cmp si, word ds:[PEN_SLOT_COUNT] */
    RECOMP_TICK(cpu);
                    RECOMP_TICK(cpu);
                    if (!cc_l(cpu)) {
                        break;
                    }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG))); /* mov ax, word ds:[bx+-PENSEL_FENCE_NEG] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* cmp ax, word ds:[bx+PEN_STATE] */
                    if (!cc_le(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG)), 0xFFFF); /* cmp word ds:[bx+-PENSEL_FENCE_NEG], 0xFFFF */
                        if (!cc_le(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG))); /* mov bx, word ds:[bx+-PENSEL_FENCE_NEG] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_LO_NEG)), cpu->ax))); /* add word ds:[bx+-LEDGER_REFUND_LO_NEG], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_HI_NEG)), cpu->dx, 16))); /* adc word ds:[bx+-LEDGER_REFUND_HI_NEG], dx */
                        }
                    }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                }
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_236F5);            /* call 0xFBF0 */
            } else {
                /* Checkout the cart. */
    far_call(cpu, SEG_234B, fn_1D5B1);       /* call 1D0A:0511 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_ne(cpu)) {
    mem_write8(cpu, cpu->ds, CART_DIRTY, (uint8_t)(0x0)); /* mov byte ds:[CART_DIRTY], 0x0 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
                        RECOMP_TICK(cpu);
                        if (!cc_l(cpu)) {
                            break;
                        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - CART_BUILDINGS_NEG))); /* mov ax, word ds:[bx+-CART_BUILDINGS_NEG] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS))); /* cmp ax, word ds:[bx+BUILDING_COUNTS] */
                        if (!cc_le(cpu)) {
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_PRICES))); /* mov ax, word ds:[bx+BUILDING_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - CART_BUILDINGS_NEG))); /* mov ax, word ds:[bx+-CART_BUILDINGS_NEG] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)))); /* sub ax, word ds:[bx+BUILDING_COUNTS] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_234B, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + REFUND_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+REFUND_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + REFUND_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+REFUND_LO], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REFUND_HI))); /* mov ax, word ss:[bp+REFUND_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REFUND_LO))); /* mov dx, word ss:[bp+REFUND_LO] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_REFUND_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REFUND_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_REFUND_HI_NEG], ax */
    mem_write16(cpu, cpu->ds, REFUND_TOTAL_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_LO), cpu->dx))); /* add word ds:[REFUND_TOTAL_LO], dx */
    mem_write16(cpu, cpu->ds, REFUND_TOTAL_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_HI), cpu->ax, 16))); /* adc word ds:[REFUND_TOTAL_HI], ax */
                        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                    }
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(BUILDING_COUNTS);            /* mov ax, BUILDING_COUNTS */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
                        RECOMP_TICK(cpu);
                        if (!cc_l(cpu)) {
                            break;
                        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ADS_ACTIVE)), 0x0); /* cmp word ds:[bx+ADS_ACTIVE], 0x0 */
                        if (!cc_ne(cpu)) {
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ADS_NEXT)), 0x0); /* cmp word ds:[bx+ADS_NEXT], 0x0 */
                            if (!cc_e(cpu)) {
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_HI))); /* mov ax, word ds:[bx+AD_PRICES_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_LO))); /* mov dx, word ds:[bx+AD_PRICES_LO] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[MONTH] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADS_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADS_LO_NEG)), cpu->dx))); /* add word ds:[bx+-LEDGER_ADS_LO_NEG], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADS_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_ADS_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-LEDGER_ADS_HI_NEG], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, SPENT_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SPENT_LO), cpu->dx))); /* add word ds:[SPENT_LO], dx */
    mem_write16(cpu, cpu->ds, SPENT_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, SPENT_HI), cpu->ax, 16))); /* adc word ds:[SPENT_HI], ax */
                            }
                        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                    }
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_NEXT);            /* mov ax, ADS_NEXT */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_ACTIVE);            /* mov ax, ADS_ACTIVE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_HI), 0x0); /* cmp word ds:[REFUND_TOTAL_HI], 0x0 */
                    int big;
                    if (cc_l(cpu)) {
                        big = 0;
                    } else if (cc_ne(cpu)) {
                        big = 1;
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REFUND_TOTAL_LO), 0x2710); /* cmp word ds:[REFUND_TOTAL_LO], 0x2710 */
                        big = !cc_b(cpu);
                    }
                    if (big) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REFUND_LEVEL), 0x6); /* cmp word ds:[REFUND_LEVEL], 0x6 */
                        if (!cc_ge(cpu)) {
    mem_write16(cpu, cpu->ds, REFUND_LEVEL, inc16(cpu, mem_read16(cpu, cpu->ds, REFUND_LEVEL))); /* inc word ds:[REFUND_LEVEL] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REFUND_LEVEL), 0x1); /* cmp word ds:[REFUND_LEVEL], 0x1 */
                            if (!cc_ne(cpu)) {
    far_call(cpu, SEG_234B, fn_17167);       /* call 13C5:3517 */
                            }
                        }
                    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, REFUND_TOTAL_HI)); /* mov ax, word ds:[REFUND_TOTAL_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, REFUND_TOTAL_LO)); /* mov dx, word ds:[REFUND_TOTAL_LO] */
    mem_write16(cpu, cpu->ds, SPENT_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SPENT_LO), cpu->dx))); /* add word ds:[SPENT_LO], dx */
    mem_write16(cpu, cpu->ds, SPENT_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, SPENT_HI), cpu->ax, 16))); /* adc word ds:[SPENT_HI], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov ax, word ds:[WORKING_CASH_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov dx, word ds:[WORKING_CASH_LO] */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[COMMITTED_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[COMMITTED_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, NEXT_SCREEN, (uint16_t)(0x1)); /* mov word ds:[NEXT_SCREEN], 0x1 */
                }
            }
            break;
        case 0x0ED6:
            break;
        case 0x0BAC:
            /* Cancel. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PLACING_FENCES), 0x0); /* cmp word ds:[PLACING_FENCES], 0x0 */
            if (cc_ne(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STORE_MODE)); /* mov ax, word ds:[STORE_MODE] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
                if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_COST_HI)); /* mov ax, word ds:[FENCE_COST_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_COST_LO)); /* mov dx, word ds:[FENCE_COST_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* add word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* adc word ds:[WORKING_CASH_HI], ax */
                } else {
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                    if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(BUILDING_COUNTS);            /* mov ax, BUILDING_COUNTS */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    } else {
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
                        if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_ACTIVE);            /* mov ax, ADS_ACTIVE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_NEXT);            /* mov ax, ADS_NEXT */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                        }
                    }
                }
    far_call(cpu, SEG_234B, fn_1D591);       /* call 1D0A:04F1 */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_236F5);            /* call 0xFBF0 */
            } else {
    mem_write8(cpu, cpu->ds, CART_DIRTY, (uint8_t)(0x0)); /* mov byte ds:[CART_DIRTY], 0x0 */
    far_call(cpu, SEG_234B, fn_1D600);       /* call 1D0A:0560 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_ne(cpu)) {
    mem_write16(cpu, cpu->ds, NEXT_SCREEN, (uint16_t)(0x1)); /* mov word ds:[NEXT_SCREEN], 0x1 */
                }
            }
            break;
        case 0x0CC9:
            enter_buy = 1;
            break;
        default: recomp_dispatch(cpu, SEG_234B, _t); return;
      } }
                                }
                            } else {
                                /* 0xCA..0xCC: fence. */
    flags_cmp16(cpu, cpu->bx, 0xCA);         /* cmp bx, 0xCA */
                                if (!cc_ne(cpu)) {
                                    fence = 1;
                                } else {
    flags_cmp16(cpu, cpu->bx, 0xCB);         /* cmp bx, 0xCB */
                                    if (!cc_ne(cpu)) {
                                        fence = 1;
                                    } else {
    flags_cmp16(cpu, cpu->bx, 0xCC);         /* cmp bx, 0xCC */
                                        if (!cc_ne(cpu)) {
                                            fence = 1;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        /* 0xCE..0xD4: jump table cs:[bx+0xEDE]. */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xCE)); /* sub bx, 0xCE */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
                        if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0xEDE)); /* jmp word cs:[bx+0xEDE] */
      switch (_t) {
        case 0x0C90:
            /* Building. */
            building = 1;
            break;

        case 0x0E60:
            /* Advertising. */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_NEXT);            /* mov ax, ADS_NEXT */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ADS_ACTIVE);            /* mov ax, ADS_ACTIVE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_04F90);       /* call 0000:4F90 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            }
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF2F)); /* add ax, 0xFF2F */
    mem_write16(cpu, cpu->ds, AD_SEL, (uint16_t)(cpu->ax)); /* mov word ds:[AD_SEL], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AD_SEL)); /* mov bx, word ds:[AD_SEL] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_HI))); /* push word ds:[bx+AD_PRICES_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_LO))); /* push word ds:[bx+AD_PRICES_LO] */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xF9B3 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PRICE_ANSWER), 0x1); /* cmp word ds:[PRICE_ANSWER], 0x1 */
            if (!cc_le(cpu)) {
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BEB6);       /* call 0B29:0C26 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_e(cpu)) {
    RECOMP_TICK(cpu);
                    enter_buy = 1;
                }
            }
            break;
        default: recomp_dispatch(cpu, SEG_234B, _t); return;
      } }
                        }
                    }
                }
                if (fence) {
                    /* 0xC9..0xCC: select fence type, show its price; confirmed -> shared block. */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF37)); /* add ax, 0xFF37 */
    mem_write16(cpu, cpu->ds, FENCE_SEL, (uint16_t)(cpu->ax)); /* mov word ds:[FENCE_SEL], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SEL)); /* mov bx, word ds:[FENCE_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+FENCE_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xF9B3 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PRICE_ANSWER), 0x1); /* cmp word ds:[PRICE_ANSWER], 0x1 */
                    if (cc_g(cpu)) {
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BEB6);       /* call 0B29:0C26 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                        if (cc_ne(cpu)) {
                            enter_buy = 1;
                        }
                    }
                } else if (building) {
                    /* 0xCD or 0xCE..0xD0: select building type, show its price; confirmed -> shared block. */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF33)); /* add ax, 0xFF33 */
    mem_write16(cpu, cpu->ds, BUILDING_SEL, (uint16_t)(cpu->ax)); /* mov word ds:[BUILDING_SEL], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SEL)); /* mov bx, word ds:[BUILDING_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_PRICES))); /* mov ax, word ds:[bx+BUILDING_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xF9B3 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PRICE_ANSWER), 0x2); /* cmp word ds:[PRICE_ANSWER], 0x2 */
                    if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BEB6);       /* call 0B29:0C26 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                        if (cc_ne(cpu)) {
                            enter_buy = 1;
                        }
                    }
                }
                /* Shared: place / buy the selected item, by store mode ds:STORE_MODE. */
                if (enter_buy) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_TIMER), 0x0); /* cmp word ds:[STORE_TIMER], 0x0 */
                    if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STORE_MODE)); /* mov ax, word ds:[STORE_MODE] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
                        if (cc_e(cpu)) {
                            /* Mode 1: pen placement. */
    mem_write16(cpu, cpu->ds, PLACING_FENCES, (uint16_t)(0x1)); /* mov word ds:[PLACING_FENCES], 0x1 */
    far_call(cpu, SEG_234B, fn_0C596);       /* call 0B29:1306 */
    mem_write16(cpu, cpu->ds, FENCE_COST_HI, (uint16_t)(0x0)); /* mov word ds:[FENCE_COST_HI], 0x0 */
    mem_write16(cpu, cpu->ds, FENCE_COST_LO, (uint16_t)(0x0)); /* mov word ds:[FENCE_COST_LO], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                            for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
                                RECOMP_TICK(cpu);
                                if (!cc_l(cpu)) {
                                    break;
                                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FENCE_SEL), 0x3); /* cmp word ds:[FENCE_SEL], 0x3 */
                                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* mov ax, word ds:[bx+PEN_STATE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, FENCE_SEL)); /* cmp ax, word ds:[FENCE_SEL] */
                                    int ok;
                                    if (cc_ge(cpu)) {
                                        ok = 0;
                                    } else {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE)), 0xFFFE); /* cmp word ds:[bx+PEN_STATE], 0xFFFE */
                                        ok = !cc_e(cpu);
                                    }
                                    if (ok) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                                    } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                    }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_OK), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PEN_OK], ax */
                                } else {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_ELECTRIFIED)), 0x0); /* cmp word ds:[bx+PEN_ELECTRIFIED], 0x0 */
                                    int ok;
                                    if (cc_ne(cpu)) {
                                        ok = 0;
                                    } else {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - PENSEL_FENCE_NEG)), 0xFFFF); /* cmp word ds:[bx+-PENSEL_FENCE_NEG], 0xFFFF */
                                        ok = !cc_le(cpu);
                                    }
                                    if (ok) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                                    } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                    }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_OK), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PEN_OK], ax */
                                }
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_OK))); /* push word ss:[bp+PEN_OK] */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                            }
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_195ED);       /* call 195E:000D */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, FENCE_SEL)); /* push word ds:[FENCE_SEL] */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24DF9);            /* call 0x12F4 */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[DG_SCROLL], ax */
    mem_write16(cpu, cpu->ds, SCROLL_MIRROR, (uint16_t)(cpu->ax)); /* mov word ds:[SCROLL_MIRROR], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                        } else {
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                            if (!cc_ne(cpu)) {
                                /* Mode 2: building. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SEL)); /* mov bx, word ds:[BUILDING_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_PRICES))); /* mov ax, word ds:[bx+BUILDING_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* sub word ds:[WORKING_CASH_LO], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* sbb word ds:[WORKING_CASH_HI], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SEL)); /* mov bx, word ds:[BUILDING_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - CART_BUILDINGS_NEG), inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - CART_BUILDINGS_NEG)))); /* inc word ds:[bx+-CART_BUILDINGS_NEG] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SEL)); /* mov bx, word ds:[BUILDING_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_PRICES))); /* mov ax, word ds:[bx+BUILDING_PRICES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xF9B3 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, STORE_TIMER, (uint16_t)(0x5)); /* mov word ds:[STORE_TIMER], 0x5 */
                            } else {
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
                                if (!cc_ne(cpu)) {
                                    /* Mode 3: advertising. */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AD_SEL)); /* mov bx, word ds:[AD_SEL] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ADS_NEXT), (uint16_t)(0x1)); /* mov word ds:[bx+ADS_NEXT], 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AD_SEL)); /* mov bx, word ds:[AD_SEL] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_HI))); /* mov ax, word ds:[bx+AD_PRICES_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES_LO))); /* mov dx, word ds:[bx+AD_PRICES_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* sub word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* sbb word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, STORE_TIMER, (uint16_t)(0x5)); /* mov word ds:[STORE_TIMER], 0x5 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /* Epilogue: return 0. */
tutorial_blocked:
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (further routines), kept verbatim. */
    /* nop */                                /* nop */
    { uint8_t _r = cpu->al | 0x90; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x90 */
    { uint8_t _r = cpu->al | 0x90; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x90 */
    { uint8_t _r = cpu->al | 0x60; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x60 */
    push16(cpu, SEG_234B);                   /* push cs */
    { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
    push16(cpu, SEG_234B);                   /* push cs */
    { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
    push16(cpu, SEG_234B);                   /* push cs */
    { uint16_t _sp = cpu->sp; push16(cpu, cpu->ax); push16(cpu, cpu->cx); push16(cpu, cpu->dx); push16(cpu, cpu->bx); push16(cpu, _sp); push16(cpu, cpu->bp); push16(cpu, cpu->si); push16(cpu, cpu->di); } /* pusha */
    push16(cpu, SEG_234B);                   /* push cs */
    mem_write16(cpu, cpu->ds, 0xA70B, (uint16_t)(cpu->ax)); /* mov word ds:[0xA70B], ax */
    { uint16_t _r = cpu->si | cpu->dx; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, dx */
    push16(cpu, SEG_234B);                   /* push cs */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint16_t _r = cpu->dx | cpu->si; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, si */
    push16(cpu, SEG_234B);                   /* push cs */
    /* data byte: 0xD6 */                    /* db 0xD6 */
    push16(cpu, SEG_234B);                   /* push cs */
    /* data byte: 0xD6 */                    /* db 0xD6 */
    push16(cpu, SEG_234B);                   /* push cs */
    /* data byte: 0xD6 */                    /* db 0xD6 */
    push16(cpu, SEG_234B);                   /* push cs */
    cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
    { uint8_t _r = cpu->al | 0x55; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x55 */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23B05_0008BA;   /* ja 0x08BA */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23B05_0008BA:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_23B05_0008DA;   /* je 0x08DA */
    goto L_fn_23B05_000A1F;                  /* jmp 0x0A1F */
L_fn_23B05_0008DA:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E440(cpu);                           /* call 1D0A:13A0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_23B05_0008F4;   /* je 0x08F4 */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_23B05_000932;   /* je 0x0932 */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_23B05_000966;   /* je 0x0966 */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_0008F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00090F;   /* je 0x090F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_23B05_00090F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_23B05_000919;  /* jne 0x0919 */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000919:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov ax, word ds:[0x6862] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC9)); /* add ax, 0xC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000932:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov ax, word ds:[0x6860] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000966:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov ax, word ds:[0x6864] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_00099B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_23B05_0009CD;   /* je 0x09CD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x09AA; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_23B05_0009CD;  /* jne 0x09CD */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_23B05_0009CD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
    if (cc_e(cpu)) goto L_fn_23B05_000A29;   /* je 0x0A29 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA92] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
    if (cc_ne(cpu)) goto L_fn_23B05_000A29;  /* jne 0x0A29 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_23B05_0009FF;   /* je 0x09FF */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_23B05_000A0D;   /* je 0x0A0D */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_0009FF:;
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_235BF(cpu);                           /* call 0xFABA */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_000A0D:;
    mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2366D(cpu);                           /* call 0xFB68 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_000A1F:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24D83(cpu);                           /* call 0x127E */
L_fn_23B05_000A29:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23B05_000A38;   /* ja 0x0A38 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23B05_000A38:;
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D0A0(cpu);                           /* call 1D0A:0000 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x68E8);            /* mov ax, 0x68E8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x234B)); /* mov word ds:[0x97E5], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xEFE)); /* mov word ds:[0x97E3], 0xEFE */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x234B)); /* mov word ds:[0x97ED], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x655)); /* mov word ds:[0x97EB], 0x655 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x234B)); /* mov word ds:[0x97F1], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x5FE)); /* mov word ds:[0x97EF], 0x5FE */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x234B)); /* mov word ds:[0x97F5], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x64)); /* mov word ds:[0x97F3], 0x64 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x68DE);            /* mov ax, 0x68DE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23B05_000B2C;   /* ja 0x0B2C */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23B05_000B2C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_23B05(CPU *cpu) { store_screen_handler(cpu); }
