/*
 * Fidelity test for blackout_palette (fn_0F57D).
 * No arguments. fn_031FF and fn_05000 (memset) are recording stubs;
 * fn_05000 fills the destination with the value byte for the length, like
 * the real memset, and returns a random AX. The set palette
 * slot far ds:[0xA2AA] is recorded by the harness dispatch_far, which does
 * not pop its frame; the body's mov sp, bp discards it on both sides, and
 * sometimes the slot changes byte ds:[0x3DF2]. Byte ds:[0x3DF2] is 0, 1 or
 * random. ds:[0x3DE4] is 0xFFFF or 0. Return IP 0xFFFF, 0 or a real IP.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void blackout_palette(CPU *cpu);

void fn_05000(CPU *cpu)
{
    uint16_t sp = cpu->sp;
    uint16_t doff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t dseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6));
    uint16_t val = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8));
    uint16_t n = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10));
    fid_stub(cpu, 0x05000, 1);
    for (uint16_t k = 0; k < n; k++)
        mem_write8(cpu, dseg, (uint16_t)(doff + k), (uint8_t)val);
}

static void fn_0F57D_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F57D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x300)); /* sub sp, 0x300 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F57D_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F57D_000012:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0F57D_000047;  /* jne 0x0047 */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x300)); /* lea ax, word ss:[bp+-0x300] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x300)); /* lea ax, word ss:[bp+-0x300] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x1)); /* mov byte ds:[0x3DF2], 0x1 */
L_fn_0F57D_000047:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0F57D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke8(c.ds, 0x3DF2, (i % 3 == 0) ? 0 : (i % 3 == 1) ? 1 : (uint8_t)fid_rand());
        fid_poke16(c.ds, 0xA2AA, 0x0200);
        fid_poke16(c.ds, 0xA2AC, 0x0F0B);
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : (i & 7) == 1 ? 0 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x0F0B, ret_ip);
        fid_run(fn_0F57D_lifted, blackout_palette, &c);
    }
    fid_done("fn_0F57D");
    return 0;
}
