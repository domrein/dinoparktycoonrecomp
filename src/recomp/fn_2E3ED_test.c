/*
 * Fidelity test for fn_2E3ED (monthly_loan_payment).
 * Stubs fn_031FF (stack check). The long-math helpers fn_0173E (signed
 * remainder), fn_0172F (signed quotient) and fn_0163F (32-bit multiply)
 * are replaced by recording stubs that pop their Pascal frames (retf 8)
 * and do the same arithmetic as src/recomp/longmath.c, returning a
 * scripted DX for the remainder so positive, zero and negative
 * remainders (including high word 0 with low word >= 0x8000) all occur.
 * Loan and vars 0 / 80 are swept through stock values, small values,
 * negatives and random 32-bit values.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void monthly_loan_payment(CPU *cpu);
static uint32_t arg32(CPU *cpu, uint16_t off)
{
    return (uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off)) |
           ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off + 2)) << 16);
}

/* Record the call and its four argument words, pop the far frame. */
static void enter_longmath(CPU *cpu, uint32_t addr)
{
    fid_rec(cpu, 'C', addr, cpu->sp);
    for (int k = 0; k < 4; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
}

/* fn_0173E: signed 32-bit remainder, retf 8. DX is scripted. */
void fn_0173E(CPU *cpu)
{
    int32_t a = (int32_t)arg32(cpu, 4), b = (int32_t)arg32(cpu, 8);
    enter_longmath(cpu, 0x0173E);
    int32_t r = b ? a % b : 0;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(fid_input() >> 8);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}

/* fn_0172F: signed 32-bit quotient, retf 8. */
void fn_0172F(CPU *cpu)
{
    int32_t a = (int32_t)arg32(cpu, 4), b = (int32_t)arg32(cpu, 8);
    enter_longmath(cpu, 0x0172F);
    int32_t q = (b && !(a == INT32_MIN && b == -1)) ? a / b : 0;
    cpu->ax = (uint16_t)q;
    cpu->dx = (uint16_t)((uint32_t)q >> 16);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}

/* fn_0163F: DX:AX * CX:BX -> DX:AX, retf. */
void fn_0163F(CPU *cpu)
{
    uint32_t a = ((uint32_t)cpu->dx << 16) | cpu->ax;
    uint32_t b = ((uint32_t)cpu->cx << 16) | cpu->bx;
    fid_rec(cpu, 'C', 0x0163F, a);
    fid_rec(cpu, 'a', b, cpu->sp);
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint32_t r = a * b;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
}

static void fn_2E3ED_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E3ED");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E3ED_000011;   /* ja 0x0011 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E3ED_000011:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0173E(cpu);                           /* call 0000:173E */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_l(cpu)) goto L_fn_2E3ED_000038;   /* jl 0x0038 */
    if (cc_g(cpu)) goto L_fn_2E3ED_000033;   /* jg 0x0033 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_2E3ED_000038;  /* jbe 0x0038 */
L_fn_2E3ED_000033:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_2E3ED_00003A;                  /* jmp 0x003A */
L_fn_2E3ED_000038:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2E3ED_00003A:;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142))); /* mov cx, word es:[bx+0x142] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140))); /* mov bx, word es:[bx+0x140] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static uint32_t pick(void)
{
    switch (fid_rand() % 4) {
    case 0: return (uint32_t)(int32_t)((int)(fid_rand() % 41) - 20) * 250u;
    case 1: return (uint32_t)(int32_t)((int)(fid_rand() % 20001) - 10000);
    case 2: return fid_rand16();
    default: return ((uint32_t)fid_rand16() << 16) | fid_rand16();
    }
}

int main(void)
{
    fid_init(0x2E3ED001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t vseg = 0x3000, voff = (uint16_t)(0x0100 + (fid_rand() % 0x40));
        fid_poke16(c.ds, 0xBFC7, voff);
        fid_poke16(c.ds, 0xBFC9, vseg);
        uint32_t unit = pick(), rate = pick(), loan = pick();
        if ((i % 6) == 0) { unit = 5000; rate = 165; loan = (uint32_t)((int)(fid_rand() % 30001) - 5000); }
        if ((i % 12) == 1) { unit = 5000; rate = 165; loan = 5000; }
        poke32(vseg, voff, unit);
        poke32(vseg, (uint16_t)(voff + 0x140), rate);
        poke32(c.ds, 0xBFBB, loan);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x28FF, ret_ip);
        fid_run(fn_2E3ED_lifted, monthly_loan_payment, &c);
    }
    printf("fn_2E3ED: 4000 cases ok\n");
    return 0;
}
