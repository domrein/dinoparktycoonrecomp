/*
 * update_coin_counter.c - cleaned body of fn_205B0 (linear 0x205B0).
 *
 * Far, entry 1D0A:3590. No arguments. No locals; BP is saved. Jump table on
 * ds:0x622E (states 0..4) which lives in segment 202C right after the retf.
 * Reached from the unreachable tail of draw_park_status_summary
 * (fn_20345).
 *
 *   if state ds:0x622E <= 4:
 *     switch state:
 *       0: timer ds:0xBB08--; if it reaches 0: counter ds:0x6252 = -1,
 *          state = 1, item ds:0xBAD8 = rand() % ds:0x6250,
 *          ds:0xBADA = word ds:0x6236[item*6]
 *       1: if counter < 4: counter++; else state = 3,
 *          if ds:0xBB02: fn_0BA53(0x64, x, y + 0xA, 1) for the item,
 *          timer = 8
 *       2: if counter >= 0: counter--; else timer = rand() % 50 + 25,
 *          state = 0, fn_06939()
 *       3: timer--; if 0: fn_0BA53(0x64, -1, -1, 0), state = 2
 *       4: counter++; if counter == 10: counter = 4, state = 2,
 *          working cash ds:0xBAD4 += 1, committed cash ds:0x5C3A += 1,
 *          fn_20319()
 *   if state != 0 && counter != -1:
 *       fn_0C392(counter, 3, x, y, ds:0xBADA)   (draw the counter frame)
 *   if state == 4:
 *       if counter < 8: fn_0DC3F(ds:0x9AAB); fn_0C392(9, 3, ds:0xBB06,
 *           ds:0xBB04, 0); fn_0DC76()
 *       else if counter == 8: fn_08AB8(ds:0xBA98, ds:0xBA9A)
 *   fn_20319()
 *
 * The unreachable tail after the retf (jump-table data and further entry
 * points) is kept verbatim. The name update_coin_counter is inferred from
 * behavior. fn_205B0 is a one-line shim.
 *
 * src/recomp/fn_205B0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define STATE                0x622E   /* state machine state 0..4 */
#define COUNTER              0x6252   /* counter / frame value, -1 = hidden */
#define TIMER                0xBB08   /* countdown timer */
#define ITEM_COUNT           0x6250   /* number of items to pick from */
#define ITEM_INDEX           0xBAD8   /* chosen item */
#define ITEM_FRAME           0xBADA   /* frame word from the item table */
#define ITEM_TABLE_FRAME     0x6236   /* item table: frame word, stride 6 */
#define ITEM_TABLE_X         0x6232   /* item table: x */
#define ITEM_TABLE_Y         0x6234   /* item table: y */
#define SOUND_ENABLED        0xBB02
#define WORKING_CASH_LO      0xBAD4
#define WORKING_CASH_HI      0xBAD6
#define COMMITTED_CASH_LO    0x5C3A
#define COMMITTED_CASH_HI    0x5C3C

