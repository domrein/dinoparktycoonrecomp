/*
 * Fidelity test for fn_1D0A0. The lifted body is copied verbatim as
 * fn_1D0A0_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub (FID_STUB_031FF). fn_04FB8 is stubbed here: it records its five
 * argument words and SP, writes a marker word through the destination so
 * memory shows each call's effect, and pops its far frame like its retf.
 * Full CPU, full memory and the event log are compared.
 *
 * Cases: random registers, flags and memory; ds:[0x3C5E] == 5 on a third
 * of the cases (the skip path); ds:[0x3DE4] above and below SP (stack
 * check taken and not); retf IP 0 / 0xFFFF / random.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_1D0A0_lifted

void fn_04FB8(CPU *cpu)
{
    uint16_t sp = cpu->sp;
    uint16_t dst = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t dseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6));
    fid_rec(cpu, 'C', 0x04FB8, dst | ((uint32_t)dseg << 16));
    fid_rec(cpu, 'c', mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8)) | ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10)) << 16),
        mem_read16(cpu, cpu->ss, (uint16_t)(sp + 12)));
    mem_write16(cpu, dseg, dst, 0xC0DE);
    cpu->ax = 0x1234;
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void fn_1D0A0_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D0A0");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D0A0_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D0A0_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
    if (cc_e(cpu)) goto L_fn_1D0A0_00007E;   /* je 0x007E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov ax, word ds:[0x6FAE] */
    mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1D0A0_00007E:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1D0A0);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        if (i % 3 == 0) fid_poke16(c.ds, 0x3C5E, 5);
        else if (i % 3 == 1) fid_poke16(c.ds, 0x3C5E, (uint16_t)(fid_rand16() | 0x100));
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        if (i % 2) fid_poke16(c.ds, 0x3DE4, (uint16_t)(c.sp + 1 + fid_rand() % 100));
        else fid_poke16(c.ds, 0x3DE4, (uint16_t)(c.sp - fid_rand() % 100));
        fid_run(fn_1D0A0_lifted, CLEANED, &c);
    }
    fid_done("fn_1D0A0");
    return 0;
}
