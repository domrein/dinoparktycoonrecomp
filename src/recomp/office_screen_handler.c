/*
 * office_screen_handler.c - cleaned body of fn_2220C (linear 0x2220C).
 *
 * Far, entry 202C:1F4C. One word argument at ss:[bp+0x6]: office page.
 * Frame of 0x60 bytes (text buffer bp-0x60, species counts bp-0x42, far
 * pointers and locals). SI and DI saved.
 *
 * Office screen page handler (inferred role; loads "office.pic"):
 *   page changed (ds:OFFICE_PAGE != arg): fn_0F033("office.pic", ds, page, 1)
 *   not the mode-X driver: fn_0C1F6()
 *   ds:OFFICE_PAGE = page
 *   page 9: fn_0B354(0); fn_20A2A(ds:0x6258, 8)
 *   pages 1..8: fn_20A2A(ds:0x62D8, 6); cursor rect (0, 0, 0x145, 0xC8)
 *     pages 2..8: hotspots 0x64..0x69 enabled for tabs before this page
 *     page 2: pen list for the 10 pens (species counts, dino count, value,
 *       species name; "- EMPTY -" for empty pens)
 *     page 3: quarterly admission table, then falls into pages 4/5
 *     pages 4 and 5: page 3 only skips fn_21A8F(); fn_20E95(page); fn_20BF0()
 *     page 6: staff payroll for the 6 staff types (count, count * wage) and
 *       totals
 *     pages 7 and 8: summary / report box; page 7 "Summary", else "Report"
 *   fn_0BCB4(-1, 2); ds:DG_SCROLL = ds:SCROLL_MIRROR = SCROLL_MAX
 *
 * The code after the retf (data and the office screen setup routine) is
 * unreachable and kept verbatim. The name office_screen_handler is inferred
 * from behavior. fn_2220C is a one-line shim.
 *
 * src/recomp/fn_2220C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "screen.h"

#define OFFICE_PAGE          0x6254
#define MODEX_DRIVER         0xA27E
#define QUARTER              0xCCFA
#define FEES_DISABLED        0x6FCB
#define REPORT_FLAGS         0xBFBA
#define PALETTE_9AAB         0x9AAB
#define STAFF_COUNT          0x6F88
#define STAFF_WAGES          0x5D49
#define DG_SCROLL            0x3DEE
#define SCROLL_MIRROR        0x3C58
#define ARG_PAGE             0x6
#define PREV_TAB             (-0x2)
#define X_POS                (-0x4)
#define BOX_W                (-0x6)
#define TITLE_SEG            (-0x8)
#define TITLE_PTR            (-0xA)
#define PEN_SEG              (-0xC)
#define PEN_PTR              (-0xE)
#define SPECIES_SEG          (-0x10)
#define SPECIES_PTR          (-0x12)
#define PAYROLL_HI           (-0x14)
#define PAYROLL_LO           (-0x16)
#define COST_HI              (-0x18)
#define COST_LO              (-0x1A)
#define STAFF_TOTAL          (-0x1C)
#define SPECIES_COUNTS       (-0x42)
#define TEXT_BUF             (-0x60)

// Old lifted code, kept for review:
//
// void fn_2220C(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_2220C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x60)); /* sub sp, 0x60 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2220C_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2220C_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov ax, word ds:[0x6254] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
//     if (cc_e(cpu)) goto L_fn_2220C_00002F;   /* je 0x002F */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6561);            /* mov ax, 0x6561 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_2220C_00002F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2220C_00003B;  /* jne 0x003B */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
// L_fn_2220C_00003B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(cpu->ax)); /* mov word ds:[0x6254], ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x9); /* cmp word ss:[bp+0x6], 0x9 */
//     if (cc_ne(cpu)) goto L_fn_2220C_00006A;  /* jne 0x006A */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6258);            /* mov ax, 0x6258 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20A2A(cpu);                           /* call 0xE81E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_00006A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
//     if (cc_ge(cpu)) goto L_fn_2220C_000073;  /* jge 0x0073 */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_000073:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x8); /* cmp word ss:[bp+0x6], 0x8 */
//     if (cc_le(cpu)) goto L_fn_2220C_00007C;  /* jle 0x007C */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_00007C:;
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x62D8);            /* mov ax, 0x62D8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20A2A(cpu);                           /* call 0xE81E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x145);             /* mov ax, 0x145 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0765B(cpu);                           /* call 0693:0D2B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
//     if (cc_e(cpu)) goto L_fn_2220C_0000E0;   /* je 0x00E0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2220C_0000DB;                  /* jmp 0x00DB */
// L_fn_2220C_0000B3:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
//     if (cc_l(cpu)) goto L_fn_2220C_0000BF;   /* jl 0x00BF */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x26C)); /* mov word ss:[bp+-0x4], 0x26C */
//     goto L_fn_2220C_0000C4;                  /* jmp 0x00C4 */
// L_fn_2220C_0000BF:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x142)); /* mov word ss:[bp+-0x4], 0x142 */
// L_fn_2220C_0000C4:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2220C_0000DB:;
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2220C_0000B3;   /* jl 0x00B3 */
// L_fn_2220C_0000E0:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_2220C_0000EE;  /* jbe 0x00EE */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_0000EE:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_202C, (uint16_t)(cpu->bx + 0x262D)); /* jmp word cs:[bx+0x262D] */
//       switch (_t) {
//         case 0x2041: goto L_fn_2220C_0000F5;
//         case 0x224C: goto L_fn_2220C_000300;
//         case 0x2316: goto L_fn_2220C_0003CA;
//         case 0x2367: goto L_fn_2220C_00041B;
//         case 0x24F8: goto L_fn_2220C_0005AC;
//         default: recomp_dispatch(cpu, SEG_202C, _t); return;
//       } }
// L_fn_2220C_0000F5:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x24F)); /* mov word ss:[bp+-0x4], 0x24F */
//     cpu->di = (uint16_t)(0x2D);              /* mov di, 0x2D */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
//     goto L_fn_2220C_0002EB;                  /* jmp 0x02EB */
// L_fn_2220C_00012A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x174);             /* mov dx, 0x174 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2220C_000181;  /* jne 0x0181 */
//     goto L_fn_2220C_0002AC;                  /* jmp 0x02AC */
// L_fn_2220C_000181:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21CAC(cpu);                           /* call 0xFAA0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12C)); /* add ax, 0x12C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC)); /* add ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov bx, word es:[bx+0xE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bx] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x453A)); /* add ax, 0x453A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x10], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x1EB);             /* mov dx, 0x1EB */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18))); /* mov dx, word es:[bx+0x18] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov ax, word es:[bx+0x16] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21D62(cpu);                           /* call 0xFB56 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x23A);             /* mov dx, 0x23A */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x656C);            /* mov ax, 0x656C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_2220C_0002BE;                  /* jmp 0x02BE */
// L_fn_2220C_0002AC:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x656F);            /* mov ax, 0x656F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_2220C_0002BE:;
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x17A);             /* mov ax, 0x17A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xC)); /* add di, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
// L_fn_2220C_0002EB:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2220C_0002F3;  /* jge 0x02F3 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2220C_00012A;                  /* jmp 0x012A */
// L_fn_2220C_0002F3:;
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_000300:;
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBFBA) | 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(_r)); } /* or byte ds:[0xBFBA], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x18A)); /* mov word ss:[bp+-0x4], 0x18A */
//     cpu->di = (uint16_t)(0x2A);              /* mov di, 0x2A */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2220C_0003BE;                  /* jmp 0x03BE */
// L_fn_2220C_000312:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x28)); /* add ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x14)); /* add ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xCCFA)); /* cmp si, word ds:[0xCCFA] */
//     if (cc_l(cpu)) goto L_fn_2220C_000373;   /* jl 0x0373 */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xCCFA)); /* cmp si, word ds:[0xCCFA] */
//     if (cc_ne(cpu)) goto L_fn_2220C_0003B9;  /* jne 0x03B9 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x0); /* cmp word ds:[0x6FCB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2220C_0003B9;   /* je 0x03B9 */
// L_fn_2220C_000373:;
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x29);              /* mov ax, 0x29 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_2220C_0003B9:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x30))); /* add word ss:[bp+-0x4], 0x30 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2220C_0003BE:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_ge(cpu)) goto L_fn_2220C_0003C6;  /* jge 0x03C6 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2220C_000312;                  /* jmp 0x0312 */
// L_fn_2220C_0003C6:;
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2197A(cpu);                           /* call 0xF76E */
// L_fn_2220C_0003CA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x246);             /* mov ax, 0x246 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x37);              /* mov ax, 0x37 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x186);             /* mov ax, 0x186 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp word ss:[bp+0x6], 0x3 */
//     if (cc_e(cpu)) goto L_fn_2220C_00040A;   /* je 0x040A */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21A8F(cpu);                           /* call 0xF883 */
// L_fn_2220C_00040A:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20E95(cpu);                           /* call 0xEC89 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20BF0(cpu);                           /* call 0xE9E4 */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_00041B:;
//     cpu->di = (uint16_t)(0x44);              /* mov di, 0x44 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+-0x16], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1C], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2220C_00050C;                  /* jmp 0x050C */
// L_fn_2220C_000432:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* push word ds:[bx+0x6F88] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x1D5);             /* mov dx, 0x1D5 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21D62(cpu);                           /* call 0xFB56 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x258);             /* mov dx, 0x258 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), cpu->ax))); /* add word ss:[bp+-0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov ax, word ss:[bp+-0x18] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov dx, word ss:[bp+-0x1A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), cpu->dx))); /* add word ss:[bp+-0x16], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax, 16))); /* adc word ss:[bp+-0x14], ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2220C_00050C:;
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     if (cc_ge(cpu)) goto L_fn_2220C_000514;  /* jge 0x0514 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2220C_000432;                  /* jmp 0x0432 */
// L_fn_2220C_000514:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* push word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x95);              /* mov dx, 0x95 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x1DE);             /* mov dx, 0x1DE */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* push word ss:[bp+-0x16] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21D62(cpu);                           /* call 0xFB56 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0xA8);              /* mov dx, 0xA8 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x22C);             /* mov dx, 0x22C */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_2220C_0006C2;                  /* jmp 0x06C2 */
// L_fn_2220C_0005AC:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x230)); /* mov word ss:[bp+-0x4], 0x230 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x6)); /* add ax, 0x6 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x3F)); /* mov word ss:[bp+-0x6], 0x3F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x246);             /* mov ax, 0x246 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x186);             /* mov ax, 0x186 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_12D5F(cpu);                           /* call 10AE:227F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x7); /* cmp word ss:[bp+0x6], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_2220C_000646;  /* jne 0x0646 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x6579)); /* mov word ss:[bp+-0xA], 0x6579 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6581);            /* mov ax, 0x6581 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x101);             /* mov ax, 0x101 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2)); /* add ax, 0xA2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20BF0(cpu);                           /* call 0xE9E4 */
//     goto L_fn_2220C_000677;                  /* jmp 0x0677 */
// L_fn_2220C_000646:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x6596)); /* mov word ss:[bp+-0xA], 0x6596 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x659D);            /* mov ax, 0x659D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x101);             /* mov ax, 0x101 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2)); /* add ax, 0xA2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21F3B(cpu);                           /* call 0xFD2F */
// L_fn_2220C_000677:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20E95(cpu);                           /* call 0xEC89 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA5);              /* mov ax, 0xA5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_2220C_0006C2:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x22)) & cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x22), (uint8_t)(_r)); } /* and byte ds:[si+0x22], cl */
//     push16(cpu, cpu->ss);                    /* push ss */
//     { uint16_t _r = cpu->dx & mem_read16(cpu, cpu->ds, 0x6723); flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, word ds:[0x6723] */
//     { uint16_t _r = cpu->di & cpu->ax; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, ax */
//     { uint8_t _r = cpu->al & 0xF8; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF8 */
//     { uint8_t _r = cpu->al & 0x39; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x39 */
//     cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
//     if (cc_a(cpu)) goto L_fn_2220C_0006FA;   /* ja 0x06FA */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2220C_0006FA:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20A85(cpu);                           /* call 0xE879 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6256), 0x0); /* cmp word ds:[0x6256], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2220C_000735;   /* je 0x0735 */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2220C(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0xB)); /* mov word ds:[0x3C5A], 0xB */
//     mem_write16(cpu, cpu->ds, 0x6256, (uint16_t)(0x0)); /* mov word ds:[0x6256], 0x0 */
//     goto L_fn_2220C_00073B;                  /* jmp 0x073B */
// L_fn_2220C_000735:;
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
// L_fn_2220C_00073B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void office_screen_handler(CPU *cpu)
{
    /* Prologue: frame of 0x60 bytes, SI and DI saved, stack check. */
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_2220C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x60)); /* sub sp, 0x60 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_202C);
    /* Page changed (ds:OFFICE_PAGE != arg): load office.pic. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, OFFICE_PAGE)); /* mov ax, word ds:[OFFICE_PAGE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* cmp ax, word ss:[bp+ARG_PAGE] */
    if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* push word ss:[bp+ARG_PAGE] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6561);            /* mov ax, 0x6561 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0F033);       /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    }
    /* Not the mode-X driver: fn_0C1F6(). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MODEX_DRIVER), 0x0); /* cmp word ds:[MODEX_DRIVER], 0x0 */
    if (!cc_ne(cpu)) {
    far_call(cpu, SEG_202C, fn_0C1F6);       /* call 0B29:0F66 */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* mov ax, word ss:[bp+ARG_PAGE] */
    mem_write16(cpu, cpu->ds, OFFICE_PAGE, (uint16_t)(cpu->ax)); /* mov word ds:[OFFICE_PAGE], ax */
    far_call(cpu, SEG_202C, fn_0BB0B);       /* call 0B29:087B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x9); /* cmp word ss:[bp+ARG_PAGE], 0x9 */
    /* Page 9: close the office screen. */
    if (!cc_ne(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0B354);       /* call 0B29:00C4 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6258);            /* mov ax, 0x6258 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20A2A);            /* call 0xE81E */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
    } else {
        /* Pages 1..8 only. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x1); /* cmp word ss:[bp+ARG_PAGE], 0x1 */
        if (cc_ge(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x8); /* cmp word ss:[bp+ARG_PAGE], 0x8 */
            if (cc_le(cpu)) {
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x62D8);            /* mov ax, 0x62D8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20A2A);            /* call 0xE81E */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x145);             /* mov ax, 0x145 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0765B);       /* call 0693:0D2B */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                /* Pages 2..8: enable the tab hotspots 0x64.. before this page. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x1); /* cmp word ss:[bp+ARG_PAGE], 0x1 */
                if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* mov ax, word ss:[bp+ARG_PAGE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PREV_TAB), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PREV_TAB], ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
                    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
                        RECOMP_TICK(cpu);
                        if (!cc_l(cpu)) {
                            break;
                        }
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PREV_TAB))); /* cmp si, word ss:[bp+PREV_TAB] */
                        if (cc_l(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(0x142)); /* mov word ss:[bp+X_POS], 0x142 */
                        } else {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(0x26C)); /* mov word ss:[bp+X_POS], 0x26C */
                        }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
                    }
                }
                /* Pages 2..8 (jump table on page - 2). */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* mov bx, word ss:[bp+ARG_PAGE] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
                if (cc_be(cpu)) {
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_202C, (uint16_t)(cpu->bx + 0x262D)); /* jmp word cs:[bx+0x262D] */
      switch (_t) {
        case 0x2041:
            /* Page 2: pen list (10 pens). */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(0x24F)); /* mov word ss:[bp+X_POS], 0x24F */
    cpu->di = (uint16_t)(0x2D);              /* mov di, 0x2D */
    push16(cpu, mem_read16(cpu, cpu->ds, PALETTE_9AAB)); /* push word ds:[PALETTE_9AAB] */
    far_call(cpu, SEG_202C, fn_0DC3F);       /* call 0D88:03BF */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + SPECIES_COUNTS)); /* lea ax, word ss:[bp+SPECIES_COUNTS] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+PEN_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR), (uint16_t)(0x4384)); /* mov word ss:[bp+PEN_PTR], 0x4384 */
            for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                if (cc_ge(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x174);             /* mov dx, 0x174 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_PTR] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                if (!cc_e(cpu)) {
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21CAC);            /* call 0xFAA0 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12C)); /* add ax, 0x12C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC)); /* add ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_PTR] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov bx, word es:[bx+0xE] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + SPECIES_COUNTS)); /* lea ax, word ss:[bp+SPECIES_COUNTS] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, inc16(cpu, mem_read16(cpu, cpu->ss, cpu->bx))); /* inc word ss:[bx] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR))); /* mov bx, word ss:[bp+PEN_PTR] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x453A)); /* add ax, 0x453A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPECIES_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+SPECIES_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPECIES_PTR), (uint16_t)(cpu->ax)); /* mov word ss:[bp+SPECIES_PTR], ax */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x1EB);             /* mov dx, 0x1EB */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPECIES_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SPECIES_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SPECIES_PTR] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18))); /* mov dx, word es:[bx+0x18] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov ax, word es:[bx+0x16] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_202C, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21D62);            /* call 0xFB56 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05E79);       /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x23A);             /* mov dx, 0x23A */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SPECIES_PTR)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SPECIES_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SPECIES_PTR] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x656C);            /* mov ax, 0x656C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
                } else {
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x656F);            /* mov ax, 0x656F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05E79);       /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                }
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xB)); /* add dx, 0xB */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x17A);             /* mov ax, 0x17A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xC)); /* add di, 0xC */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_PTR)), 0x14))); /* add word ss:[bp+PEN_PTR], 0x14 */
            }
    far_call(cpu, SEG_202C, fn_0C1E1);       /* call 0B29:0F51 */
    far_call(cpu, SEG_202C, fn_0DC76);       /* call 0D88:03F6 */
            break;
        case 0x224C:
            /* Page 3: quarterly admission prices. */
    { uint8_t _r = mem_read8(cpu, cpu->ds, REPORT_FLAGS) | 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, REPORT_FLAGS, (uint8_t)(_r)); } /* or byte ds:[REPORT_FLAGS], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(0x18A)); /* mov word ss:[bp+X_POS], 0x18A */
    cpu->di = (uint16_t)(0x2A);              /* mov di, 0x2A */
    cpu->si = logic16(cpu, 0); /* xor si, si */
            for (;;) {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
                if (cc_ge(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x28)); /* add ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x14)); /* add ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, QUARTER)); /* cmp si, word ds:[QUARTER] */
                int show;
                if (cc_l(cpu)) {
                    show = 1;
                } else {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, QUARTER)); /* cmp si, word ds:[QUARTER] */
                    if (cc_ne(cpu)) {
                        show = 0;
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FEES_DISABLED), 0x0); /* cmp word ds:[FEES_DISABLED], 0x0 */
                        show = !cc_e(cpu);
                    }
                }
                if (show) {
    cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x29);              /* mov ax, 0x29 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0FA1E);       /* call 0F0B:096E */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS)), 0x30))); /* add word ss:[bp+X_POS], 0x30 */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
            }
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_2197A);            /* call 0xF76E */
            /* Falls through into pages 4 and 5. */
        case 0x2316:
            /* Pages 4 and 5 (and page 3 after its table). */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x246);             /* mov ax, 0x246 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x37);              /* mov ax, 0x37 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x186);             /* mov ax, 0x186 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x3); /* cmp word ss:[bp+ARG_PAGE], 0x3 */
            if (!cc_e(cpu)) {
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21A8F);            /* call 0xF883 */
            }
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* push word ss:[bp+ARG_PAGE] */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20E95);            /* call 0xEC89 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20BF0);            /* call 0xE9E4 */
            break;
        case 0x2367:
            /* Page 6: staff payroll for the 6 staff types, totals. */
    cpu->di = (uint16_t)(0x44);              /* mov di, 0x44 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_HI), (uint16_t)(0x0)); /* mov word ss:[bp+PAYROLL_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_LO), (uint16_t)(0x0)); /* mov word ss:[bp+PAYROLL_LO], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_TOTAL), (uint16_t)(0x0)); /* mov word ss:[bp+STAFF_TOTAL], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
            for (;;) {
    flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
                if (cc_ge(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* push word ds:[bx+STAFF_COUNT] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x1D5);             /* mov dx, 0x1D5 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+STAFF_COUNT] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx); /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_WAGES))); /* mov ax, word ds:[bx+STAFF_WAGES] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_202C, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI), (uint16_t)(cpu->dx)); /* mov word ss:[bp+COST_HI], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO), (uint16_t)(cpu->ax)); /* mov word ss:[bp+COST_LO], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21D62);            /* call 0xFB56 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05E79);       /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x258);             /* mov dx, 0x258 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+STAFF_COUNT] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_TOTAL), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_TOTAL)), cpu->ax))); /* add word ss:[bp+STAFF_TOTAL], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_HI))); /* mov ax, word ss:[bp+COST_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + COST_LO))); /* mov dx, word ss:[bp+COST_LO] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_LO)), cpu->dx))); /* add word ss:[bp+PAYROLL_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_HI)), cpu->ax, 16))); /* adc word ss:[bp+PAYROLL_HI], ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
            }
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_TOTAL))); /* push word ss:[bp+STAFF_TOTAL] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x95);              /* mov dx, 0x95 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x1DE);             /* mov dx, 0x1DE */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_HI))); /* push word ss:[bp+PAYROLL_HI] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PAYROLL_LO))); /* push word ss:[bp+PAYROLL_LO] */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21D62);            /* call 0xFB56 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05E79);       /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->dx = (uint16_t)(0xA8);              /* mov dx, 0xA8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (uint16_t)(0x22C);             /* mov dx, 0x22C */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
            break;
        case 0x24F8:
            /* Pages 7 and 8: summary / report. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(0x230)); /* mov word ss:[bp+X_POS], 0x230 */
    far_call(cpu, SEG_202C, fn_10F4A);       /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x6)); /* add ax, 0x6 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BOX_W), (uint16_t)(0x3F)); /* mov word ss:[bp+BOX_W], 0x3F */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x90);              /* mov ax, 0x90 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x246);             /* mov ax, 0x246 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x186);             /* mov ax, 0x186 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BOX_W))); /* push word ss:[bp+BOX_W] */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_12D5F);       /* call 10AE:227F */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE)), 0x7); /* cmp word ss:[bp+ARG_PAGE], 0x7 */
            if (!cc_ne(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+TITLE_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_PTR), (uint16_t)(0x6579)); /* mov word ss:[bp+TITLE_PTR], 0x6579 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6581);            /* mov ax, 0x6581 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x101);             /* mov ax, 0x101 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2)); /* add ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BOX_W)))); /* add ax, word ss:[bp+BOX_W] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20BF0);            /* call 0xE9E4 */
            } else {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+TITLE_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_PTR), (uint16_t)(0x6596)); /* mov word ss:[bp+TITLE_PTR], 0x6596 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x659D);            /* mov ax, 0x659D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x101);             /* mov ax, 0x101 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2)); /* add ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov ax, word ss:[bp+X_POS] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BOX_W)))); /* add ax, word ss:[bp+BOX_W] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* push word ss:[bp+X_POS] */
    far_call(cpu, SEG_202C, fn_0B977);       /* call 0B29:06E7 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_21F3B);            /* call 0xFD2F */
            }
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_PAGE))); /* push word ss:[bp+ARG_PAGE] */
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20E95);            /* call 0xEC89 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_SEG))); /* push word ss:[bp+TITLE_SEG] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_PTR))); /* push word ss:[bp+TITLE_PTR] */
    far_call(cpu, SEG_202C, fn_10FD9);       /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BOX_W))); /* mov ax, word ss:[bp+BOX_W] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS))); /* mov dx, word ss:[bp+X_POS] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + X_POS), (uint16_t)(cpu->dx)); /* mov word ss:[bp+X_POS], dx */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA5);              /* mov ax, 0xA5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_SEG))); /* push word ss:[bp+TITLE_SEG] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TITLE_PTR))); /* push word ss:[bp+TITLE_PTR] */
    far_call(cpu, SEG_202C, fn_1101A);       /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
            break;
        default: recomp_dispatch(cpu, SEG_202C, _t); return;
      } }
                }
            }
        }
    }
    /* Every page: fn_0BCB4(-1, 2); scroll to SCROLL_MAX. */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_0BCB4);       /* call 0B29:0A24 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[DG_SCROLL], ax */
    mem_write16(cpu, cpu->ds, SCROLL_MIRROR, (uint16_t)(cpu->ax)); /* mov word ds:[SCROLL_MIRROR], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    return;
    /* Unreachable tail after the retf (data and the office screen setup routine), kept verbatim. */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x22)) & cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x22), (uint8_t)(_r)); } /* and byte ds:[si+0x22], cl */
    push16(cpu, cpu->ss);                    /* push ss */
    { uint16_t _r = cpu->dx & mem_read16(cpu, cpu->ds, 0x6723); flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, word ds:[0x6723] */
    { uint16_t _r = cpu->di & cpu->ax; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, ax */
    { uint8_t _r = cpu->al & 0xF8; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF8 */
    { uint8_t _r = cpu->al & 0x39; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x39 */
    cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
    if (cc_a(cpu)) goto L_fn_2220C_0006FA;   /* ja 0x06FA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2220C_0006FA:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20A85(cpu);                           /* call 0xE879 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6256), 0x0); /* cmp word ds:[0x6256], 0x0 */
    if (cc_e(cpu)) goto L_fn_2220C_000735;   /* je 0x0735 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2220C(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0xB)); /* mov word ds:[0x3C5A], 0xB */
    mem_write16(cpu, cpu->ds, 0x6256, (uint16_t)(0x0)); /* mov word ds:[0x6256], 0x0 */
    goto L_fn_2220C_00073B;                  /* jmp 0x073B */
L_fn_2220C_000735:;
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
L_fn_2220C_00073B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A4A6(cpu);                           /* call 1984:0C66 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_2220C(CPU *cpu) { office_screen_handler(cpu); }
