/*
 * Fidelity test for pick_random_bidder_string (fn_27E31).
 * Near (SEG_27B0:0331), returns a random far pointer from ds:0x6C44.
 * fn_031FF and fn_01B4D (rand) are recording stubs. The group argument covers
 * -2..9, extremes and random values. catz_div0 is recorded if hit.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_01B4D, 0x01B4D)
void catz_div0(const char *kind) { static CPU z; (void)kind; fid_rec(&z, 'Z', 0xD1F0, 0); }

void pick_random_bidder_string(CPU *cpu);
static void fn_27E31_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E31");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E31_000015;   /* ja 0x0015 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E31_000015:;
    flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
    if (cc_g(cpu)) goto L_fn_27E31_000023;   /* jg 0x0023 */
    flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
    if (cc_e(cpu)) goto L_fn_27E31_000023;   /* je 0x0023 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_27E31_000025;  /* jge 0x0025 */
L_fn_27E31_000023:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_27E31_000025:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add bx, word ss:[bp+-0x2] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C46))); /* mov dx, word ds:[bx+0x6C46] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C44))); /* mov ax, word ds:[bx+0x6C44] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E31_000058;   /* ja 0x0058 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E31_000058:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_27E31_00007D;  /* jne 0x007D */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x006E; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
    if (cc_l(cpu)) goto L_fn_27E31_00007D;   /* jl 0x007D */
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_27E31_00007D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
    if (cc_b(cpu)) goto L_fn_27E31_000098;   /* jb 0x0098 */
    if (cc_a(cpu)) goto L_fn_27E31_000092;   /* ja 0x0092 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
    if (cc_be(cpu)) goto L_fn_27E31_000098;  /* jbe 0x0098 */
L_fn_27E31_000092:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
L_fn_27E31_000098:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x27E310001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        static const uint16_t kinds[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xFFFF, 0xFFFE, 0x8000 };
        uint16_t args[1] = { (i % 5 == 4) ? fid_rand16() : kinds[i % 13] };
        fid_far_frame(&c, args, 1, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_27E31_lifted, pick_random_bidder_string, &c);
    }
    fid_done("fn_27E31");
    return 0;
}
