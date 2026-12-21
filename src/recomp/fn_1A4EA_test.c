/*
 * Fidelity test for step_object_script (fn_1A4EA).
 * Far function, one word argument ss:[bp+6] (0, 1 or random).
 * fn_1B2AC (near, CS pushed) and fn_1A649 (near, CS pushed) and fn_031FF
 * are recording stubs; fn_1B2AC writes nothing, so the decoded command
 * and operands are whatever the random stack holds, and fn_1A649's AX
 * is scripted, so the "result 0 -> advance script pointer" path and the
 * nonzero path both occur. The current object ds:[0x580E] is 0..5.
 * ds:[0x3DE4] is 0 on a quarter of the cases. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_NEAR_STUB(fn_1B2AC, 0x1B2AC)
FID_NEAR_STUB(fn_1A649, 0x1A649)

void step_object_script(CPU *cpu);
static void fn_1A4EA_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A4EA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A4EA_000012;   /* ja 0x0012 */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A4EA_000012:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5706))); /* push word ds:[bx+-0x5706] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708))); /* push word ds:[bx+-0x5708] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7)); /* lea ax, word ss:[bp+-0x7] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1B2AC(cpu);                           /* call 0x0DC2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_1A4EA_00005E;   /* je 0x005E */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov al, byte ss:[bp+-0x7] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A649(cpu);                           /* call 0x015F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_1A4EA_000060;                  /* jmp 0x0060 */
L_fn_1A4EA_00005E:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_1A4EA_000060:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_1A4EA_000075;  /* jne 0x0075 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)), cpu->ax))); /* add word ds:[bx+-0x5708], ax */
L_fn_1A4EA_000075:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1A4EA0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x580E, (uint16_t)(fid_rand() % 6));
        uint16_t args[1];
        args[0] = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 1 : fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1111, ret_ip);
        fid_run(fn_1A4EA_lifted, step_object_script, &c);
    }
    fid_done("fn_1A4EA");
    return 0;
}
