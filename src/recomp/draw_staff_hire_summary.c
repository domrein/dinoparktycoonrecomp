/*
 * draw_staff_hire_summary.c - cleaned body of fn_1E74D (linear 0x1E74D).
 *
 * Far, entry 1D0A:1A43. No arguments. Frame of 0x16 bytes:
 *   ss:[bp-0x2]   right_x     right edge of the current column
 *   ss:[bp-0x4]   total width (returned by the text width call)
 *   ss:[bp-0xE]   text[]      number / money buffer
 *   ss:[bp-0x12]  int32 total of the staff costs
 *   ss:[bp-0x16]  int32 cost  of one staff type
 * SI (staff type) and DI (row y) are saved.
 *
 *   total = 0
 *   font 0; right_x = 0x165; y = 0x4D - font height + 3
 *   for si = 0 .. 5:
 *       draw_staff_tab(si)
 *       sprintf(text, "%d", saved staff ds:0xB9F6[si]); draw right-aligned at right_x
 *       y += 0xE
 *   font 1; right_x = 0x1F0; y = 0x4D - font height + 2
 *   for si = 0 .. 5:
 *       cost = (int32)saved staff ds:0xB9F6[si] * wage ds:0x5D49[si]  (fn_0163F)
 *       text = format_money(cost); draw right-aligned at right_x
 *       total += cost; y += 0xE
 *   text = format_money(total); clear the total box; draw total right-aligned
 *   fn_0C33E; fn_1E6DB
 *   if saved staff ds:0xB9F6 differs from current staff ds:0x6F88 (12 bytes):
 *       fn_0BF31(2, 1)
 *   else fn_0BF31(2, 0)
 *
 * ds:0x5D49 is the staff table (stride 0x36, +0 wage). Distinct from
 * draw_staff_payroll fn_1F1E2. Called from setup_staff_screen fn_1EFD9.
 * The name draw_staff_hire_summary is inferred from behavior. fn_1E74D is a
 * one-line shim.
 *
 * src/recomp/fn_1E74D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SAVED_STAFF     0xB9F6   /* int16[6] saved staff counts (0x10000 - 0x460A) */
#define STAFF_COUNT     0x6F88   /* int16[6] current staff counts */
#define STAFF_WAGE      0x5D49   /* staff records, stride 0x36, +0 wage */
#define FMT_D           0x608A   /* "%d" */
#define RIGHT_X         (-0x2)
#define TOTAL_WIDTH     (-0x4)
#define TEXT            (-0xE)
#define TOTAL_HI        (-0x10)
#define TOTAL_LO        (-0x12)
#define COST_HI         (-0x14)
#define COST_LO         (-0x16)

