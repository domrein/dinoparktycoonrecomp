/*
 * Fidelity test for fn_2CA18 (quarter_end_blocked_in_view).
 * No arguments. fn_031FF (stack check) is a recording stub.
 * Input quirk: the CS jump table at SEG_28FF:0x3A74 (9 words for view modes
 * 2..10) is populated with the real case targets (0x3A47 blocked, 0x3A4C
 * recursive check of ds:[0x3C5E], 0x3A6E allowed) and an occasional unknown
 * target to exercise the default recomp_dispatch path. When the initial view
 * maps to 0x3A4C, ds:[0x3C5E] is chosen so it does not also map to 0x3A4C
 * (avoiding infinite self-recursion).
 * Stack at 8000:F000. Full CPU (including flags), full memory image and
 * event log compared against a verbatim lifted copy.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

void quarter_end_blocked_in_view(CPU *cpu);

static void fn_2CA18_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CA18");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2CA18_00000C;   /* ja 0x000C */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2CA18_00000C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
    if (cc_a(cpu)) goto L_fn_2CA18_000046;   /* ja 0x0046 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3A74)); /* jmp word cs:[bx+0x3A74] */
      switch (_t) {
        case 0x3A47: goto L_fn_2CA18_00001F;
        case 0x3A4C: goto L_fn_2CA18_000024;
        case 0x3A6E: goto L_fn_2CA18_000046;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2CA18_00001F:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_000024:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
    if (cc_e(cpu)) goto L_fn_2CA18_00003F;   /* je 0x003F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2CA18_lifted(cpu);                           /* call 0x0000 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
    mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_00003F:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_000046:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_2CA18_000048:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3A))); /* cmp cl, byte ds:[si+0x3A] */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->ch, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x3A))); /* cmp ch, byte ss:[bp+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    recomp_dispatch(cpu, 0x2CA7, 0x5); return; /* fallthrough 0x02CA75 */
}

int main(void)
{
    fid_init(0x2CA180001ull);
    static const uint16_t jmptab[9] = {
        0x3A47, 0x3A47, 0x3A6E, 0x3A4C, 0x3A47, 0x3A6E, 0x3A47, 0x3A6E, 0x3A47
    };
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        for (int k = 0; k < 9; k++)
            fid_poke16(SEG_28FF, (uint16_t)(0x3A74 + k * 2), jmptab[k]);
        if (i % 20 == 19)
            fid_poke16(SEG_28FF, (uint16_t)(0x3A74 + (i % 9) * 2), 0x3AAA); /* default dispatch */

        uint16_t view;
        switch (i % 5) {
        case 0: view = 5; break; /* recursive check_prev case */
        case 1: view = (uint16_t)(2 + (i % 9)); break;
        case 2: view = (uint16_t)(i % 2); break; /* < 2 */
        case 3: view = (uint16_t)(11 + (i % 10)); break; /* > 10 */
        default: view = fid_rand16(); break;
        }
        uint16_t prev = (i % 4 == 0) ? 5 : (uint16_t)(i % 13);
        if (view == 5 && prev == 5 && (i & 8)) prev = 5; /* hits prev == 5 shortcut */
        else if (prev == 5 && view != 5) prev = 5;
        /* Ensure recursion terminates (only slot 5 maps to 0x3A4C, and prev == 5 returns 1 directly). */

        fid_poke16(c.ds, 0x3C5A, view);
        fid_poke16(c.ds, 0x3C5E, prev);

        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2CA18_lifted, quarter_end_blocked_in_view, &c);
    }
    fid_done("fn_2CA18");
    return 0;
}
