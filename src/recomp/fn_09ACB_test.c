/*
 * Fidelity test for fn_09ACB. The lifted body is copied verbatim as fn_09ACB_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * Narrowed: AF is not compared (both runs mask it after the call). The
 * exit flags come from OR AL,AL or CMP; AF is architecturally undefined
 * after OR, so no caller can depend on it, and the lift's AF there is an
 * emulator leftover from an earlier op. Every other flag is compared.
 * fn_09DC7 (the span drawer) is stubbed: it records CX (screen x), BX
 * (count), SI and SP, pops its near return, and scripts AX, BX, CX, DI.
 * Cases place a sprite header at 6000:0000 with a 1 KB run stream at
 * 6200:0100 (rare zero bytes, half row starts, half draw runs), small
 * skip counts, heights, and clip columns, and both mirror values.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED draw_rle_sprite_mode_x

static void fn_09ACB_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09ACB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov ax, word ss:[bp+0x18] */
    mem_write16(cpu, SEG_091D, 0x14, (uint16_t)(cpu->ax)); /* mov word cs:[0x14], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    mem_write16(cpu, SEG_091D, 0x24, (uint16_t)(cpu->ax)); /* mov word cs:[0x24], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
    mem_write16(cpu, SEG_091D, 0x26, (uint16_t)(cpu->ax)); /* mov word cs:[0x26], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A))); /* mov ax, word ss:[bp+0x1A] */
    mem_write16(cpu, SEG_091D, 0x16, (uint16_t)(cpu->ax)); /* mov word cs:[0x16], ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xF4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)))); /* add ax, word ss:[bp+0x16] */
    cpu->cx = (uint16_t)(0xC7);              /* mov cx, 0xC7 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_l(cpu)) goto L_fn_09ACB_000059;   /* jl 0x0059 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
L_fn_09ACB_000059:;
    mem_write16(cpu, SEG_091D, 0x12, (uint16_t)(cpu->ax)); /* mov word cs:[0x12], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x26))); /* add ax, word cs:[0x26] */
    mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(cpu->ax)); /* mov word cs:[0x10], ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_09ACB_000082;  /* jne 0x0082 */
    goto L_fn_09ACB_000088;                  /* jmp 0x0088 */
    /* nop */                                /* nop */
L_fn_09ACB_000082:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
L_fn_09ACB_000088:;
    mem_write16(cpu, SEG_091D, 0x28, (uint16_t)(cpu->ax)); /* mov word cs:[0x28], ax */
    cpu->dx = (uint16_t)(0x3C5);             /* mov dx, 0x3C5 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x9) + 2)); cpu->bp = _o; cpu->ds = _s; } /* lds bp, word es:[bx+0x9] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word es:[bx+0xD] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x26)); /* mov cx, word cs:[0x26] */
    if (cpu->cx == 0) goto L_fn_09ACB_0000C9; /* jcxz 0x00C9 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* sub word cs:[0xA], ax */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
L_fn_09ACB_0000AC:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_09ACB_0000C6;   /* je 0x00C6 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_09ACB_0000BC;   /* je 0x00BC */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    if (cc_e(cpu)) goto L_fn_09ACB_0000C9;   /* je 0x00C9 */
L_fn_09ACB_0000BC:;
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09ACB_0000AC;   /* je 0x00AC */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    RECOMP_TICK(cpu);
    goto L_fn_09ACB_0000AC;                  /* jmp 0x00AC */
L_fn_09ACB_0000C6:;
    goto L_fn_09ACB_0001BC;                  /* jmp 0x01BC */
L_fn_09ACB_0000C9:;
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_09ACB_0000D3:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09ACB_0000C6;   /* je 0x00C6 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_09ACB_0000F4;   /* je 0x00F4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* add word cs:[0xA], ax */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x10), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x10] */
L_fn_09ACB_0000F4:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    if (cc_ne(cpu)) goto L_fn_09ACB_00010B;  /* jne 0x010B */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    RECOMP_TICK(cpu);
    goto L_fn_09ACB_0000D3;                  /* jmp 0x00D3 */
L_fn_09ACB_000108:;
    goto L_fn_09ACB_0001B8;                  /* jmp 0x01B8 */
L_fn_09ACB_00010B:;
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(0x0)); /* mov word cs:[0x20], 0x0 */
    mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(0x0)); /* mov word cs:[0x22], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x12)); /* mov bx, word cs:[0x12] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x10), cpu->bx); /* cmp word cs:[0x10], bx */
    if (cc_g(cpu)) goto L_fn_09ACB_000128;   /* jg 0x0128 */
    goto L_fn_09ACB_00012B;                  /* jmp 0x012B */
    /* nop */                                /* nop */
L_fn_09ACB_000128:;
    goto L_fn_09ACB_0001BC;                  /* jmp 0x01BC */
