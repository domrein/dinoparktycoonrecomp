/*
 * Fidelity test for fn_09729. The lifted body is copied verbatim as fn_09729_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Arguments are bounded so a case stays fast: width 1..40 (0 every 25th
 * case), row byte 1..12, and every 40th case a row byte of 0 (256 rows)
 * with width 1..3. Window index, positions, strides and pixels are random,
 * so both the opaque and transparent paths and the ES carry are hit.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"


#define CLEANED blit_transparent_to_mode_x

static void fn_09729_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09729");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x0); /* cmp word ss:[bp+0x12], 0x0 */
    if (cc_ne(cpu)) goto L_fn_09729_00001A;  /* jne 0x001A */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_09729_00001A:;
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov ax, word ds:[di] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov dx, word ds:[di] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_09729_000049:;
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_09729_000050;  /* jne 0x0050 */
    goto L_fn_09729_00005A;                  /* jmp 0x005A */
    /* nop */                                /* nop */
L_fn_09729_000050:;
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    RECOMP_TICK(cpu);
    goto L_fn_09729_000049;                  /* jmp 0x0049 */
L_fn_09729_00005A:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov bx, word ss:[bp+0x16] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_09729_000091:;
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    { uint8_t _v = cpu->ah; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, cl */
    cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov bx, word ss:[bp+0x12] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
L_fn_09729_0000A5:;
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
L_fn_09729_0000AB:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_09729_0000B3;  /* jne 0x00B3 */
    goto L_fn_09729_0000B7;                  /* jmp 0x00B7 */
    /* nop */                                /* nop */
L_fn_09729_0000B3:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    goto L_fn_09729_0000B8;                  /* jmp 0x00B8 */
    /* nop */                                /* nop */
L_fn_09729_0000B7:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_09729_0000B8:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x3)); /* add si, 0x3 */
    flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_09729_0000AB;   /* ja 0x00AB */
    { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp8(cpu, cpu->ah, 0x10);          /* cmp ah, 0x10 */
    if (cc_e(cpu)) goto L_fn_09729_0000CE;   /* je 0x00CE */
    goto L_fn_09729_0000D0;                  /* jmp 0x00D0 */
    /* nop */                                /* nop */
L_fn_09729_0000CE:;
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
L_fn_09729_0000D0:;
    flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
    if (cc_l(cpu)) goto L_fn_09729_0000D7;   /* jl 0x00D7 */
    goto L_fn_09729_0000D8;                  /* jmp 0x00D8 */
    /* nop */                                /* nop */
L_fn_09729_0000D7:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_09729_0000D8:;
    flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
    if (cc_ne(cpu)) goto L_fn_09729_0000DF;  /* jne 0x00DF */
    goto L_fn_09729_0000E1;                  /* jmp 0x00E1 */
    /* nop */                                /* nop */
L_fn_09729_0000DF:;
    RECOMP_TICK(cpu);
    goto L_fn_09729_0000A5;                  /* jmp 0x00A5 */
L_fn_09729_0000E1:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->di = (uint16_t)(flags_adc(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x2A), 16)); /* adc di, word cs:[0x2A] */
    if (cc_ae(cpu)) goto L_fn_09729_0000F5;  /* jae 0x00F5 */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1000)); /* add bx, 0x1000 */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
L_fn_09729_0000F5:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C))); /* add si, word cs:[0x1C] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+0x14] */
    if (cc_e(cpu)) goto L_fn_09729_000119;   /* je 0x0119 */
    RECOMP_TICK(cpu);
    goto L_fn_09729_000091;                  /* jmp 0x0091 */
L_fn_09729_000119:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x09729);
    for (int i = 0; i < 2000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        args[6] = (i % 25 == 0) ? 0 : (uint16_t)(1 + fid_rand() % 40);
        args[7] = (uint16_t)(1 + fid_rand() % 12);
        if (i % 40 == 1) { args[6] = (uint16_t)(1 + fid_rand() % 3); args[7] = 0; }
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        fid_run(fn_09729_lifted, CLEANED, &c);
    }
    fid_done("fn_09729");
    return 0;
}
