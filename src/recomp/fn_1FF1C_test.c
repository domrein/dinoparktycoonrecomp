/*
 * Fidelity test for update_flyby_sound (fn_1FF1C).
 * Far (SEG_1D0A), random-walks the flyby sound parameter and plays the sound.
 * fn_031FF, fn_01B4D (rand), fn_08CCD and fn_08B64 are recording stubs.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

/* Recorded if a division traps (divisors are constants, so it should not). */
void catz_div0(const char *kind) { static CPU z; (void)kind; fid_rec(&z, 'Z', 0xD1F0, 0); }

FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_08CCD, 0x08CCD)
FID_FAR_STUB(fn_08B64, 0x08B64)

void update_flyby_sound(CPU *cpu);
static void fn_1FF1C_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FF1C");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1FF1C_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1FF1C_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), 0xFFFF); /* cmp word ds:[0x5EE9], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1FF1C_000018;  /* jne 0x0018 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
L_fn_1FF1C_000018:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x002D; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), cpu->ax))); /* add word ds:[0x5EE9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
    if (cc_le(cpu)) goto L_fn_1FF1C_00004D;  /* jle 0x004D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
    mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
    goto L_fn_1FF1C_000062;                  /* jmp 0x0062 */
L_fn_1FF1C_00004D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
    if (cc_ge(cpu)) goto L_fn_1FF1C_000062;  /* jge 0x0062 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
    mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
L_fn_1FF1C_000062:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9)); /* push word ds:[0x5EE9] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08CCD(cpu);                           /* call 0862:06AD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08B64(cpu);                           /* call 0862:0544 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1FF1C0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t bases[] = { 0, 1, 1000, 0x2000, 0x7FFF, 0x8000, 0xFC18, 0xFFFF };
        uint16_t base = (i % 3) ? bases[i % 8] : fid_rand16();
        fid_poke16(c.ds, 0xBA92, base);
        uint16_t p[] = { 0xFFFF, base, (uint16_t)(base - 1000), (uint16_t)(base + 1000), (uint16_t)(base - 1001), (uint16_t)(base + 1001) };
        fid_poke16(c.ds, 0x5EE9, (i % 7 == 6) ? fid_rand16() : p[i % 6]);
        fid_poke16(c.ds, 0xBA50, fid_rand16());
        fid_poke16(c.ds, 0xBA52, fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1FF1C_lifted, update_flyby_sound, &c);
    }
    fid_done("fn_1FF1C");
    return 0;
}
