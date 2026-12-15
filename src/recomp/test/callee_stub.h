/*
 * callee_stub.h - recording stubs for the callees of a function under test
 * (playbook section 4, "Callees: stub"). Include after test/harness.h.
 *
 * A test links only itself and the cleaned file, so every fn_XXXXX the
 * body calls is defined in the test with FID_FAR_STUB / FID_NEAR_STUB.
 * Both the verbatim lifted copy and the cleaned body call the same stub.
 * Each stub records (address, SP) and the 8 stack words above its return
 * frame (the arguments), pops that frame as its retf / ret would, then
 * sets AX, BX, CX, DX and CF, ZF, SF, OF from the scripted input so the
 * code after the call runs on every path. The event logs of the two runs
 * are compared in order by fid_run.
 */
#ifndef RECOMP_TEST_CALLEE_STUB_H
#define RECOMP_TEST_CALLEE_STUB_H

static inline void fid_stub(CPU *cpu, uint32_t addr, int far)
{
    uint16_t base = far ? 4 : 2;
    uint32_t r;
    fid_rec(cpu, 'C', addr, cpu->sp);
    for (int k = 0; k < 8; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + base + 2 * k)));
    (void)pop16(cpu);
    if (far)
        (void)pop16(cpu);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->bx = (uint16_t)r;
    cpu->cx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_ZF | FLAG_SF | FLAG_OF)) |
        (r & (FLAG_CF | FLAG_ZF | FLAG_SF | FLAG_OF)));
}

/* harness.h defines its own FID_*_STUB; tests that include both keep
 * these (the later definition), now without a redefinition warning. */
#undef FID_FAR_STUB
#undef FID_NEAR_STUB
#define FID_FAR_STUB(name, addr) void name(CPU *cpu) { fid_stub(cpu, addr, 1); }
#define FID_NEAR_STUB(name, addr) void name(CPU *cpu) { fid_stub(cpu, addr, 0); }

#endif
