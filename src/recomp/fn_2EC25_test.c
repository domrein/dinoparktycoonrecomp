/*
 * Fidelity test for show_disk_damaged_error (fn_2EC25).
 * Far function, no arguments. fn_031FF, fn_02378, fn_0527D and fn_2EDA3
 * (press_any_key_and_exit) are recording stubs.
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

void show_disk_damaged_error(CPU *cpu);

FID_FAR_STUB(fn_02378, 0x02378)
FID_FAR_STUB(fn_0527D, 0x0527D)
FID_FAR_STUB(fn_2EDA3, 0x2EDA3)

static void fn_2EC25_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EC25");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EC25_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EC25_00000B:;
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02378(cpu);                           /* call 0000:2378 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7164);            /* mov ax, 0x7164 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x715E);            /* mov ax, 0x715E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x718C);            /* mov ax, 0x718C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7160);            /* mov ax, 0x7160 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x719F);            /* mov ax, 0x719F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x715F);            /* mov ax, 0x715F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x71CD);            /* mov ax, 0x71CD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x71C7);            /* mov ax, 0x71C7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EDA3(cpu);                           /* call 0x017E */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2EC25001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x2E79, ret_ip);
        fid_run(fn_2EC25_lifted, show_disk_damaged_error, &c);
    }
    fid_done("fn_2EC25");
    return 0;
}
