/*
 * Fidelity test for fn_25B79 (setup_bank_screen).
 * Stubs fn_031FF (stack check) and the callees fn_2597F (near), fn_0BB0B,
 * fn_0BCB4, fn_0B977 and fn_01B4D with recording stubs.
 * Byte ds:0xBFBA is 0 in about half the cases, else small or random.
 * Loan ds:0xBFBB and committed cash ds:0x5C3A are 0, small or random, so
 * the "Pay money to bank" hotspot is both added and skipped.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void setup_bank_screen(CPU *cpu);

void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

FID_NEAR_STUB(fn_2597F, 0x2597F)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0BCB4, 0x0BCB4)
FID_FAR_STUB(fn_0B977, 0x0B977)
FID_FAR_STUB(fn_01B4D, 0x01B4D)

static void fn_25B79_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25B79");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25AAD_0000D7;   /* ja 0x00D7 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25AAD_0000D7:;
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2597F(cpu);                           /* call 0xFED2 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
    if (cc_e(cpu)) goto L_fn_25AAD_0000F9;   /* je 0x00F9 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_25AAD_000105;                  /* jmp 0x0105 */
L_fn_25AAD_0000F9:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_25AAD_000105:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
    if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6958);            /* mov ax, 0x6958 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFBD); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFBD] */
    if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5C3C); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5C3C] */
    if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x696F);            /* mov ax, 0x696F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF2);              /* mov ax, 0xF2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC2);              /* mov ax, 0xC2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
L_fn_25AAD_000160:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0169; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA92], dx */
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static uint32_t pick(void)
{
    switch (fid_rand() % 3) {
    case 0: return 0;
    case 1: return (uint32_t)(int32_t)((int)(fid_rand() % 2001) - 1000);
    default: return ((uint32_t)fid_rand16() << 16) | fid_rand16();
    }
}

int main(void)
{
    fid_init(0x25B79001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint8_t mode = (i & 1) ? 0 : (uint8_t)((i % 4 == 0) ? 1 + fid_rand() % 7 : fid_rand());
        if ((i & 1) == 0 && mode == 0) mode = 1;
        fid_poke8(c.ds, 0xBFBA, mode);
        poke32(c.ds, 0xBFBB, pick());
        poke32(c.ds, 0x5C3A, pick());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x234B, ret_ip);
        fid_run(fn_25B79_lifted, setup_bank_screen, &c);
    }
    printf("fn_25B79: 4000 cases ok\n");
    return 0;
}
