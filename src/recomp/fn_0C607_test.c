/*
 * Fidelity test for set_timer_deadline (fn_0C607).
 * Far function, argument a 32-bit delay (low word, high word). The tick
 * count ds:[0x25A]:ds:[0x258] and the delay are random, with cases that
 * carry from the low word and that overflow 32 bits. ds:[0x3DE4] is
 * 0xFFFF or a value above SP (stack check fires).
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

void set_timer_deadline(CPU *cpu);

static void fn_0C607_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C607");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C607_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C607_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add dx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 16)); /* adc ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E96], ax */
    mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E94], dx */
    mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C607_000035;   /* ja 0x0035 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C607_000035:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E96)); /* mov dx, word ds:[0x8E96] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E94)); /* mov ax, word ds:[0x8E94] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C607_000048;   /* ja 0x0048 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C607_000048:;
    mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(0x0)); /* mov word ds:[0x8E96], 0x0 */
    mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(0x0)); /* mov word ds:[0x8E94], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C607_000067;   /* ja 0x0067 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C607_000067:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_0C607_00008C;   /* je 0x008C */
    flags_cmp16(cpu, cpu->si, 0x39);         /* cmp si, 0x39 */
    if (cc_e(cpu)) goto L_fn_0C607_00007C;   /* je 0x007C */
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_ne(cpu)) goto L_fn_0C607_00008A;  /* jne 0x008A */
L_fn_0C607_00007C:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0C607_00007C;  /* jne 0x007C */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    goto L_fn_0C607_00008C;                  /* jmp 0x008C */
L_fn_0C607_00008A:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_0C607_00008C:;
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C5DF(cpu);                           /* call 0xFFD8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0C607_00009B;   /* je 0x009B */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_0C607_00009B;  /* jne 0x009B */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_0C607_00009B:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C607001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2] = { fid_rand16(), fid_rand16() };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t tlo = fid_rand16();
        if (i % 4 == 0) { tlo = 0xFFF0; args[0] = 0x0020; }
        fid_poke16(c.ds, 0x258, tlo);
        fid_poke16(c.ds, 0x25A, fid_rand16());
        fid_poke16(c.ds, 0x8E94, fid_rand16());
        fid_poke16(c.ds, 0x8E96, fid_rand16());
        fid_poke16(c.ds, 0x3D19, fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x0B29, ret_ip);
        fid_run(fn_0C607_lifted, set_timer_deadline, &c);
    }
    fid_done("fn_0C607");
    return 0;
}
