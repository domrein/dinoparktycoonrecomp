/*
 * Fidelity test for fn_27ECA (auction_bid_step).
 * Stubs fn_031FF (stack check) and the callees fn_01B4D (rand), fn_05BE8,
 * fn_0BF31, the near callees fn_27E31 and fn_27C84, with recording stubs.
 * The long-math helpers fn_0163F (DX:AX * CX:BX) and fn_01736 (unsigned
 * 32-bit quotient, retf 8) are recording stubs that do the same
 * arithmetic as src/recomp/longmath.c.
 * The current bid ds:0xBE68 is 0, a multiple of 50, small, large or
 * random, so the "bid unchanged, +$50" branch is taken sometimes.
 * Working cash ds:0xBAD4 is set near the new bid, below, above or random,
 * and ds:0x6BFA is 7 or other, so every bid-button branch is taken.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void auction_bid_step(CPU *cpu);

void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_NEAR_STUB(fn_27E31, 0x27E31)
FID_NEAR_STUB(fn_27C84, 0x27C84)
FID_FAR_STUB(fn_1C27D, 0x1C27D) /* only in the unreachable tail */

static uint32_t arg32(CPU *cpu, uint16_t off)
{
    return (uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off)) |
           ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off + 2)) << 16);
}

/* fn_01736: unsigned 32-bit quotient, retf 8. */
void fn_01736(CPU *cpu)
{
    uint32_t a = arg32(cpu, 4), b = arg32(cpu, 8);
    fid_rec(cpu, 'C', 0x01736, cpu->sp);
    for (int k = 0; k < 4; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint32_t q = b ? a / b : 0;
    cpu->ax = (uint16_t)q;
    cpu->dx = (uint16_t)(q >> 16);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}
/* fn_0163F: DX:AX * CX:BX -> DX:AX, retf. */
void fn_0163F(CPU *cpu)
{
    uint32_t a = ((uint32_t)cpu->dx << 16) | cpu->ax;
    uint32_t b = ((uint32_t)cpu->cx << 16) | cpu->bx;
    fid_rec(cpu, 'C', 0x0163F, a);
    fid_rec(cpu, 'a', b, cpu->sp);
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint32_t r = a * b;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
}

static void fn_27ECA_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27ECA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27ECA_000011;   /* ja 0x0011 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27ECA_000011:;
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x19)); /* mov word ds:[0xBEF6], 0x19 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
    mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x69);              /* mov bx, 0x69 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov dx, word ds:[0xBE6A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov ax, word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
    if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
    if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE68), 0x32))); /* add word ds:[0xBE68], 0x32 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBE6A), 0x0, 16))); /* adc word ds:[0xBE6A], 0x0 */
L_fn_27ECA_0000A7:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00B8; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB2))); /* push word ds:[bx+0x6CB2] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB0))); /* push word ds:[bx+0x6CB0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA)); /* push word ds:[0x6BFA] */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27E31(cpu);                           /* call 0xFF67 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00E6; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA6))); /* push word ds:[bx+0x6CA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA4))); /* push word ds:[bx+0x6CA4] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6ED7);            /* mov ax, 0x6ED7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1C)); /* add sp, 0x1C */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27C84(cpu);                           /* call 0xFDBA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) goto L_fn_27ECA_00013A;   /* jb 0x013A */
    if (cc_a(cpu)) goto L_fn_27ECA_000129;   /* ja 0x0129 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_27ECA_00013A;  /* jbe 0x013A */
L_fn_27ECA_000129:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_27ECA_000151;                  /* jmp 0x0151 */
L_fn_27ECA_00013A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
    if (cc_e(cpu)) goto L_fn_27ECA_000151;   /* je 0x0151 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_27ECA_000151:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C42], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27ECA_000166;   /* ja 0x0166 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27ECA_000166:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1C27D(cpu);                           /* call 1B5D:0CAD */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x27ECA001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint32_t bid;
        switch (i % 6) {
        case 0: bid = 0; break;
        case 1: bid = 50u * (fid_rand() % 200); break;
        case 2: bid = fid_rand() % 1000; break;
        case 3: bid = 0x7FFFFFFFu - fid_rand() % 1000; break;
        case 4: bid = 0xFFFFFFFFu - fid_rand() % 1000; break;
        default: bid = ((uint32_t)fid_rand16() << 16) | fid_rand16(); break;
        }
        fid_poke16(c.ds, 0xBE68, (uint16_t)bid);
        fid_poke16(c.ds, 0xBE6A, (uint16_t)(bid >> 16));
        uint32_t next = (bid * 105u / 100u / 50u) * 50u;
        if (next == bid) next += 50;
        uint32_t cash;
        switch ((i / 6) % 5) {
        case 0: cash = next; break;
        case 1: cash = next + 1; break;
        case 2: cash = next - 1; break;
        case 3: cash = fid_rand() % 5000; break;
        default: cash = ((uint32_t)fid_rand16() << 16) | fid_rand16(); break;
        }
        fid_poke16(c.ds, 0xBAD4, (uint16_t)cash);
        fid_poke16(c.ds, 0xBAD6, (uint16_t)(cash >> 16));
        fid_poke16(c.ds, 0x6BFA, (i % 3) == 0 ? 7 : (uint16_t)(fid_rand() % 10));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x27B0, ret_ip);
        fid_run(fn_27ECA_lifted, auction_bid_step, &c);
    }
    printf("fn_27ECA: 4000 cases ok\n");
    return 0;
}
