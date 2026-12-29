/*
 * Fidelity test for fn_19509 (run_exit_sequence).
 * DS = 0x2000. No arguments, no frame. Every callee and the stack check
 * fn_031FF are recording stubs. fn_0C2C3 rewrites byte ds:[0x4292] on some
 * cases (read again for the second call); fn_07A43 returns 0 half the time
 * and rewrites ds:[0x3F60] on some cases (read for ds:[0x3F60] - 1).
 * The enhancements switch is stubbed: settings_enhanced() returns 0 or 1
 * by case and dino_quit() counts the quit and jumps back out of the run with
 * longjmp (in the game it does not return). Byte ds:[0x4292] 0, 1 or random. Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"
#include <setjmp.h>

static int g_mutate;

/* Rewrites the dirty-map byte ds:[0x4292], which the preamble reads again
 * for its second fn_0C2C3 call. */
void fn_0C2C3(CPU *cpu)
{
    fid_stub(cpu, 0x0C2C3, 1);
    if (g_mutate)
        mem_write8(cpu, 0x2000, 0x4292, (uint8_t)(fid_input() & 1));
}

/* Rewrites ds:[0x3F60], read again for the later ds:[0x3F60] - 1. */
static void mutate_3f60(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0x3F60, (uint16_t)fid_input());
}

static int g_enhanced;

int settings_enhanced(void) { return g_enhanced; }
int g_quits;
/* dino_quit() does not return in the game, and the compiler treats it as
 * _Noreturn, so the stub counts the quit and jumps back out of the run
 * instead of returning. */
static jmp_buf g_quit_jmp;
void dino_quit(void)
{
    g_quits++;
    longjmp(g_quit_jmp, 1);
}

FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_08A72, 0x08A72)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0B354, 0x0B354)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)
FID_FAR_STUB(fn_0CC2C, 0x0CC2C)
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)
FID_FAR_STUB(fn_17E58, 0x17E58)
FID_FAR_STUB(fn_180AF, 0x180AF)

void fn_0B73A(CPU *cpu)
{
    fid_stub(cpu, 0x0B73A, 1);
}

void fn_07A43(CPU *cpu)
{
    fid_stub(cpu, 0x07A43, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
    mutate_3f60(cpu);
}

void run_exit_sequence(CPU *cpu);

static void fn_19509_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_19509");
    /* State 0x13, Exit to DOS. What follows replays the MECC card (fn_17E58)
     * and the Manley card (fn_180AF) and only then reaches INT 21h AH=4C.
     * Skipping that replay is the enhancements switch. Off plays the cards
     * and then terminates, which is what the game did. */
    { extern int settings_enhanced(void);
      if (settings_enhanced()) dino_quit(); }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19509_00000B;   /* ja 0x000B */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19509_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x15CC)); /* mov word ds:[0x97E3], 0x15CC */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x157E)); /* mov word ds:[0x97EB], 0x157E */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x1558)); /* mov word ds:[0x97EF], 0x1558 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A43(cpu);                           /* call 0693:1113 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_19509_0000C2;   /* je 0x00C2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_19509_0000C2:;
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08A72(cpu);                           /* call 0862:0452 */
    push16(cpu, SEG_17E5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_17E58(cpu);                           /* call 0xE94F */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_17E5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_180AF(cpu);                           /* call 0xEBA6 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CC2C(cpu);                           /* call 0C6A:058C */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

/* fid_run(), but a side that calls dino_quit() ends there via longjmp. */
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
        if (setjmp(g_quit_jmp) == 0)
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

int main(void)
{
    fid_init(0x195090001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke8(c.ds, 0x4292, (i % 3) == 2 ? (uint8_t)fid_rand16() : (uint8_t)(i % 3));
        fid_poke16(c.ds, 0x3F60, fid_rand16());
        g_mutate = (i & 3) != 0;
        g_enhanced = (i & 4) != 0;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        run_case(fn_19509_lifted, run_exit_sequence, &c);
    }
    fid_done("fn_19509");
    return 0;
}
