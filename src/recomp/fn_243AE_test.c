/*
 * Fidelity test for fn_243AE (blink_store_selection).
 * One byte argument at ss:[bp+0x6]. The stack is pinned at 8000:F000 so it
 * cannot overlap DGROUP. Callees are recording stubs (test/callee_stub.h).
 * Full CPU (including flags), full memory image and event log are compared
 * against a verbatim lifted copy over 4000 randomized and edge cases.
 *
 * Edge cases: store tab ds:0x685C cycles through 0..4, selections
 * ds:0x6860/0x6862/0x6864 are -1 or small, ds:0x685E is 0 or nonzero,
 * blink counter ds:0xBA92 cycles through 0..3, argument byte 0 / nonzero.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void blink_store_selection(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_1E440, 0x1E440)
FID_NEAR_STUB(fn_234B8, 0x234B8)
FID_FAR_STUB(fn_0BACC, 0x0BACC)
FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_NEAR_STUB(fn_235BF, 0x235BF)
FID_NEAR_STUB(fn_2366D, 0x2366D)
FID_FAR_STUB(fn_1D11F, 0x1D11F)
FID_NEAR_STUB(fn_24D83, 0x24D83)

static void fn_243AE_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_243AE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23B05_0008BA;   /* ja 0x08BA */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23B05_0008BA:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_23B05_0008DA;   /* je 0x08DA */
    goto L_fn_23B05_000A1F;                  /* jmp 0x0A1F */
L_fn_23B05_0008DA:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E440(cpu);                           /* call 1D0A:13A0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_23B05_0008F4;   /* je 0x08F4 */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_23B05_000932;   /* je 0x0932 */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_23B05_000966;   /* je 0x0966 */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_0008F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00090F;   /* je 0x090F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_23B05_00090F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_23B05_000919;  /* jne 0x0919 */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000919:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov ax, word ds:[0x6862] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC9)); /* add ax, 0xC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000932:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov ax, word ds:[0x6860] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_000966:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xF9B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov ax, word ds:[0x6864] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_23B05_00099B;                  /* jmp 0x099B */
L_fn_23B05_00099B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_23B05_0009CD;   /* je 0x09CD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x09AA; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_23B05_0009CD;  /* jne 0x09CD */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_23B05_0009CD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
    if (cc_e(cpu)) goto L_fn_23B05_000A29;   /* je 0x0A29 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA92] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
    if (cc_ne(cpu)) goto L_fn_23B05_000A29;  /* jne 0x0A29 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_23B05_0009FF;   /* je 0x09FF */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_23B05_000A0D;   /* je 0x0A0D */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_0009FF:;
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_235BF(cpu);                           /* call 0xFABA */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_000A0D:;
    mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2366D(cpu);                           /* call 0xFB68 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_23B05_000A1F:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24D83(cpu);                           /* call 0x127E */
L_fn_23B05_000A29:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x243AE0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 5 != 4) {
            fid_poke16(c.ds, 0x685C, (uint16_t)(i % 5));
            fid_poke16(c.ds, 0x685E, (i % 7) == 0 ? 1 : 0);
            fid_poke16(c.ds, 0x6860, (i % 3) == 0 ? 0xFFFF : (uint16_t)(i % 4));
            fid_poke16(c.ds, 0x6862, (i % 3) == 1 ? 0xFFFF : (uint16_t)(i % 3));
            fid_poke16(c.ds, 0x6864, (i % 3) == 2 ? 0xFFFF : (uint16_t)(i % 4));
            fid_poke16(c.ds, 0xBA92, (uint16_t)(i % 4));
        }
        uint16_t args[1] = { (uint16_t)((i & 1) ? (fid_rand16() | 0x0100) : (fid_rand16() & 0xFF00)) };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x234B, ret_ip);
        fid_run(fn_243AE_lifted, blink_store_selection, &c);
    }
    printf("fn_243AE: 4000 cases ok\n");
    fid_done("fn_243AE");
    return 0;
}
