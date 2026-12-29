/*
 * Fidelity test for fn_25216 (dinomart_screen_handler).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
int tutorial_dinomart_block_click(CPU *cpu, uint16_t id) { (void)cpu; (void)id; return 0; }
#include "test/callee_stub.h"

void dinomart_screen_handler(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_08B64, 0x08B64)
FID_FAR_STUB(fn_0BACC, 0x0BACC)
FID_FAR_STUB(fn_0BEB6, 0x0BEB6)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_0C1E1, 0x0C1E1)
FID_FAR_STUB(fn_0C5AC, 0x0C5AC)
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_17C46, 0x17C46)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_1A4A6, 0x1A4A6)
FID_FAR_STUB(fn_1E440, 0x1E440)
FID_FAR_STUB(fn_271F1, 0x271F1)
FID_NEAR_STUB(fn_234B8, 0x234B8)
FID_NEAR_STUB(fn_24ECF, 0x24ECF)
FID_NEAR_STUB(fn_25019, 0x25019)
FID_NEAR_STUB(fn_2508C, 0x2508C)
FID_NEAR_STUB(fn_251CE, 0x251CE)

static void fn_25216_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25216");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25216_000016;   /* ja 0x0016 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25216_000016:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_000022;  /* jne 0x0022 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E440(cpu);                           /* call 1D0A:13A0 */
L_fn_25216_000022:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_25216_00002B;   /* je 0x002B */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_00002B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_0000B0;  /* jne 0x00B0 */
    flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
    if (cc_l(cpu)) goto L_fn_25216_0000B0;   /* jl 0x00B0 */
    flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
    if (cc_g(cpu)) goto L_fn_25216_0000B0;   /* jg 0x00B0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_25216_0000A6;  /* jne 0x00A6 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A5], ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ds, 0xBB1E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB1E], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ds, 0xBB1C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB1C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xE2A2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x2); /* cmp word ds:[0x9ABB], 0x2 */
    if (cc_e(cpu)) goto L_fn_25216_00008D;   /* je 0x008D */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_00008D:;
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BEB6(cpu);                           /* call 0B29:0C26 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_25216_0000A0;  /* jne 0x00A0 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0000A0:;
    goto L_fn_25216_00024B;                  /* jmp 0x024B */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0000A6:;
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_251CE(cpu);                           /* call 0xFFB8 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0000B0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_25216_000100;   /* je 0x0100 */
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
    if (cc_l(cpu)) goto L_fn_25216_000100;   /* jl 0x0100 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24ECF(cpu);                           /* call 0xFCB9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A5], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_25216_0000EB;  /* jne 0x00EB */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0000EB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000100:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_25216_00010B;   /* je 0x010B */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_251CE(cpu);                           /* call 0xFFB8 */
L_fn_25216_00010B:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
    if (cc_be(cpu)) goto L_fn_25216_000116;  /* jbe 0x0116 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000116:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_234B, (uint16_t)(cpu->bx + 0x217D)); /* jmp word cs:[bx+0x217D] */
      switch (_t) {
        case 0x20EB: goto L_fn_25216_000385;
        case 0x1E83: goto L_fn_25216_00011D;
        case 0x2159: goto L_fn_25216_0003F3;
        case 0x20F3: goto L_fn_25216_00038D;
        case 0x1F66: goto L_fn_25216_000200;
        case 0x1FB1: goto L_fn_25216_00024B;
        default: recomp_dispatch(cpu, SEG_234B, _t); return;
      } }
L_fn_25216_00011D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_000135;  /* jne 0x0135 */
    goto L_fn_25216_0001D5;                  /* jmp 0x01D5 */
L_fn_25216_000135:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A4A6(cpu);                           /* call 1984:0C66 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov bx, word ds:[0x68A9] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x44DC), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x44DC], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov ax, word ds:[0x68A9] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->dx))); /* add word ds:[0x585A], dx */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->ax, 16))); /* adc word ds:[0x585C], ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2508C(cpu);                           /* call 0xFE76 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_25216_0001B2;                  /* jmp 0x01B2 */
L_fn_25216_000174:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396)), 0x0); /* cmp word ds:[bx+0x4396], 0x0 */
    if (cc_e(cpu)) goto L_fn_25216_0001B1;   /* je 0x01B1 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D6))); /* mov ax, word ds:[bx+-0x46D6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* cmp ax, word ds:[bx+0x4392] */
    if (cc_e(cpu)) goto L_fn_25216_0001B1;   /* je 0x01B1 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2), (uint16_t)(0x0)); /* mov word ds:[bx+-0x46D2], 0x0 */
L_fn_25216_0001B1:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_25216_0001B2:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_25216_000174;   /* jl 0x0174 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1E1(cpu);                           /* call 0B29:0F51 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0001D5:;
    mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000200:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_25216_000228;   /* je 0x0228 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_271F1(cpu);                           /* call 2619:1061 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000228:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_00024B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x68A5)); /* cmp ax, word ds:[0x68A5] */
    if (cc_e(cpu)) goto L_fn_25216_000299;   /* je 0x0299 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_25019(cpu);                           /* call 0xFE03 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_25216_000299;  /* jne 0x0299 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000299:;
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x02BD; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_25216_0002C8;   /* je 0x02C8 */
    cpu->ax = (uint16_t)(0x95);              /* mov ax, 0x95 */
    goto L_fn_25216_0002CB;                  /* jmp 0x02CB */
