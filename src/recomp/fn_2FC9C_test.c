/*
 * Fidelity test for fn_2FC9C. The lifted body is copied verbatim as
 * lifted_fn_2FC9C. Harness compares the full CPU, the whole memory
 * image, and the event log. dos_int21 is the recording interrupt stub.
 *
 * lds reads the path with the entry DS. pop ds restores it before the
 * store at ds:[0x7482]. The interrupt's flags stay.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED open_path_read_write

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_2FC9C(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC9C");
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x747E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x747E + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x747E] */
    cpu->ax = (uint16_t)(0x3D02);            /* mov ax, 0x3D02 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->ds, 0x7482, (uint16_t)(cpu->ax)); /* mov word ds:[0x7482], ax */
    cpu->sp += 2; return;                    /* ret */
}

/* DS is restored, the handle word is the AX the interrupt returned,
 * and the open was AX 0x3D02 with the path far pointer. */
static void scratch(const CPU *start, uint16_t path_off, uint16_t path_seg, uint16_t ret_ip)
{
    CPU c = *start;
    uint16_t sp0 = c.sp;
    uint16_t ax = c.ax, bx = c.bx, cx = c.cx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    uint16_t flags = c.flags;

    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_2FC9C(&c);
    if (c.ds != ds || c.es != es || c.ss != ss || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (c.cs != SEG_2EE1 || c.sp != (uint16_t)(sp0 + 2) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if ((c.flags & (uint16_t)~FLAG_CF) != (flags & (uint16_t)~FLAG_CF))
        fid_fail("flags");
    if (mem_read16(&c, ds, 0x7482) != c.ax)
        fid_fail("handle");
    if (mem_read16(&c, ds, 0x747E) != path_off || mem_read16(&c, ds, 0x7480) != path_seg)
        fid_fail("path");
    if (mem_read16(&c, ss, sp0) != ret_ip)
        fid_fail("return ip");
    if (mem_read16(&c, ss, (uint16_t)(sp0 - 2)) != ds)
        fid_fail("saved ds");
    if (fid_nlog[0] != 2)
        fid_fail("event count");
    if (fid_log[0][0].kind != 'I' || fid_log[0][0].a != 0x21 || fid_log[0][0].b != 0x3D02)
        fid_fail("open ax");
    if (fid_log[0][1].kind != 'i' ||
        fid_log[0][1].a != (bx | ((uint32_t)cx << 16)) ||
        fid_log[0][1].b != (path_off | ((uint32_t)path_seg << 16)) ||
        fid_log[0][1].sp != (uint16_t)(sp0 - 2))
        fid_fail("open path");
    (void)ax;
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
}

static void directed(uint16_t ds, uint16_t entry_sp, uint16_t path_off,
                     uint16_t path_seg, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();

    c.ds = ds;
    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 2);
    c.ax = 0xABCD;
    c.ip = 0x0E8C;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    fid_poke16(ds, 0x747E, path_off);
    fid_poke16(ds, 0x7480, path_seg);
    fid_poke16(ds, 0x7482, 0x1111);
    fid_near_frame(&c, NULL, 0, ret_ip);
    scratch(&c, path_off, path_seg, ret_ip);
    fid_run(lifted_fn_2FC9C, CLEANED, &c);
}

int main(void)
{
    static const uint16_t dss[] = { 0x2000, 0, 0x3020 };
    static const uint16_t offs[] = { 0, 0xCD00, 0xFFFF };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    int i;

    fid_init(0x2FC9C);
    for (int d = 0; d < 3; d++)
        for (int o = 0; o < 3; o++)
            for (int r = 0; r < 3; r++) {
                uint16_t segs[3] = { 0x3000, dss[d], 0xFFFF };
                for (int s = 0; s < 3; s++)
                    directed(dss[d], 0x8000, offs[o], segs[s], rets[r]);
            }
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++) {
            directed(0x2000, edges[e], 0xCD00, 0x3000, rets[r]);
            directed(0x2000, edges[e], 0xCD00, 0x2000, rets[r]);
        }
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        fid_near_frame(&c, NULL, 0, ret);
        fid_run(lifted_fn_2FC9C, CLEANED, &c);
    }
    fid_done("fn_2FC9C");
    return 0;
}
