/*
 * Fidelity test for sound_effect_playing (fn_09054).
 * Far function, no arguments. DG_SFX (byte ds:[0x3DEB]) is 0, 1 or
 * random; the driver word ds:[0x46E] is 0, non-zero or random.
 * fn_031FF (stack check) and ail_call_0689 (fn_002B5) are recording
 * stubs. Some cases use a real return address.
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

void sound_effect_playing(CPU *cpu);

FID_FAR_STUB(fn_002B5, 0x002B5)

static void fn_09054_lifted(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09054");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_09054_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_09054_00000B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_09054_00001B;   /* je 0x001B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_09054_00001E;  /* jne 0x001E */
L_fn_09054_00001B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_09054_00001E:;
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002B5(cpu);                           /* call 0000:02B5 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x09054001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint8_t sfx;
        switch (i % 3) {
        case 0: sfx = 0; break;
        case 1: sfx = 1; break;
        default: sfx = (uint8_t)fid_rand16(); break;
        }
        fid_poke8(c.ds, 0x3DEB, sfx);
        uint16_t drv;
        switch ((i / 3) % 3) {
        case 0: drv = 0; break;
        case 1: drv = (uint16_t)(1 + fid_input() % 100); break;
        default: drv = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x46E, drv);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x0862, ret_ip);
        fid_run(fn_09054_lifted, sound_effect_playing, &c);
    }
    fid_done("fn_09054");
    return 0;
}
