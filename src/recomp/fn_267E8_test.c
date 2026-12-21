/*
 * Fidelity test for fade_palette_fully (fn_267E8).
 * Near (SEG_2619:0658), repeats step_palette_toward until the palette reaches
 * the target, optionally waiting -step BIOS ticks after each step.
 * fn_031FF and step_palette_toward (fn_26707) are recording stubs.
 * Stub quirks: the fn_26707 stub returns AX 0 (fade done) on about 1 call in 3,
 * else 1..3, so the outer loop ends; the update_cursor (fn_06C43) stub advances
 * the BIOS timer ds:[0x25A]:[0x258] by 0, 0x400, 0x800 or 0xC00 ticks so the wait loop ends.
 * The step argument is negative, 0, positive or random.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static void stub_26707(CPU *cpu)
{
    fid_stub(cpu, 0x26707, 1);
    cpu->ax = (cpu->ax % 3 == 0) ? 0 : (uint16_t)(1 + cpu->ax % 3);
}
void step_palette_toward(CPU *cpu) { stub_26707(cpu); }
static void stub_06C43(CPU *cpu)
{
    fid_stub(cpu, 0x06C43, 1);
    uint16_t lo = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258) + (cpu->ax % 4) * 0x400);
    uint16_t hi = mem_read16(cpu, cpu->ds, 0x25A);
    if (lo < (uint16_t)((cpu->ax % 4) * 0x400)) hi++;
    mem_write16(cpu, cpu->ds, 0x258, lo);
    mem_write16(cpu, cpu->ds, 0x25A, hi);
}
void update_cursor(CPU *cpu) { stub_06C43(cpu); }
void fn_26707(CPU *cpu) { stub_26707(cpu); }
void fn_06C43(CPU *cpu) { stub_06C43(cpu); }

void fade_palette_fully(CPU *cpu);
static void fn_267E8_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_267E8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov di, word ss:[bp+0x12] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_267E8_000016;   /* ja 0x0016 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_267E8_000016:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ge(cpu)) goto L_fn_267E8_000025;  /* jge 0x0025 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    goto L_fn_267E8_000027;                  /* jmp 0x0027 */
L_fn_267E8_000025:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_267E8_000027:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
L_fn_267E8_00002C:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26707(cpu);                           /* call 0xFF1F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_267E8_000082;   /* je 0x0082 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x6], cx */
    goto L_fn_267E8_00006E;                  /* jmp 0x006E */
L_fn_267E8_000069:;
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
L_fn_267E8_00006E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_267E8_000069;   /* jg 0x0069 */
    if (cc_ne(cpu)) goto L_fn_267E8_000082;  /* jne 0x0082 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_267E8_000069;   /* ja 0x0069 */
L_fn_267E8_000082:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_267E8_00002C;  /* jne 0x002C */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x267E80001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        static const uint16_t steps[] = { 1, 2, 0, 0xFFFF, 0xFFFE, 0xFFF0, 0x8000, 0x7FFF };
        uint16_t step = (i % 5 == 4) ? fid_rand16() : steps[i % 8];
        uint16_t args[7] = { 0x9DBF, 0x2000, 0x9ABF, 0x2000, 0x140, 0xC8, step };
        for (int k = 0; k < 6; k++) if (i % 7 == 6) args[k] = fid_rand16();
        fid_poke16(c.ds, 0x258, (i % 3 == 0) ? 0xFFFE : fid_rand16());
        fid_poke16(c.ds, 0x25A, (i % 3 == 0) ? 0x0001 : fid_rand16());
        fid_far_frame(&c, args, 7, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_267E8_lifted, fade_palette_fully, &c);
    }
    fid_done("fn_267E8");
    return 0;
}
