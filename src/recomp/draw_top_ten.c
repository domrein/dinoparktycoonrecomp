/*
 * draw_top_ten.c - cleaned body of fn_184C6 (linear 0x184C6).
 *
 * Far, entry 17E5:0676. No arguments. Returns 0 in AX. Frame of 0x118 bytes:
 *   ss:[bp-0x2]    y of the list (starts 0x23, then + 0xA)
 *   ss:[bp-0x4]    panel width 0xF9
 *   ss:[bp-0x6]    panel height 0x83
 *   ss:[bp-0x8]    row step
 *   ss:[bp-0xA]    text colour (0xEB highlight, 0x85 normal)
 *   ss:[bp-0x104]  top-ten table: 10 entries of 0x19 bytes
 *                    entry +0x00  name
 *                    entry +0x15  int32 score
 *   ss:[bp-0x118]  formatted score buffer
 * SI (row) and DI (text x, starts 0x31) are saved.
 *
 *   ds:0xBB1A = 0
 *   fill panel (2, 0x23, 0x31, 0xF9, 0x83, colour 0x9C)       (fn_0FA1E)
 *   row step = font_height + (0x83 - font_height * 11) / 10   (fn_10F4A twice)
 *   load the top-ten table into ss:[bp-0x104]  (fn_18228, reads topten.dat)
 *   y += 0xA
 *   DI += font_height / 2
 *   ds:0xBB42 = -1 (rank of the highlighted entry, inferred)
 *   for SI = 0 .. 9:
 *     colour 0x85, unless the entry name equals ds:0xCCE3 (fn_05E49),
 *       the entry score equals committed cash ds:0x5C3A, and no earlier
 *       entry was highlighted: then ds:0xBB42 = SI and colour 0xEB
 *     draw the name at (y, DI)                (fn_1101A)
 *     buffer = format_money(entry score)      (fn_21D62, fn_05E79)
 *     draw the score right-aligned at x = 0x112 - text_width(buffer)
 *     DI += row step
 *   return 0
 *
 * The name draw_top_ten is inferred from behavior. fn_184C6 is a one-line
 * shim.
 *
 * src/recomp/fn_184C6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define COUNTER_BB1A    0xBB1A
#define HIGHLIGHT_RANK  0xBB42   /* highlighted top-ten rank, -1 none (inferred) */
#define CASH_LO         0x5C3A   /* int32 committed cash */
#define CASH_HI         0x5C3C
#define NAME_INPUT      0xCCE3   /* name typed for the top ten (inferred) */
#define LOCAL_Y         (-0x2)
#define LOCAL_WIDTH     (-0x4)
#define LOCAL_HEIGHT    (-0x6)
#define LOCAL_STEP      (-0x8)
#define LOCAL_COLOUR    (-0xA)
#define LOCAL_TABLE     (-0x104)
#define LOCAL_SCORE     (-0xEF)  /* table + 0x15 */
#define LOCAL_BUFFER    (-0x118)

static void inc_reg16_si(CPU *cpu)
{
    int c = cf(cpu);
    cpu->si = flags_add16(cpu, cpu->si, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}

/* AX = SI * 0x19 (entry offset). */
static void entry_offset(CPU *cpu)
{
    cpu->ax = cpu->si;                       /* mov ax, si */
    cpu->dx = 0x19;                          /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);                    /* imul dx */
}

/* idiv bx: signed DX:AX / BX, quotient AX, remainder DX. */
static void idiv16_bx(CPU *cpu)
{
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)cpu->bx;
    long long q = d ? (long long)n / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)n % d);
    } else {
        cpu->cs = SEG_17E5;
        cpu->ip = 0x005F;
        recomp_div0("idiv16");
    }
}

