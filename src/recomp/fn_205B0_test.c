/*
 * Fidelity test for fn_205B0 (update_coin_counter).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void update_coin_counter(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_06939, 0x06939)
FID_FAR_STUB(fn_06A12, 0x06A12)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_08DB7, 0x08DB7)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0B977, 0x0B977)
FID_FAR_STUB(fn_0BA53, 0x0BA53)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0BCB4, 0x0BCB4)
FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_0DC3F, 0x0DC3F)
FID_FAR_STUB(fn_0DC76, 0x0DC76)
FID_NEAR_STUB(fn_20319, 0x20319)
FID_NEAR_STUB(fn_20345, 0x20345)

static void fn_205B0_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_205B0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_00000E;   /* ja 0x000E */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_00000E:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x622E)); /* mov bx, word ds:[0x622E] */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
    if (cc_be(cpu)) goto L_fn_205B0_00001A;  /* jbe 0x001A */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_00001A:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    /* jmp word cs:[bx+0x4C4]. Table lives in segment 202C, right after this
       function's retf, and every target is a body still in fn_205B0.
       The lift read segment 1D0A and returned, so the push bp frame
       stayed live and these five rows never ran. */
    switch (cpu->bx) {
    case 0:  goto L_fn_205B0_000021;
    case 2:  goto L_fn_205B0_000060;
    case 4:  goto L_fn_205B0_0000B7;
    case 6:  goto L_fn_205B0_0000E5;
    case 8:  goto L_fn_205B0_00010E;
    default: goto L_fn_205B0_00013F;
    }
L_fn_205B0_000021:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB08] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 0x0); /* cmp word ds:[0xBB08], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_00002F;   /* je 0x002F */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_00002F:;
    mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(0xFFFF)); /* mov word ds:[0x6252], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x1)); /* mov word ds:[0x622E], 0x1 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x6250); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0041; recomp_div0("idiv16"); } } /* idiv word ds:[0x6250] */
    mem_write16(cpu, cpu->ds, 0xBAD8, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD8], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6236))); /* mov ax, word ds:[bx+0x6236] */
    mem_write16(cpu, cpu->ds, 0xBADA, (uint16_t)(cpu->ax)); /* mov word ds:[0xBADA], ax */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_000060:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x4); /* cmp word ds:[0x6252], 0x4 */
    if (cc_ge(cpu)) goto L_fn_205B0_00006E;  /* jge 0x006E */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6252] */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_00006E:;
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x3)); /* mov word ds:[0x622E], 0x3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_0000AB;   /* je 0x00AB */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6234))); /* mov ax, word ds:[bx+0x6234] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6232))); /* push word ds:[bx+0x6232] */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_205B0_0000AB:;
    mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(0x8)); /* mov word ds:[0xBB08], 0x8 */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_0000B7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x0); /* cmp word ds:[0x6252], 0x0 */
    if (cc_l(cpu)) goto L_fn_205B0_0000C4;   /* jl 0x00C4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6252] */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_0000C4:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CD; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x19)); /* add dx, 0x19 */
    mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_0000E5:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB08] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB08), 0x0); /* cmp word ds:[0xBB08], 0x0 */
    if (cc_ne(cpu)) goto L_fn_205B0_00013F;  /* jne 0x013F */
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
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_00010E:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6252] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0xA); /* cmp word ds:[0x6252], 0xA */
    if (cc_ne(cpu)) goto L_fn_205B0_00013F;  /* jne 0x013F */
    mem_write16(cpu, cpu->ds, 0x6252, (uint16_t)(0x4)); /* mov word ds:[0x6252], 0x4 */
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x2)); /* mov word ds:[0x622E], 0x2 */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x1))); /* add word ds:[0xBAD4], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0, 16))); /* adc word ds:[0xBAD6], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x1))); /* add word ds:[0x5C3A], 0x1 */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0, 16))); /* adc word ds:[0x5C3C], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20319(cpu);                           /* call 0xFD69 */
    goto L_fn_205B0_00013F;                  /* jmp 0x013F */
L_fn_205B0_00013F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x622E), 0x0); /* cmp word ds:[0x622E], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_00017C;   /* je 0x017C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0xFFFF); /* cmp word ds:[0x6252], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_205B0_00017C;   /* je 0x017C */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBADA)); /* push word ds:[0xBADA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6234))); /* push word ds:[bx+0x6234] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD8)); /* mov ax, word ds:[0xBAD8] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6232))); /* push word ds:[bx+0x6232] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6252)); /* push word ds:[0x6252] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_205B0_00017C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x622E), 0x4); /* cmp word ds:[0x622E], 0x4 */
    if (cc_ne(cpu)) goto L_fn_205B0_0001CE;  /* jne 0x01CE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x8); /* cmp word ds:[0x6252], 0x8 */
    if (cc_ge(cpu)) goto L_fn_205B0_0001B7;  /* jge 0x01B7 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB04)); /* push word ds:[0xBB04] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB06)); /* push word ds:[0xBB06] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    goto L_fn_205B0_0001CE;                  /* jmp 0x01CE */
L_fn_205B0_0001B7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6252), 0x8); /* cmp word ds:[0x6252], 0x8 */
    if (cc_ne(cpu)) goto L_fn_205B0_0001CE;  /* jne 0x01CE */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_205B0_0001CE:;
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20319(cpu);                           /* call 0xFD69 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ax, 16))); /* adc word ss:[bp+di], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x2AFD)))); /* add sp, word ds:[bx+-0x2AFD] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)))); /* add dx, word ds:[di+-0x75] */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_205B0_0001ED;   /* ja 0x01ED */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_205B0_0001ED:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_ne(cpu)) goto L_fn_205B0_00024A;  /* jne 0x024A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_205B0_000204;   /* je 0x0204 */
    flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
    if (cc_e(cpu)) goto L_fn_205B0_00020C;   /* je 0x020C */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_000204:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00020C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_00024A;   /* je 0x024A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB02] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6230, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6230), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6230] */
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
    mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x4)); /* mov word ds:[0x622E], 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    mem_write16(cpu, cpu->ds, 0xBB06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB06], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    mem_write16(cpu, cpu->ds, 0xBB04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB04], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
    goto L_fn_205B0_00024A;                  /* jmp 0x024A */
L_fn_205B0_00024A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
    if (cc_e(cpu)) goto L_fn_205B0_000262;   /* je 0x0262 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_205B0_000262:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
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

int main(void)
{
    fid_init(0x205B00001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 4 != 3) {
            static const uint16_t states[6] = { 0, 1, 2, 3, 4, 9 };
            fid_poke16(c.ds, 0x622E, states[i % 6]);
            static const uint16_t counters[8] = { 0xFFFF, 0, 3, 4, 7, 8, 9, 10 };
            fid_poke16(c.ds, 0x6252, (i % 3) ? counters[i % 8] : (uint16_t)fid_rand16());
            fid_poke16(c.ds, 0xBB08, (i % 3 == 0) ? 1 : (uint16_t)(1 + i % 4));
            fid_poke16(c.ds, 0xBB02, (uint16_t)(i % 2));
            fid_poke16(c.ds, 0x6250, 5);
            fid_poke16(c.ds, 0xBAD8, (uint16_t)(i % 5));
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1D0A, ret_ip);
        fid_run(fn_205B0_lifted, update_coin_counter, &c);
    }
    fid_done("fn_205B0");
    return 0;
}
