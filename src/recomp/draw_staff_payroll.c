/*
 * draw_staff_payroll.c - cleaned body of fn_1F1E2 (linear 0x1F1E2).
 *
 * Far, entry 1D0A:2142. Arguments: x at ss:[bp+6], y at ss:[bp+8].
 * Frame 0x1C:
 *   ss:[bp-0x2]:[bp-0x4]  int32 total
 *   ss:[bp-0x6]:[bp-0x8]  int32 cost = count * wage
 *   ss:[bp-0xA]           row y
 *   ss:[bp-0xC]           font height
 *   ss:[bp-0x1C]          text buffer
 * SI (staff type) and DI (text x) are saved.
 *
 *   total = 0
 *   fn_0C392(1, 3, x, y, 0)
 *   fn_10F17(0)
 *   row y = y + 0x30 - font_height                  (fn_10F4A)
 *   for SI = 0 .. ds:0x5E63 - 1 (staff types):
 *     sprintf(buffer, "%d", saved staff count ds:0xB9F6[SI])
 *     draw it right-aligned at x + 0x16, row y
 *     cost = (int32)count * (int32)wage ds:0x5D49[SI]   (fn_0163F)
 *     buffer = format_money(cost)                     (fn_21D62)
 *     total += cost
 *     draw it right-aligned at x + 0xA9, row y
 *     row y += 0xC
 *   buffer = format_money(total)
 *   draw it right-aligned at x + 0xA9, row y
 *
 * ds:0xB9F6 is 0x10000 - 0x460A. ds:0x5D49 is the staff table (stride
 * 0x36, +0 wage). ds:0x608A is "%d".
 *
 * The name draw_staff_payroll is inferred from behavior. fn_1F1E2 is a
 * one-line shim.
 *
 * src/recomp/fn_1F1E2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SAVED_STAFF     0xB9F6   /* int16[] saved staff counts (0x10000 - 0x460A) */
#define STAFF_TABLE     0x5D49   /* staff records, stride 0x36, +0 wage */
#define STAFF_TYPES     0x5E63
#define STR_PERCENT_D   0x608A   /* "%d" */
#define LOCAL_TOTAL_LO  (-0x4)
#define LOCAL_TOTAL_HI  (-0x2)
#define LOCAL_COST_LO   (-0x8)
#define LOCAL_COST_HI   (-0x6)
#define LOCAL_ROW_Y     (-0xA)
#define LOCAL_FONT_H    (-0xC)
#define LOCAL_BUFFER    (-0x1C)

static void inc_reg16_si(CPU *cpu)
{
    int c = cf(cpu);
    cpu->si = flags_add16(cpu, cpu->si, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}

/* BX = SI * 2. */
static void index_x2(CPU *cpu)
{
    cpu->bx = shl16(cpu, cpu->si, 1);         /* mov bx, si; shl bx, 0x1 */
}

static void push_buffer(CPU *cpu)
{
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x1C] */
    push16(cpu, cpu->ax);                    /* push ax */
}

/* Draw the buffer right-aligned so it ends at x + right, on row y. */
static void draw_right_aligned(CPU *cpu, uint16_t right)
{
    push_buffer(cpu);
    far_call(cpu, SEG_1D0A, fn_10FD9);        /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->dx = bp16(cpu, 0x6);                /* mov dx, word ss:[bp+0x6] */
    cpu->dx = flags_add16(cpu, cpu->dx, right); /* add dx, right */
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
    cpu->di = cpu->dx;                       /* mov di, dx */
    cpu->al = 0xF9;                          /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x3;                           /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, LOCAL_ROW_Y));     /* push word ss:[bp+-0xA] */
    push16(cpu, cpu->dx);                    /* push dx */
    push_buffer(cpu);
    far_call(cpu, SEG_1D0A, fn_1101A);        /* call 10AE:053A */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
}

