/*
 * Fidelity test for set_actor_sprite_size (fn_15723).
 * Argument: far pointer to an actor, usually ds:0x1000 (sometimes another
 * segment). fn_031FF (stack check) is a recording stub.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void set_actor_sprite_size(CPU *cpu);


static void fn_15723_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15723");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_15723_00000E;   /* ja 0x000E */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_15723_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B20))); /* mov ax, word ds:[bx+-0x5B20] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B1E))); /* mov al, byte ds:[bx+-0x5B1E] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x18], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x15723001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[2] = { 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        args[0] = 0x1000; args[1] = (i % 4) == 0 ? (uint16_t)fid_rand16() : 0x2000;
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x13C5, ret_ip);
        fid_run(fn_15723_lifted, set_actor_sprite_size, &c);
    }
    fid_done("fn_15723");
    return 0;
}
