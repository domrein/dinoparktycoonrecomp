/*
 * Fidelity test for fn_07C26. The lifted body is copied verbatim.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, event log).
 * No callees. The stores always use DS 0x3020, then DS is restored.
 * First #define CLEANED is the lifted copy; the clean commit points it
 * at the cleaned body.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_07C26

static void lifted_fn_07C26(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07C26");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
    mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void expect(int ok, const char *what)
{
    if (!ok) {
        fprintf(stderr, "case %d: %s\n", fid_case, what);
        exit(1);
    }
}

/* entry_sp is SP at the far entry, before push ds. SS is 0x4000 so the
 * stack does not overlap DGROUP 0x3020. */
static void run_directed(uint16_t entry_ds, uint16_t entry_sp, uint16_t ax,
                         uint16_t flags, uint16_t ret_cs, uint16_t ret_ip,
                         uint16_t tail, uint16_t head)
{
    CPU c = fid_random_cpu();
    c.ds = entry_ds;
    c.ax = ax;
    c.flags = flags;
    c.dir = (flags & FLAG_DF) ? 1 : 0;
    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 4);
    c.ip = 0x0166;
    c.cs = 0x1111;
    fid_poke16(0x3020, 0x144, tail);
    fid_poke16(0x3020, 0x146, head);
    fid_poke8(0x3020, 0x143, 0x3C);
    for (int i = 0; i < 16; i++)
        fid_poke8(0x3020, (uint16_t)(0x148 + i), 0x5A);
    fid_poke8(0x3020, 0x158, 0xA5);
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);

    CPU s = c;
    s.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_07C26(&s);

    expect(s.ax == 0, "AX");
    expect(s.ds == entry_ds, "DS");
    expect(s.cs == SEG_07AC, "CS");
    expect(s.sp == (uint16_t)(entry_sp + 4), "SP");
    expect(s.bp == c.bp && s.bx == c.bx && s.cx == c.cx && s.dx == c.dx, "regs");
    expect(s.si == c.si && s.di == c.di && s.es == c.es && s.ss == c.ss, "segs");
    expect(s.fs == c.fs && s.gs == c.gs && s.ip == c.ip && s.flags == c.flags, "flags");
    expect(mem_read16(&s, 0x3020, 0x144) == 0, "tail");
    expect(mem_read16(&s, 0x3020, 0x146) == 0, "head");
    expect(mem_read8(&s, 0x3020, 0x143) == 0x3C, "before");
    for (int i = 0; i < 16; i++)
        expect(mem_read8(&s, 0x3020, (uint16_t)(0x148 + i)) == 0x5A, "buffer");
    expect(mem_read8(&s, 0x3020, 0x158) == 0xA5, "held");
    expect(mem_read16(&s, 0x4000, (uint16_t)(entry_sp - 2)) == entry_ds, "saved ds");
    expect(fid_nlog[0] == ((ret_ip == 0 || ret_ip == 0xFFFF) ? 0 : 1), "events");
    if (fid_nlog[0] == 1) {
        expect(fid_log[0][0].kind == 'D', "dispatch");
        expect(fid_log[0][0].sp == (uint16_t)(entry_sp + 4), "dispatch sp");
    }
    for (int i = 0; i < fid_nlog[0]; i++)
        expect(fid_log[0][i].kind != 'I', "int");

    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
    fid_run(lifted_fn_07C26, CLEANED, &c);
}

int main(void)
{
    static const uint16_t dses[] = { 0x2000, 0, 0x3020, 0xFFFF };
    static const uint16_t sps[] = { 0, 2, 0xFFFE, 0x8000 };
    static const uint16_t rips[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t rcss[] = { 0, SEG_10AE, 0x2222 };
    static const uint16_t flags[] = { 0x0002, 0x0003, 0x0402, 0x0CD7 };
    static const uint16_t tails[] = { 0x0001, 0x0007, 0xFFFF };
    static const uint16_t heads[] = { 0x0000, 0x0003, 0x00FF };

    fid_init(0x07C26);

    for (unsigned d = 0; d < 4; d++)
        for (unsigned s = 0; s < 4; s++)
            for (unsigned ip = 0; ip < 3; ip++)
                for (unsigned cs = 0; cs < 3; cs++)
                    run_directed(dses[d], sps[s], 0xBEEF, 0x0CD7,
                                 rcss[cs], rips[ip], 0x0011, 0x0022);

    for (unsigned f = 0; f < 4; f++)
        for (unsigned t = 0; t < 3; t++)
            run_directed(0x2000, 0x8000, (uint16_t)(t == 0 ? 0 : t == 1 ? 0xFFFF : 0x00FF),
                         flags[f], SEG_10AE, 0x1234, tails[t], heads[t]);

    for (int i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        c.ip = 0x0166;
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        fid_poke16(0x3020, 0x144, fid_rand16());
        fid_poke16(0x3020, 0x146, fid_rand16());
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_run(lifted_fn_07C26, CLEANED, &c);
    }

    fid_done("fn_07C26");
    return 0;
}
