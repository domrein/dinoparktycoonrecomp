/*
 * Fidelity test for fn_0B40A (animate_view_flyby).
 * DS = 0x2000. fn_01B4D, fn_0DC3F, fn_0C392, fn_0DC76 and the stack check
 * fn_031FF are recording stubs. The fn_01B4D stub returns a random AX
 * (including negative values, so the signed remainder takes both signs)
 * and, on some calls, rewrites the flyby frame ds:[0x3C64], direction
 * ds:[0x3C66] and countdown ds:[0x91CF], which the function does not
 * re-read after the call but which later draws use. The fn_0DC3F stub
 * sometimes changes the frame ds:[0x3C64], which is pushed after it.
 * ds:[0x685E] (store busy) 0 in 3 of 4 cases; ds:[0x3C5A] 8, 3 or other;
 * countdown 0, 1, 2 or random; frame 0x33, 0x34, 0x35, 0x36, 0x32 or
 * random; direction random or +-1. Stack limit low or high so both stack
 * check outcomes run; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_01B4D(CPU *cpu)
{
    fid_stub(cpu, 0x01B4D, 1);
    if (cpu->bx & 1) {
        mem_write16(cpu, cpu->ds, 0x3C64, cpu->cx);
        mem_write16(cpu, cpu->ds, 0x3C66, cpu->dx);
    }
}

void fn_0DC3F(CPU *cpu)
{
    fid_stub(cpu, 0x0DC3F, 1);
    if (cpu->bx & 1)
        mem_write16(cpu, cpu->ds, 0x3C64, cpu->cx);
}

FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_0DC76, 0x0DC76)

void animate_view_flyby(CPU *cpu);

/* idiv failure path (not reachable with divisors 9 and 500). */
void recomp_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

static void fn_0B40A_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B40A");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B40A_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B40A_00000C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B40A_000016;   /* je 0x0016 */
    goto L_fn_0B40A_0000C0;                  /* jmp 0x00C0 */
L_fn_0B40A_000016:;
    cpu->si = (uint16_t)(0x89 + ((SCREEN_W - 320) >> 1)); /* mov si, 0x89 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x8); /* cmp word ds:[0x3C5A], 0x8 */
    if (cc_e(cpu)) goto L_fn_0B40A_000027;   /* je 0x0027 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x3); /* cmp word ds:[0x3C5A], 0x3 */
    if (cc_ne(cpu)) goto L_fn_0B40A_00002B;  /* jne 0x002B */
L_fn_0B40A_000027:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add si, word ds:[0x3DEE] */
L_fn_0B40A_00002B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B40A_00005C;   /* je 0x005C */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x91CF] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0B40A_00009B;  /* jne 0x009B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
    if (cc_e(cpu)) goto L_fn_0B40A_000052;   /* je 0x0052 */
    mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C66], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(0x35)); /* mov word ds:[0x3C64], 0x35 */
    goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
L_fn_0B40A_000052:;
    mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0x1)); /* mov word ds:[0x3C66], 0x1 */
    goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
    goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
L_fn_0B40A_00005C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C66)); /* mov ax, word ds:[0x3C66] */
    mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), cpu->ax))); /* add word ds:[0x3C64], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x36); /* cmp word ds:[0x3C64], 0x36 */
    if (cc_ne(cpu)) goto L_fn_0B40A_000084;  /* jne 0x0084 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0073; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x36)); /* add dx, 0x36 */
    mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(cpu->dx)); /* mov word ds:[0x3C64], dx */
    mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(0xA)); /* mov word ds:[0x91CF], 0xA */
    goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
L_fn_0B40A_000084:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
    if (cc_ne(cpu)) goto L_fn_0B40A_00009B;  /* jne 0x009B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0094; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(cpu->dx)); /* mov word ds:[0x91CF], dx */
L_fn_0B40A_00009B:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C64)); /* push word ds:[0x3C64] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C392(cpu);                           /* call 0x0F88 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
L_fn_0B40A_0000C0:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B40A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;

        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x685E, (i & 7) == 3 ? (uint16_t)(1 + (fid_rand() % 5)) : 0);
        {
            static const uint16_t scr[] = { 8, 3, 0, 1, 0xFFFF };
            fid_poke16(c.ds, 0x3C5A, scr[fid_rand() % 5]);
        }
        fid_poke16(c.ds, 0x3DEE, fid_rand16());
        {
            static const uint16_t cd[] = { 0, 1, 2, 3 };
            fid_poke16(c.ds, 0x91CF, (i & 1) ? cd[fid_rand() % 4] : fid_rand16());
        }
        {
            static const uint16_t fr[] = { 0x33, 0x34, 0x35, 0x36, 0x32, 0x37 };
            fid_poke16(c.ds, 0x3C64, (i & 3) ? fr[fid_rand() % 6] : fid_rand16());
        }
        fid_poke16(c.ds, 0x3C66, (i & 1) ? (uint16_t)((fid_rand() & 1) ? 1 : 0xFFFF) : fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF));
        fid_run(fn_0B40A_lifted, animate_view_flyby, &c);
    }
    fid_done("fn_0B40A");
    return 0;
}