// Old lifted code, kept for review:
//
// void fn_1E74D(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E74D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E74D_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E74D_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x165)); /* mov word ss:[bp+-0x2], 0x165 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1E74D_00008E;                  /* jmp 0x008E */
// L_fn_1E74D_000040:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E5D8(cpu);                           /* call 0xFE8B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))); /* push word ds:[bx+-0x460A] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1E74D_00008E:;
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1E74D_000040;   /* jl 0x0040 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1F0)); /* mov word ss:[bp+-0x2], 0x1F0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1E74D_00012E;                  /* jmp 0x012E */
// L_fn_1E74D_0000B7:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))); /* mov ax, word ds:[bx+-0x460A] */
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
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov dx, word ss:[bp+-0x16] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), cpu->dx))); /* add word ss:[bp+-0x12], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), cpu->ax, 16))); /* adc word ss:[bp+-0x10], ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1E74D_00012E:;
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1E74D_0000B7;   /* jl 0x00B7 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(0x78);               /* mov al, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCE)); /* add ax, 0xFFCE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCE)); /* add ax, 0xFFCE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E6DB(cpu);                           /* call 0xFF8E */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1E74D_0001E6;   /* je 0x01E6 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1E74D_0001E6:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_staff_hire_summary(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E74D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);
    /* total = 0 */
    set_bp16(cpu, TOTAL_HI, (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
    set_bp16(cpu, TOTAL_LO, (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10F17);           /* call 10AE:0437 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    /* font 0; counts column ends at x 0x165; y = 0x4D - font height + 3 */
    set_bp16(cpu, RIGHT_X, (uint16_t)(0x165)); /* mov word ss:[bp+-0x2], 0x165 */
    far_call(cpu, SEG_1D0A, fn_10F4A);           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        push16(cpu, cpu->si);                    /* push si */
        /* draw_staff_tab(si) */
        push16(cpu, SEG_1D0A);                       /* push cs */
        near_call(cpu, fn_1E5D8);                    /* call 0xFE8B */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + SAVED_STAFF)))); /* push word ds:[bx+-0x460A] */
        push16(cpu, cpu->ds);                    /* push ds */
        /* sprintf(text, "%d", saved staff count ds:0xB9F6[si]) */
        cpu->ax = FMT_D;            /* mov ax, 0x608A */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_05BE8);           /* call 0000:5BE8 */
        pop_args(cpu, 0xA);                          /* add sp, 0xA */
        cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_10FD9);           /* call 10AE:04F9 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        cpu->dx = (uint16_t)(bp16(cpu, RIGHT_X)); /* mov dx, word ss:[bp+-0x2] */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_1101A);           /* call 10AE:053A */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10F17);           /* call 10AE:0437 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    /* font 1; cost column ends at x 0x1F0; y = 0x4D - font height + 2 */
    set_bp16(cpu, RIGHT_X, (uint16_t)(0x1F0)); /* mov word ss:[bp+-0x2], 0x1F0 */
    far_call(cpu, SEG_1D0A, fn_10F4A);           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + SAVED_STAFF)))); /* mov ax, word ds:[bx+-0x460A] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
        push16(cpu, cpu->dx);                    /* push dx */
        imul16(cpu, cpu->bx); /* imul bx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_WAGE))); /* mov ax, word ds:[bx+0x5D49] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        /* cost = (int32)saved count * wage ds:0x5D49[si] (fn_0163F multiplies) */
        far_call(cpu, SEG_1D0A, fn_0163F);           /* call 0000:163F */
        set_bp16(cpu, COST_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
        set_bp16(cpu, COST_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_21D62);           /* call 202C:1AA2 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_05E79);           /* call 0000:5E79 */
        pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_10FD9);           /* call 10AE:04F9 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        cpu->dx = (uint16_t)(bp16(cpu, RIGHT_X)); /* mov dx, word ss:[bp+-0x2] */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_1101A);           /* call 10AE:053A */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        cpu->ax = (uint16_t)(bp16(cpu, COST_HI)); /* mov ax, word ss:[bp+-0x14] */
        cpu->dx = (uint16_t)(bp16(cpu, COST_LO)); /* mov dx, word ss:[bp+-0x16] */
        /* total += cost */
        set_bp16(cpu, TOTAL_LO, (uint16_t)(flags_add16(cpu, bp16(cpu, TOTAL_LO), cpu->dx))); /* add word ss:[bp+-0x12], dx */
        set_bp16(cpu, TOTAL_HI, (uint16_t)(flags_adc(cpu, bp16(cpu, TOTAL_HI), cpu->ax, 16))); /* adc word ss:[bp+-0x10], ax */
        cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* format the total as money and copy it into text */
    push16(cpu, bp16(cpu, TOTAL_HI)); /* push word ss:[bp+-0x10] */
    push16(cpu, bp16(cpu, TOTAL_LO)); /* push word ss:[bp+-0x12] */
    far_call(cpu, SEG_1D0A, fn_21D62);           /* call 202C:1AA2 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_05E79);           /* call 0000:5E79 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10FD9);           /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    set_bp16(cpu, TOTAL_WIDTH, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(0x78);               /* mov al, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(bp16(cpu, RIGHT_X)); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCE)); /* add ax, 0xFFCE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* clear the total box (fill_rect_on_page) */
    far_call(cpu, SEG_1D0A, fn_0FA1E);           /* call 0F0B:096E */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(bp16(cpu, RIGHT_X)); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, TOTAL_WIDTH))); /* sub ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_1101A);           /* call 10AE:053A */
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(bp16(cpu, RIGHT_X)); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCE)); /* add ax, 0xFFCE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0C33E);           /* call 0B29:10AE */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    /* fn_1E6DB: draw the rest of the staff panel (inferred) */
    push16(cpu, SEG_1D0A);                       /* push cs */
    near_call(cpu, fn_1E6DB);                    /* call 0xFF8E */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STAFF_COUNT;            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVED_STAFF;            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* compare saved staff ds:0xB9F6 with current staff ds:0x6F88 (12 bytes) */
    far_call(cpu, SEG_1D0A, fn_04F90);           /* call 0000:4F90 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
    /* staff changed: enable control 2; unchanged: disable control 2 */
    if (cc_ne(cpu)) {   /* or ax, ax; je 0x01E6: staff changed */
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0BF31);           /* call 0B29:0CA1 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
    } else {
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0BF31);           /* call 0B29:0CA1 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
    }
}

void fn_1E74D(CPU *cpu) { draw_staff_hire_summary(cpu); }