// Old lifted code, kept for review:
//
// void fn_205B0(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_205B0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_205B0_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_205B0_00000E:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x622E)); /* mov bx, word ds:[0x622E] */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_be(cpu)) goto L_fn_205B0_00001A;  /* jbe 0x001A */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_00001A:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     /* jmp word cs:[bx+0x4C4]. Table lives in segment 202C, right after this
//        function's retf, and every target is a body still in fn_205B0.
//        The lift read segment 1D0A and returned, so the push bp frame
//        stayed live and these five rows never ran. */
//     switch (cpu->bx) {
//     case 0:  goto L_fn_205B0_000021;
//     case 2:  goto L_fn_205B0_000060;
//     case 4:  goto L_fn_205B0_0000B7;
//     case 6:  goto L_fn_205B0_0000E5;
//     case 8:  goto L_fn_205B0_00010E;
//     default: goto L_fn_205B0_00013F;
//     }
// L_fn_205B0_000021:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB08] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 0x0); /* cmp word ds:[0xBB08], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_00002F;   /* je 0x002F */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_00002F:;
//     mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(0xFFFF)); /* mov word ds:[0x6252], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x1)); /* mov word ds:[0x622E], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x6250); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0041; recomp_div0("idiv16"); } } /* idiv word ds:[0x6250] */
//     mem_write16(cpu, cpu->ds, 0xBAD8, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD8], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6236))); /* mov ax, word ds:[bx+0x6236] */
//     mem_write16(cpu, cpu->ds, 0xBADA, (uint16_t)(cpu->ax)); /* mov word ds:[0xBADA], ax */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_000060:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x4); /* cmp word ds:[0x6252], 0x4 */
//     if (cc_ge(cpu)) goto L_fn_205B0_00006E;  /* jge 0x006E */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6252] */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_00006E:;
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x3)); /* mov word ds:[0x622E], 0x3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_0000AB;   /* je 0x00AB */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6234))); /* mov ax, word ds:[bx+0x6234] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6232))); /* push word ds:[bx+0x6232] */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_205B0_0000AB:;
//     mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(0x8)); /* mov word ds:[0xBB08], 0x8 */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_0000B7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x0); /* cmp word ds:[0x6252], 0x0 */
//     if (cc_l(cpu)) goto L_fn_205B0_0000C4;   /* jl 0x00C4 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6252] */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_0000C4:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CD; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x19)); /* add dx, 0x19 */
//     mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_0000E5:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB08] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 0x0); /* cmp word ds:[0xBB08], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_205B0_00013F;  /* jne 0x013F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_00010E:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6252] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0xA); /* cmp word ds:[0x6252], 0xA */
//     if (cc_ne(cpu)) goto L_fn_205B0_00013F;  /* jne 0x013F */
//     mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(0x4)); /* mov word ds:[0x6252], 0x4 */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x1))); /* add word ds:[0xBAD4], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0, 16))); /* adc word ds:[0xBAD6], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x1))); /* add word ds:[0x5C3A], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0, 16))); /* adc word ds:[0x5C3C], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20319(cpu);                           /* call 0xFD69 */
//     goto L_fn_205B0_00013F;                  /* jmp 0x013F */
// L_fn_205B0_00013F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x622E), 0x0); /* cmp word ds:[0x622E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_00017C;   /* je 0x017C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0xFFFF); /* cmp word ds:[0x6252], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_205B0_00017C;   /* je 0x017C */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBADA)); /* push word ds:[0xBADA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6234))); /* push word ds:[bx+0x6234] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6232))); /* push word ds:[bx+0x6232] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6252)); /* push word ds:[0x6252] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_205B0_00017C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x622E), 0x4); /* cmp word ds:[0x622E], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_205B0_0001CE;  /* jne 0x01CE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x8); /* cmp word ds:[0x6252], 0x8 */
//     if (cc_ge(cpu)) goto L_fn_205B0_0001B7;  /* jge 0x01B7 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB04)); /* push word ds:[0xBB04] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB06)); /* push word ds:[0xBB06] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     goto L_fn_205B0_0001CE;                  /* jmp 0x01CE */
// L_fn_205B0_0001B7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x8); /* cmp word ds:[0x6252], 0x8 */
//     if (cc_ne(cpu)) goto L_fn_205B0_0001CE;  /* jne 0x01CE */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_205B0_0001CE:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20319(cpu);                           /* call 0xFD69 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ax, 16))); /* adc word ss:[bp+di], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x2AFD)))); /* add sp, word ds:[bx+-0x2AFD] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)))); /* add dx, word ds:[di+-0x75] */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_205B0_0001ED;   /* ja 0x01ED */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_205B0_0001ED:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_205B0_00024A;  /* jne 0x024A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_205B0_000204;   /* je 0x0204 */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_205B0_00020C;   /* je 0x020C */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_000204:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_00020C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_00024A;   /* je 0x024A */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB02] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6230, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6230), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6230] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x4)); /* mov word ds:[0x622E], 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     mem_write16(cpu, cpu->ds, 0xBB06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB06], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     mem_write16(cpu, cpu->ds, 0xBB04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB04], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_00024A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_000262;   /* je 0x0262 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_205B0_000262:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_205B0_000273;   /* ja 0x0273 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_205B0_000273:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_205B0_0002C1;                  /* jmp 0x02C1 */
// L_fn_205B0_000282:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6178))); /* push word ds:[bx+0x6178] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6176))); /* push word ds:[bx+0x6176] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6174))); /* push word ds:[bx+0x6174] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6172))); /* push word ds:[bx+0x6172] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6170))); /* push word ds:[bx+0x6170] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616E))); /* push word ds:[bx+0x616E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616C))); /* push word ds:[bx+0x616C] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_205B0_0002C1:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x617C)); /* cmp si, word ds:[0x617C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_205B0_000282;   /* jl 0x0282 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02F4; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20345(cpu);                           /* call 0xFD95 */
//     mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(0x3)); /* mov word ds:[0xBB02], 0x3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB02)); /* mov ax, word ds:[0xBB02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6230)); /* cmp ax, word ds:[0x6230] */
//     if (cc_le(cpu)) goto L_fn_205B0_000319;  /* jle 0x0319 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6230)); /* mov ax, word ds:[0x6230] */
//     mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB02], ax */
// L_fn_205B0_000319:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x64A0);            /* mov ax, 0x64A0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void update_coin_counter(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_205B0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_1D0A);
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, STATE)); /* mov bx, word ds:[0x622E] */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
    if (cc_be(cpu)) {
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        /* jmp word cs:[bx+0x4C4]. Table lives in segment 202C, right after this
        function's retf, and every target is a body still in fn_205B0.
        The lift read segment 1D0A and returned, so the push bp frame
        stayed live and these five rows never ran. */
        switch (cpu->bx) {
        case 0:
            /* State 0: idle countdown, then pick a new counter. */
            mem_write16(cpu, cpu->ds, TIMER, dec16(cpu, mem_read16(cpu, cpu->ds, TIMER))); /* dec word ds:[0xBB08] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, TIMER), 0x0); /* cmp word ds:[0xBB08], 0x0 */
            if (cc_e(cpu)) {
                mem_write16(cpu, cpu->ds, COUNTER, (uint16_t)(0xFFFF)); /* mov word ds:[0x6252], 0xFFFF */
                mem_write16(cpu, cpu->ds, STATE, (uint16_t)(0x1)); /* mov word ds:[0x622E], 0x1 */
                far_call(cpu, SEG_1D0A, fn_01B4D);       /* call 0000:1B4D */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, ITEM_COUNT); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0041; recomp_div0("idiv16"); } } /* idiv word ds:[0x6250] */
                mem_write16(cpu, cpu->ds, ITEM_INDEX, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD8], dx */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ITEM_INDEX)); /* mov ax, word ds:[0xBAD8] */
                cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_TABLE_FRAME))); /* mov ax, word ds:[bx+0x6236] */
                mem_write16(cpu, cpu->ds, ITEM_FRAME, (uint16_t)(cpu->ax)); /* mov word ds:[0xBADA], ax */
            }
            break;
        case 2:
            /* State 1: count the counter up to 4. */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0x4); /* cmp word ds:[0x6252], 0x4 */
            if (!cc_ge(cpu)) {
                mem_write16(cpu, cpu->ds, COUNTER, inc16(cpu, mem_read16(cpu, cpu->ds, COUNTER))); /* inc word ds:[0x6252] */
            } else {
                mem_write16(cpu, cpu->ds, STATE, (uint16_t)(0x3)); /* mov word ds:[0x622E], 0x3 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SOUND_ENABLED), 0x0); /* cmp word ds:[0xBB02], 0x0 */
                if (!cc_e(cpu)) {
                    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ITEM_INDEX)); /* mov ax, word ds:[0xBAD8] */
                    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_TABLE_Y))); /* mov ax, word ds:[bx+0x6234] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ITEM_INDEX)); /* mov ax, word ds:[0xBAD8] */
                    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_TABLE_X))); /* push word ds:[bx+0x6232] */
                    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
                    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                }
                mem_write16(cpu, cpu->ds, TIMER, (uint16_t)(0x8)); /* mov word ds:[0xBB08], 0x8 */
            }
            break;
        case 4:
            /* State 2: count the counter down below 0, then go idle. */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0x0); /* cmp word ds:[0x6252], 0x0 */
            if (!cc_l(cpu)) {
                mem_write16(cpu, cpu->ds, COUNTER, dec16(cpu, mem_read16(cpu, cpu->ds, COUNTER))); /* dec word ds:[0x6252] */
            } else {
                far_call(cpu, SEG_1D0A, fn_01B4D);       /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CD; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x19)); /* add dx, 0x19 */
                mem_write16(cpu, cpu->ds, TIMER, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
                mem_write16(cpu, cpu->ds, STATE, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
                far_call(cpu, SEG_1D0A, fn_06939);       /* call 0693:0009 */
            }
            break;
        case 6:
            /* State 3: hold, then play the sound and go to state 2. */
            mem_write16(cpu, cpu->ds, TIMER, dec16(cpu, mem_read16(cpu, cpu->ds, TIMER))); /* dec word ds:[0xBB08] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, TIMER), 0x0); /* cmp word ds:[0xBB08], 0x0 */
            if (!cc_ne(cpu)) {
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
                pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                mem_write16(cpu, cpu->ds, STATE, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
            }
            break;
        case 8:
            /* State 4: count up to 10; award $1 to working and committed cash. */
            mem_write16(cpu, cpu->ds, COUNTER, inc16(cpu, mem_read16(cpu, cpu->ds, COUNTER))); /* inc word ds:[0x6252] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0xA); /* cmp word ds:[0x6252], 0xA */
            if (!cc_ne(cpu)) {
                mem_write16(cpu, cpu->ds, COUNTER, (uint16_t)(0x4)); /* mov word ds:[0x6252], 0x4 */
                mem_write16(cpu, cpu->ds, STATE, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
                mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), 0x1))); /* add word ds:[0xBAD4], 0x1 */
                mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), 0x0, 16))); /* adc word ds:[0xBAD6], 0x0 */
                mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), 0x1))); /* add word ds:[0x5C3A], 0x1 */
                mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), 0x0, 16))); /* adc word ds:[0x5C3C], 0x0 */
                push16(cpu, SEG_1D0A);                   /* push cs */
                near_call(cpu, fn_20319);            /* call 0xFD69 */
            }
            break;
        default:
            break;
        }
    }
    /* Draw the counter unless idle or hidden (-1). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STATE), 0x0); /* cmp word ds:[0x622E], 0x0 */
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0xFFFF); /* cmp word ds:[0x6252], 0xFFFF */
        if (!cc_e(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->ds, ITEM_FRAME)); /* push word ds:[0xBADA] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ITEM_INDEX)); /* mov ax, word ds:[0xBAD8] */
            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_TABLE_Y))); /* push word ds:[bx+0x6234] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ITEM_INDEX)); /* mov ax, word ds:[0xBAD8] */
            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_TABLE_X))); /* push word ds:[bx+0x6232] */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, COUNTER)); /* push word ds:[0x6252] */
            far_call(cpu, SEG_1D0A, fn_0C392);       /* call 0B29:1102 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
        }
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STATE), 0x4); /* cmp word ds:[0x622E], 0x4 */
    if (cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0x8); /* cmp word ds:[0x6252], 0x8 */
        if (!cc_ge(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
            far_call(cpu, SEG_1D0A, fn_0DC3F);       /* call 0D88:03BF */
            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBB04)); /* push word ds:[0xBB04] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xBB06)); /* push word ds:[0xBB06] */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_0C392);       /* call 0B29:1102 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            far_call(cpu, SEG_1D0A, fn_0DC76);       /* call 0D88:03F6 */
        } else {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COUNTER), 0x8); /* cmp word ds:[0x6252], 0x8 */
            if (cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
                far_call(cpu, SEG_1D0A, fn_08AB8);       /* call 0862:0498 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            }
        }
    }
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_20319);            /* call 0xFD69 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (jump-table data and further entry points), kept verbatim. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ax, 16))); /* adc word ss:[bp+di], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x2AFD)))); /* add sp, word ds:[bx+-0x2AFD] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)))); /* add dx, word ds:[di+-0x75] */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_0001ED;   /* ja 0x01ED */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_0001ED:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_ne(cpu)) goto L_fn_205B0_00024A;  /* jne 0x024A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_205B0_000204;   /* je 0x0204 */
    flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
    if (cc_e(cpu)) goto L_fn_205B0_00020C;   /* je 0x020C */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_000204:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00020C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_00024A;   /* je 0x024A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB02] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6230, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6230), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6230] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x4)); /* mov word ds:[0x622E], 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    mem_write16(cpu, cpu->ds, 0xBB06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB06], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    mem_write16(cpu, cpu->ds, 0xBB04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB04], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00024A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_000262;   /* je 0x0262 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_205B0_000262:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_000273;   /* ja 0x0273 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_000273:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_205B0_0002C1;                  /* jmp 0x02C1 */
L_fn_205B0_000282:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6178))); /* push word ds:[bx+0x6178] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6176))); /* push word ds:[bx+0x6176] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6174))); /* push word ds:[bx+0x6174] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6172))); /* push word ds:[bx+0x6172] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6170))); /* push word ds:[bx+0x6170] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616E))); /* push word ds:[bx+0x616E] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616C))); /* push word ds:[bx+0x616C] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_205B0_0002C1:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x617C)); /* cmp si, word ds:[0x617C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_205B0_000282;   /* jl 0x0282 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02F4; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20345(cpu);                           /* call 0xFD95 */
    mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(0x3)); /* mov word ds:[0xBB02], 0x3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB02)); /* mov ax, word ds:[0xBB02] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6230)); /* cmp ax, word ds:[0x6230] */
    if (cc_le(cpu)) goto L_fn_205B0_000319;  /* jle 0x0319 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6230)); /* mov ax, word ds:[0x6230] */
    mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB02], ax */
L_fn_205B0_000319:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x64A0);            /* mov ax, 0x64A0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    return;
}

void fn_205B0(CPU *cpu) { update_coin_counter(cpu); }


