/*
 * Fidelity test for fn_1F47F. The lifted body is copied verbatim as fn_1F47F_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Callees are recorded stubs. The selection ds:[0x5EE1] is 0xFFFF in a
 * quarter of the cases and 0..3 otherwise; the row count ds:[0x5EE5] is
 * 0..9 and the row selections ds:[0xBA14 + i*6] are 0..3, so every path
 * runs.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0BA53, 0x0BA53)
FID_FAR_STUB(fn_0B099, 0x0B099)
FID_FAR_STUB(fn_0EC68, 0x0EC68)
FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_1FB8B, 0x1FB8B)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)

#define CLEANED refresh_selection_panel

static void fn_1F47F_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F47F");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1F47F_00000D;   /* ja 0x000D */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1F47F_00000D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F47F_000018;  /* jne 0x0018 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_1F47F_00001B;                  /* jmp 0x001B */
L_fn_1F47F_000018:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_1F47F_00001B:;
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x76);              /* mov ax, 0x76 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x75);              /* mov ax, 0x75 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F47F_00005B;  /* jne 0x005B */
    goto L_fn_1F47F_00017D;                  /* jmp 0x017D */
L_fn_1F47F_00005B:;
    cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x11);              /* mov ax, 0x11 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6149);            /* mov ax, 0x6149 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EC68(cpu);                           /* call 0D88:13E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x5EDF, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EDF], 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1F47F_00011A;                  /* jmp 0x011A */
L_fn_1F47F_0000BF:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE1)); /* cmp si, word ds:[0x5EE1] */
    if (cc_ne(cpu)) goto L_fn_1F47F_0000DD;  /* jne 0x00DD */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x71)); /* add ax, 0x71 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_1F47F_000119;                  /* jmp 0x0119 */
L_fn_1F47F_0000DD:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E97))); /* push word ds:[bx+0x5E97] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E95))); /* push word ds:[bx+0x5E95] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x71)); /* add ax, 0x71 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_1F47F_000119:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1F47F_00011A:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1F47F_0000BF;   /* jl 0x00BF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    mem_write16(cpu, cpu->ds, 0x5EE3, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE3], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1F47F_00016D;                  /* jmp 0x016D */
L_fn_1F47F_000129:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC))); /* mov ax, word ds:[bx+-0x45EC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE1)); /* cmp ax, word ds:[0x5EE1] */
    if (cc_ne(cpu)) goto L_fn_1F47F_00016C;  /* jne 0x016C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE))); /* push word ds:[bx+-0x45EE] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0))); /* push word ds:[bx+-0x45F0] */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1F47F_00016C:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1F47F_00016D:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE5)); /* cmp si, word ds:[0x5EE5] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1F47F_000129;   /* jl 0x0129 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FB8B(cpu);                           /* call 0x070C */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
L_fn_1F47F_00017D:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x1F47F);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        {
            uint16_t sel = (i % 4 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % 4);
            uint16_t rows = (uint16_t)(fid_rand() % 10);
            fid_poke16(c.ds, 0x5EE1, sel);
            fid_poke16(c.ds, 0x5EE5, rows);
            for (uint16_t k = 0; k < rows; k++)
                fid_poke16(c.ds, (uint16_t)(0xBA14 + k * 6), (uint16_t)(fid_rand() % 4));
        }
        fid_run(fn_1F47F_lifted, CLEANED, &c);
    }
    fid_done("fn_1F47F");
    return 0;
}
