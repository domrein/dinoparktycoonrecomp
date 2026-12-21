/*
 * Fidelity test for press_any_key_and_exit (fn_2EDA3).
 * Far function, no arguments. fn_031FF (stack check), fn_0527D (print),
 * fn_027A6 (read key; returns 0 about half the time so the retry path
 * runs) and fatal_exit (fn_0F4FE) are recording stubs.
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

void press_any_key_and_exit(CPU *cpu);

FID_FAR_STUB(fn_0527D, 0x0527D)
FID_FAR_STUB(fn_0F4FE, 0x0F4FE)

/* Key reader: returns 0 half the time, otherwise a scripted value. */
void fn_027A6(CPU *cpu)
{
    fid_stub(cpu, 0x027A6, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

static void fn_2EDA3_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EDA3");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EDA3_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EDA3_00000B:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x740A);            /* mov ax, 0x740A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_027A6(cpu);                           /* call 0000:27A6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2EDA3_000026;  /* jne 0x0026 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_027A6(cpu);                           /* call 0000:27A6 */
L_fn_2EDA3_000026:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x741E);            /* mov ax, 0x741E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EDA3_000040;   /* ja 0x0040 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EDA3_000040:;
    cpu->ax = (uint16_t)(0x180);             /* mov ax, 0x180 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8104);            /* mov ax, 0x8104 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_050BF(cpu);                           /* call 0000:50BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ge(cpu)) goto L_fn_2EDA3_000068;  /* jge 0x0068 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EDA3_000068:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2EDA3001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x2E79, ret_ip);
        fid_run(fn_2EDA3_lifted, press_any_key_and_exit, &c);
    }
    fid_done("fn_2EDA3");
    return 0;
}