/* buffer = format_money(DX:AX) */
static void format_into_buffer(CPU *cpu)
{
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push_buffer(cpu);
    far_call(cpu, SEG_1D0A, fn_05E79);        /* call 0000:5E79 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
}

// Old lifted code, kept for review:
//
// void fn_1F1E2(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1F1E2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1C)); /* sub sp, 0x1C */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F1E2_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F1E2_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x30)); /* add ax, 0x30 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)))); /* sub ax, word ss:[bp+-0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1F1E2_000122;                  /* jmp 0x0122 */
// L_fn_1F1E2_000059:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))); /* push word ds:[bx+-0x460A] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x16)); /* add dx, 0x16 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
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
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* adc word ss:[bp+-0x2], ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA9)); /* add dx, 0xA9 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0xC))); /* add word ss:[bp+-0xA], 0xC */
// L_fn_1F1E2_000122:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     if (cc_ge(cpu)) goto L_fn_1F1E2_00012B;  /* jge 0x012B */
//     RECOMP_TICK(cpu);
//     goto L_fn_1F1E2_000059;                  /* jmp 0x0059 */
// L_fn_1F1E2_00012B:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA9)); /* add dx, 0xA9 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1C)); /* lea ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1F1E2. */
void draw_staff_payroll(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F1E2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x1C); /* sub sp, 0x1C */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);

    set_bp16(cpu, LOCAL_TOTAL_HI, 0x0);      /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, LOCAL_TOTAL_LO, 0x0);      /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8));             /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6));             /* push word ss:[bp+0x6] */
    cpu->al = 0x3;                           /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0C392);        /* call 0B29:1102 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10F17);        /* call 10AE:0437 */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    far_call(cpu, SEG_1D0A, fn_10F4A);        /* call 10AE:046A */
    set_bp16(cpu, LOCAL_FONT_H, cpu->ax);    /* mov word ss:[bp+-0xC], ax */
    cpu->ax = bp16(cpu, 0x8);                /* mov ax, word ss:[bp+0x8] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0x30); /* add ax, 0x30 */
    cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_FONT_H)); /* sub ax, word ss:[bp+-0xC] */
    set_bp16(cpu, LOCAL_ROW_Y, cpu->ax);     /* mov word ss:[bp+-0xA], ax */

    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
        if (cc_ge(cpu))                      /* jge 0x012B */
            break;
        RECOMP_TICK(cpu);

        /* sprintf(buffer, "%d", saved count) and draw it */
        index_x2(cpu);
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF))); /* push word ds:[bx+-0x460A] */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = STR_PERCENT_D;             /* mov ax, 0x608A */
        push16(cpu, cpu->ax);                /* push ax */
        push_buffer(cpu);
        far_call(cpu, SEG_1D0A, fn_05BE8);    /* call 0000:5BE8 */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        draw_right_aligned(cpu, 0x16);

        /* cost = (int32)count * (int32)wage */
        index_x2(cpu);
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF)); /* mov ax, word ds:[bx+-0x460A] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = cpu->si;                   /* mov ax, si */
        cpu->bx = 0x36;                      /* mov bx, 0x36 */
        push16(cpu, cpu->dx);                /* push dx */
        imul16(cpu, cpu->bx);                /* imul bx */
        cpu->bx = cpu->ax;                   /* mov bx, ax */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_TABLE)); /* mov ax, word ds:[bx+0x5D49] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->cx = pop16(cpu);                /* pop cx */
        cpu->bx = pop16(cpu);                /* pop bx */
        far_call(cpu, SEG_1D0A, fn_0163F);    /* call 0000:163F */
        set_bp16(cpu, LOCAL_COST_HI, cpu->dx); /* mov word ss:[bp+-0x6], dx */
        set_bp16(cpu, LOCAL_COST_LO, cpu->ax); /* mov word ss:[bp+-0x8], ax */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_21D62);    /* call 202C:1AA2 */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        format_into_buffer(cpu);
        cpu->ax = bp16(cpu, LOCAL_COST_HI);  /* mov ax, word ss:[bp+-0x6] */
        cpu->dx = bp16(cpu, LOCAL_COST_LO);  /* mov dx, word ss:[bp+-0x8] */
        set_bp16(cpu, LOCAL_TOTAL_LO, flags_add16(cpu, bp16(cpu, LOCAL_TOTAL_LO), cpu->dx)); /* add word ss:[bp+-0x4], dx */
        set_bp16(cpu, LOCAL_TOTAL_HI, flags_adc(cpu, bp16(cpu, LOCAL_TOTAL_HI), cpu->ax, 16)); /* adc word ss:[bp+-0x2], ax */
        draw_right_aligned(cpu, 0xA9);
        inc_reg16_si(cpu);                   /* inc si */
        set_bp16(cpu, LOCAL_ROW_Y, flags_add16(cpu, bp16(cpu, LOCAL_ROW_Y), 0xC)); /* add word ss:[bp+-0xA], 0xC */
    }

    /* total line */
    push16(cpu, bp16(cpu, LOCAL_TOTAL_HI));  /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_TOTAL_LO));  /* push word ss:[bp+-0x4] */
    far_call(cpu, SEG_1D0A, fn_21D62);        /* call 202C:1AA2 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    format_into_buffer(cpu);
    draw_right_aligned(cpu, 0xA9);
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1F1E2: address shim for existing call sites. */
void fn_1F1E2(CPU *cpu) { draw_staff_payroll(cpu); }
