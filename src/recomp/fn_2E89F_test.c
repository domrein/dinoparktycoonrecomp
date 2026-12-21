/*
 * Fidelity test for acquire_network_use_stamp (fn_2E89F).
 * Far function, no arguments. fn_031FF, fn_2E927 (write_network_use_stamp)
 * and dead-tail symbols (fn_033BB, fn_050BF, fn_01BEC, fn_034A5) are
 * recording stubs. fn_2EA04 (default_drive_is_remote) and fn_2EA5D
 * (check_network_use_stamp) return 0 half the time and nonzero otherwise.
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

void acquire_network_use_stamp(CPU *cpu);

FID_FAR_STUB(fn_2E927, 0x2E927)
/* Dead-tail symbols referenced only after retf in fn_2E89F_lifted: */
FID_FAR_STUB(fn_033BB, 0x033BB)
FID_FAR_STUB(fn_050BF, 0x050BF)
FID_FAR_STUB(fn_01BEC, 0x01BEC)
FID_FAR_STUB(fn_034A5, 0x034A5)

void fn_2EA04(CPU *cpu)
{
    fid_stub(cpu, 0x2EA04, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

void fn_2EA5D(CPU *cpu)
{
    fid_stub(cpu, 0x2EA5D, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

static void fn_2E89F_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2E89F");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E89F_00000C;   /* ja 0x000C */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E89F_00000C:;
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EA04(cpu);                           /* call 0x0165 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2E89F_000029;   /* je 0x0029 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EA5D(cpu);                           /* call 0x01BE */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_2E89F_000025;   /* je 0x0025 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2E927(cpu);                           /* call 0x0088 */
L_fn_2E89F_000025:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2E89F_000029:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E89F_00003A;   /* ja 0x003A */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E89F_00003A:;
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EA04(cpu);                           /* call 0x0165 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2E89F_000086;   /* je 0x0086 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033BB(cpu);                           /* call 0000:33BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2E89F_000086;  /* jne 0x0086 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_050BF(cpu);                           /* call 0000:50BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_l(cpu)) goto L_fn_2E89F_000086;   /* jl 0x0086 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD60);            /* mov ax, 0xCD60 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01BEC(cpu);                           /* call 0000:1BEC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2E89F_000086:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2E89F001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x2E79, ret_ip);
        fid_run(fn_2E89F_lifted, acquire_network_use_stamp, &c);
    }
    fid_done("fn_2E89F");
    return 0;
}
