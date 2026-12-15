/*
 * Fidelity test for fn_1DD42. The lifted body is copied verbatim as fn_1DD42_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Callees are recorded stubs (fn_13F21, fn_176EC, fn_04FB8 and the stack
 * check). Every entry field is random, and in a third of the cases the
 * +0xC words are set to 0 and ds:[0x6FAE] to 0xFFFF, so every branch runs.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_13F21, 0x13F21)
FID_FAR_STUB(fn_176EC, 0x176EC)
FID_FAR_STUB(fn_04FB8, 0x04FB8)

#define CLEANED tally_table_changes

static void fn_1DD42_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1DD42");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1DD42_00000C;   /* ja 0x000C */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1DD42_00000C:;
    mem_write16(cpu, cpu->ds, 0xBA94, (uint16_t)(0x0)); /* mov word ds:[0xBA94], 0x0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13F21(cpu);                           /* call 13C5:02D1 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1DD42_000059;                  /* jmp 0x0059 */
L_fn_1DD42_00001B:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8)), 0x0); /* cmp word ds:[bx+-0x46D8], 0x0 */
    if (cc_e(cpu)) goto L_fn_1DD42_000044;   /* je 0x0044 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1DD42_000044;  /* jne 0x0044 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_176EC(cpu);                           /* call 13C5:3A9C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1DD42_000044:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+-0x46DA], 0xFFFE */
    if (cc_e(cpu)) goto L_fn_1DD42_000058;   /* je 0x0058 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA94, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA94), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA94] */
L_fn_1DD42_000058:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1DD42_000059:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1DD42_00001B;   /* jl 0x001B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1DD42_00006B;  /* jne 0x006B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
    mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
L_fn_1DD42_00006B:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1DD42_0000A1;                  /* jmp 0x00A1 */
L_fn_1DD42_00006F:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* cmp ax, word ds:[bx+-0x46DA] */
    if (cc_ge(cpu)) goto L_fn_1DD42_0000A0;  /* jge 0x00A0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->ax))); /* add word ds:[0x585A], ax */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->dx, 16))); /* adc word ds:[0x585C], dx */
L_fn_1DD42_0000A0:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1DD42_0000A1:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1DD42_00006F;   /* jl 0x006F */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x1DD42);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        if (i % 3 == 0) {
            for (int e = 0; e < 10; e++) {
                if (fid_rand() & 1) fid_poke16(c.ds, (uint16_t)(0x4390 + e * 0x14), 0);
                if (fid_rand() & 1) fid_poke16(c.ds, (uint16_t)(0xB926 + e * 0x14), 0xFFFE);
            }
            fid_poke16(c.ds, 0x6FAE, 0xFFFF);
        }
        fid_run(fn_1DD42_lifted, CLEANED, &c);
    }
    fid_done("fn_1DD42");
    return 0;
}
