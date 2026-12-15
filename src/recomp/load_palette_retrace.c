/*
 * load_palette_retrace.c - cleaned body of fn_0ACEC (linear 0x0ACEC).
 *
 * Far. Entry 091D:1B1C. fn_101F0 far-calls it and does not read a
 * register result. The image routine is 59 bytes and ends at retf.
 *
 * Port 0x3DA bit 3 is the vertical retrace. The first loop waits
 * until that bit is clear. The second waits until it is set. cli,
 * then the low byte of [bp+6] is written to 0x3C8, and [bp+8] * 3
 * bytes from the far pointer at [bp+0xA] are written to 0x3C9. sti.
 * lodsb steps SI by 1, or by -1 when DF is set. loop does not change
 * flags. A colour count of 0 makes that count 0, and loop then runs
 * 65536 times.
 *
 * The opening mov ds/es, 0x3020 is overwritten by lds before DS is
 * used. ES is not used for a load or a store. The bytes after retf
 * are the cs:[0x1B57] table and a second routine at linear 0xAD3B.
 * They are not this function.
 *
 * src/recomp/fn_0ACEC_test.c runs the image routine beside this body.
 */
#include "gen/recomp_all.h"

static void lodsb(CPU *cpu)
{
    int step = df(cpu) ? -1 : 1;

    cpu->al = mem_read8(cpu, cpu->ds, cpu->si);
    cpu->si = (uint16_t)(cpu->si + step);
}

static void inc_keep_cf(CPU *cpu, uint16_t *reg)
{
    int saved = cf(cpu);

    *reg = flags_add16(cpu, *reg, 1);
    if (saved)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void shl16_1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v << 1);
    int cfbit = (v >> 15) & 1;
    int of = ((result >> 15) & 1) ^ cfbit;

    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cfbit ? FLAG_CF : 0) | (of ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);

    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0ACEC(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0ACEC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
// L_fn_0ACEC_00001D:;
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0ACEC_00001D;  /* jne 0x001D */
// L_fn_0ACEC_000022:;
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_0ACEC_000022;   /* je 0x0022 */
//     cpu->dx = (uint16_t)(0x3C8);             /* mov dx, 0x3C8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->flags &= ~FLAG_IF;                  /* cli */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
// L_fn_0ACEC_000030:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000030; /* loop 0x0030 */
//     cpu->flags |= FLAG_IF;                   /* sti */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_palette_retrace(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("load_palette_retrace");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->cx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->ax = cpu->cx;
    shl16_1(cpu, &cpu->ax);
    cpu->cx = flags_add16(cpu, cpu->cx, cpu->ax);

    cpu->dx = 0x3DA;
    do {
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, (uint8_t)(cpu->al & 0x8));
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));
    do {
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, (uint8_t)(cpu->al & 0x8));
        RECOMP_TICK(cpu);
    } while (cc_e(cpu));

    cpu->dx = 0x3C8;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->flags &= ~FLAG_IF;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_keep_cf(cpu, &cpu->dx);
    do {
        lodsb(cpu);
        port_out8(cpu, cpu->dx, cpu->al);
        RECOMP_TICK(cpu);
        cpu->cx--;
    } while (cpu->cx != 0);
    cpu->flags |= FLAG_IF;

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0ACEC(CPU *cpu) { load_palette_retrace(cpu); }
