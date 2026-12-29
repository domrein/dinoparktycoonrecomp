/*
 * Fidelity test for show_memory_error (fn_2E5C1).
 * Far (retf), the memory manager error handler. Arguments [bp+6]:[bp+8]
 * (printed as "at %ld"). Frame of 0x70 bytes. Stack check.
 * get_heap_stats (fn_2F603) is a stub that writes three scripted 32-bit
 * values through its three far pointer arguments (they are read again by
 * the sprintf call). sprintf (fn_05BE8) and exit (fn_01604) are recording
 * stubs. fatal_exit (fn_0F4FE) exits the game and does not return, so its
 * stub records the call and leaves the run with longjmp; the exit(1) call
 * and the epilogue after it are therefore not reached (unreachable in the
 * game as well). ds:[0x7430] is a random error code. ds:[0x3DE4] is
 * 0xFFFF or 0x0100. The stack is at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include <setjmp.h>
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void show_memory_error(CPU *cpu);

void fn_2F603(CPU *cpu)
{
    fid_stub(cpu, 0x2F603, 1);
    for (int k = 0; k < 3; k++) {
        uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 * k));
        uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2 + 4 * k));
        mem_write16(cpu, seg, off, (uint16_t)fid_input());
        mem_write16(cpu, seg, (uint16_t)(off + 2), (uint16_t)fid_input());
    }
}
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_01604, 0x01604)

static jmp_buf g_exit_jmp;
void fn_0F4FE(CPU *cpu)
{
    fid_stub(cpu, 0x0F4FE, 1);
    longjmp(g_exit_jmp, 1);
}

/* fid_run(), but a side that calls fatal_exit() ends there via longjmp. */
static void run_case(void (*lifted)(CPU *), void (*cleaned)(CPU *), const CPU *start)
{
    CPU cpu[2];
    void (*fn[2])(CPU *) = { lifted, cleaned };
    fid_in_seed = fid_rand();
    for (int s = 0; s < 2; s++) {
        cpu[s] = *start;
        cpu[s].mem = fid_mem[s];
        fid_nlog[s] = 0;
        fid_side = s;
        if (setjmp(g_exit_jmp) == 0)
            fn[s](&cpu[s]);
    }
    {
        CPU a = cpu[0], b = cpu[1];
        a.mem = NULL;
        b.mem = NULL;
        if (memcmp(&a, &b, sizeof a) != 0) {
            fprintf(stderr, "case %d: CPU differs\n", fid_case);
            fid_report_cpu(&a, &b);
            exit(1);
        }
    }
    if (fid_nlog[0] != fid_nlog[1]) {
        fprintf(stderr, "case %d: event count lifted %d cleaned %d\n", fid_case, fid_nlog[0], fid_nlog[1]);
        exit(1);
    }
    for (int i = 0; i < fid_nlog[0]; i++) {
        const FidEv *x = &fid_log[0][i], *y = &fid_log[1][i];
        if (x->kind != y->kind || x->a != y->a || x->b != y->b || x->sp != y->sp) {
            fprintf(stderr, "case %d: event %d differs\n", fid_case, i);
            exit(1);
        }
    }
    if (memcmp(fid_mem[0], fid_mem[1], MEM_SIZE) != 0) {
        fprintf(stderr, "case %d: memory differs\n", fid_case);
        exit(1);
    }
    fid_case++;
}

static void fn_2E5C1_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E5C1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x70)); /* sub sp, 0x70 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E5C1_000011;   /* ja 0x0011 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E5C1_000011:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F603(cpu);                           /* call 2EE1:07F3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7430)); /* push word ds:[0x7430] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x70A8);            /* mov ax, 0x70A8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70)); /* lea ax, word ss:[bp+-0x70] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1A)); /* add sp, 0x1A */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70)); /* lea ax, word ss:[bp+-0x70] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01604(cpu);                           /* call 0000:1604 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2E5C1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (i % 3 == 0) ? 0 : fid_rand16();
        args[1] = (i % 3 == 0) ? 0 : fid_rand16();
        fid_poke16(c.ds, 0x7430, (uint16_t)(fid_rand() % 6));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x2E5C, ret_ip);
        run_case(fn_2E5C1_lifted, show_memory_error, &c);
    }
    fid_done("fn_2E5C1");
    return 0;
}
