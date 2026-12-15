/*
 * Fidelity test for fn_0B0C3. The lifted body is copied verbatim as
 * fn_0B0C3_lifted. Harness: src/recomp/test/harness.h (full CPU, full
 * memory, dispatch log). fn_0B0C3 has no direct caller; it is reached only
 * through the dispatch table, so the full exit state is compared.
 *
 * Cases: random registers, flags (DF random) and memory, with rows and
 * columns kept small so a case stays fast; mirror on and off; strides
 * 0x140, 0x280 and random; y and x near 16-bit wrap so the MUL overflow
 * and ADC carry paths (ES += 0x1000) run; source pointers with random
 * offsets so the paragraph normalize is exercised; a few rows=0/cols=0
 * cases (65536 iterations) and retf IP 0 / 0xFFFF.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED fn_0B0C3_lifted

static void fn_0B0C3_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0B0C3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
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
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov cx, word ss:[bp+0x10] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0B0C3_00005D;  /* jne 0x005D */
    goto L_fn_0B0C3_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_0B0C3_00005D:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_0B0C3_000065:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add bx, word ss:[bp+0xE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov dx, word ss:[bp+0x12] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)), 0x0); /* cmp word ss:[bp+0x18], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B0C3_000078;   /* je 0x0078 */
    goto L_fn_0B0C3_0000A3;                  /* jmp 0x00A3 */
    /* nop */                                /* nop */
L_fn_0B0C3_000078:;
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov cx, word ss:[bp+0x14] */
L_fn_0B0C3_00007D:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_0B0C3_000085;   /* je 0x0085 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_0B0C3_000085:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0B0C3_00008A; /* loop 0x008A */
    goto L_fn_0B0C3_00008C;                  /* jmp 0x008C */
L_fn_0B0C3_00008A:;
    RECOMP_TICK(cpu);
    goto L_fn_0B0C3_00007D;                  /* jmp 0x007D */
L_fn_0B0C3_00008C:;
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc bx, word cs:[0x2C] */
    if (cc_ae(cpu)) goto L_fn_0B0C3_00009B;  /* jae 0x009B */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_0B0C3_00009B:;
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    if (cc_e(cpu)) goto L_fn_0B0C3_0000A0;   /* je 0x00A0 */
    RECOMP_TICK(cpu);
    goto L_fn_0B0C3_000078;                  /* jmp 0x0078 */
L_fn_0B0C3_0000A0:;
    goto L_fn_0B0C3_0000CF;                  /* jmp 0x00CF */
    /* nop */                                /* nop */
L_fn_0B0C3_0000A3:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)))); /* add bx, word ss:[bp+0x16] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
L_fn_0B0C3_0000A7:;
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov cx, word ss:[bp+0x14] */
L_fn_0B0C3_0000AC:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_0B0C3_0000B4;   /* je 0x00B4 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_0B0C3_0000B4:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0B0C3_0000B9; /* loop 0x00B9 */
    goto L_fn_0B0C3_0000BB;                  /* jmp 0x00BB */
L_fn_0B0C3_0000B9:;
    RECOMP_TICK(cpu);
    goto L_fn_0B0C3_0000AC;                  /* jmp 0x00AC */
L_fn_0B0C3_0000BB:;
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc bx, word cs:[0x2C] */
    if (cc_ae(cpu)) goto L_fn_0B0C3_0000CA;  /* jae 0x00CA */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_0B0C3_0000CA:;
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    if (cc_e(cpu)) goto L_fn_0B0C3_0000CF;   /* je 0x00CF */
    RECOMP_TICK(cpu);
    goto L_fn_0B0C3_0000A7;                  /* jmp 0x00A7 */
L_fn_0B0C3_0000CF:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B0C3);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[10];
        uint16_t strides[3] = { 0x140, 0x280, fid_rand16() };
        uint16_t stride = strides[i % 3];
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        fid_poke16(SEG_091D, 0x2C, stride);
        args[0] = fid_rand16();                       /* src off */
        args[1] = fid_rand16();                       /* src seg */
        args[2] = fid_rand16();                       /* dst off */
        args[3] = fid_rand16();                       /* dst seg */
        args[4] = (i % 5 == 0) ? (uint16_t)(0xFF00 + (fid_rand() & 0xFF)) : (uint16_t)(fid_rand() % 640); /* x */
        args[5] = (i % 4 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 400);  /* y */
        args[6] = (uint16_t)(1 + fid_rand() % 6);     /* rows */
        args[7] = (uint16_t)(1 + fid_rand() % 24);    /* cols */
        args[8] = fid_rand16() % 64;                  /* width */
        args[9] = (i & 1) ? 0 : fid_rand16();         /* mirror */
        if (i == 10) args[6] = 0, args[7] = 1;        /* 65536 rows */
        if (i == 11) args[7] = 0, args[6] = 1;        /* 65536 columns */
        if (i == 12) args[9] = 0, args[7] = 0, args[6] = 1;
        fid_far_frame(&c, args, 10, fid_rand16(), ret);
        fid_run(fn_0B0C3_lifted, CLEANED, &c);
    }
    fid_done("fn_0B0C3");
    return 0;
}
