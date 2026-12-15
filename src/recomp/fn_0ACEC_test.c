/*
 * Fidelity test for fn_0ACEC. The lifted body is the image routine
 * through retf (091D:1B1C, 59 bytes). Full CPU, full memory, and the
 * port/dispatch log are compared. Status reads are port 0x3DA bit 3.
 * The DAC index goes to 0x3C8 and the RGB bytes go to 0x3C9.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

/* BEGIN LIFTED */
static void fn_0ACEC_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ACEC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
L_fn_0ACEC_00001D:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_00001D;  /* jne 0x001D */
L_fn_0ACEC_000022:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0ACEC_000022;   /* je 0x0022 */
    cpu->dx = (uint16_t)(0x3C8);             /* mov dx, 0x3C8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_0ACEC_000030:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000030; /* loop 0x0030 */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* END LIFTED */

/* Test-first stand-in. The clean commit removes this and links the body. */
void fn_0ACEC(CPU *cpu)
{
    fn_0ACEC_lifted(cpu);
}

static void check_ports(uint16_t index, uint16_t count, int df, uint16_t ret_ip)
{
    const FidEv *ev;
    int n = fid_events(0, &ev);
    int i = 0;
    int left = 0;
    int bytes = (int)count * 3;
    int b;

    if (n < 2)
        fid_fail("short port log");
    while (i < n && ev[i].kind == 'r') {
        int bit;

        if (ev[i].a != 0x3DA)
            fid_fail("status port");
        bit = (ev[i].b & 8) != 0;
        if (!left) {
            if (!bit)
                left = 1;
        } else if (bit) {
            i++;
            break;
        }
        i++;
    }
    if (!left || i < 1 || (ev[i - 1].b & 8) == 0)
        fid_fail("retrace");
    if (i >= n || ev[i].kind != 'w' || ev[i].a != 0x3C8 ||
        ev[i].b != (uint32_t)(index & 0xFF))
        fid_fail("dac index");
    i++;
    for (b = 0; b < bytes; b++) {
        uint16_t off = df ? (uint16_t)(0xA0 - b) : (uint16_t)(0xA0 + b);
        uint8_t expect = (uint8_t)(0x30 + (off & 0x3F));

        if (i >= n || ev[i].kind != 'w' || ev[i].a != 0x3C9 || ev[i].b != expect)
            fid_fail("dac data");
        i++;
    }
    if (ret_ip != 0 && ret_ip != 0xFFFF) {
        if (i >= n || ev[i].kind != 'D' || ev[i].a != 0x091D || ev[i].b != ret_ip)
            fid_fail("dispatch");
        i++;
    }
    if (i != n)
        fid_fail("extra port");
}

static void run_case(uint16_t index, uint16_t count, int df, uint16_t ret_ip, int ie)
{
    CPU c;
    uint16_t args[4];
    int i;

    c = fid_random_cpu();
    c.ss = 0x5000;
    c.sp = 0x4000;
    c.ip = 0x1B1C;
    if (df)
        c.flags = (uint16_t)(c.flags | FLAG_DF);
    else
        c.flags = (uint16_t)(c.flags & ~FLAG_DF);
    c.dir = (c.flags & FLAG_DF) ? 1 : 0;
    if (ie)
        c.flags = (uint16_t)(c.flags | FLAG_IF);

    for (i = 0; i < 64; i++)
        fid_poke8(0x6000, (uint16_t)(0x80 + i), (uint8_t)(0x30 + ((0x80 + i) & 0x3F)));

    args[0] = index;
    args[1] = count;
    args[2] = 0xA0;
    args[3] = 0x6000;
    fid_far_frame(&c, args, 4, 0x091D, ret_ip);
    fid_run(fn_0ACEC_lifted, fn_0ACEC, &c);
    check_ports(index, count, df, ret_ip);
}

int main(void)
{
    static const uint16_t indexes[] = {0, 1, 15, 16, 127, 255, 0xAB20};
    static const uint16_t counts[] = {1, 2, 3, 8};
    static const uint16_t rets[] = {0, 0xFFFF};
    int ii, ci, di, ri;

    fid_init(0x0ACEC);
    for (ii = 0; ii < 7; ii++)
    for (ci = 0; ci < 4; ci++)
    for (di = 0; di < 2; di++)
    for (ri = 0; ri < 2; ri++)
        run_case(indexes[ii], counts[ci], di, rets[ri], ii & 1);

    run_case(0x20, 4, 1, 0x1234, 1);
    fid_done("fn_0ACEC");
    return 0;
}
