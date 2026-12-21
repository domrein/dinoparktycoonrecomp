/*
 * Fidelity test for default_drive_is_remote (fn_2EA04).
 * No arguments. fn_02ACE (intdos) and fn_031FF are recording stubs.
 * DOS version ds:[0x7D] (major) is 0..5 and ds:[0x7E] (minor) 0..3, so
 * 3.00, below 3 and 3.1+ all occur. The stub leaves the REGS DX word on
 * the stack random, so the remote bit 0x1000 is set and clear. ds:[0x3DE4]
 * is 0 on a quarter of the cases. The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against
 * a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_02ACE, 0x02ACE)

void default_drive_is_remote(CPU *cpu);

static void fn_2EA04_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EA04");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EA04_000011;   /* ja 0x0011 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EA04_000011:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_ne(cpu)) goto L_fn_2EA04_00001F;  /* jne 0x001F */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7E), 0x0); /* cmp byte ds:[0x7E], 0x0 */
    if (cc_e(cpu)) goto L_fn_2EA04_000026;   /* je 0x0026 */
L_fn_2EA04_00001F:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_ae(cpu)) goto L_fn_2EA04_00002C;  /* jae 0x002C */
L_fn_2EA04_000026:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EA04_00002C:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF), (uint8_t)(0x44)); /* mov byte ss:[bp+-0xF], 0x44 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint8_t)(0x9)); /* mov byte ss:[bp+-0x10], 0x9 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xE], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02ACE(cpu);                           /* call 0000:2ACE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0x1000); /* test word ss:[bp+-0xA], 0x1000 */
    if (cc_be(cpu)) goto L_fn_2EA04_000053;  /* jbe 0x0053 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_2EA04_000055;                  /* jmp 0x0055 */
L_fn_2EA04_000053:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2EA04_000055:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2EA040001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x7D, (uint8_t)(fid_rand() % 6));
        fid_poke8(c.ds, 0x7E, (uint8_t)(fid_rand() % 4));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_2EA04_lifted, default_drive_is_remote, &c);
    }
    fid_done("fn_2EA04");
    return 0;
}
