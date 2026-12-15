/*
 * Fidelity test for fn_0B299. The lifted body is copied verbatim as
 * fn_0B299_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. fn_07BA2 is stubbed to return a non-zero code a scripted number of
 * times (0..5) and then 0; fn_071BA and fn_0765B record their argument
 * words and SP and set AX to a scripted value. Every stub pops its far
 * frame like its retf. Full CPU, full memory and the event log are
 * compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_0B299_lifted

static int g_keys[2];   /* per run: fid_side 0 = lifted, 1 = cleaned */

void fn_07BA2(CPU *cpu)
{
    cpu->ax = (g_keys[fid_side]-- > 0) ? (uint16_t)(fid_input() | 1) : 0;
    fid_rec(cpu, 'C', 0x07BA2, cpu->ax);
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void rec_args(CPU *cpu, uint32_t tag, int n)
{
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    cpu->ax = (uint16_t)fid_input();
    cpu->flags = (uint16_t)((cpu->flags & ~FLAG_ZF) | ((cpu->ax & 4) ? FLAG_ZF : 0));
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_071BA(CPU *cpu) { rec_args(cpu, 0x071BA, 2); }
void fn_0765B(CPU *cpu) { rec_args(cpu, 0x0765B, 4); }

static void fn_0B299_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B299");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B299_00000D;   /* ja 0x000D */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    goto L_fn_0B299_00000D;                  /* jmp 0x000D */
L_fn_0B299_00000D:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0B299_00000D;  /* jne 0x000D */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071BA(cpu);                           /* call 0693:088A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0765B(cpu);                           /* call 0693:0D2B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B299);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        int keys = i % 6;
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp + 1 + fid_rand() % 50) : (uint16_t)(c.sp - fid_rand() % 50));
        g_keys[0] = g_keys[1] = keys;       /* both runs see the same key count */
        fid_run(fn_0B299_lifted, CLEANED, &c);
    }
    fid_done("fn_0B299");
    return 0;
}
