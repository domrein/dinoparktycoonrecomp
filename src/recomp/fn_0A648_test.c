/*
 * Fidelity test for fn_0A648. The lifted body is copied verbatim as fn_0A648_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * Each case plants a sprite header and an opcode stream of 20-219 random
 * non-zero bytes ended by 0, so the loops end; a quarter of the cases use
 * the screen path (destination segment 0). Clips, skip rows, height, y and
 * the mirror flag (0, 1 or 2) are bounded randomly.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED draw_rle_sprite

static void fn_0A648_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A648");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A))); /* mov ax, word ss:[bp+0x1A] */
    mem_write16(cpu, SEG_091D, 0x14, (uint16_t)(cpu->ax)); /* mov word cs:[0x14], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    mem_write16(cpu, SEG_091D, 0x24, (uint16_t)(cpu->ax)); /* mov word cs:[0x24], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
    mem_write16(cpu, SEG_091D, 0x26, (uint16_t)(cpu->ax)); /* mov word cs:[0x26], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1C))); /* mov ax, word ss:[bp+0x1C] */
    mem_write16(cpu, SEG_091D, 0x16, (uint16_t)(cpu->ax)); /* mov word cs:[0x16], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)))); /* add ax, word ss:[bp+0x18] */
    cpu->cx = (uint16_t)(0xC7);              /* mov cx, 0xC7 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_l(cpu)) goto L_fn_0A648_00004D;   /* jl 0x004D */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
L_fn_0A648_00004D:;
    mem_write16(cpu, SEG_091D, 0x12, (uint16_t)(cpu->ax)); /* mov word cs:[0x12], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x26))); /* add ax, word cs:[0x26] */
    mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(cpu->ax)); /* mov word cs:[0x10], ax */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_ne(cpu)) goto L_fn_0A648_000064;  /* jne 0x0064 */
    goto L_fn_0A648_00009C;                  /* jmp 0x009C */
    /* nop */                                /* nop */
L_fn_0A648_000064:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
    mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->cx)); /* mov word cs:[0xC], cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_0A648_000079;   /* je 0x0079 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
L_fn_0A648_000079:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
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
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add si, word ss:[bp+0xE] */
    goto L_fn_0A648_0000B2;                  /* jmp 0x00B2 */
    /* nop */                                /* nop */
L_fn_0A648_00009C:;
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov dx, word cs:[0x2A] */
    mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->dx)); /* mov word cs:[0xC], dx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
L_fn_0A648_0000B2:;
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->si)); /* mov word cs:[0xA], si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A648_0000C6;  /* jne 0x00C6 */
    goto L_fn_0A648_0000D7;                  /* jmp 0x00D7 */
    /* nop */                                /* nop */
L_fn_0A648_0000C6:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov cx, word es:[bx] */
    cpu->flags |= FLAG_DF;                   /* std */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->cx))); /* add word cs:[0xA], cx */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0xA] */
    goto L_fn_0A648_0000D8;                  /* jmp 0x00D8 */
    /* nop */                                /* nop */
L_fn_0A648_0000D7:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_0A648_0000D8:;
    cpu->di = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov di, word cs:[0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x9) + 2)); cpu->bp = _o; cpu->ds = _s; } /* lds bp, word es:[bx+0x9] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word es:[bx+0xD] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x26)); /* mov cx, word cs:[0x26] */
    if (cpu->cx == 0) goto L_fn_0A648_000115; /* jcxz 0x0115 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xC)); /* mov ax, word cs:[0xC] */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* sub word cs:[0xA], ax */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
L_fn_0A648_0000F8:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_0A648_000112;   /* je 0x0112 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_0A648_000108;   /* je 0x0108 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    if (cc_e(cpu)) goto L_fn_0A648_000115;   /* je 0x0115 */
L_fn_0A648_000108:;
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0A648_0000F8;   /* je 0x00F8 */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A648_0000F8;                  /* jmp 0x00F8 */
L_fn_0A648_000112:;
    /* jmp 0x9C87, the pop ds/di/si/es/bp; cld; retf in the middle of fn_09ACB.
     * BP is the sprite cursor here. A dispatch of that address misses, and
     * returning without these pops leaves the cursor in BP so the caller's
     * mov sp, bp collapses the stack. */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0A648_000115:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
