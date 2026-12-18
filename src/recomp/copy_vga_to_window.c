/*
 * copy_vga_to_window.c - cleaned body of fn_09283 (linear 0x09283).
 *
 * Far. Entry 091D:00B3. No far call of that entry is in the image.
 * fn_0F033 stores 091D:00B3 at ds:[0xA2C2] on the Mode X path. Cursor
 * save calls that slot with six words: window index, x, y, width,
 * row count, and the source offset in segment 0xA000.
 *
 * Destination ES is the window segment cs:[(index << 1) + 0x2E]. The
 * destination offset is the low 16 bits of y * cs:[0x2C] plus x >> 2.
 * Each row copies the low 16 bits of the width, plus 4 when the low two
 * bits are set, then shifted right by 2. The next destination row starts
 * one stride later. Source DS is 0xA000 and SI is the offset argument.
 * Those rows are packed: SI follows movsb and is not advanced by the
 * stride. DF is honored. A row count of 0 does not terminate.
 *
 * Before the copy, sequencer port 0x3C4 is written with 0x0F02. Graphics
 * controller index 5 is read from 0x3CF and written back with bits 0 and
 * 1 cleared (mask 0xFC) and then bit 0 set. The mask, the OR, the port
 * words, 0xA000, and the stride are the image's.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 *
 * AX is the stride minus the bytes copied per row. BX and CX are 0. DX
 * is the destination offset. SI, DI, ES, DS, and BP are popped back. CS
 * stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_09283_test.c runs a verbatim lifted copy beside this body.
 *
 * The name copy_vga_to_window is inferred from that copy. fn_09283 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09283(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09283");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov si, word ss:[bp+0x10] */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     { uint8_t _r = cpu->al | 0x1; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x1 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_09283_00005D;   /* je 0x005D */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
// L_fn_09283_00005D:;
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bp)); /* sub ax, bp */
// L_fn_09283_000066:;
//     cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_09283_000066;  /* jne 0x0066 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void shl_bx_1(CPU *cpu)
{
    uint16_t v = cpu->bx;
    uint16_t result = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    int overflow = ((result >> 15) & 1) ^ carry;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->bx = result;
}

static void shr_ax_1(CPU *cpu)
{
    uint16_t v = cpu->ax;
    uint16_t result = (uint16_t)(v >> 1);
    int carry = v & 1;
    int overflow = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->ax = result;
}

static void mul_ax(CPU *cpu, uint16_t by)
{
    uint32_t product = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
}

static void inc_keep_cf(CPU *cpu, uint16_t *reg)
{
    int saved_cf = cf(cpu);
    *reg = flags_add16(cpu, *reg, 1);
    if (saved_cf)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void dec_keep_cf(CPU *cpu, uint16_t *reg)
{
    int saved_cf = cf(cpu);
    *reg = flags_sub16(cpu, *reg, 1);
    if (saved_cf)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void movsb(CPU *cpu)
{
    int step = df(cpu) ? -1 : 1;
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
    cpu->si = (uint16_t)(cpu->si + step);
    cpu->di = (uint16_t)(cpu->di + step);
}

void copy_vga_to_window(CPU *cpu)
{
    uint8_t masked;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("copy_vga_to_window");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->cx = mem_read16(cpu, SEG_091D, 0x2C);
    push16(cpu, cpu->cx);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    shl_bx_1(cpu);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    mul_ax(cpu, cpu->cx);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
#ifdef DINO_DYNAMIC_VGA
    /* In 128 KB Mode X (0xA0000..0xBFFFF), Window 2 sits at 0xAFB40..0xB78DF,
     * overlapping 0xA000:0xFC80 (row 2 of Window 2). Keep the cursor-save
     * scratch sliver at the top of 0xB000 (0xBFC80..0xBFFFF), past Window 3. */
    cpu->ax = 0xB000;
#else
    cpu->ax = 0xA000;
#endif
    cpu->ds = cpu->ax;
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));

    cpu->dx = 0x3C4;
    cpu->al = 0x2;
    cpu->ah = 0xF;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->dx = 0x3CE;
    cpu->al = 0x5;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_keep_cf(cpu, &cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    masked = (uint8_t)(cpu->al & 0xFC);
    flags_logic8(cpu, masked);
    cpu->al = masked;
    masked = (uint8_t)(cpu->al | 0x1);
    flags_logic8(cpu, masked);
    cpu->al = masked;
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->dx = cpu->di;
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    flags_logic16(cpu, (uint16_t)(cpu->ax & 0x3));
    if (!cc_e(cpu))
        cpu->ax = flags_add16(cpu, cpu->ax, 4);
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->bp = cpu->ax;
    cpu->ax = pop16(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->bp);

    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsb(cpu);
        }
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
        dec_keep_cf(cpu, &cpu->bx);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_09283(CPU *cpu) { copy_vga_to_window(cpu); }
