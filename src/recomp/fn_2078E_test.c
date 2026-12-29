/*
 * Fidelity test for fn_2078E (picture_view_click_handler).
 * DS = 0x2000. Two word arguments: hotspot id ss:[bp+6] and event ss:[bp+8].
 * The event is 3 (click) in half the cases, otherwise 0, 1, 2, 4 or random.
 * The id is 2, 0x64 or random. ds:[0xBB02] is 0, 1, 3 or random; ds:[0x6230],
 * ds:[0x3C5C], mouse x/y random. Callees fn_0BA53, fn_06A12, fn_071EF and the
 * stack check fn_031FF are recording stubs. fn_0BA53 and fn_06A12 rewrite
 * ds:[0xBB02] on some cases, which is read again after the calls.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

static void maybe_change_coins(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0xBB02, (uint16_t)(fid_input() % 3));
}

void fn_0BA53(CPU *cpu)
{
    fid_stub(cpu, 0x0BA53, 1);
    maybe_change_coins(cpu);
}

void fn_06A12(CPU *cpu)
{
    fid_stub(cpu, 0x06A12, 1);
    maybe_change_coins(cpu);
}

FID_FAR_STUB(fn_071EF, 0x071EF)

void picture_view_click_handler(CPU *cpu);

static void fn_2078E_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_2078E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_0001ED;   /* ja 0x01ED */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_0001ED:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_ne(cpu)) goto L_fn_205B0_00024A;  /* jne 0x024A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_205B0_000204;   /* je 0x0204 */
    flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
    if (cc_e(cpu)) goto L_fn_205B0_00020C;   /* je 0x020C */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_000204:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00020C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_00024A;   /* je 0x024A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB02] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6230, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6230), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6230] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x4)); /* mov word ds:[0x622E], 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    mem_write16(cpu, cpu->ds, 0xBB06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB06], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    mem_write16(cpu, cpu->ds, 0xBB04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB04], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00024A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_000262;   /* je 0x0262 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_205B0_000262:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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
    fid_init(0x2078E0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = (i & 1);
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        switch (i % 4) {
        case 0: args[0] = 2; break;
        case 1: args[0] = 0x64; break;
        case 2: args[0] = (i & 8) ? 0x63 : 0x65; break;
        default: args[0] = fid_rand16(); break;
        }
        switch ((i / 4) % 4) {
        case 0: case 1: args[1] = 3; break;
        case 2: args[1] = (uint16_t)(i % 3); break;
        default: args[1] = fid_rand16(); break;
        }
        switch (i % 5) {
        case 0: fid_poke16(c.ds, 0xBB02, 0); break;
        case 1: fid_poke16(c.ds, 0xBB02, 1); break;
        case 2: fid_poke16(c.ds, 0xBB02, 3); break;
        default: fid_poke16(c.ds, 0xBB02, fid_rand16()); break;
        }
        fid_poke16(c.ds, 0x6230, fid_rand16());
        fid_poke16(c.ds, 0x3C5C, fid_rand16());
        fid_poke16(c.ds, 0x7BBA, fid_rand16());
        fid_poke16(c.ds, 0x7BBC, fid_rand16());
        fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_2078E_lifted, picture_view_click_handler, &c);
    }
    fid_done("fn_2078E");
    return 0;
}
