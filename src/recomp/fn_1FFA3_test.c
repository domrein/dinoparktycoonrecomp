/*
 * Fidelity test for fn_1FFA3. The lifted body is copied verbatim as
 * fn_1FFA3_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. fn_01B4D (rand) returns scripted values (any 16-bit value,
 * negative included); fn_1FF1C, fn_0C392 and fn_08C17 record their SP
 * and argument words, set AX to a scripted value and pop their frame.
 * The state, countdown (often 1 so every transition fires), position,
 * velocity, target, DG_ANIM and dirty-map byte are randomised. Full CPU,
 * full memory and the event log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_1FFA3_lifted

static void rec_args(CPU *cpu, uint32_t tag, int n)
{
    fid_rec(cpu, 'S', tag, cpu->sp);
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    cpu->ax = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_01B4D(CPU *cpu)
{
    uint16_t v = (uint16_t)fid_input();
    fid_rec(cpu, 'S', 0x01B4D, cpu->sp);
    cpu->ax = (v & 0x100) ? v : (uint16_t)(v & 0x7FFF);
    cpu->dx = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}
/* Unreachable here (divisors 2..100 of a sign-extended word); recorded if it ever fires. */
void catz_div0(const char *kind) { static CPU z; (void)kind; fid_rec(&z, 'Z', 0xD1F0, 0); }

void fn_1FF1C(CPU *cpu) { rec_args(cpu, 0x1FF1C, 0); }
void fn_0C392(CPU *cpu) { rec_args(cpu, 0x0C392, 5); }
void fn_08C17(CPU *cpu) { rec_args(cpu, 0x08C17, 0); }

static uint16_t small(int i, int range)
{
    return (i % 9 == 0) ? fid_rand16() : (uint16_t)((int)(fid_rand() % (2 * range + 1)) - range);
}

static void fn_1FFA3_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FFA3");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1FFA3_00000C;   /* ja 0x000C */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1FFA3_00000C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1FFA3_000018;  /* jne 0x0018 */
    goto L_fn_1FFA3_000243;                  /* jmp 0x0243 */
L_fn_1FFA3_000018:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
    if (cc_e(cpu)) goto L_fn_1FFA3_000022;   /* je 0x0022 */
    goto L_fn_1FFA3_0000E2;                  /* jmp 0x00E2 */
L_fn_1FFA3_000022:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
    if (cc_e(cpu)) goto L_fn_1FFA3_000030;   /* je 0x0030 */
    goto L_fn_1FFA3_000243;                  /* jmp 0x0243 */
L_fn_1FFA3_000030:;
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x003F; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0E], dx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x004E; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0C], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA04], ax */
    mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA02], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0065; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA06], dx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0077; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA08], dx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0089; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_1FFA3_000099;   /* je 0x0099 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov ax, word ds:[0xBA0E] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0E], ax */
    goto L_fn_1FFA3_0000A7;                  /* jmp 0x00A7 */
L_fn_1FFA3_000099:;
    mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x140))); /* add word ds:[0xBA0E], 0x140 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA06)); /* mov ax, word ds:[0xBA06] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
L_fn_1FFA3_0000A7:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00B0; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_1FFA3_0000C0;   /* je 0x00C0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov ax, word ds:[0xBA0C] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0C], ax */
    goto L_fn_1FFA3_0000CE;                  /* jmp 0x00CE */
L_fn_1FFA3_0000C0:;
    mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xC8))); /* add word ds:[0xBA0C], 0xC8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA08)); /* mov ax, word ds:[0xBA08] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
L_fn_1FFA3_0000CE:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00D7; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FF1C(cpu);                           /* call 0xFF79 */
L_fn_1FFA3_0000E2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x2); /* cmp word ds:[0x5EE7], 0x2 */
    if (cc_ne(cpu)) goto L_fn_1FFA3_000134;  /* jne 0x0134 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1FFA3_000110;  /* jne 0x0110 */
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0103; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FF1C(cpu);                           /* call 0xFF79 */
    goto L_fn_1FFA3_000134;                  /* jmp 0x0134 */
