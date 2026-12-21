/*
 * Fidelity test for wait_sound_effect_done (fn_09035).
 * No arguments. fn_031FF and sound_effect_playing fn_09054 are recording
 * stubs; the stub returns 0 (done) on 3 of 4 calls, so the poll loop ends
 * after a few calls. Byte ds:[0x3DEB] is 0, 1 or random. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"
/* sound_effect_playing: records like FID_NEAR_STUB, but returns 0 (done)
 * often enough that the poll loop ends after a few calls. */
void fn_09054(CPU *cpu)
{
    fid_stub(cpu, 0x09054, 0);
    if ((fid_input() & 3) != 0)
        cpu->ax = 0;
}
void sound_effect_playing(CPU *cpu) { fn_09054(cpu); }

void wait_sound_effect_done(CPU *cpu);

static void fn_09035_lifted(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09035");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_09035_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_09035_00000B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_09035_000015:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09054(cpu);                           /* call 0x001F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x090350001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        switch (i % 3) {
        case 0: fid_poke8(c.ds, 0x3DEB, 0); break;
        case 1: fid_poke8(c.ds, 0x3DEB, 1); break;
        default: fid_poke8(c.ds, 0x3DEB, (uint8_t)fid_rand()); break;
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_09035_lifted, wait_sound_effect_done, &c);
    }
    fid_done("fn_09035");
    return 0;
}
