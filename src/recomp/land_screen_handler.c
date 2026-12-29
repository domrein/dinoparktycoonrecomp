/*
 * land_screen_handler.c - cleaned body of fn_1DFF3 (linear 0x1DFF3).
 *
 * Far, entry 1D0A:0F53. Arguments: ss:[bp+6] control id (DI), ss:[bp+8]
 * event type. Frame of 2 bytes: bp-2 = (byte ds:0x4292 == 0), the other
 * page. SI and DI saved. Control handler of the land (real estate) screen.
 * Returns 0.
 *
 * Only event 3 (click) is handled:
 *   pen slot buttons 5000..5009 (pen = id - 5000):
 *     saved pen state ds:0xB926[pen] > -2: refund the pen price
 *         ds:0x5A3E[land selection] to working cash, saved state = -2
 *     else if price > working cash (unsigned): message box string 0x2C
 *     else working cash -= price, saved state = -1
 *     icon 2 enabled (fn_0BF31(2, 1)) when the pen table ds:0x4384 differs
 *         from the saved table ds:0xB91C (200 bytes), else disabled
 *     draw_land_slot(pen)
 *   id 9: open the pen slot view (below)
 *   id 1: game state ds:0x3C5C = 5
 *   id 2 (done): warn_cart_overspent(); if ok tally_table_changes() and
 *     game state 1
 *   id 4 (cancel):
 *     pen slot view (DG_SCROLL == SCROLL_MAX): owned land ds:0x6FAE == -1 ->
 *         scroll 0, working cash = committed cash, setup_view_hotspots();
 *         else game state 1
 *     land view: confirm_cancel_purchases(); if ok restore land selection
 *         and cash, copy saved pens back, game state 1
 *   ids 100..102 (land types): deselect the previous land sprite (state 0)
 *     unless unchanged; enable button 9 on the first selection; select
 *     id - 100, its sprite state 4 unless 2; double click (ds:0x9ABB >= 2)
 *     opens the pen slot view
 *   open the pen slot view: selected land sprite state 7, DG_SCROLL =
 *     ds:0x3C58 = SCROLL_MAX, all ten pen states and saved pen states -2,
 *     setup_view_hotspots()
 * Finally, if a land is selected, draw sprite 2 of the selected land at
 * (x + 9, y + 11) on the other page.
 *
 * Widescreen: the SCROLL_MAX macro is kept as in the lift.
 * The unreachable tail after the retf (the land screen setup routine) is
 * kept verbatim.
 *
 * The name land_screen_handler is inferred from behavior. fn_1DFF3 is a
 * one-line shim.
 *
 * src/recomp/fn_1DFF3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

/* DGROUP globals (DG_SCROLL ds:0x3DEE from dgroup.h) */
#define DIRTY_MAP_SELECT     0x4292   /* byte */
#define GAME_STATE           0x3C5C
#define SCROLL_TARGET        0x3C58
#define PEN_TABLE            0x4384   /* 0x14-byte pen records */
#define PEN_STATE            0x438E   /* pen +0xA */
#define SAVED_PEN_TABLE      0xB91C
#define SAVED_PEN_STATE      0xB926   /* saved pen +0xA (ds:[bx-0x46DA]) */
#define LAND_SELECTION       0xBA96   /* selected land type, -1 = none */
#define OWNED_LAND           0x6FAE   /* -1 = no land owned yet (inferred) */
#define CLICK_COUNT          0x9ABB   /* click count, >= 2 = double click (inferred) */
#define LAND_SPRITE_STATE    0xBA5C   /* 10-byte land sprite records, +4 state (ds:[bx-0x45A4]) */
#define PEN_PRICE            0x5A3E   /* int16 pen price per land type */
#define LAND_SPRITE_X        0x5A44   /* 16-byte land button records */
#define LAND_SPRITE_Y        0x5A46
#define WORKING_CASH_LO      0xBAD4
#define WORKING_CASH_HI      0xBAD6
#define COMMITTED_CASH_LO    0x5C3A
#define COMMITTED_CASH_HI    0x5C3C

/* Frame slots */
#define ARG_ID               0x6
#define ARG_EVENT            0x8
#define OTHER_PAGE           (-0x2)