L_fn_0A648_00011D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0A648_000112;   /* je 0x0112 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_0A648_000165;   /* je 0x0165 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov ax, word cs:[0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0xC))); /* add ax, word cs:[0xC] */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x7000);       /* cmp di, 0x7000 */
    if (cc_l(cpu)) goto L_fn_0A648_000159;   /* jl 0x0159 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->di)); /* mov word cs:[0xA], di */
L_fn_0A648_000159:;
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x10), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x10] */
L_fn_0A648_000165:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    if (cc_ne(cpu)) goto L_fn_0A648_000197;  /* jne 0x0197 */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov ax, word cs:[0xA] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_e(cpu)) goto L_fn_0A648_000185;   /* je 0x0185 */
    goto L_fn_0A648_00018D;                  /* jmp 0x018D */
    /* nop */                                /* nop */
L_fn_0A648_000185:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0xE))); /* add ax, word cs:[0xE] */
    goto L_fn_0A648_000192;                  /* jmp 0x0192 */
    /* nop */                                /* nop */
L_fn_0A648_00018D:;
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0xE))); /* sub ax, word cs:[0xE] */
L_fn_0A648_000192:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    RECOMP_TICK(cpu);
    goto L_fn_0A648_00011D;                  /* jmp 0x011D */
L_fn_0A648_000197:;
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x12)); /* mov bx, word cs:[0x12] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x10), cpu->bx); /* cmp word cs:[0x10], bx */
    if (cc_g(cpu)) goto L_fn_0A648_0001A6;   /* jg 0x01A6 */
    goto L_fn_0A648_0001A9;                  /* jmp 0x01A9 */
    /* nop */                                /* nop */
L_fn_0A648_0001A6:;
    /* jmp 0x9C87, the pop ds/di/si/es/bp; cld; retf in the middle of fn_09ACB.
     * BP is the sprite cursor here. A dispatch of that address misses, and
     * returning without these pops leaves the cursor in BP so the caller's
     * mov sp, bp collapses the stack. */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0A648_0001A9:;
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    if (cc_ne(cpu)) goto L_fn_0A648_0001B0;  /* jne 0x01B0 */
    goto L_fn_0A648_0002B2;                  /* jmp 0x02B2 */
L_fn_0A648_0001B0:;
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(0x0)); /* mov word cs:[0x20], 0x0 */
    mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(0x0)); /* mov word cs:[0x22], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov ax, word cs:[0xE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x24)); /* cmp ax, word cs:[0x24] */
    if (cc_l(cpu)) goto L_fn_0A648_0001D0;   /* jl 0x01D0 */
    goto L_fn_0A648_000229;                  /* jmp 0x0229 */
    /* nop */                                /* nop */
L_fn_0A648_0001D0:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x24)); /* cmp ax, word cs:[0x24] */
    if (cc_le(cpu)) goto L_fn_0A648_0001DC;  /* jle 0x01DC */
    goto L_fn_0A648_0001FE;                  /* jmp 0x01FE */
    /* nop */                                /* nop */
L_fn_0A648_0001DC:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_e(cpu)) goto L_fn_0A648_0001E9;   /* je 0x01E9 */
    goto L_fn_0A648_0001EE;                  /* jmp 0x01EE */
    /* nop */                                /* nop */
L_fn_0A648_0001E9:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    goto L_fn_0A648_0001F0;                  /* jmp 0x01F0 */
    /* nop */                                /* nop */
L_fn_0A648_0001EE:;
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
L_fn_0A648_0001F0:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_0A648_000288;                  /* jmp 0x0288 */
    goto L_fn_0A648_000229;                  /* jmp 0x0229 */
    /* nop */                                /* nop */
L_fn_0A648_0001FE:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x24)); /* mov ax, word cs:[0x24] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0xE))); /* sub ax, word cs:[0xE] */
L_fn_0A648_000207:;
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_g(cpu)) goto L_fn_0A648_00020F;   /* jg 0x020F */
    goto L_fn_0A648_000229;                  /* jmp 0x0229 */
    /* nop */                                /* nop */
L_fn_0A648_00020F:;
    { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x22), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x22] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A648_000220;  /* jne 0x0220 */
    goto L_fn_0A648_000224;                  /* jmp 0x0224 */
    /* nop */                                /* nop */
L_fn_0A648_000220:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    goto L_fn_0A648_000225;                  /* jmp 0x0225 */
    /* nop */                                /* nop */
