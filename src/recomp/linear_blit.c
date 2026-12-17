/*
 * linear_blit.c - cleaned body of fn_0A2D2 (linear 0x0A2D2).
 *
 * Far. Entry 091D:1102. No far call of that entry is in the image, and
 * no direct caller writes the address into a slot.
 *
 * [bp+6]/[bp+8] is a far pointer. The word at that pointer is the source
 * stride. The source start is 4 bytes past the pointer, plus [bp+0xA],
 * plus [bp+0xC] times the stride, folded with a 16-bit add. The pointer
 * is then normalized so SI is 0..15 and DS holds the paragraph. That
 * normalize does not keep a carry out of the 16-bit add.
 *
 * Destination ES is 0xA000. DI is y shifted left six times, plus y with
 * its bytes swapped, plus x. y is [bp+0x10] and x is [bp+0xE]. When y is
 * below 256 that offset is y * 0x140. Each row copies the low 16 bits of
 * the byte width [bp+0x12], shifted right by 1, as words. The next
 * source row advances by stride minus that width. The next destination
 * row advances by 0x140 minus that width. An odd width drops the last
 * byte. DF is honored. A row count of 0 does not terminate. 0x140 and
 * 0xA000 are the image's.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 *
 * AX ends 0. BX is the source gap. CX ends 0. DX is 0x140 minus the
 * width. SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D.
 * retf does not write cpu->cs.
 *
 * src/recomp/fn_0A2D2_test.c runs a verbatim lifted copy beside this body.
 *
 * The name linear_blit is inferred from that copy. fn_0A2D2 is a one-line
 * shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0A2D2(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A2D2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov bx, word ss:[bp+0x10] */
//     { uint8_t _t = cpu->bl; cpu->bl = (uint8_t)(cpu->bh); cpu->bh = (uint8_t)(_t); } /* xchg bl, bh */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
//     cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov bp, word ss:[bp+0x12] */
//     cpu->dx = (uint16_t)(0x140);             /* mov dx, 0x140 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->bp)); /* sub dx, bp */
//     cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->bp)); /* sub bx, bp */
//     { uint16_t _v = cpu->bp; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bp = (uint16_t)(_r); } } /* shr bp, 0x1 */
// L_fn_0A2D2_000069:;
//     cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0A2D2_000069;  /* jne 0x0069 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void shl_ax_1(CPU *cpu)
{
    uint16_t v = cpu->ax;
    uint16_t result = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    int overflow = ((result >> 15) & 1) ^ carry;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->ax = result;
}

static void shr_reg_1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v >> 1);
    int carry = v & 1;
    int overflow = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

static void mul_ax(CPU *cpu, uint16_t by)
{
    uint32_t product = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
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

static void xchg_bl_bh(CPU *cpu)
{
    uint8_t tmp = cpu->bl;
    cpu->bl = cpu->bh;
    cpu->bh = tmp;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void movsw(CPU *cpu)
{
    int step = df(cpu) ? -2 : 2;
    mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si));
    cpu->si = (uint16_t)(cpu->si + step);
    cpu->di = (uint16_t)(cpu->di + step);
}

static void logic16(CPU *cpu, uint16_t *reg, uint16_t value)
{
    flags_logic16(cpu, value);
    *reg = value;
}

void linear_blit(CPU *cpu)
{
    int i;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("linear_blit");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->cx = mem_read16(cpu, cpu->ds, cpu->si);
    mul_ax(cpu, cpu->cx);
    cpu->ax = flags_add16(cpu, cpu->ax, 4);
    cpu->ax = flags_add16(cpu, cpu->ax,
        mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
    cpu->ax = cpu->si;
    logic16(cpu, &cpu->ax, (uint16_t)(cpu->ax & 0xFFF0));
    for (i = 0; i < 4; i++)
        shr_reg_1(cpu, &cpu->ax);
    cpu->bx = cpu->ds;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->ds = cpu->ax;
    logic16(cpu, &cpu->si, (uint16_t)(cpu->si & 0xF));

    cpu->ax = 0xA000;
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    for (i = 0; i < 6; i++)
        shl_ax_1(cpu);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    xchg_bl_bh(cpu);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14));
    cpu->bp = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12));
    cpu->dx = SCREEN_W;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->bp);
    cpu->bx = cpu->cx;
    cpu->bx = flags_sub16(cpu, cpu->bx, cpu->bp);
    shr_reg_1(cpu, &cpu->bp);

    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsw(cpu);
        }
        cpu->si = flags_add16(cpu, cpu->si, cpu->bx);
        cpu->di = flags_add16(cpu, cpu->di, cpu->dx);
        dec_keep_cf(cpu, &cpu->ax);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0A2D2(CPU *cpu) { linear_blit(cpu); }
