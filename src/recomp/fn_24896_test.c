/*
 * Fidelity test for fn_24896. The lifted body is copied verbatim.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, event log).
 * fn_031FF is the stack-check stub. The add is ds:[0xBB22] + ds:[0x3DEE],
 * stored at the far pointer ds:0x91D1 plus 0x6EF.
 * First #define CLEANED is the lifted copy; the clean commit points it
 * at the cleaned body.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED store_scrolled_x

static void lifted_fn_24896(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24896");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_24896_00000B;   /* ja 0x000B */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_24896_00000B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB22)); /* mov ax, word ds:[0xBB22] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6EF], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void expect(int ok, const char *what)
{
    if (!ok) {
        fprintf(stderr, "case %d: %s\n", fid_case, what);
        exit(1);
    }
}

/* entry_sp is SP at entry, before the stack check. SS is 0x4000. */
static void run_directed(uint16_t entry_ds, uint16_t entry_sp, uint16_t lim,
                         uint16_t flags, uint16_t center, uint16_t scroll,
                         uint16_t obj_off, uint16_t obj_seg,
                         uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    uint16_t dest = (uint16_t)(obj_off + 0x6EF);
    c.ds = entry_ds;
    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 4);
    c.ip = 0x13E6;
    c.cs = 0x1111;
    c.flags = flags;
    c.dir = (flags & FLAG_DF) ? 1 : 0;
    c.ax = 0xBEEF;
    fid_poke16(entry_ds, 0x3DE4, lim);
    fid_poke16(entry_ds, 0x91D1, obj_off);
    fid_poke16(entry_ds, 0x91D3, obj_seg);
    fid_poke16(entry_ds, 0xBB22, center);
    fid_poke16(entry_ds, 0x3DEE, scroll);
    fid_poke8(obj_seg, (uint16_t)(dest - 1), 0x3C);
    fid_poke8(obj_seg, (uint16_t)(dest + 2), 0xC3);
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);

    CPU s = c;
    s.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_24896(&s);

    CPU flags_cpu;
    flags_cpu.flags = c.flags;
    uint16_t sum = flags_add16(&flags_cpu, center, scroll);
    int stack = lim <= entry_sp;
    int disp = ret_ip != 0 && ret_ip != 0xFFFF;

    expect(s.ax == sum, "AX");
    expect(s.flags == flags_cpu.flags, "flags");
    expect(s.bx == obj_off, "BX");
    expect(s.es == obj_seg, "ES");
    expect(s.ds == entry_ds, "DS");
    expect(s.cs == SEG_234B, "CS");
    expect(s.sp == (uint16_t)(entry_sp + 4), "SP");
    expect(s.bp == c.bp && s.cx == c.cx && s.dx == c.dx, "regs");
    expect(s.si == c.si && s.di == c.di && s.ss == c.ss, "si di ss");
    expect(s.fs == c.fs && s.gs == c.gs && s.ip == c.ip && s.dir == c.dir, "rest");
    expect(mem_read16(&s, obj_seg, dest) == sum, "store");
    expect(mem_read8(&s, obj_seg, (uint16_t)(dest - 1)) == 0x3C, "before");
    expect(mem_read8(&s, obj_seg, (uint16_t)(dest + 2)) == 0xC3, "after");
    expect(mem_read16(&s, entry_ds, 0xBB22) == center, "center");
    expect(mem_read16(&s, entry_ds, 0x3DEE) == scroll, "scroll");
    expect(fid_nlog[0] == stack + disp, "events");
    if (stack) {
        expect(fid_log[0][0].kind == 'C' && fid_log[0][0].a == 0x031FF, "stack");
        expect(fid_log[0][0].sp == (uint16_t)(entry_sp - 4), "stack sp");
    }
    if (disp) {
        expect(fid_log[0][stack].kind == 'D', "dispatch");
        expect(fid_log[0][stack].sp == (uint16_t)(entry_sp + 4), "dispatch sp");
    }

    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
    fid_run(lifted_fn_24896, CLEANED, &c);
}

int main(void)
{
    static const uint16_t centers[] = { 0, 1, 0x7FFF, 0x8000, 0xFFFF };
    static const uint16_t scrolls[] = { 0, 1, 0x140, 0x8000, 0xFFFF };
    static const uint16_t offs[] = { 0, 0x10, 0xF911 };
    static const uint16_t rips[] = { 0, 0xFFFF, 0x1234 };

    fid_init(0x24896);

    for (unsigned c = 0; c < 5; c++)
        for (unsigned s = 0; s < 5; s++)
            for (unsigned o = 0; o < 3; o++)
                for (int fire = 0; fire < 2; fire++)
                    for (unsigned ip = 0; ip < 3; ip++)
                        run_directed(0x2000, 0x0100,
                                     fire ? 0x0100 : 0xFFFF,
                                     0x0CD7, centers[c], scrolls[s],
                                     offs[o], 0x5000, SEG_234B, rips[ip]);

    for (unsigned d = 0; d < 3; d++) {
        static const uint16_t dses[] = { 0, 0x3020, 0xFFFF };
        static const uint16_t sps[] = { 0, 2, 0xFFFE };
        static const uint16_t flags[] = { 0x0002, 0x0402, 0x0003 };
        for (unsigned sp = 0; sp < 3; sp++)
            for (unsigned f = 0; f < 3; f++) {
                uint16_t lim = (uint16_t)(sps[sp] + 1);
                run_directed(dses[d], sps[sp], lim, flags[f],
                             0x00A0, 0x0010, 0x20, 0x6000, 0, 0);
            }
    }

    for (int i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        c.ip = 0x13E6;
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_run(lifted_fn_24896, CLEANED, &c);
    }

    fid_done("fn_24896");
    return 0;
}