L_fn_25216_0002C8:;
    cpu->ax = (uint16_t)(0x5E);              /* mov ax, 0x5E */
L_fn_25216_0002CB:;
    mem_write16(cpu, cpu->ds, 0xBB16, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB16], ax */
    mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0xA)); /* mov word ds:[0xBB10], 0xA */
    mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x0)); /* mov word ds:[0xBB12], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_ne(cpu)) goto L_fn_25216_0002E6;  /* jne 0x02E6 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB14), 0xF))); /* sub word ds:[0xBB14], 0xF */
L_fn_25216_0002E6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    mem_write16(cpu, cpu->ds, 0x68A9, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A9], ax */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_25216_000371;  /* jne 0x0371 */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_251CE(cpu);                           /* call 0xFFB8 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000371:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08B64(cpu);                           /* call 0862:0544 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_000385:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_00038D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_25216_0003F3;   /* je 0x03F3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov ax, word ds:[0x68A9] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* sub word ds:[bx+-0x3CF5], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* sbb word ds:[bx+-0x3CF3], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2508C(cpu);                           /* call 0xFE76 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1E1(cpu);                           /* call 0B29:0F51 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A9)); /* mov bx, word ds:[0x68A9] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x44DC), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x44DC], 0x1 */
    goto L_fn_25216_0003F3;                  /* jmp 0x03F3 */
L_fn_25216_0003F3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_00040F;  /* jne 0x040F */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17C46(cpu);                           /* call 13C5:3FF6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_25216_00040F:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    recomp_dispatch(cpu, 0x2564, 0xF); return; /* tail-jmp 0x02564F */ /* jmp 0x0439 */
    mem_write16(cpu, cpu->ds, 0x2159, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x2159), 0xFFF3, 16))); /* sbb word ds:[0x2159], 0xFFF3 */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F)) & cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1F), (uint8_t)(_r)); } /* and byte ss:[bp+0x1F], ah */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21)) & cpu->bx; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x21), (uint16_t)(_r)); } /* and word ds:[bx+di+0x21], bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F)) & cpu->si; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x551F), (uint16_t)(_r)); } /* and word ds:[bx+di+0x551F], si */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25216_00043C;   /* ja 0x043C */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25216_00043C:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_25216_000444;   /* je 0x0444 */
    goto L_fn_25216_000457;                  /* jmp 0x0457 */
L_fn_25216_000444:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_25216_000450;  /* jne 0x0450 */
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000450:;
    cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000457:;
    flags_cmp16(cpu, cpu->di, 0x64);         /* cmp di, 0x64 */
    if (cc_l(cpu)) goto L_fn_25216_000466;   /* jl 0x0466 */
    flags_cmp16(cpu, cpu->di, 0x77);         /* cmp di, 0x77 */
    if (cc_g(cpu)) goto L_fn_25216_000466;   /* jg 0x0466 */
    cpu->si = (uint16_t)(0x6D);              /* mov si, 0x6D */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000466:;
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
    if (cc_l(cpu)) goto L_fn_25216_000477;   /* jl 0x0477 */
    flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
    if (cc_g(cpu)) goto L_fn_25216_000477;   /* jg 0x0477 */
    cpu->si = (uint16_t)(0x6E);              /* mov si, 0x6E */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_000477:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    goto L_fn_25216_00047C;                  /* jmp 0x047C */
L_fn_25216_00047C:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_25216_00049B;   /* je 0x049B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_25216_00049B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t ids[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 10, 0x64, 0x65, 0x77, 0x78,
                                    0x63, 0x1388, 0x1389, 0x1391, 0x1387, 0xFFFF };
    fid_init(0x25216001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 5 != 4) {
            fid_poke16(c.ds, 0x685E, (i % 3 == 0) ? 1 : (i % 29 == 28) ? fid_rand16() : 0);
            fid_poke16(c.ds, 0xBB1A, (i % 4 < 2) ? 0xFFFF : (uint16_t)(i % 5));
            fid_poke16(c.ds, 0x9ABB, (uint16_t)(i % 3));
            fid_poke16(c.ds, 0x68A5, (i % 7 == 6) ? 0xFFFF : (uint16_t)((i / 2) % 20));
            fid_poke16(c.ds, 0x4742, 0x14);
            fid_poke16(c.ds, 0x68A9, (uint16_t)((i / 3) % 20));
            fid_poke16(c.ds, 0xCCFE, (uint16_t)(i % 12));
            fid_poke8(c.ds, 0x3DFE, (uint8_t)(i % 2));
            for (int p = 0; p < 10; p++) {
                fid_poke16(c.ds, (uint16_t)(0x4396 + p * 0x14), (uint16_t)((i + p) % 3 == 0 ? 0 : 1));
                fid_poke16(c.ds, (uint16_t)(0x4392 + p * 0x14), (uint16_t)((i + p) % 4));
                fid_poke16(c.ds, (uint16_t)(0xB92A + p * 0x14), (uint16_t)((i + p) % 3));
            }
        }
        uint16_t id = (i % 6 == 5) ? fid_rand16() : ids[i % 21];
        uint16_t ev = (i % 5 == 3) ? (uint16_t)(fid_rand16() & 7) : 3;
        uint16_t args[2] = { id, ev };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x234B, ret_ip);
        fid_run(fn_25216_lifted, dinomart_screen_handler, &c);
    }
    fid_done("fn_25216");
    return 0;
}
