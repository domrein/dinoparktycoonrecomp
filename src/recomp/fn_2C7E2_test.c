/*
 * Fidelity test for fn_2C7E2 (shift_ledger_entries).
 * DS = 0x2000. Frame with three word arguments: ledger offset/segment and
 * entry size; half the cases use the (CS, 0xFFFF) frame of its near caller.
 * The ledger is DS:0x4000 and the size is 1..0x30 (bounded).
 * fn_04FB8 (copy) and fn_05000 (memset) and the stack check fn_031FF are
 * recording stubs that perform the copy / fill on the memory they are given
 * (bounded to 0x40 bytes), so the shifted ledger is compared.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

/* fn_04FB8(dst off, dst seg, src off, src seg, count) */
void fn_04FB8(CPU *cpu)
{
    uint16_t doff = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t dseg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t soff = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t sseg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t cnt = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    fid_stub(cpu, 0x04FB8, 1);
    for (uint16_t k = 0; k < cnt && k < 0x40; k++)
        mem_write8(cpu, dseg, (uint16_t)(doff + k), mem_read8(cpu, sseg, (uint16_t)(soff + k)));
}

void fn_05000(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t val = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t cnt = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    fid_stub(cpu, 0x05000, 1);
    for (uint16_t k = 0; k < cnt && k < 0x40; k++)
        mem_write8(cpu, seg, (uint16_t)(off + k), (uint8_t)val);
}

void shift_ledger_entries(CPU *cpu);

static void fn_2C7E2_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C7E2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C7E2_000016;   /* ja 0x0016 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C7E2_000016:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    cpu->di = (uint16_t)(0x4);               /* mov di, 0x4 */
    goto L_fn_2C7E2_00004B;                  /* jmp 0x004B */
L_fn_2C7E2_00002F:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* sub word ss:[bp+-0x4], si */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_2C7E2_00004B:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_2C7E2_00002F;   /* jg 0x002F */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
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

/* Stack limit: low (call fn_031FF) or high (no stack check call). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x2C7E20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        for (uint16_t k = 0; k < 0x200; k++)
            fid_poke8(0x2000, (uint16_t)(0x3F00 + k), (uint8_t)fid_rand16());
        uint16_t args[3];
        args[0] = 0x4000;
        args[1] = 0x2000;
        args[2] = (uint16_t)(1 + i % 0x30);
        if (i & 1)
            fid_far_frame(&c, args, 3, 0x28FF, 0xFFFF);
        else
            fid_far_frame(&c, args, 3, 0x1111, ret_ip_for(i));
        fid_run(fn_2C7E2_lifted, shift_ledger_entries, &c);
    }
    fid_done("fn_2C7E2");
    return 0;
}
