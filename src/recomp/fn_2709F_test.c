/*
 * Fidelity test for fn_2709F (picker_screen_draw_hook).
 * DS = 0x2000. BP saved, 4 bytes of locals. The page argument is not read; a
 * random word is pushed as it. ds:[0x6A08] is -1, 0, 0x64, 0x76 or random.
 * ds:[0xBB3E] is 0x13, 0x12, 0x14, -1 or random. Callees fn_0BACC, fn_0C392,
 * fn_0EEDB and the stack check fn_031FF are recording stubs. fn_0BACC returns
 * DX:AX = 0:0 on some cases, a null offset with nonzero segment on some, and
 * otherwise a far pointer into 3000:0100.. (the object words there are
 * random). fn_0BACC and fn_0C392 rewrite ds:[0xBB3E] on some cases (re-read
 * afterwards).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"


static int g_case;

void fn_0BACC(CPU *cpu)
{
    fid_stub(cpu, 0x0BACC, 1);
    switch ((g_case / 5) % 5) {
    case 0: cpu->ax = 0; cpu->dx = 0; break;
    case 1: cpu->ax = 0; cpu->dx = 0x3000; break;
    default:
        cpu->ax = (uint16_t)(0x0100 + (fid_input() & 0xFF));
        cpu->dx = 0x3000;
        break;
    }
    if ((fid_input() & 3) == 0)
        mem_write16(cpu, 0x2000, 0xBB3E, (fid_input() & 1) ? 0x13 : (uint16_t)fid_input());
}

void fn_0C392(CPU *cpu)
{
    fid_stub(cpu, 0x0C392, 1);
    if ((fid_input() & 3) == 0)
        mem_write16(cpu, 0x2000, 0xBB3E, (fid_input() & 1) ? 0x13 : (uint16_t)fid_input());
}

FID_FAR_STUB(fn_0EEDB, 0x0EEDB)

void picker_screen_draw_hook(CPU *cpu);

static void fn_2709F_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2709F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2709F_000011;   /* ja 0x0011 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2709F_000011:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6A08), 0xFFFF); /* cmp word ds:[0x6A08], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6A08)); /* push word ds:[0x6A08] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2709F_00004B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
    if (cc_ne(cpu)) goto L_fn_2709F_00006A;  /* jne 0x006A */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE2);              /* mov ax, 0xE2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE0);              /* mov ax, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EEDB(cpu);                           /* call 0D88:165B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2709F_00006A:;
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
    fid_init(0x2709F0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));

        g_case = i;
        args[0] = fid_rand16();
        for (int k = 0; k < 0x200; k++)
            fid_poke8(0x3000, (uint16_t)(0x0100 + k), (uint8_t)fid_rand());
        switch (i % 5) {
        case 0: fid_poke16(c.ds, 0x6A08, 0xFFFF); break;
        case 1: fid_poke16(c.ds, 0x6A08, 0); break;
        case 2: fid_poke16(c.ds, 0x6A08, 0x64); break;
        case 3: fid_poke16(c.ds, 0x6A08, 0x76); break;
        default: fid_poke16(c.ds, 0x6A08, fid_rand16()); break;
        }
        switch ((i / 5) % 5) {
        case 0: fid_poke16(c.ds, 0xBB3E, 0x13); break;
        case 1: fid_poke16(c.ds, 0xBB3E, 0x12); break;
        case 2: fid_poke16(c.ds, 0xBB3E, 0x14); break;
        case 3: fid_poke16(c.ds, 0xBB3E, 0xFFFF); break;
        default: fid_poke16(c.ds, 0xBB3E, fid_rand16()); break;
        }
        fid_far_frame(&c, args, 1, 0x1111, ret_ip_for(i));
        fid_run(fn_2709F_lifted, picker_screen_draw_hook, &c);
    }
    fid_done("fn_2709F");
    return 0;
}
