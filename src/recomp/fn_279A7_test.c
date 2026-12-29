/*
 * Fidelity test for fn_279A7 (whatare_screen_click_handler).
 * DS = 0x2000. Far frame with two word arguments: id ss:[bp+6] and event
 * ss:[bp+8]. Event cycles through 3 and other values; id cycles through
 * 2, 6, 7 and other values. The page ds:[0x6BBC] is -1, 0, 1, 3, 4, 5 or
 * random. draw_types_page (fn_27925, near), set_icon_state (fn_0BF31) and
 * the stack check fn_031FF are recording stubs. On odd cases draw_types_page
 * and set_icon_state rewrite the page ds:[0x6BBC] sometimes (re-read after
 * the calls).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases. The lifted copy
 * includes the unreachable tail (fn_27A52 and fn_27B0F).
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

/* A callee that may change globals the body re-reads after the call. */
static void maybe_rewrite(CPU *cpu, const uint16_t *offs, int n)
{
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, offs[fid_input() % (uint32_t)n], (uint16_t)fid_input());
}

static const uint16_t re[] = { 0x6BBC };
void fn_27925(CPU *cpu) { fid_stub(cpu, 0x27925, 0); maybe_rewrite(cpu, re, 1); }
void fn_0BF31(CPU *cpu) { fid_stub(cpu, 0x0BF31, 1); maybe_rewrite(cpu, re, 1); }

void whatare_screen_click_handler(CPU *cpu);

static void fn_279A7_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_279A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_00000E;   /* ja 0x000E */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_279A7_000019;   /* je 0x0019 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_000019:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_279A7_00002D;   /* je 0x002D */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_279A7_000035;   /* je 0x0035 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_279A7_00006E;   /* je 0x006E */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_00002D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_000035:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6BBC] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0xFF7E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_279A7_000053;  /* jne 0x0053 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_279A7_000053:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
    if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_00006E:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BBC] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0xFF7E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
    if (cc_ne(cpu)) goto L_fn_279A7_00008C;  /* jne 0x008C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_279A7_00008C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
    if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_0000A7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_0000B6;   /* ja 0x00B6 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_0000B6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x587)); /* mov word ds:[0x97EB], 0x587 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x54E)); /* mov word ds:[0x97EF], 0x54E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_000173;   /* ja 0x0173 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_000173:;
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C42], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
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
    static const uint16_t ids[] = { 2, 6, 7, 0, 1, 3, 8, 0xFFFF };
    static const uint16_t pages[] = { 0xFFFF, 0, 1, 3, 4, 5 };
    fid_init(0x279A70001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = i & 1;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0xBE44, fid_rand16());
        fid_poke16(c.ds, 0x3C5C, fid_rand16());
        fid_poke16(c.ds, 0x6BBC, (i % 7) == 6 ? fid_rand16() : pages[i % 7]);
        uint16_t args[2];
        args[0] = (i % 3) == 2 ? fid_rand16() : ids[(i / 3) % 8];
        args[1] = (i % 2) ? 3 : (uint16_t)(fid_rand16() | 4);
        if ((i % 8) == 7)
            args[1] = 3;
        fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_279A7_lifted, whatare_screen_click_handler, &c);
    }
    fid_done("fn_279A7");
    return 0;
}