L_fn_0A648_000224:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_0A648_000225:;
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A648_000207;                  /* jmp 0x0207 */
L_fn_0A648_000229:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov ax, word cs:[0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x22))); /* add ax, word cs:[0x22] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x1C))); /* sub ax, word cs:[0x1C] */
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(cpu->ax)); /* mov word cs:[0x20], ax */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x20), 0x0); /* cmp word cs:[0x20], 0x0 */
    if (cc_l(cpu)) goto L_fn_0A648_000248;   /* jl 0x0248 */
    goto L_fn_0A648_000251;                  /* jmp 0x0251 */
    /* nop */                                /* nop */
L_fn_0A648_000248:;
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(0x0)); /* mov word cs:[0x20], 0x0 */
    goto L_fn_0A648_000272;                  /* jmp 0x0272 */
L_fn_0A648_000251:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x20), cpu->cx); /* cmp word cs:[0x20], cx */
    if (cc_ge(cpu)) goto L_fn_0A648_00025B;  /* jge 0x025B */
    goto L_fn_0A648_000262;                  /* jmp 0x0262 */
    /* nop */                                /* nop */
L_fn_0A648_00025B:;
    mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(cpu->cx)); /* mov word cs:[0x20], cx */
    goto L_fn_0A648_000288;                  /* jmp 0x0288 */
L_fn_0A648_000262:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x20), 0x0); /* cmp word cs:[0x20], 0x0 */
    if (cc_g(cpu)) goto L_fn_0A648_00026D;   /* jg 0x026D */
    goto L_fn_0A648_000272;                  /* jmp 0x0272 */
    /* nop */                                /* nop */
L_fn_0A648_00026D:;
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x20))); /* sub cx, word cs:[0x20] */
L_fn_0A648_000272:;
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x1); /* cmp word cs:[0x14], 0x1 */
    if (cc_e(cpu)) goto L_fn_0A648_00027D;   /* je 0x027D */
    goto L_fn_0A648_000286;                  /* jmp 0x0286 */
    /* nop */                                /* nop */
L_fn_0A648_00027D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0A648_00027D; /* loop 0x027D */
    goto L_fn_0A648_000288;                  /* jmp 0x0288 */
    /* nop */                                /* nop */
L_fn_0A648_000286:;
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
L_fn_0A648_000288:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x20))); /* add si, word cs:[0x20] */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A648_0002A5;  /* jne 0x02A5 */
    goto L_fn_0A648_0002AD;                  /* jmp 0x02AD */
    /* nop */                                /* nop */
L_fn_0A648_0002A5:;
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x20))); /* sub di, word cs:[0x20] */
    goto L_fn_0A648_0002B2;                  /* jmp 0x02B2 */
    /* nop */                                /* nop */
L_fn_0A648_0002AD:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x20))); /* add di, word cs:[0x20] */
L_fn_0A648_0002B2:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    RECOMP_TICK(cpu);
    goto L_fn_0A648_00011D;                  /* jmp 0x011D */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x0A648);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        {
            uint16_t hseg = fid_rand16(), hoff = fid_rand16();
            uint16_t sseg = fid_rand16(), soff = (uint16_t)(fid_rand() % 0xF000);
            int n = 20 + (int)(fid_rand() % 200);
            args[0] = hoff;
            args[1] = hseg;
            fid_poke16(hseg, hoff, (uint16_t)(fid_rand() % 80));
            fid_poke16(hseg, (uint16_t)(hoff + 9), soff);
            fid_poke16(hseg, (uint16_t)(hoff + 11), sseg);
            for (int k = 0; k < n; k++) {
                uint8_t b = (uint8_t)fid_rand();
                if (b == 0 || fid_rand() % 25 == 0)
                    b = (uint8_t)(0x80 | (fid_rand() & 0x7F));
                fid_poke8(sseg, (uint16_t)(soff + k), b);
            }
            fid_poke8(sseg, (uint16_t)(soff + n), 0);
            if (i % 4 == 0)
                args[3] = 0;                    /* screen path */
            else
                fid_poke16(args[3], args[2], (uint16_t)(fid_rand() % 700));
            args[4] = (uint16_t)(fid_rand() % 640);
            args[5] = (uint16_t)(fid_rand() % 230);
            args[6] = (uint16_t)(fid_rand() % 40);
            args[7] = (uint16_t)(fid_rand() % 90);
            args[8] = (uint16_t)(fid_rand() % 6);
            args[9] = (uint16_t)(fid_rand() % 260);
            args[10] = (uint16_t)((i % 5 == 0) ? 2 : (fid_rand() & 1));
        }
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        fid_run(fn_0A648_lifted, CLEANED, &c);
    }
    fid_done("fn_0A648");
    return 0;
}
