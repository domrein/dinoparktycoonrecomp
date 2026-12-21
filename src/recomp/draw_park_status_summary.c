/*
 * draw_park_status_summary.c - cleaned body of fn_20345 (linear 0x20345).
 *
 * Far, entry 1D0A:3635. No arguments. Frame of 0x26 bytes:
 *   ss:[bp-0x2]   row
 *   ss:[bp-0x4]   value of the row (-1 = n/a)
 *   ss:[bp-0x6]   text x
 *   ss:[bp-0x8]   row y
 *   ss:[bp-0xA]   text width
 *   ss:[bp-0xC]   total dinos
 *   ss:[bp-0xE]   built pens
 *   ss:[bp-0x10]  occupied pens
 *   ss:[bp-0x14]  stock[2]
 *   ss:[bp-0x18]  demand[2]
 *   ss:[bp-0x22]  text[]
 *   ss:[bp-0x26]  far pointer to the current pen
 * SI and DI are saved.
 *
 *   font 0; totals = 0; demand[2] = 0
 *   for each of the 10 pens (0x14-byte records at ds:0x4384):
 *     if pen +0xE != -1 (occupied):
 *       total dinos += count (+0x10); occupied pens++
 *       demand[species diet +0x12] += species food +0x10 * count
 *     if pen +0xA > -2 (signed): built pens++
 *   row y = 0x82 - font height
 *   for row = 0 .. 5 (switch on row * 2):
 *     0 total dinos; 1 built pens; 2 occupied pens
 *     3 food days: -1 if no dinos, else min over the two diets with demand
 *       of stock / demand (stock = sum of 3 entries ds:0x6F94), signed
 *     4 ds:0x6FA6 + ds:0x6FAA; 5 sum of staff ds:0x6F88
 *     text = value != -1 ? sprintf("%d", value) : "n/a"
 *     clear and draw the text right-aligned ending at x 0x13A; y += 0xA
 *   fn_0C33E
 *
 * The code after the retf (table data decoded as instructions and a
 * fallthrough into fn_205B0) is kept verbatim. The name
 * draw_park_status_summary is inferred from behavior. fn_20345 is a
 * one-line shim.
 *
 * src/recomp/fn_20345_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define PEN_TABLE       0x4384   /* pen records, stride 0x14 */
#define SPECIES_FOOD    0x454A   /* species record +0x10 (ds:0x453A + 0x10) */
#define SPECIES_DIET    0x454C   /* species record +0x12 */
#define FOOD_STOCK      0x6F94
#define SHOP_COUNT_A    0x6FA6
#define SHOP_COUNT_B    0x6FAA
#define STAFF_COUNT     0x6F88
#define STAFF_TYPES     0x5E63
#define FMT_D           0x6499   /* "%d" */
#define STR_NA          0x649C   /* "n/a" */
#define ROW             (-0x2)
#define VALUE           (-0x4)
#define TEXT_X          (-0x6)
#define ROW_Y           (-0x8)
#define TEXT_WIDTH      (-0xA)
#define TOTAL_DINOS     (-0xC)
#define BUILT_PENS      (-0xE)
#define OCCUPIED_PENS   (-0x10)
#define STOCK           (-0x14)
#define DEMAND          (-0x18)
#define TEXT            (-0x22)
#define PEN_SEG         (-0x24)
#define PEN_OFF         (-0x26)