// Old lifted code, kept for review:
//
// void fn_184C6(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_184C6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x118)); /* sub sp, 0x118 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_184C6_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_184C6_000014:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x23)); /* mov word ss:[bp+-0x2], 0x23 */
//     cpu->di = (uint16_t)(0x31);              /* mov di, 0x31 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x4], 0xF9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x83)); /* mov word ss:[bp+-0x6], 0x83 */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     cpu->al = (uint8_t)(0x9C);               /* mov al, 0x9C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_17E5; cpu->ip = 0x005F; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x104)); /* lea ax, word ss:[bp+-0x104] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_18228(cpu);                           /* call 0xFD62 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xA))); /* add word ss:[bp+-0x2], 0xA */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB42], 0xFFFF */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_184C6_000168;                  /* jmp 0x0168 */
// L_fn_184C6_00008F:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x104)); /* lea dx, word ss:[bp+-0x104] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_184C6_0000E3;  /* jne 0x00E3 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xEF)); /* lea dx, word ss:[bp+-0xEF] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_ne(cpu)) goto L_fn_184C6_0000E3;  /* jne 0x00E3 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_ne(cpu)) goto L_fn_184C6_0000E3;  /* jne 0x00E3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0xFFFF); /* cmp word ds:[0xBB42], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_184C6_0000E3;  /* jne 0x00E3 */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(cpu->si)); /* mov word ds:[0xBB42], si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xEB)); /* mov word ss:[bp+-0xA], 0xEB */
//     goto L_fn_184C6_0000E8;                  /* jmp 0x00E8 */
// L_fn_184C6_0000E3:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x85)); /* mov word ss:[bp+-0xA], 0x85 */
// L_fn_184C6_0000E8:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x104)); /* lea dx, word ss:[bp+-0x104] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xEF)); /* lea dx, word ss:[bp+-0xEF] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* push word ss:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x118)); /* lea ax, word ss:[bp+-0x118] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x118)); /* lea ax, word ss:[bp+-0x118] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(0x112);             /* mov dx, 0x112 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x118)); /* lea ax, word ss:[bp+-0x118] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add di, word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_184C6_000168:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_184C6_000170;  /* jge 0x0170 */
//     RECOMP_TICK(cpu);
//     goto L_fn_184C6_00008F;                  /* jmp 0x008F */
// L_fn_184C6_000170:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x184C6. */
void draw_top_ten(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_184C6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x118); /* sub sp, 0x118 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_17E5);

    set_bp16(cpu, LOCAL_Y, 0x23);            /* mov word ss:[bp+-0x2], 0x23 */
    cpu->di = 0x31;                          /* mov di, 0x31 */
    set_bp16(cpu, LOCAL_WIDTH, 0xF9);        /* mov word ss:[bp+-0x4], 0xF9 */
    set_bp16(cpu, LOCAL_HEIGHT, 0x83);       /* mov word ss:[bp+-0x6], 0x83 */
    mem_write16(cpu, cpu->ds, COUNTER_BB1A, 0x0); /* mov word ds:[0xBB1A], 0x0 */
    cpu->al = 0x9C;                          /* mov al, 0x9C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, LOCAL_HEIGHT));    /* push word ss:[bp+-0x6] */
    push16(cpu, bp16(cpu, LOCAL_WIDTH));     /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, bp16(cpu, LOCAL_Y));         /* push word ss:[bp+-0x2] */
    cpu->al = 0x2;                           /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_0FA1E);        /* call 0F0B:096E */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* row step = first height + (0x83 - second height * 11) / 10 */
    far_call(cpu, SEG_17E5, fn_10F4A);        /* call 10AE:046A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_10F4A);        /* call 10AE:046A */
    cpu->dx = 0xB;                           /* mov dx, 0xB */
    imul16(cpu, cpu->dx);                    /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = bp16(cpu, LOCAL_HEIGHT);       /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = pop16(cpu);                    /* pop dx */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx); /* sub ax, dx */
    cpu->bx = 0xA;                           /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    idiv16_bx(cpu);                          /* idiv bx */
    cpu->dx = pop16(cpu);                    /* pop dx */
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax); /* add dx, ax */
    set_bp16(cpu, LOCAL_STEP, cpu->dx);      /* mov word ss:[bp+-0x8], dx */

    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea ax, word ss:[bp+-0x104] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5);                   /* push cs */
    near_call(cpu, fn_18228);                /* call 0xFD62 (load top ten) */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    set_bp16(cpu, LOCAL_Y, flags_add16(cpu, bp16(cpu, LOCAL_Y), 0xA)); /* add word ss:[bp+-0x2], 0xA */
    far_call(cpu, SEG_17E5, fn_10F4A);        /* call 10AE:046A */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx); /* sub ax, dx */
    cpu->ax = sar16(cpu, cpu->ax, 0x1);      /* sar ax, 0x1 */
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax); /* add di, ax */
    mem_write16(cpu, cpu->ds, HIGHLIGHT_RANK, 0xFFFF); /* mov word ds:[0xBB42], 0xFFFF */

    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);      /* cmp si, 0xA */
        if (cc_ge(cpu))                      /* jge 0x0170 */
            break;
        RECOMP_TICK(cpu);

        /* highlight the first entry with this name and this score */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = NAME_INPUT;                /* mov ax, 0xCCE3 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea dx, word ss:[bp+-0x104] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_05E49);    /* call 0000:5E49 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        int highlight = 0;
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        if (cc_e(cpu)) {
            entry_offset(cpu);
            cpu->dx = (uint16_t)(cpu->bp + LOCAL_SCORE); /* lea dx, word ss:[bp+-0xEF] */
            cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word ss:[bx+0x2] */
            cpu->dx = mem_read16(cpu, cpu->ss, cpu->bx); /* mov dx, word ss:[bx] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_HI)); /* cmp ax, word ds:[0x5C3C] */
            if (cc_e(cpu)) {
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_LO)); /* cmp dx, word ds:[0x5C3A] */
                if (cc_e(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HIGHLIGHT_RANK), 0xFFFF); /* cmp word ds:[0xBB42], 0xFFFF */
                    highlight = cc_e(cpu);
                }
            }
        }
        if (highlight) {
            mem_write16(cpu, cpu->ds, HIGHLIGHT_RANK, cpu->si); /* mov word ds:[0xBB42], si */
            set_bp16(cpu, LOCAL_COLOUR, 0xEB); /* mov word ss:[bp+-0xA], 0xEB */
        } else {
            set_bp16(cpu, LOCAL_COLOUR, 0x85); /* mov word ss:[bp+-0xA], 0x85 */
        }

        /* draw the name */
        cpu->al = bp8(cpu, LOCAL_COLOUR);    /* mov al, byte ss:[bp+-0xA] */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, bp16(cpu, LOCAL_Y));     /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->ss);                /* push ss */
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea dx, word ss:[bp+-0x104] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_1101A);    /* call 10AE:053A */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */

        /* buffer = format_money(entry score) */
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_SCORE); /* lea dx, word ss:[bp+-0xEF] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        cpu->bx = cpu->ax;                   /* mov bx, ax */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* push word ss:[bx+0x2] */
        push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
        far_call(cpu, SEG_17E5, fn_21D62);    /* call 202C:1AA2 */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x118] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_05E79);    /* call 0000:5E79 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */

        /* draw the score right-aligned at 0x112 */
        cpu->al = bp8(cpu, LOCAL_COLOUR);    /* mov al, byte ss:[bp+-0xA] */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x118] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_10FD9);    /* call 10AE:04F9 */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        cpu->dx = 0x112;                     /* mov dx, 0x112 */
        cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x118] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_1101A);    /* call 10AE:053A */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */

        cpu->di = flags_add16(cpu, cpu->di, bp16(cpu, LOCAL_STEP)); /* add di, word ss:[bp+-0x8] */
        inc_reg16_si(cpu);                   /* inc si */
    }
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x184C6: address shim for existing call sites. */
void fn_184C6(CPU *cpu) { draw_top_ten(cpu); }
