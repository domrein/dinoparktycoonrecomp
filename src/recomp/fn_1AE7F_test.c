/*
 * Fidelity test for set_act_wait_condition (fn_1AE7F).
 * Far function, 3 stack argument word(s). fn_031FF is a recording stub. Under DINO_DYNAMIC_VGA, wide_wings_act_target_x is stubbed with a
 * deterministic transform so both paths verify the widescreen hook.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
/* Deterministic stand-in so lifted and cleaned paths see the same hook. */
int16_t wide_wings_act_target_x(uint8_t wait_op, int16_t tx)
{
    if ((wait_op & 1) && tx <= 0) return (int16_t)(tx - 52);
    if (!(wait_op & 1) && tx >= 319) return (int16_t)(tx + 52);
    return tx;
}
#endif

void set_act_wait_condition(CPU *cpu);
static void fn_1AE7F_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AE7F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1AE7F_00000E;   /* ja 0x000E */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1AE7F_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5674), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x5674], dl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
#ifdef DINO_DYNAMIC_VGA
    cpu->dx = (uint16_t)wide_wings_act_target_x(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5674)), (int16_t)cpu->dx);
#endif
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5673), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5673], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5671), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5671], dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{

        static const int16_t xs[] = { -70, -40, -1, 0, 160, 319, 320, 360 };
        static const uint8_t ops[] = { 0x4A, 0x4B, 0xB1, 0xB2, 0xB4, 0xB5, 0xB6, 0xB7, 0x01 };
    fid_init(0x1AE7F0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x580E, (i % 5 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 10));
        uint16_t args[3];
        args[0] = (i & 1) ? ops[(i >> 1) % 9] : (uint16_t)(fid_rand() & 0xFF);
        args[1] = (i & 2) ? (uint16_t)xs[(i >> 2) % 8] : fid_rand16();
        args[2] = fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 3, 0x1111, ret_ip);
        fid_run(fn_1AE7F_lifted, set_act_wait_condition, &c);
    }
    fid_done("fn_1AE7F");
    return 0;
}