// Old lifted code, kept for review:
//
// void fn_20345(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_20345");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x26)); /* sub sp, 0x26 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20345_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20345_000013:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x24], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x26], 0x4384 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_20345_000094;                  /* jmp 0x0094 */
// L_fn_20345_00003D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x26) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x26] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_20345_000082;   /* je 0x0082 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->ax))); /* add word ss:[bp+-0xC], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454A))); /* mov ax, word ds:[bx+0x454A] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov bx, word ss:[bp+-0x26] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word es:[bx+0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
// L_fn_20345_000082:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x26) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x26] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_20345_00008F;  /* jle 0x008F */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
// L_fn_20345_00008F:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26)), 0x14))); /* add word ss:[bp+-0x26], 0x14 */
// L_fn_20345_000094:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_20345_00003D;   /* jl 0x003D */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x82);              /* mov dx, 0x82 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     goto L_fn_20345_000235;                  /* jmp 0x0235 */
// L_fn_20345_0000AE:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
//     if (cc_be(cpu)) goto L_fn_20345_0000B9;  /* jbe 0x00B9 */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_0000B9:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     /* jmp word cs:[bx+0x2E4]. Table lives in segment 202C, right after this
//        function's retf, and every target is a body still in fn_20345.
//        The lift read segment 1D0A and returned, so the sub sp, 0x26 frame
//        stayed live and these six rows never ran. */
//     switch (cpu->bx) {
//     case 0:  goto L_fn_20345_0000C0;
//     case 2:  goto L_fn_20345_0000C9;
//     case 4:  goto L_fn_20345_0000D2;
//     case 6:  goto L_fn_20345_0000DB;
//     case 8:  goto L_fn_20345_000183;
//     case 10: goto L_fn_20345_00018F;
//     default: goto L_fn_20345_0001AA;
//     }
// L_fn_20345_0000C0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_0000C9:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_0000D2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_0000DB:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_20345_0000E9;  /* jne 0x00E9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x4], 0xFFFF */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_0000E9:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7D00)); /* mov word ss:[bp+-0x4], 0x7D00 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_20345_000179;                  /* jmp 0x0179 */
// L_fn_20345_0000F3:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_20345_000125;                  /* jmp 0x0125 */
// L_fn_20345_000105:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea dx, word ss:[bp+-0x14] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_20345_000125:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_20345_000105;   /* jl 0x0105 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_20345_000178;   /* je 0x0178 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea dx, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, cpu->bx); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x014F; recomp_div0("idiv16"); } } /* idiv word ss:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
//     if (cc_ge(cpu)) goto L_fn_20345_000172;  /* jge 0x0172 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea dx, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, cpu->bx); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016D; recomp_div0("idiv16"); } } /* idiv word ss:[bx] */
//     goto L_fn_20345_000175;                  /* jmp 0x0175 */
// L_fn_20345_000172:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
// L_fn_20345_000175:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
// L_fn_20345_000178:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_20345_000179:;
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     if (cc_ge(cpu)) goto L_fn_20345_000181;  /* jge 0x0181 */
//     RECOMP_TICK(cpu);
//     goto L_fn_20345_0000F3;                  /* jmp 0x00F3 */
// L_fn_20345_000181:;
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_000183:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA6)); /* mov ax, word ds:[0x6FA6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FAA))); /* add ax, word ds:[0x6FAA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_20345_0001AA;                  /* jmp 0x01AA */
// L_fn_20345_00018F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_20345_0001A4;                  /* jmp 0x01A4 */
// L_fn_20345_000198:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_20345_0001A4:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_20345_000198;   /* jl 0x0198 */
// L_fn_20345_0001AA:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_20345_0001C7;   /* je 0x01C7 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_20345_0001D9;                  /* jmp 0x01D9 */
// L_fn_20345_0001C7:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x649C);            /* mov ax, 0x649C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_20345_0001D9:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* sub ax, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->al = (uint8_t)(0x69);               /* mov al, 0x69 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0xA))); /* add word ss:[bp+-0x8], 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_20345_000235:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x6); /* cmp word ss:[bp+-0x2], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_20345_00023E;  /* jge 0x023E */
//     RECOMP_TICK(cpu);
//     goto L_fn_20345_0000AE;                  /* jmp 0x00AE */
// L_fn_20345_00023E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF88)); /* add ax, 0xFF88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x113);             /* mov ax, 0x113 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1)), cpu->cx))); /* add word ss:[bp+0x1], cx */
//     push16(cpu, cpu->di);                    /* push di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1)), cpu->sp))); /* add word ds:[bx+si+0x1], sp */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(_r)); } /* or byte ss:[bp+si], al */
//     cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x2, 8)); /* adc al, 0x2 */
//     fn_205B0(cpu); return;                   /* fallthrough 0x0205B0 */
// }

