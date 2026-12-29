/*
 * Fidelity test for fn_1ECE4. The lifted body is copied verbatim as fn_1ECE4_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Callees are recorded stubs; fn_07793 also clears ds:[0x9AAF] so the wait
 * loop ends. In 4 of 5 cases the two jump tables hold the game's entries,
 * the event is 3 or 1 and the id one of 0..15 / 0x69..0x70; DG_SCROLL is
 * 0x140 in half the cases, sel is 0..5 or -1, ds:[0x5E63] is 0..4 and the
 * bytes ds:[0x3DFE] / ds:[0x6FC8] are zero in half the cases, so every
 * branch runs. The fifth case keeps random tables (unknown-entry dispatch).
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
int tutorial_staff_block_click(CPU *cpu, uint16_t id) { (void)cpu; (void)id; return 0; }
#include "test/callee_stub.h"

FID_FAR_STUB(fn_1EC32, 0x1EC32)
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_0163F, 0x0163F)
FID_FAR_STUB(fn_1E74D, 0x1E74D)
FID_FAR_STUB(fn_1D600, 0x1D600)
FID_FAR_STUB(fn_1E556, 0x1E556)
FID_FAR_STUB(fn_0BACC, 0x0BACC)
FID_FAR_STUB(fn_1F1E2, 0x1F1E2)
FID_FAR_STUB(fn_1005A, 0x1005A)
FID_FAR_STUB(fn_1EFD9, 0x1EFD9)   /* only in the data the lift decodes after the retf */
/* wait loop body: clears ds:[0x9AAF] so the help-text wait ends after one call. */
void fn_07793(CPU *cpu)
{
    fid_stub(cpu, 0x07793, 1);
    mem_write16(cpu, cpu->ds, 0x9AAF, 0);
}

#define CLEANED handle_object_panel_control

static void fn_1ECE4_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1ECE4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1ECE4_000016;   /* ja 0x0016 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1ECE4_000016:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_1ECE4_00001F;   /* je 0x001F */
    goto L_fn_1ECE4_000273;                  /* jmp 0x0273 */
L_fn_1ECE4_00001F:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    flags_cmp16(cpu, cpu->bx, 0x69);         /* cmp bx, 0x69 */
    if (cc_ne(cpu)) goto L_fn_1ECE4_000029;  /* jne 0x0029 */
    goto L_fn_1ECE4_00018E;                  /* jmp 0x018E */
L_fn_1ECE4_000029:;
    if (cc_g(cpu)) goto L_fn_1ECE4_00003B;   /* jg 0x003B */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0xD);          /* cmp bx, 0xD */
    if (cc_be(cpu)) goto L_fn_1ECE4_000034;  /* jbe 0x0034 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000034:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F1D)); /* jmp word cs:[bx+0x1F1D] */
      switch (_t) {
        case 0x1C91: goto L_fn_1ECE4_00004D;
        case 0x1CB2: goto L_fn_1ECE4_00006E;
        case 0x1F00: goto L_fn_1ECE4_0002BC;
        case 0x1D61: goto L_fn_1ECE4_00011D;
        case 0x1E76: goto L_fn_1ECE4_000232;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1ECE4_00003B:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x6A)); /* sub bx, 0x6A */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
    if (cc_be(cpu)) goto L_fn_1ECE4_000046;  /* jbe 0x0046 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000046:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F13)); /* jmp word cs:[bx+0x1F13] */
      switch (_t) {
        case 0x1DD2: goto L_fn_1ECE4_00018E;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1ECE4_00004D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
    if (cc_ne(cpu)) goto L_fn_1ECE4_00005F;  /* jne 0x005F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1EC32(cpu);                           /* call 0xFF4E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1ECE4_00005F:;
    mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_00006E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
    if (cc_ne(cpu)) goto L_fn_1ECE4_0000B1;  /* jne 0x00B1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1EC32(cpu);                           /* call 0xFF4E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_0000B1:;
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    mem_write16(cpu, cpu->ds, 0x5A3C, (uint16_t)(0x0)); /* mov word ds:[0x5A3C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5A3A, (uint16_t)(0x0)); /* mov word ds:[0x5A3A], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1ECE4_000114;                  /* jmp 0x0114 */
L_fn_1ECE4_0000EB:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))); /* mov ax, word ds:[bx+-0x460A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0x5A3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5A3A), cpu->ax))); /* add word ds:[0x5A3A], ax */
    mem_write16(cpu, cpu->ds, 0x5A3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5A3C), cpu->dx, 16))); /* adc word ds:[0x5A3C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1ECE4_000114:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1ECE4_0000EB;   /* jl 0x00EB */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_00011D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
    if (cc_ne(cpu)) goto L_fn_1ECE4_00017A;  /* jne 0x017A */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1EC32(cpu);                           /* call 0xFF4E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E74D(cpu);                           /* call 0xFA69 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_00017A:;
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D600(cpu);                           /* call 0xE91C */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1ECE4_000185;  /* jne 0x0185 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000185:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_00018E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0xFFFF); /* cmp word ds:[0x5C2C], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1ECE4_0001B7;   /* je 0x01B7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
    goto L_fn_1ECE4_0001C2;                  /* jmp 0x01C2 */
L_fn_1ECE4_0001B7:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1EC32(cpu);                           /* call 0xFF4E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1ECE4_0001C2:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF97)); /* add ax, 0xFF97 */
    mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C2C], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0x5); /* cmp word ds:[0x5C2C], 0x5 */
    if (cc_e(cpu)) goto L_fn_1ECE4_0001F2;   /* je 0x01F2 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_1ECE4_0001F2;   /* je 0x01F2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E556(cpu);                           /* call 0xF872 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x3)); /* mov word ds:[bx+0x5D4F], 0x3 */
    goto L_fn_1ECE4_000212;                  /* jmp 0x0212 */