// Old lifted code, kept for review:
//
// void fn_1DFF3(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1DFF3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1DFF3_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1DFF3_000016:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_00002C;   /* je 0x002C */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_00002C:;
//     flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
//     if (cc_ge(cpu)) goto L_fn_1DFF3_000035;  /* jge 0x0035 */
//     goto L_fn_1DFF3_000116;                  /* jmp 0x0116 */
// L_fn_1DFF3_000035:;
//     flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
//     if (cc_le(cpu)) goto L_fn_1DFF3_00003E;  /* jle 0x003E */
//     goto L_fn_1DFF3_000116;                  /* jmp 0x0116 */
// L_fn_1DFF3_00003E:;
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0x1388)); /* sub di, 0x1388 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+-0x46DA], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_1DFF3_000076;  /* jle 0x0076 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov bx, word ds:[0xBA96] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* add word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* adc word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(0xFFFE)); /* mov word ds:[bx+-0x46DA], 0xFFFE */
//     goto L_fn_1DFF3_0000D0;                  /* jmp 0x00D0 */
// L_fn_1DFF3_000076:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov bx, word ds:[0xBA96] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
//     if (cc_g(cpu)) goto L_fn_1DFF3_0000B3;   /* jg 0x00B3 */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_00008F;  /* jne 0x008F */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
//     if (cc_a(cpu)) goto L_fn_1DFF3_0000B3;   /* ja 0x00B3 */
// L_fn_1DFF3_00008F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov bx, word ds:[0xBA96] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->ax))); /* sub word ds:[0xBAD4], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->dx, 16))); /* sbb word ds:[0xBAD6], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(0xFFFF)); /* mov word ds:[bx+-0x46DA], 0xFFFF */
//     goto L_fn_1DFF3_0000D0;                  /* jmp 0x00D0 */
// L_fn_1DFF3_0000B3:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1DFF3_0000D0:;
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1DFF3_0000FC;   /* je 0x00FC */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1DFF3_00010B;                  /* jmp 0x010B */
// L_fn_1DFF3_0000FC:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1DFF3_00010B:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D253(cpu);                           /* call 0xF260 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_000116:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     flags_cmp16(cpu, cpu->ax, 0x9);          /* cmp ax, 0x9 */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_000120;  /* jne 0x0120 */
//     goto L_fn_1DFF3_0001BE;                  /* jmp 0x01BE */
// L_fn_1DFF3_000120:;
//     if (cc_g(cpu)) goto L_fn_1DFF3_00013A;   /* jg 0x013A */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_00014C;   /* je 0x014C */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_00012F;  /* jne 0x012F */
//     goto L_fn_1DFF3_000209;                  /* jmp 0x0209 */
// L_fn_1DFF3_00012F:;
//     flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_000137;  /* jne 0x0137 */
//     goto L_fn_1DFF3_00021D;                  /* jmp 0x021D */
// L_fn_1DFF3_000137:;
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_00013A:;
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_000155;   /* je 0x0155 */
//     flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_000155;   /* je 0x0155 */
//     flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_000155;   /* je 0x0155 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_00014C:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_000155:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1DFF3_000177;   /* je 0x0177 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA96)); /* cmp ax, word ds:[0xBA96] */
//     if (cc_e(cpu)) goto L_fn_1DFF3_000177;   /* je 0x0177 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x0)); /* mov word ds:[bx+-0x45A4], 0x0 */
// L_fn_1DFF3_000177:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_00018E;  /* jne 0x018E */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1DFF3_00018E:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4)), 0x2); /* cmp word ds:[bx+-0x45A4], 0x2 */
//     if (cc_e(cpu)) goto L_fn_1DFF3_0001B4;   /* je 0x01B4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x4)); /* mov word ds:[bx+-0x45A4], 0x4 */
// L_fn_1DFF3_0001B4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x2); /* cmp word ds:[0x9ABB], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_1DFF3_0001BE;  /* jge 0x01BE */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_0001BE:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x7)); /* mov word ds:[bx+-0x45A4], 0x7 */
//     cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DFF3_0001FD;                  /* jmp 0x01FD */
// L_fn_1DFF3_0001DB:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(0xFFFE);            /* mov dx, 0xFFFE */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x438E], dx */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x46DA], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DFF3_0001FD:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DFF3_0001DB;   /* jl 0x01DB */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1DE25(cpu);                           /* call 0xFE32 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_000209:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D5B1(cpu);                           /* call 0xF5BE */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1DFF3_00028C;   /* je 0x028C */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1DD42(cpu);                           /* call 0xFD4F */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_00021D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), SCROLL_MAX); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_000250;  /* jne 0x0250 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_000246;  /* jne 0x0246 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1DE25(cpu);                           /* call 0xFE32 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_000246:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_000250:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D600(cpu);                           /* call 0xF60D */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1DFF3_00028C;   /* je 0x028C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov ax, word ds:[0x6FAE] */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
//     goto L_fn_1DFF3_00028C;                  /* jmp 0x028C */
// L_fn_1DFF3_00028C:;
//     goto L_fn_1DFF3_00028E;                  /* jmp 0x028E */
// L_fn_1DFF3_00028E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1DFF3_0002C6;   /* je 0x02C6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov bx, word ds:[0xBA96] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A46))); /* mov ax, word ds:[bx+0x5A46] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x11)); /* add ax, 0x11 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov bx, word ds:[0xBA96] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A44))); /* mov ax, word ds:[bx+0x5A44] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1DFF3_0002C6:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1DFF3_0002D9;   /* ja 0x02D9 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1DFF3_0002D9:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D0A0(cpu);                           /* call 0xF0AD */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5FFD);            /* mov ax, 0x5FFD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA8A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA8A], ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6009);            /* mov ax, 0x6009 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6016);            /* mov ax, 0x6016 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D11F(cpu);                           /* call 0xF12C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xB45)); /* mov word ds:[0x97E3], 0xB45 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xF53)); /* mov word ds:[0x97EB], 0xF53 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xD85)); /* mov word ds:[0x97EF], 0xD85 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x5B6)); /* mov word ds:[0x97F3], 0x5B6 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1DFF3_000401;  /* jne 0x0401 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D746(cpu);                           /* call 0xF753 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6022);            /* mov ax, 0x6022 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x602B);            /* mov ax, 0x602B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     goto L_fn_1DFF3_000415;                  /* jmp 0x0415 */
// L_fn_1DFF3_000401:;
//     cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
// L_fn_1DFF3_000415:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6038);            /* mov ax, 0x6038 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void land_screen_handler(CPU *cpu)
{
    /* Prologue: frame of 2 bytes, SI and DI saved; DI = control id; stack check. */
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1DFF3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_ID))); /* mov di, word ss:[bp+ARG_ID] */
    stack_check(cpu, SEG_1D0A);
    /* Local bp-2 = (dirty-map select byte ds:DIRTY_MAP_SELECT == 0). */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DIRTY_MAP_SELECT)); /* mov al, byte ds:[DIRTY_MAP_SELECT] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + OTHER_PAGE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+OTHER_PAGE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_EVENT)), 0x3); /* cmp word ss:[bp+ARG_EVENT], 0x3 */
    if (cc_e(cpu)) {
        /* Event 3 (click). */
        { extern int tutorial_land_block_click(CPU *cpu, uint16_t id);
          if (tutorial_land_block_click(cpu, cpu->di)) goto tutorial_blocked; }
        flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
        int pen_click;
        if (cc_ge(cpu)) {
            flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
            pen_click = cc_le(cpu);
        } else {
            pen_click = 0;
        }
        int open_pen_view = 0;
        if (pen_click) {
            /* Pen slot button 5000..5009: toggle buying the pen. */
            cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0x1388)); /* sub di, 0x1388 */
            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
            cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+SAVED_PEN_STATE], 0xFFFE */
            if (!cc_le(cpu)) {
                /* Saved pen not under construction: sell it back (refund the pen price). */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov bx, word ds:[LAND_SELECTION] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_PRICE))); /* mov ax, word ds:[bx+PEN_PRICE] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* add word ds:[WORKING_CASH_LO], ax */
                mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* adc word ds:[WORKING_CASH_HI], dx */
                cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(0xFFFE)); /* mov word ds:[bx+SAVED_PEN_STATE], 0xFFFE */
            } else {
                /* Buy: affordable when the pen price <= working cash (unsigned 32-bit). */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov bx, word ds:[LAND_SELECTION] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_PRICE))); /* mov ax, word ds:[bx+PEN_PRICE] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* cmp dx, word ds:[WORKING_CASH_HI] */
                int not_enough;
                if (cc_g(cpu)) {
                    not_enough = 1;
                } else if (cc_ne(cpu)) {
                    not_enough = 0;
                } else {
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* cmp ax, word ds:[WORKING_CASH_LO] */
                    not_enough = cc_a(cpu);
                }
                if (!not_enough) {
                    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov bx, word ds:[LAND_SELECTION] */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_PRICE))); /* mov ax, word ds:[bx+PEN_PRICE] */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->ax))); /* sub word ds:[WORKING_CASH_LO], ax */
                    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->dx, 16))); /* sbb word ds:[WORKING_CASH_HI], dx */
                    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(0xFFFF)); /* mov word ds:[bx+SAVED_PEN_STATE], 0xFFFF */
                } else {
                    /* Not enough cash: message box with string 0x2C. */
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_1D0A, fn_195ED);       /* call 195E:000D */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_1D0A, fn_13336);       /* call 10AE:2856 */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                }
            }
            /* Enable icon 2 when the pen tables differ, disable it otherwise; redraw the slot. */
            cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(SAVED_PEN_TABLE);            /* mov ax, SAVED_PEN_TABLE */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(PEN_TABLE);            /* mov ax, PEN_TABLE */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_04F90);       /* call 0000:4F90 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_e(cpu)) {
                cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            } else {
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            }
            push16(cpu, cpu->di);                    /* push di */
            push16(cpu, SEG_1D0A);                   /* push cs */
            near_call(cpu, fn_1D253);            /* call 0xF260 */
            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        } else {
            /* Other controls. */
            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
            flags_cmp16(cpu, cpu->ax, 0x9);          /* cmp ax, 0x9 */
            if (cc_e(cpu)) {
                /* Button 9: open the pen slot view for the selected land (below). */
                open_pen_view = 1;
            } else if (!cc_g(cpu)) {
                /* Ids below 9. */
                flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
                if (cc_e(cpu)) {
                    /* Button 1: game state 5. */
                    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x5)); /* mov word ds:[GAME_STATE], 0x5 */
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                    if (cc_e(cpu)) {
                        /* Button 2 (done): warn if overspent, else tally and leave. */
                        push16(cpu, SEG_1D0A);                   /* push cs */
                        near_call(cpu, fn_1D5B1);            /* call 0xF5BE */
                        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                        if (!cc_e(cpu)) {
                            push16(cpu, SEG_1D0A);                   /* push cs */
                            near_call(cpu, fn_1DD42);            /* call 0xFD4F */
                            mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
                        }
                    } else {
                        flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
                        if (cc_e(cpu)) {
                            /* Button 4 (cancel). */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL), SCROLL_MAX); /* cmp word ds:[DG_SCROLL], 0x140 */
                            if (cc_e(cpu)) {
                                /* Pen slot view. */
                                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, OWNED_LAND), 0xFFFF); /* cmp word ds:[OWNED_LAND], 0xFFFF */
                                if (cc_e(cpu)) {
                                    /* No land owned yet: back to the land selection view. */
                                    mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(0x0)); /* mov word ds:[DG_SCROLL], 0x0 */
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
                                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
                                    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[WORKING_CASH_HI], ax */
                                    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[WORKING_CASH_LO], dx */
                                    push16(cpu, SEG_1D0A);                   /* push cs */
                                    near_call(cpu, fn_1DE25);            /* call 0xFE32 */
                                } else {
                                    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
                                }
                            } else {
                                /* Land selection view: confirm cancel, then restore saved pens and cash. */
                                push16(cpu, SEG_1D0A);                   /* push cs */
                                near_call(cpu, fn_1D600);            /* call 0xF60D */
                                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                                if (!cc_e(cpu)) {
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, OWNED_LAND)); /* mov ax, word ds:[OWNED_LAND] */
                                    mem_write16(cpu, cpu->ds, LAND_SELECTION, (uint16_t)(cpu->ax)); /* mov word ds:[LAND_SELECTION], ax */
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[COMMITTED_CASH_HI] */
                                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[COMMITTED_CASH_LO] */
                                    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[WORKING_CASH_HI], ax */
                                    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[WORKING_CASH_LO], dx */
                                    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    push16(cpu, cpu->ds);                    /* push ds */
                                    cpu->ax = (uint16_t)(PEN_TABLE);            /* mov ax, PEN_TABLE */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    push16(cpu, cpu->ds);                    /* push ds */
                                    cpu->ax = (uint16_t)(SAVED_PEN_TABLE);            /* mov ax, SAVED_PEN_TABLE */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    far_call(cpu, SEG_1D0A, fn_04FB8);       /* call 0000:4FB8 */
                                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                                    mem_write16(cpu, cpu->ds, GAME_STATE, (uint16_t)(0x1)); /* mov word ds:[GAME_STATE], 0x1 */
                                }
                            }
                        }
                    }
                }
            } else {
                /* Ids above 9: land type buttons 100..102. */
                flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
                int land_button;
                if (cc_e(cpu)) {
                    land_button = 1;
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
                    if (cc_e(cpu)) {
                        land_button = 1;
                    } else {
                        flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
                        land_button = cc_e(cpu);
                    }
                }
                if (land_button) {
                    /* Deselect the previous land sprite unless it is the same one. */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LAND_SELECTION), 0xFFFF); /* cmp word ds:[LAND_SELECTION], 0xFFFF */
                    if (!cc_e(cpu)) {
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* cmp ax, word ds:[LAND_SELECTION] */
                        if (!cc_e(cpu)) {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov ax, word ds:[LAND_SELECTION] */
                            cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x0)); /* mov word ds:[bx+LAND_SPRITE_STATE], 0x0 */
                        }
                    }
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LAND_SELECTION), 0xFFFF); /* cmp word ds:[LAND_SELECTION], 0xFFFF */
                    if (cc_e(cpu)) {
                        /* First selection: enable button 9. */
                        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 */
                        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    }
                    /* Select this land; its sprite state becomes 4 unless it is 2. */
                    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
                    mem_write16(cpu, cpu->ds, LAND_SELECTION, (uint16_t)(cpu->ax)); /* mov word ds:[LAND_SELECTION], ax */
                    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4)), 0x2); /* cmp word ds:[bx+LAND_SPRITE_STATE], 0x2 */
                    if (!cc_e(cpu)) {
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov ax, word ds:[LAND_SELECTION] */
                        cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
                        imul16(cpu, cpu->dx); /* imul dx */
                        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x4)); /* mov word ds:[bx+LAND_SPRITE_STATE], 0x4 */
                    }
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CLICK_COUNT), 0x2); /* cmp word ds:[CLICK_COUNT], 0x2 */
                    if (cc_ge(cpu)) {
                        /* Double click (ds:CLICK_COUNT >= 2): open the pen slot view (below). */
                        open_pen_view = 1;
                    }
                }
            }
        }
        if (open_pen_view) {
            /* Open the pen slot view: selected land sprite state 7, scroll to SCROLL_MAX,
            * all ten pens and saved pens under construction (-2), setup_view_hotspots. */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov ax, word ds:[LAND_SELECTION] */
            cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45A4), (uint16_t)(0x7)); /* mov word ds:[bx+LAND_SPRITE_STATE], 0x7 */
            cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
            mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[DG_SCROLL], ax */
            mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(cpu->ax)); /* mov word ds:[SCROLL_TARGET], ax */
            cpu->si = logic16(cpu, 0); /* xor si, si */
            for (;;) {
                flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->dx = (uint16_t)(0xFFFE);            /* mov dx, 0xFFFE */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+PEN_STATE], dx */
                cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+SAVED_PEN_STATE], ax */
                cpu->si = inc16(cpu, cpu->si); /* inc si */
            }
            push16(cpu, SEG_1D0A);                   /* push cs */
            near_call(cpu, fn_1DE25);            /* call 0xFE32 */
        }
    }
    /* Every event: highlight the selected land sprite on the other page. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LAND_SELECTION), 0xFFFF); /* cmp word ds:[LAND_SELECTION], 0xFFFF */
    if (!cc_e(cpu)) {
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov bx, word ds:[LAND_SELECTION] */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LAND_SPRITE_Y))); /* mov ax, word ds:[bx+LAND_SPRITE_Y] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x11)); /* add ax, 0x11 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov bx, word ds:[LAND_SELECTION] */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LAND_SPRITE_X))); /* mov ax, word ds:[bx+LAND_SPRITE_X] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + OTHER_PAGE))); /* mov al, byte ss:[bp+OTHER_PAGE] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0C392);       /* call 0B29:1102 */
        pop_args(cpu, 0xA);                          /* add sp, 0xA */
    }
tutorial_blocked:
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (the land screen setup routine), kept verbatim. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1DFF3_0002D9;   /* ja 0x02D9 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1DFF3_0002D9:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D0A0(cpu);                           /* call 0xF0AD */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5FFD);            /* mov ax, 0x5FFD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA8A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA8A], ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6009);            /* mov ax, 0x6009 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6016);            /* mov ax, 0x6016 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D11F(cpu);                           /* call 0xF12C */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xB45)); /* mov word ds:[0x97E3], 0xB45 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xF53)); /* mov word ds:[0x97EB], 0xF53 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xD85)); /* mov word ds:[0x97EF], 0xD85 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x5B6)); /* mov word ds:[0x97F3], 0x5B6 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1DFF3_000401;  /* jne 0x0401 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D746(cpu);                           /* call 0xF753 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6022);            /* mov ax, 0x6022 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x602B);            /* mov ax, 0x602B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    goto L_fn_1DFF3_000415;                  /* jmp 0x0415 */
L_fn_1DFF3_000401:;
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1E1(cpu);                           /* call 0B29:0F51 */
L_fn_1DFF3_000415:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6038);            /* mov ax, 0x6038 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_1DFF3(CPU *cpu) { land_screen_handler(cpu); }
