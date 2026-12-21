/*
 * Fidelity test for seek_file (fn_19801).
 * Five word arguments: FILE far pointer, long offset, whence (random).
 * fn_031FF, fseek fn_046A1 and fatal_exit fn_0F4FE are recording stubs;
 * fseek returns 0 half the time, else -1 or random. The stack is at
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

void fn_046A1(CPU *cpu)
{
    fid_stub(cpu, 0x046A1, 1);
    switch (cpu->bx % 4) {
    case 0: case 1: cpu->ax = 0; break;
    case 2: cpu->ax = 0xFFFF; break;
    default: break;
    }
}
FID_FAR_STUB(fn_0F4FE, 0x0F4FE)
void fatal_exit(CPU *cpu) { fn_0F4FE(cpu); }

void seek_file(CPU *cpu);

static void fn_19801_lifted(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_19801");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19801_00000F;   /* ja 0x000F */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19801_00000F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_046A1(cpu);                           /* call 0000:46A1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_19801_000039;   /* je 0x0039 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x57FF);            /* mov ax, 0x57FF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_19801_000039:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x198010001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[5];
        for (int k = 0; k < 5; k++)
            args[k] = fid_rand16();
        if (i % 3 == 0)
            args[4] = (uint16_t)(fid_rand() % 3);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x1111, ret_ip);
        fid_run(fn_19801_lifted, seek_file, &c);
    }
    fid_done("fn_19801");
    return 0;
}
