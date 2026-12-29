/*
 * Fidelity test for fn_0ACC7 (copy_far_bytes).
 * Source in segment 0x2000, destination in 0x3000, away from the stack at
 * 8000:F000. Counts 0..599. The caller's BP is random (sometimes near the
 * frame) because AX is read from ss:[bp+0x12] after BP is restored. DF random.
 * No callees.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

void copy_far_bytes(CPU *cpu);

static void fn_0ACC7_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ACC7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov cx, word ss:[bp+0x12] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    cpu->dx = (uint16_t)(0x0);               /* mov dx, 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0ACC70001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;

        uint16_t src_seg = (uint16_t)(0x2000 + (fid_rand16() & 0x003F));
        uint16_t src_off = (uint16_t)(fid_rand16() & 0x0FFF);
        uint16_t dst_seg = (uint16_t)(0x3000 + (fid_rand16() & 0x003F));
        uint16_t dst_off = (uint16_t)(fid_rand16() & 0x0FFF);
        uint16_t n = (i % 7 == 0) ? 0 : (uint16_t)(fid_rand16() % 600);
        /* Caller's BP: the return value is read from ss:[bp+0x12] after BP is restored. */
        c.bp = (i & 1) ? (uint16_t)(0xF000 + (fid_rand16() & 0x3F)) : fid_rand16();
        uint16_t args[6] = { src_off, src_seg, dst_off, dst_seg, fid_rand16(), n };
        fid_far_frame(&c, args, 6, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0ACC7_lifted, copy_far_bytes, &c);
    }
    fid_done("fn_0ACC7");
    return 0;
}
