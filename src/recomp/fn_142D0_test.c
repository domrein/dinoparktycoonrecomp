/*
 * Fidelity test for remove_park_actor (fn_142D0).
 * One word argument: actor index, 0..9 mostly, sometimes random small.
 * The record array far pointer ds:[0xA5EE] is 3000:0100. Record word
 * +0x2E is FFFF or a slot index 0..9. ds:[0x452C] and ds:[0x452E] are
 * random, sometimes 0. fn_031FF is the harness stub. ds:[0x3DE4] is 0
 * on a quarter of the cases. The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against
 * a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void remove_park_actor(CPU *cpu);

static void fn_142D0_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_142D0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_142D0_000011;   /* ja 0x0011 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_142D0_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_142D0_00004A;   /* je 0x004A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word es:[bx+0x2E] */
    cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0xFFFF)); /* mov word ds:[bx+-0x5BD8], 0xFFFF */
L_fn_142D0_00004A:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x452C] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x452E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x452E] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x142D00001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0xA5EE, 0x0100);
        fid_poke16(c.ds, 0xA5F0, 0x3000);
        uint16_t args[1];
        args[0] = (i % 6) == 5 ? (uint16_t)(fid_rand() % 64) : (uint16_t)(i % 10);
        uint16_t link = (i % 3) == 0 ? 0xFFFF : (uint16_t)(fid_rand() % 10);
        fid_poke16(0x3000, (uint16_t)(0x0100 + args[0] * 0x30 + 0x2E), link);
        fid_poke16(c.ds, 0x452C, (i % 4) == 0 ? 0 : fid_rand16());
        fid_poke16(c.ds, 0x452E, (i % 4) == 1 ? 0 : fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1111, ret_ip);
        fid_run(fn_142D0_lifted, remove_park_actor, &c);
    }
    fid_done("fn_142D0");
    return 0;
}
