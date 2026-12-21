/*
 * Fidelity test for wait_key_blink_cursor (fn_13916).
 * Far routine, three word arguments. fn_031FF (stack check), fn_0FA1E
 * (draw cursor bar), fn_02B85 (kbhit) and read_key_extended (fn_138F1) are
 * recording stubs.
 * Stub quirk: to avoid an infinite polling loop while still exercising
 * multiple iterations, blinking, and non-blink iterations, fn_02B85 advances
 * the 32-bit timer ds:[0x25A]:ds:[0x258] by 0..15 ticks (from fid_input) and
 * returns 0 on 1 of 2 calls; fn_138F1 returns 0xFFFF on 1 of 4 calls else a
 * non-0xFFFF key code. Stack is at 8000:F000. Full CPU (including flags),
 * full memory image and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void wait_key_blink_cursor(CPU *cpu);

FID_FAR_STUB(fn_0FA1E, 0x0FA1E)

void fn_02B85(CPU *cpu)
{
    fid_stub(cpu, 0x02B85, 1);
    uint32_t step = fid_input();
    uint32_t lo = (uint32_t)mem_read16(cpu, cpu->ds, 0x258) + (step & 0xF);
    uint16_t hi = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A) + (lo >> 16));
    mem_write16(cpu, cpu->ds, 0x258, (uint16_t)lo);
    mem_write16(cpu, cpu->ds, 0x25A, hi);
    if ((step & 0x10) != 0)
        cpu->ax = 0;
    else if (cpu->ax == 0)
        cpu->ax = 1;
}

void fn_138F1(CPU *cpu)
{
    fid_stub(cpu, 0x138F1, 1);
    uint32_t r = fid_input();
    if ((r & 3) == 0)
        cpu->ax = 0xFFFF;
    else if (cpu->ax == 0xFFFF)
        cpu->ax = 0x001B;
}
void read_key_extended(CPU *cpu) { fn_138F1(cpu); }

static void fn_13916_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13916");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13916_000013;   /* ja 0x0013 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13916_000013:;
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_13916_000089;                  /* jmp 0x0089 */
L_fn_13916_000027:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
    if (cc_g(cpu)) goto L_fn_13916_00007A;   /* jg 0x007A */
    if (cc_ne(cpu)) goto L_fn_13916_00003B;  /* jne 0x003B */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
    if (cc_a(cpu)) goto L_fn_13916_00007A;   /* ja 0x007A */
L_fn_13916_00003B:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_13916_000043;   /* je 0x0043 */
    cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
    goto L_fn_13916_000045;                  /* jmp 0x0045 */
L_fn_13916_000043:;
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
L_fn_13916_000045:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x9)); /* add dx, 0x9 */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x0, 16)); /* adc ax, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_13916_00007A:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02B85(cpu);                           /* call 0000:2B85 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_13916_000089;   /* je 0x0089 */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_138F1(cpu);                           /* call 0xFFDB */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_13916_000089:;
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_13916_000027;   /* je 0x0027 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x13916001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x258, (i % 7) == 0 ? (uint16_t)(0xFFF0 + (fid_rand() & 0xF)) : fid_rand16());
        fid_poke16(c.ds, 0x25A, fid_rand16());
        uint16_t args[3] = { fid_rand16(), fid_rand16(), fid_rand16() };
        fid_far_frame(&c, args, 3, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_13916_lifted, wait_key_blink_cursor, &c);
    }
    fid_done("fn_13916");
    return 0;
}
