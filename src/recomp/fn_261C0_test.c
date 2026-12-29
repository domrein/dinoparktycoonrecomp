/*
 * Fidelity test for fn_261C0 (picture_screen_click_handler).
 * DS = 0x2000. Two word arguments: id ss:[bp+6] (2, 6, 7, other or
 * random) and event ss:[bp+8] (3 in most cases, else other). Key
 * ds:[0x9AB3] is 0x1C or not. ds:[0xBE58] (picture index) and ds:[0xBE56]
 * (count) are small values chosen around each other, or random, so the
 * first/last picture edges are hit. set_icon_state (fn_0BF31) and
 * redraw_picture_block (fn_262B0, push cs / near call) are recording
 * stubs; fn_262B0 sometimes rewrites ds:[0xBE58], which is read again
 * after the call. Stack check fn_031FF stubbed. Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0BF31, 0x0BF31)
static int g_mutate;

/* redraw_picture_block does not change ds:[0xBE58] in the game, but the
 * stub sometimes does, so the reads after the call see fresh values. */
void fn_262B0(CPU *cpu)
{
    fid_stub(cpu, 0x262B0, 1);
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0xBE58, (uint16_t)(fid_input() % 4));
}

void picture_screen_click_handler(CPU *cpu);

static void fn_261C0_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_261C0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_261C0_000012;   /* ja 0x0012 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_261C0_000012:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1C); /* cmp word ds:[0x9AB3], 0x1C */
    if (cc_ne(cpu)) goto L_fn_261C0_000022;  /* jne 0x0022 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
L_fn_261C0_000022:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_261C0_00002B;   /* je 0x002B */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
L_fn_261C0_00002B:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_261C0_00003F;   /* je 0x003F */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_261C0_000048;   /* je 0x0048 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_261C0_000089;   /* je 0x0089 */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
L_fn_261C0_00003F:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
L_fn_261C0_000048:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
    if (cc_e(cpu)) goto L_fn_261C0_0000CB;   /* je 0x00CB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
    if (cc_ne(cpu)) goto L_fn_261C0_000069;  /* jne 0x0069 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_261C0_000069:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBE58] */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_262B0(cpu);                           /* call 0x00F0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
    if (cc_ne(cpu)) goto L_fn_261C0_0000CB;  /* jne 0x00CB */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
L_fn_261C0_000089:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
    if (cc_le(cpu)) goto L_fn_261C0_0000CB;  /* jle 0x00CB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
    if (cc_ne(cpu)) goto L_fn_261C0_0000AA;  /* jne 0x00AA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_261C0_0000AA:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_262B0(cpu);                           /* call 0x00F0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
    if (cc_ne(cpu)) goto L_fn_261C0_0000CB;  /* jne 0x00CB */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
L_fn_261C0_0000CB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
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
    CPU c;
    fid_init(0x261C0001ull);
    for (int i = 0; i < 4000; i++) {
        c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        static const uint16_t ids[] = { 2, 6, 7, 1, 3, 0 };
        uint16_t args[2];
        args[0] = (i % 7 == 6) ? fid_rand16() : ids[i % 6];
        args[1] = (i % 5 == 4) ? (uint16_t)(fid_rand() % 6) : 3;
        fid_poke16(c.ds, 0x9AB3, (i % 3 == 0) ? 0x1C : (uint16_t)(fid_rand() % 0x40));
        if (i % 6 == 5) {
            fid_poke16(c.ds, 0xBE58, fid_rand16());
            fid_poke16(c.ds, 0xBE56, fid_rand16());
        } else {
            uint16_t cnt = (uint16_t)(1 + fid_rand() % 9);
            fid_poke16(c.ds, 0xBE56, cnt);
            fid_poke16(c.ds, 0xBE58, (uint16_t)(fid_rand() % (cnt + 2)));
        }
        g_mutate = (i % 2);
        fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_261C0_lifted, picture_screen_click_handler, &c);
    }
    fid_done("fn_261C0");
    return 0;
}