L_fn_1FFA3_000110:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C)); /* push word ds:[0xBA0C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E)); /* push word ds:[0xBA0E] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1FFA3_000134:;
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FF1C(cpu);                           /* call 0xFF79 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
    mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), cpu->ax))); /* add word ds:[0xBA0E], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
    mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), cpu->ax))); /* add word ds:[0xBA0C], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1FFA3_000183;                  /* jmp 0x0183 */
L_fn_1FFA3_00014A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
    if (cc_le(cpu)) goto L_fn_1FFA3_000159;  /* jle 0x0159 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA02] */
    goto L_fn_1FFA3_000166;                  /* jmp 0x0166 */
L_fn_1FFA3_000159:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
    if (cc_ge(cpu)) goto L_fn_1FFA3_000166;  /* jge 0x0166 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA02] */
L_fn_1FFA3_000166:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
    if (cc_le(cpu)) goto L_fn_1FFA3_000175;  /* jle 0x0175 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA04] */
    goto L_fn_1FFA3_000182;                  /* jmp 0x0182 */
L_fn_1FFA3_000175:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
    if (cc_ge(cpu)) goto L_fn_1FFA3_000182;  /* jge 0x0182 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA04] */
L_fn_1FFA3_000182:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1FFA3_000183:;
    flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1FFA3_00014A;   /* jl 0x014A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
    if (cc_ne(cpu)) goto L_fn_1FFA3_0001A4;  /* jne 0x01A4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x019A; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
L_fn_1FFA3_0001A4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
    if (cc_ne(cpu)) goto L_fn_1FFA3_0001C0;  /* jne 0x01C0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x01B6; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
L_fn_1FFA3_0001C0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x154); /* cmp word ds:[0xBA0E], 0x154 */
    if (cc_g(cpu)) goto L_fn_1FFA3_0001DE;   /* jg 0x01DE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0xFFEC); /* cmp word ds:[0xBA0E], 0xFFEC */
    if (cc_l(cpu)) goto L_fn_1FFA3_0001DE;   /* jl 0x01DE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xDC); /* cmp word ds:[0xBA0C], 0xDC */
    if (cc_g(cpu)) goto L_fn_1FFA3_0001DE;   /* jg 0x01DE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xFFEC); /* cmp word ds:[0xBA0C], 0xFFEC */
    if (cc_ge(cpu)) goto L_fn_1FFA3_0001FB;  /* jge 0x01FB */
L_fn_1FFA3_0001DE:;
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x01ED; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1FFA3_0001FB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C)); /* push word ds:[0xBA0C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E)); /* push word ds:[0xBA0E] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1FFA3_000243;  /* jne 0x0243 */
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x2)); /* mov word ds:[0x5EE7], 0x2 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x023C; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
L_fn_1FFA3_000243:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1FFA3);
    for (int i = 0; i < 6000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp - 2 + 1 + fid_rand() % 50) : (uint16_t)(c.sp - 2 - fid_rand() % 50));
        fid_poke8(c.ds, 0x3DFE, (i % 11 == 0) ? 0 : (uint8_t)(fid_rand() | 1));
        fid_poke16(c.ds, 0x5EE7, (i % 13 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 3));
        fid_poke16(c.ds, 0x5EDD, (i % 3 == 0) ? 1 : (i % 3 == 1) ? (uint16_t)(fid_rand() % 4) : fid_rand16());
        fid_poke16(c.ds, 0xBA0E, (i % 4 == 0) ? (uint16_t)(0x154 - 3 + fid_rand() % 7) : (i % 4 == 1) ? (uint16_t)(0xFFEC - 3 + fid_rand() % 7) : small(i, 400));
        fid_poke16(c.ds, 0xBA0C, (i % 5 == 0) ? (uint16_t)(0xDC - 3 + fid_rand() % 7) : (i % 5 == 1) ? (uint16_t)(0xFFEC - 3 + fid_rand() % 7) : small(i, 260));
        fid_poke16(c.ds, 0xBA02, small(i, 21));
        fid_poke16(c.ds, 0xBA04, small(i, 21));
        fid_poke16(c.ds, 0xBA06, small(i, 21));
        fid_poke16(c.ds, 0xBA08, small(i, 21));
        fid_poke8(c.ds, 0x4292, (i % 2) ? 0 : (uint8_t)fid_rand());
        fid_run(fn_1FFA3_lifted, CLEANED, &c);
    }
    fid_done("fn_1FFA3");
    return 0;
}