L_fn_1ECE4_0001F2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x2)); /* mov word ds:[bx+0x5D4F], 0x2 */
L_fn_1ECE4_000212:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E74D(cpu);                           /* call 0xFA69 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000232:;
    flags_cmp16(cpu, cpu->di, 0xD);          /* cmp di, 0xD */
    if (cc_ne(cpu)) goto L_fn_1ECE4_000252;  /* jne 0x0252 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x63); /* cmp word ds:[bx+-0x460A], 0x63 */
    if (cc_ge(cpu)) goto L_fn_1ECE4_000269;  /* jge 0x0269 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
    goto L_fn_1ECE4_000269;                  /* jmp 0x0269 */
    goto L_fn_1ECE4_000269;                  /* jmp 0x0269 */
L_fn_1ECE4_000252:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1ECE4_000269;   /* je 0x0269 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
L_fn_1ECE4_000269:;
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E74D(cpu);                           /* call 0xFA69 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000273:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x1); /* cmp word ss:[bp+0x8], 0x1 */
    if (cc_ne(cpu)) goto L_fn_1ECE4_0002BC;  /* jne 0x02BC */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, cpu->ax, 0x70);         /* cmp ax, 0x70 */
    if (cc_e(cpu)) goto L_fn_1ECE4_000282;   /* je 0x0282 */
    goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
L_fn_1ECE4_000282:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1F1E2(cpu);                           /* call 0x04FE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1005A(cpu);                           /* call 0F0B:0FAA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1ECE4_0002B5;                  /* jmp 0x02B5 */
L_fn_1ECE4_0002B0:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07793(cpu);                           /* call 0693:0E63 */
L_fn_1ECE4_0002B5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1ECE4_0002B0;  /* jne 0x02B0 */
L_fn_1ECE4_0002BC:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6FC8), 0x0); /* cmp byte ds:[0x6FC8], 0x0 */
    if (cc_e(cpu)) goto L_fn_1ECE4_0002C7;   /* je 0x02C7 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E74D(cpu);                           /* call 0xFA69 */
L_fn_1ECE4_0002C7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
    { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
    { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
    { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
    { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0xB2, 8)); /* sbb al, 0xB2 */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x0, 8)); /* sbb al, 0x0 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, 0x1F00, 16)); /* sbb ax, 0x1F00 */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
    if (cc_be(cpu)) { recomp_dispatch(cpu, 0x1EFF, 0x5); return; } /* tail-jcc 0x01EFF5 */ /* jbe 0x0311 */
    if (cc_be(cpu)) { recomp_dispatch(cpu, 0x1EFF, 0x7); return; } /* tail-jcc 0x01EFF7 */ /* jbe 0x0313 */
    fn_1EFD9(cpu); return;                   /* fallthrough 0x01EFD9 */
}


int main(void)
{
    fid_init(0x1ECE4);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        if (i % 5) {
            static const uint16_t ids[24] = { 0, 1, 2, 3, 4, 5, 6, 12, 13, 14, 15, 0x68,
                                              0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70,
                                              1, 2, 4, 13 };
            static const uint16_t evs[5] = { 3, 3, 3, 1, 2 };
            args[0] = ids[fid_rand() % 24];
            args[1] = evs[fid_rand() % 5];
            if (fid_rand() % 4 == 0) args[0] = 0x70;
        }
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        fid_poke16(c.ds, 0x5E63, (uint16_t)(fid_rand() % 5));
        if (i % 5) {
            static const uint16_t sels[7] = { 0, 1, 2, 3, 4, 5, 0xFFFF };
            static const uint16_t cnt[4] = { 0, 1, 0x62, 0x63 };
            uint16_t s = sels[fid_rand() % 7];
            fid_poke16(SEG_1D0A, 0x1F1D, 0x1C91);
            fid_poke16(SEG_1D0A, 0x1F1F, 0x1CB2);
            fid_poke16(SEG_1D0A, 0x1F21, 0x1F00);
            fid_poke16(SEG_1D0A, 0x1F23, 0x1D61);
            for (uint16_t k = 0x1F25; k < 0x1F35; k += 2) fid_poke16(SEG_1D0A, k, 0x1F00);
            fid_poke16(SEG_1D0A, 0x1F35, 0x1E76);
            fid_poke16(SEG_1D0A, 0x1F37, 0x1E76);
            for (uint16_t k = 0x1F13; k < 0x1F1D; k += 2) fid_poke16(SEG_1D0A, k, 0x1DD2);
            fid_poke16(c.ds, 0x3DEE, (fid_rand() & 1) ? 0x140 : (uint16_t)(fid_rand() % 0x141));
            fid_poke16(c.ds, 0x5C2C, s);
            fid_poke16(c.ds, (uint16_t)(s * 2 - 0x460A), cnt[fid_rand() % 4]);
            if (fid_rand() & 1) fid_poke16(c.ds, 0x3DFE, (uint16_t)(fid_rand16() & 0xFF00));
            if (fid_rand() & 1) fid_poke16(c.ds, 0x6FC8, (uint16_t)(fid_rand16() & 0xFF00));
            if (fid_rand() & 1) fid_poke16(c.ds, 0x9AAF, 0);
        }
        fid_run(fn_1ECE4_lifted, CLEANED, &c);
    }
    fid_done("fn_1ECE4");
    return 0;
}
