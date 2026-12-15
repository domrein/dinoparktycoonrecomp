/*
 * Fidelity test for fn_0A905. The lifted body is copied verbatim as
 * fn_0A905_lifted. Harness: src/recomp/test/harness.h (full CPU, full
 * memory, dispatch log). No direct caller; only the dispatch table reaches
 * it, so the full exit state is compared.
 *
 * Each case plants a sprite header with far pointers to a control stream
 * and to pixel bytes. The stream is random non-zero bytes with a 0 at a
 * random place (so rows, skips and copies of every length run, and the
 * row-skip loop sometimes meets the 0 and takes the unbalanced exit).
 * Destination segment 0 (screen, 0xA000) and non-zero (bitmap, with the
 * DS += 0x1000 high-word loop and the 0x7000 renormalize), mirror on and
 * off, skip counts 0..5, random registers, flags (DF random) and memory.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED fn_0A905_lifted

static void fn_0A905_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A905");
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
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x26))); /* add ax, word cs:[0x26] */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_ne(cpu)) goto L_fn_0A905_00004D;  /* jne 0x004D */
    goto L_fn_0A905_00008A;                  /* jmp 0x008A */
    /* nop */                                /* nop */
L_fn_0A905_00004D:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov dx, word ds:[si] */
    mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->dx)); /* mov word cs:[0xC], dx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_0A905_000060:;
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0A905_000067;  /* jne 0x0067 */
    goto L_fn_0A905_000071;                  /* jmp 0x0071 */
    /* nop */                                /* nop */
L_fn_0A905_000067:;
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A905_000060;                  /* jmp 0x0060 */
L_fn_0A905_000071:;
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
    goto L_fn_0A905_0000A0;                  /* jmp 0x00A0 */
    /* nop */                                /* nop */
L_fn_0A905_00008A:;
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov dx, word cs:[0x2A] */
    mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->dx)); /* mov word cs:[0xC], dx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
L_fn_0A905_0000A0:;
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->si)); /* mov word cs:[0xA], si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A905_0000B4;  /* jne 0x00B4 */
    goto L_fn_0A905_0000C5;                  /* jmp 0x00C5 */
    /* nop */                                /* nop */
L_fn_0A905_0000B4:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov cx, word es:[bx] */
    cpu->flags |= FLAG_DF;                   /* std */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->cx))); /* add word cs:[0xA], cx */
    { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0xA] */
    goto L_fn_0A905_0000C6;                  /* jmp 0x00C6 */
    /* nop */                                /* nop */
L_fn_0A905_0000C5:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_0A905_0000C6:;
    cpu->di = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov di, word cs:[0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x9) + 2)); cpu->bp = _o; cpu->ds = _s; } /* lds bp, word es:[bx+0x9] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word es:[bx+0xD] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x26)); /* mov cx, word cs:[0x26] */
    if (cpu->cx == 0) goto L_fn_0A905_000103; /* jcxz 0x0103 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xC)); /* mov ax, word cs:[0xC] */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* sub word cs:[0xA], ax */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
L_fn_0A905_0000E6:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_0A905_0000F2;  /* jne 0x00F2 */
    goto L_fn_0A905_000183;                  /* jmp 0x0183 */
L_fn_0A905_0000F2:;
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_0A905_0000F9;   /* je 0x00F9 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    if (cc_e(cpu)) goto L_fn_0A905_000103;   /* je 0x0103 */
L_fn_0A905_0000F9:;
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0A905_0000E6;   /* je 0x00E6 */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A905_0000E6;                  /* jmp 0x00E6 */
L_fn_0A905_000103:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov dx, word cs:[0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xC)); /* mov bx, word cs:[0xC] */
L_fn_0A905_00010F:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_0A905_000183;   /* je 0x0183 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_0A905_00014F;   /* je 0x014F */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, cpu->bx, 16)); /* adc dx, bx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->dx)); /* mov word cs:[0xA], dx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    flags_cmp16(cpu, cpu->di, 0x7000);       /* cmp di, 0x7000 */
    if (cc_l(cpu)) goto L_fn_0A905_00014D;   /* jl 0x014D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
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
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->di)); /* mov word cs:[0xA], di */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
L_fn_0A905_00014D:;
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
L_fn_0A905_00014F:;
    flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
    if (cc_ne(cpu)) goto L_fn_0A905_000167;  /* jne 0x0167 */
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A905_000163;  /* jne 0x0163 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A905_00010F;                  /* jmp 0x010F */
L_fn_0A905_000163:;
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0A905_00010F;                  /* jmp 0x010F */
L_fn_0A905_000167:;
    { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0A905_00010F;   /* je 0x010F */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0A905_00017B;  /* jne 0x017B */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    RECOMP_TICK(cpu);
    goto L_fn_0A905_00010F;                  /* jmp 0x010F */
L_fn_0A905_00017B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0A905_00017B; /* loop 0x017B */
    RECOMP_TICK(cpu);
    goto L_fn_0A905_00010F;                  /* jmp 0x010F */
L_fn_0A905_000183:;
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
    fid_init(0x0A905);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        uint16_t hseg = (uint16_t)(0x2000 + fid_rand() % 0x4000), hoff = fid_rand16() % 0xFF00;
        uint16_t sseg = (uint16_t)(0x2000 + fid_rand() % 0x4000), soff = fid_rand16();
        uint16_t len = (uint16_t)(1 + fid_rand() % 300);
        uint16_t strides[3] = { 0x50, 0xA0, fid_rand16() };
        fid_poke16(SEG_091D, 0x2C, strides[i % 3]);
        fid_poke16(hseg, hoff, (uint16_t)(fid_rand() % 100));      /* width */
        fid_poke16(hseg, (uint16_t)(hoff + 9), soff);
        fid_poke16(hseg, (uint16_t)(hoff + 11), sseg);
        for (uint16_t k = 0; k <= len; k++) {
            uint8_t b = (uint8_t)fid_rand();
            if (b == 0) b = 0x80;
            fid_poke8(sseg, (uint16_t)(soff + k), k == len ? 0 : b);
        }
        args[0] = hoff; args[1] = hseg;
        args[2] = fid_rand16();
        args[3] = (i % 2) ? 0 : fid_rand16();                       /* dest seg; 0 = screen */
        if (args[3]) fid_poke16(args[3], args[2], (uint16_t)(fid_rand() % 700));
        args[4] = (uint16_t)(fid_rand() % 700);                     /* x */
        args[5] = (i % 5 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 300); /* y */
        args[6] = fid_rand16(); args[7] = fid_rand16();
        args[8] = (uint16_t)(fid_rand() % 6);                       /* skip rows */
        args[9] = fid_rand16();
        args[10] = (i % 4 < 2) ? 0 : fid_rand16();                  /* mirror */
        args[11] = fid_rand16();
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        fid_run(fn_0A905_lifted, CLEANED, &c);
    }
    fid_done("fn_0A905");
    return 0;
}