void draw_park_status_summary(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_20345");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x26)); /* sub sp, 0x26 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10F17);           /* call 10AE:0437 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    set_bp16(cpu, OCCUPIED_PENS, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    set_bp16(cpu, BUILT_PENS, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    set_bp16(cpu, TOTAL_DINOS, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    /* totals: occupied pens, built pens, total dinos; demand[2] = 0; pen pointer = PEN_TABLE */
    set_bp16(cpu, PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x24], ds */
    set_bp16(cpu, PEN_OFF, PEN_TABLE); /* mov word ss:[bp+-0x26], 0x4384 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    set_bp16(cpu, -0x16, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    set_bp16(cpu, DEMAND, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* for each of the 10 pens (records of 0x14 bytes) */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        { uint16_t _o = bp16(cpu, PEN_OFF); uint16_t _s = bp16(cpu, PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x26] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
        /* pen occupied (species +0xE != -1) */
        if (cc_ne(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
            /* total dinos += count; occupied pens++ */
            set_bp16(cpu, TOTAL_DINOS, (uint16_t)(flags_add16(cpu, bp16(cpu, TOTAL_DINOS), cpu->ax))); /* add word ss:[bp+-0xC], ax */
            { int _cf = cf(cpu); set_bp16(cpu, OCCUPIED_PENS, (uint16_t)(flags_add16(cpu, bp16(cpu, OCCUPIED_PENS), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_FOOD))); /* mov ax, word ds:[bx+0x454A] */
            cpu->bx = (uint16_t)(bp16(cpu, PEN_OFF)); /* mov bx, word ss:[bp+-0x26] */
            /* demand[species diet +0x12] += species food +0x10 * count */
            imul16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* imul word es:[bx+0x10] */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_DIET))); /* mov bx, word ds:[bx+0x454C] */
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + DEMAND)); /* lea ax, word ss:[bp+-0x18] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
        }
        { uint16_t _o = bp16(cpu, PEN_OFF); uint16_t _s = bp16(cpu, PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x26] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
        /* pen +0xA > -2 (signed): built pens++ */
        if (cc_g(cpu)) {
            { int _cf = cf(cpu); set_bp16(cpu, BUILT_PENS, (uint16_t)(flags_add16(cpu, bp16(cpu, BUILT_PENS), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
        set_bp16(cpu, PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, PEN_OFF), 0x14))); /* add word ss:[bp+-0x26], 0x14 */
    }
    far_call(cpu, SEG_1D0A, fn_10F4A);           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x82);              /* mov dx, 0x82 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    /* row y = 0x82 - font height */
    set_bp16(cpu, ROW_Y, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    set_bp16(cpu, ROW, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, ROW), 0x6); /* cmp word ss:[bp+-0x2], 0x6 */
        if (cc_ge(cpu)) break;   /* cmp word ss:[bp+-0x2], 0x6; jge 0x023E */
        RECOMP_TICK(cpu);
        cpu->bx = (uint16_t)(bp16(cpu, ROW)); /* mov bx, word ss:[bp+-0x2] */
        flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
        if (cc_be(cpu)) {   /* cmp bx, 0x5; jbe 0x00B9: rows 0..5 */
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            /* jmp word cs:[bx+0x2E4]. Table lives in segment 202C, right after this
            function's retf, and every target is a body still in fn_20345.
            The lift read segment 1D0A and returned, so the sub sp, 0x26 frame
            stayed live and these six rows never ran. */
            /* value of this row (jump table decoded as switch on row * 2) */
            switch (cpu->bx) {
            /* row 0: total dinos */
            case 0:
                cpu->ax = (uint16_t)(bp16(cpu, TOTAL_DINOS)); /* mov ax, word ss:[bp+-0xC] */
                set_bp16(cpu, VALUE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                break;
            /* row 1: built pens */
            case 2:
                cpu->ax = (uint16_t)(bp16(cpu, BUILT_PENS)); /* mov ax, word ss:[bp+-0xE] */
                set_bp16(cpu, VALUE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                break;
            /* row 2: occupied pens */
            case 4:
                cpu->ax = (uint16_t)(bp16(cpu, OCCUPIED_PENS)); /* mov ax, word ss:[bp+-0x10] */
                set_bp16(cpu, VALUE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                break;
            /* row 3: food supply in days = min over diets of stock / demand; -1 (n/a) with no dinos */
            case 6:
                flags_cmp16(cpu, bp16(cpu, TOTAL_DINOS), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
                /* no dinos: n/a */
                if (cc_e(cpu)) {   /* cmp word ss:[bp+-0xC], 0; jne 0x00E9: no dinos -> n/a */
                    set_bp16(cpu, VALUE, (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x4], 0xFFFF */
                } else {
                    set_bp16(cpu, VALUE, (uint16_t)(0x7D00)); /* mov word ss:[bp+-0x4], 0x7D00 */
                    cpu->si = logic16(cpu, 0); /* xor si, si */
                    /* for each diet si = 0..1 */
                    for (;;) {
                        flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
                        if (cc_ge(cpu)) break;   /* jge 0x0181 */
                        RECOMP_TICK(cpu);
                        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + STOCK)); /* lea ax, word ss:[bp+-0x14] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                        mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
                        cpu->di = logic16(cpu, 0); /* xor di, di */
                        /* stock[si] = sum of the three food stocks ds:0x6F94[si * 3 + di] */
                        for (;;) {
                            flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
                            RECOMP_TICK(cpu);
                            if (cc_ge(cpu)) break;
                            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK))); /* mov ax, word ds:[bx+0x6F94] */
                            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->dx = (uint16_t)((uint16_t)(cpu->bp + STOCK)); /* lea dx, word ss:[bp+-0x14] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                            mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
                            cpu->di = inc16(cpu, cpu->di); /* inc di */
                        }
                        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + DEMAND)); /* lea ax, word ss:[bp+-0x18] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
                        /* diet has demand: value = min(value, stock / demand) (signed) */
                        if (!cc_e(cpu)) {   /* cmp word ss:[bx], 0; je 0x0178: no demand for this diet */
                            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + STOCK)); /* lea ax, word ss:[bp+-0x14] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
                            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->dx = (uint16_t)((uint16_t)(cpu->bp + DEMAND)); /* lea dx, word ss:[bp+-0x18] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, cpu->bx); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x014F; recomp_div0("idiv16"); } } /* idiv word ss:[bx] */
                            flags_cmp16(cpu, cpu->ax, bp16(cpu, VALUE)); /* cmp ax, word ss:[bp+-0x4] */
                            if (cc_l(cpu)) {   /* cmp ax, word ss:[bp+-0x4]; jge 0x0172: keep the smaller */
                                cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + STOCK)); /* lea ax, word ss:[bp+-0x14] */
                                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
                                cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                                cpu->dx = (uint16_t)((uint16_t)(cpu->bp + DEMAND)); /* lea dx, word ss:[bp+-0x18] */
                                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, cpu->bx); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016D; recomp_div0("idiv16"); } } /* idiv word ss:[bx] */
                            } else {
                                cpu->ax = (uint16_t)(bp16(cpu, VALUE)); /* mov ax, word ss:[bp+-0x4] */
                            }
                            set_bp16(cpu, VALUE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                        }
                        cpu->si = inc16(cpu, cpu->si); /* inc si */
                    }
                }
                break;
            /* row 4: ds:0x6FA6 + ds:0x6FAA (shop item counts, inferred) */
            case 8:
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SHOP_COUNT_A)); /* mov ax, word ds:[0x6FA6] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SHOP_COUNT_B))); /* add ax, word ds:[0x6FAA] */
                set_bp16(cpu, VALUE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                break;
            /* row 5: total staff = sum of ds:0x6F88[si] */
            case 10:
                set_bp16(cpu, VALUE, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
                cpu->si = logic16(cpu, 0); /* xor si, si */
                for (;;) {
                    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
                    RECOMP_TICK(cpu);
                    if (cc_ge(cpu)) break;
                    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+0x6F88] */
                    set_bp16(cpu, VALUE, (uint16_t)(flags_add16(cpu, bp16(cpu, VALUE), cpu->ax))); /* add word ss:[bp+-0x4], ax */
                    cpu->si = inc16(cpu, cpu->si); /* inc si */
                }
                break;
            default:
                break;
            }
        }
        /* text = value != -1 ? sprintf("%d", value) : "n/a" */
        flags_cmp16(cpu, bp16(cpu, VALUE), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
        if (!cc_e(cpu)) {   /* cmp word ss:[bp+-0x4], 0xFFFF; je 0x01C7 */
            push16(cpu, bp16(cpu, VALUE)); /* push word ss:[bp+-0x4] */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = FMT_D;            /* mov ax, 0x6499 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0x22] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_05BE8);           /* call 0000:5BE8 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
        } else {
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = STR_NA;            /* mov ax, 0x649C */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0x22] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_05E79);           /* call 0000:5E79 */
            pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        }
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0x22] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_10FD9);           /* call 10AE:04F9 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        /* right-align the text so it ends at x 0x13A */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        set_bp16(cpu, TEXT_WIDTH, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
        cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, TEXT_WIDTH))); /* sub ax, word ss:[bp+-0xA] */
        set_bp16(cpu, TEXT_X, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
        cpu->al = (uint8_t)(0x69);               /* mov al, 0x69 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, TEXT_WIDTH)); /* push word ss:[bp+-0xA] */
        push16(cpu, bp16(cpu, ROW_Y)); /* push word ss:[bp+-0x8] */
        push16(cpu, bp16(cpu, TEXT_X)); /* push word ss:[bp+-0x6] */
        cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0FA1E);           /* call 0F0B:096E */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, ROW_Y)); /* push word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(bp16(cpu, TEXT_X)); /* mov ax, word ss:[bp+-0x6] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0x22] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_1101A);           /* call 10AE:053A */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        /* next row, 0xA pixels down */
        set_bp16(cpu, ROW_Y, (uint16_t)(flags_add16(cpu, bp16(cpu, ROW_Y), 0xA))); /* add word ss:[bp+-0x8], 0xA */
        { int _cf = cf(cpu); set_bp16(cpu, ROW, (uint16_t)(flags_add16(cpu, bp16(cpu, ROW), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
    }
    /* refresh the summary area */
    cpu->ax = (uint16_t)(bp16(cpu, ROW_Y)); /* mov ax, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF88)); /* add ax, 0xFF88 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x113);             /* mov ax, 0x113 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0C33E);           /* call 0B29:10AE */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: jump-table data decoded as
     * instructions, then a fallthrough into fn_205B0. */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1)), cpu->cx))); /* add word ss:[bp+0x1], cx */
    push16(cpu, cpu->di);                    /* push di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1)), cpu->sp))); /* add word ds:[bx+si+0x1], sp */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(_r)); } /* or byte ss:[bp+si], al */
    cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x2, 8)); /* adc al, 0x2 */
    fn_205B0(cpu); return;                   /* fallthrough 0x0205B0 */
}

void fn_20345(CPU *cpu) { draw_park_status_summary(cpu); }
