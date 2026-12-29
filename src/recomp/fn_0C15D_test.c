/*
 * Fidelity test for fn_0C15D (restore_screen_tables).
 * DS = 0x2000. fn_04FB8 (the block copy) and the stack check fn_031FF are
 * recording stubs. The fn_04FB8 stub does not copy; on some calls it
 * rewrites the words and bytes the function copies after the call
 * (ds:[0x3C54], ds:[0x3C56], ds:[0x95F3], ds:[0x95ED], ds:[0x95EB],
 * byte ds:[0x3C68], ds:[0x3D11], ds:[0x5919], ds:[0x5917] and their backup
 * copies ds:0x8E98..0x8F57), so the re-reads after each call see both the
 * original and changed values. Stack limit low or high so both stack check
 * outcomes run; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_04FB8(CPU *cpu)
{
    static const uint16_t words[] = {
        0x3C54, 0x3C56, 0x95F3, 0x95ED, 0x95EB, 0x3D11, 0x5919, 0x5917,
        0x8F57, 0x8F55, 0x8F53, 0x8EA1, 0x8E9F, 0x8E9C, 0x8E9A, 0x8E98,
    };
    fid_stub(cpu, 0x04FB8, 1);
    if (cpu->bx & 1)
        for (unsigned k = 0; k < sizeof words / sizeof words[0]; k++)
            mem_write16(cpu, cpu->ds, words[k], (uint16_t)(cpu->dx + k));
    if (cpu->bx & 2) {
        mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)cpu->cx);
        mem_write8(cpu, cpu->ds, 0x8E9E, (uint8_t)cpu->cx);
    }
}

void restore_screen_tables(CPU *cpu);

static void fn_0C15D_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C15D");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C15D_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C15D_00000B:;
    cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F57)); /* mov ax, word ds:[0x8F57] */
    mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C54], ax */
    cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F55)); /* mov ax, word ds:[0x8F55] */
    mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C56], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F53)); /* mov ax, word ds:[0x8F53] */
    mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8EA1)); /* mov ax, word ds:[0x8EA1] */
    mem_write16(cpu, cpu->ds, 0x95ED, (uint16_t)(cpu->ax)); /* mov word ds:[0x95ED], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9F)); /* mov ax, word ds:[0x8E9F] */
    mem_write16(cpu, cpu->ds, 0x95EB, (uint16_t)(cpu->ax)); /* mov word ds:[0x95EB], ax */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x8E9E)); /* mov al, byte ds:[0x8E9E] */
    mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C68], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9C)); /* mov ax, word ds:[0x8E9C] */
    mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9A)); /* mov ax, word ds:[0x8E9A] */
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E98)); /* mov ax, word ds:[0x8E98] */
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(cpu->ax)); /* mov word ds:[0x5917], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C15D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;

        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF));
        fid_run(fn_0C15D_lifted, restore_screen_tables, &c);
    }
    fid_done("fn_0C15D");
    return 0;
}