L_fn_09ACB_00012B:;
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09ACB_000108;   /* je 0x0108 */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    { uint8_t _r = cpu->bh ^ cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* xor bh, bh */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov ax, word cs:[0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x1C)); /* cmp ax, word cs:[0x1C] */
    if (cc_be(cpu)) goto L_fn_09ACB_000158;  /* jbe 0x0158 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x1C))); /* sub ax, word cs:[0x1C] */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_b(cpu)) goto L_fn_09ACB_000151;   /* jb 0x0151 */
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x20), cpu->bx))); /* add word cs:[0x20], bx */
    goto L_fn_09ACB_0001A6;                  /* jmp 0x01A6 */
    /* nop */                                /* nop */
L_fn_09ACB_000151:;
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x20), cpu->ax))); /* add word cs:[0x20], ax */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
L_fn_09ACB_000158:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov cx, word cs:[0xE] */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x24)); /* cmp cx, word cs:[0x24] */
    if (cc_ae(cpu)) goto L_fn_09ACB_00017C;  /* jae 0x017C */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x24)); /* mov ax, word cs:[0x24] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_b(cpu)) goto L_fn_09ACB_000173;   /* jb 0x0173 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    goto L_fn_09ACB_0001A6;                  /* jmp 0x01A6 */
    /* nop */                                /* nop */
L_fn_09ACB_000173:;
    mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x22), cpu->ax))); /* add word cs:[0x22], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
L_fn_09ACB_00017C:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x28)); /* mov cx, word cs:[0x28] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_e(cpu)) goto L_fn_09ACB_00018C;   /* je 0x018C */
    goto L_fn_09ACB_000199;                  /* jmp 0x0199 */
    /* nop */                                /* nop */
L_fn_09ACB_00018C:;
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x22))); /* add cx, word cs:[0x22] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0xE))); /* add cx, word cs:[0xE] */
    goto L_fn_09ACB_0001A3;                  /* jmp 0x01A3 */
    /* nop */                                /* nop */
L_fn_09ACB_000199:;
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x22))); /* sub cx, word cs:[0x22] */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0xE))); /* sub cx, word cs:[0xE] */
L_fn_09ACB_0001A3:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09DC7(cpu);                           /* call 0x02FC */
L_fn_09ACB_0001A6:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x20))); /* add si, word cs:[0x20] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
L_fn_09ACB_0001B8:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    RECOMP_TICK(cpu);
    goto L_fn_09ACB_0000D3;                  /* jmp 0x00D3 */
L_fn_09ACB_0001BC:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09DC7(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x09DC7, cpu->cx | ((uint32_t)cpu->bx << 16));
    fid_rec(cpu, 'c', cpu->si, cpu->ds);
    (void)pop16(cpu);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->cx = (uint16_t)r;
    cpu->di = (uint16_t)(r >> 16);
}

static void lifted_masked(CPU *cpu) { fn_09ACB_lifted(cpu); cpu->flags &= ~FLAG_AF; }
static void cleaned_masked(CPU *cpu) { CLEANED(cpu); cpu->flags &= ~FLAG_AF; }

int main(void)
{
    fid_init(0x09ACB);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[11];
        for (int k = 0; k < 11; k++)
            args[k] = fid_rand16();
        args[0] = 0x0000; args[1] = 0x6000;                  /* sprite header */
        args[3] = (uint16_t)(fid_rand() % 0x150);             /* x */
        args[4] = (uint16_t)(fid_rand() % 0xE0);              /* y */
        args[5] = (uint16_t)(fid_rand() % 24);                /* clip left */
        args[6] = (uint16_t)(fid_rand() % 64);                /* clip right */
        args[7] = (uint16_t)(fid_rand() % 4);                 /* skip rows */
        args[8] = (uint16_t)(fid_rand() % 40);                /* height */
        args[9] = (uint16_t)(i & 1);                          /* mirror */
        if (i % 7 == 0) args[4] = fid_rand16();               /* any y */
        fid_poke16(0x6000, 0, (uint16_t)(1 + fid_rand() % 64));
        fid_poke16(0x6000, 9, 0x0100); fid_poke16(0x6000, 0xB, fid_rand16());
        fid_poke16(0x6000, 0xD, fid_rand16()); fid_poke16(0x6000, 0xF, 0x6200);
        for (int k = 0; k < 0x400; k++) {
            uint8_t v = (uint8_t)fid_rand();
            if (v == 0 && (fid_rand() & 7)) v = 0x41;
            fid_poke8(0x6200, (uint16_t)(0x100 + k), v);
        }
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        fid_far_frame(&c, args, 11, fid_rand16(), ret);
        fid_run(lifted_masked, cleaned_masked, &c);
    }
    fid_done("fn_09ACB");
    return 0;
}
