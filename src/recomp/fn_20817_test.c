/*
 * Fidelity test for fn_20817 (enter_picture_view_screen).
 * DS = 0x2000. No arguments. SI saved. Hotspot count ds:[0x617C] is 0, 1, 2,
 * 3, 5 or a small random value (bounded so the loop stays short); the
 * 16-byte records at ds:0x616C are random. ds:[0x6230] is -1, 0, 1, 2, 3, 4
 * or random, compared signed with the 3 stored in ds:[0xBB02].
 * Callees fn_0BB0B, fn_0B977, fn_0BCB4, fn_0BA53, fn_01B4D, fn_20345,
 * fn_08F75, fn_08DB7 and the stack check fn_031FF are recording stubs.
 * fn_0B977 rewrites ds:[0x617C] on some cases (re-read by the loop test);
 * fn_20345 rewrites ds:[0x6230] on some cases (read after it).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

static int g_mutate;

void fn_0B977(CPU *cpu)
{
    fid_stub(cpu, 0x0B977, 1);
    if (g_mutate && (fid_input() & 3) == 0)
        mem_write16(cpu, 0x2000, 0x617C, (uint16_t)(fid_input() % 6));
}

void fn_20345(CPU *cpu)
{
    fid_stub(cpu, 0x20345, 1);
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0x6230, (uint16_t)((fid_input() % 7) - 1));
}

FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0BCB4, 0x0BCB4)
FID_FAR_STUB(fn_0BA53, 0x0BA53)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_08DB7, 0x08DB7)

void enter_picture_view_screen(CPU *cpu);

static void fn_20817_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_20817");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_000273;   /* ja 0x0273 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_000273:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_205B0_0002C1;                  /* jmp 0x02C1 */
L_fn_205B0_000282:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6178))); /* push word ds:[bx+0x6178] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6176))); /* push word ds:[bx+0x6176] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6174))); /* push word ds:[bx+0x6174] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6172))); /* push word ds:[bx+0x6172] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6170))); /* push word ds:[bx+0x6170] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616E))); /* push word ds:[bx+0x616E] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616C))); /* push word ds:[bx+0x616C] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_205B0_0002C1:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x617C)); /* cmp si, word ds:[0x617C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_205B0_000282;   /* jl 0x0282 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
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
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02F4; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20345(cpu);                           /* call 0xFD95 */
    mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(0x3)); /* mov word ds:[0xBB02], 0x3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB02)); /* mov ax, word ds:[0xBB02] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6230)); /* cmp ax, word ds:[0x6230] */
    if (cc_le(cpu)) goto L_fn_205B0_000319;  /* jle 0x0319 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6230)); /* mov ax, word ds:[0x6230] */
    mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB02], ax */
L_fn_205B0_000319:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x64A0);            /* mov ax, 0x64A0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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
    fid_init(0x208170001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = (i & 1);
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        for (int k = 0; k < 8 * 16; k++)
            fid_poke8(c.ds, (uint16_t)(0x616C + k), (uint8_t)fid_rand());
        switch (i % 7) {
        case 0: fid_poke16(c.ds, 0x617C, 0); break;
        case 1: fid_poke16(c.ds, 0x617C, 1); break;
        case 2: fid_poke16(c.ds, 0x617C, 3); break;
        case 3: fid_poke16(c.ds, 0x617C, 5); break;
        case 4: fid_poke16(c.ds, 0x617C, 0xFFFF); break;  /* -1: loop skipped */
        case 5: fid_poke16(c.ds, 0x617C, 2); break;
        default: fid_poke16(c.ds, 0x617C, (uint16_t)(fid_rand() % 8)); break;
        }
        switch (i % 6) {
        case 0: fid_poke16(c.ds, 0x6230, 3); break;
        case 1: fid_poke16(c.ds, 0x6230, 2); break;
        case 2: fid_poke16(c.ds, 0x6230, 4); break;
        case 3: fid_poke16(c.ds, 0x6230, 0xFFFF); break;
        case 4: fid_poke16(c.ds, 0x6230, 0); break;
        default: fid_poke16(c.ds, 0x6230, fid_rand16()); break;
        }
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_20817_lifted, enter_picture_view_screen, &c);
    }
    fid_done("fn_20817");
    return 0;
}
