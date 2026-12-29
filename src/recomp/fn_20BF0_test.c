/*
 * Fidelity test for fn_20BF0 (draw_report_year_buttons).
 * DS = 0x2000. No arguments. Frame of 6 bytes, SI and DI saved.
 * ds:[0xCCFE] and ds:[0x6FCB] are 0 or nonzero; ds:[0xCCFC] (year count) is
 * -1, 0, 1, 2, 3, 4, 5, 8 or random small, so the loop runs 0..5 times.
 * Callees fn_10F4A, fn_0B977, fn_20ADE and the stack check fn_031FF are
 * recording stubs. fn_0B977 and fn_20ADE rewrite ds:[0xCCFC] on some cases
 * (re-read by the loop test). Stack limit low or high; return IP 0xFFFF, 0
 * and a real IP. Stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy
 * across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

static void maybe_change_year(CPU *cpu)
{
    if (g_mutate && (fid_input() & 3) == 0)
        mem_write16(cpu, 0x2000, 0xCCFC, (uint16_t)((fid_input() % 8) - 1));
}

void fn_0B977(CPU *cpu)
{
    fid_stub(cpu, 0x0B977, 1);
    maybe_change_year(cpu);
}

void fn_20ADE(CPU *cpu)
{
    fid_stub(cpu, 0x20ADE, 1);
    maybe_change_year(cpu);
}

FID_FAR_STUB(fn_10F4A, 0x10F4A)

void draw_report_year_buttons(CPU *cpu);

static void fn_20BF0_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20BF0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_20BF0_000013;   /* ja 0x0013 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_20BF0_000013:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x24A)); /* mov word ss:[bp+-0x2], 0x24A */
    cpu->di = (uint16_t)(0x2D);              /* mov di, 0x2D */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x21)); /* mov word ss:[bp+-0x4], 0x21 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x0); /* cmp word ds:[0xCCFE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_20BF0_000039;  /* jne 0x0039 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x0); /* cmp word ds:[0x6FCB], 0x0 */
    if (cc_e(cpu)) goto L_fn_20BF0_00003D;   /* je 0x003D */
L_fn_20BF0_000039:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_20BF0_000040;                  /* jmp 0x0040 */
L_fn_20BF0_00003D:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_20BF0_000040:;
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_20BF0_000077;                  /* jmp 0x0077 */
L_fn_20BF0_000044:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6542);            /* mov ax, 0x6542 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFB)); /* add ax, 0xFB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20ADE(cpu);                           /* call 0xFEEE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20BF0_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x4); /* cmp word ds:[0xCCFC], 0x4 */
    if (cc_ge(cpu)) goto L_fn_20BF0_000083;  /* jge 0x0083 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    goto L_fn_20BF0_000086;                  /* jmp 0x0086 */
L_fn_20BF0_000083:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
L_fn_20BF0_000086:;
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_20BF0_000044;  /* jge 0x0044 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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

int main(void)
{
    fid_init(0x20BF00001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = (i & 1);
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0xCCFE, (i & 2) ? 0 : (uint16_t)(1 + (fid_rand() % 5)));
        fid_poke16(c.ds, 0x6FCB, (i & 4) ? 0 : (uint16_t)(fid_rand() & 1));
        switch (i % 9) {
        case 0: fid_poke16(c.ds, 0xCCFC, 0xFFFF); break;
        case 1: fid_poke16(c.ds, 0xCCFC, 0); break;
        case 2: fid_poke16(c.ds, 0xCCFC, 1); break;
        case 3: fid_poke16(c.ds, 0xCCFC, 2); break;
        case 4: fid_poke16(c.ds, 0xCCFC, 3); break;
        case 5: fid_poke16(c.ds, 0xCCFC, 4); break;
        case 6: fid_poke16(c.ds, 0xCCFC, 5); break;
        case 7: fid_poke16(c.ds, 0xCCFC, 8); break;
        default: fid_poke16(c.ds, 0xCCFC, (uint16_t)(fid_rand() % 6)); break;
        }
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_20BF0_lifted, draw_report_year_buttons, &c);
    }
    fid_done("fn_20BF0");
    return 0;
}
