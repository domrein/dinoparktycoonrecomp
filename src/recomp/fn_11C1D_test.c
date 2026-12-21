/*
 * Fidelity test for fn_11C1D (list_control_handler).
 * Stubs fn_10F4A, fn_10FD9, fn_1101A, fn_0B977, fn_135BA, fn_06A12, fn_06939, fn_12D38, fn_12E9A, fn_0FA1E, fn_127BB, fn_05E79 and fn_05EE3.
 * fn_10F4A returns a font height of 1..12 (row height 3..14). fn_05E79 copies the far string like strcpy and fn_05EE3 returns its length like far_strlen_or_zero, so the trim loop runs on real strings; fn_10FD9 returns the length * 6.
 * Message cycles through 0x32, 0x35, 0x36, 0x3C, 1, 2, 3, 0, 4 and 0x37, random in 1 of 8 cases.
 * The item array has 0..11 items and a 0:0 terminator; count/top/visible/selection globals are set to match.
 * Mouse x is left of, at, or right of DI - 8; mouse y is in the upper or lower half.
 * ds:[0xA27E] (Mode X driver), ds:[0x42A4] and the title pointer is 0:0 in 1 of 7 cases. ds:[0x3DE4] is 0 in 1 of 4 cases.
 * Branch coverage is counted from the lifted run's callee log and printed.
 * Full CPU, memory, and event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

void list_control_handler(CPU *cpu);
#define CLEANED list_control_handler

FID_FAR_STUB(fn_06939, 0x06939)
FID_FAR_STUB(fn_06A12, 0x06A12)
FID_FAR_STUB(fn_0B977, 0x0B977)
FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_127BB, 0x127BB)
FID_FAR_STUB(fn_12D38, 0x12D38)
FID_FAR_STUB(fn_12E9A, 0x12E9A)
FID_FAR_STUB(fn_135BA, 0x135BA)

static uint8_t peek8(uint16_t seg, uint16_t off) { return fid_mem[fid_side][SEG_OFF(seg, off)]; }
static void put8(uint16_t seg, uint16_t off, uint8_t v) { fid_mem[fid_side][SEG_OFF(seg, off)] = v; }

/* Record the call like fid_stub, but leave the scripted input stream alone. */
static void record_call(CPU *cpu, uint32_t addr)
{
    uint16_t base = 4;
    fid_rec(cpu, 'C', addr, cpu->sp);
    for (int k = 0; k < 8; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + base + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static uint16_t g_font_h = 8;

void fn_10F4A(CPU *cpu)
{
    record_call(cpu, 0x10F4A);
    cpu->ax = g_font_h;
}

static uint16_t str_len(uint16_t seg, uint16_t off)
{
    uint16_t n = 0;
    while (n < 250 && peek8(seg, (uint16_t)(off + n)) != 0)
        n++;
    return n;
}

void fn_05EE3(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    record_call(cpu, 0x05EE3);
    cpu->ax = str_len(seg, off);
}

void fn_05E79(CPU *cpu)
{
    uint16_t dst_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t dst_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t src_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t src_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    record_call(cpu, 0x05E79);
    for (uint16_t n = 0; n < 250; n++) {
        uint8_t ch = peek8(src_seg, (uint16_t)(src_off + n));
        put8(dst_seg, (uint16_t)(dst_off + n), ch);
        if (ch == 0)
            break;
    }
    cpu->ax = dst_off;
    cpu->dx = dst_seg;
}

void fn_10FD9(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    record_call(cpu, 0x10FD9);
    cpu->ax = (uint16_t)(str_len(seg, off) * 6);
}

void fn_1101A(CPU *cpu)
{
    record_call(cpu, 0x1101A);
}

static void fn_11C1D_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_11C1D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x74)); /* sub sp, 0x74 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_11C1D_000013;   /* ja 0x0013 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_11C1D_000013:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10F4A(cpu);                           /* call 0xF32D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_11C1D_00006D;   /* je 0x006D */
    if (cc_g(cpu)) goto L_fn_11C1D_000052;   /* jg 0x0052 */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_11C1D_00003F;  /* jne 0x003F */
    goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
L_fn_11C1D_00003F:;
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_11C1D_000047;  /* jne 0x0047 */
    goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
L_fn_11C1D_000047:;
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_ne(cpu)) goto L_fn_11C1D_00004F;  /* jne 0x004F */
    goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
L_fn_11C1D_00004F:;
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_000052:;
    flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
    if (cc_ne(cpu)) goto L_fn_11C1D_00005A;  /* jne 0x005A */
    goto L_fn_11C1D_0001B6;                  /* jmp 0x01B6 */
L_fn_11C1D_00005A:;
    flags_cmp16(cpu, cpu->ax, 0x36);         /* cmp ax, 0x36 */
    if (cc_ne(cpu)) goto L_fn_11C1D_000062;  /* jne 0x0062 */
    goto L_fn_11C1D_000457;                  /* jmp 0x0457 */
L_fn_11C1D_000062:;
    flags_cmp16(cpu, cpu->ax, 0x3C);         /* cmp ax, 0x3C */
    if (cc_ne(cpu)) goto L_fn_11C1D_00006A;  /* jne 0x006A */
    goto L_fn_11C1D_0001EE;                  /* jmp 0x01EE */
L_fn_11C1D_00006A:;
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_00006D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ds, 0xA412, (uint16_t)(cpu->ax)); /* mov word ds:[0xA412], ax */
    mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(0x0)); /* mov word ds:[0xA414], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
    mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(0x0)); /* mov word ds:[0xA41E], 0x0 */
    mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(0x0)); /* mov word ds:[0xA41C], 0x0 */
    mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* sub word es:[bx+0xA], 0x2 */
    goto L_fn_11C1D_0000A5;                  /* jmp 0x00A5 */
L_fn_11C1D_00009E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xA] */
L_fn_11C1D_0000A5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00AD; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_11C1D_00009E;  /* jne 0x009E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00B9; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0xA41A, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41A], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* add word es:[bx+0xA], 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_11C1D_00010B;   /* je 0x010B */
    goto L_fn_11C1D_0000D4;                  /* jmp 0x00D4 */
L_fn_11C1D_0000CD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x4] */
L_fn_11C1D_0000D4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00DF; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_11C1D_0000CD;  /* jne 0x00CD */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    goto L_fn_11C1D_0000FF;                  /* jmp 0x00FF */
L_fn_11C1D_0000F7:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
L_fn_11C1D_0000FF:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0105; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_11C1D_0000F7;  /* jne 0x00F7 */
L_fn_11C1D_00010B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
    if (cc_e(cpu)) goto L_fn_11C1D_000162;   /* je 0x0162 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* sub ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xF3BC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xF3FD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_11C1D_000162:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_0001B6:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41E], ax */
    mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(cpu->dx)); /* mov word ds:[0xA41C], dx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_11C1D_0001CD;                  /* jmp 0x01CD */
L_fn_11C1D_0001CC:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_11C1D_0001CD:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_11C1D_0001CC;  /* jne 0x01CC */
    mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(cpu->si)); /* mov word ds:[0xA414], si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
L_fn_11C1D_0001EE:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
    if (cc_g(cpu)) goto L_fn_11C1D_000212;   /* jg 0x0212 */
    goto L_fn_11C1D_000341;                  /* jmp 0x0341 */
L_fn_11C1D_000212:;
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xD)); /* sub di, 0xD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_12D38(cpu);                           /* call 0x111B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0246; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x42D5);            /* mov ax, 0x42D5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xF3FD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_12D38(cpu);                           /* call 0x111B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x02B5; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x42D7);            /* mov ax, 0x42D7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xF3FD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x1)); /* mov word ds:[0xA420], 0x1 */
L_fn_11C1D_000341:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* sub ax, word es:[bx+0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_12E9A(cpu);                           /* call 0x127D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
    if (cc_le(cpu)) goto L_fn_11C1D_00038F;  /* jle 0x038F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
L_fn_11C1D_00038F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov si, word ds:[0xA418] */
    goto L_fn_11C1D_00043A;                  /* jmp 0x043A */
L_fn_11C1D_000396:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x6], 0xF9 */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA416)); /* cmp si, word ds:[0xA416] */
    if (cc_ne(cpu)) goto L_fn_11C1D_0003C9;  /* jne 0x03C9 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF7)); /* mov word ss:[bp+-0x6], 0xF7 */
L_fn_11C1D_0003C9:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_000404;                  /* jmp 0x0404 */
L_fn_11C1D_0003EB:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea dx, word ss:[bp+-0x74] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
L_fn_11C1D_000404:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xF3BC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_11C1D_0003EB;   /* jg 0x03EB */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xF3FD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_11C1D_00043A:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp si, word ss:[bp+-0xA] */
    if (cc_ge(cpu)) goto L_fn_11C1D_000442;  /* jge 0x0442 */
    RECOMP_TICK(cpu);
    goto L_fn_11C1D_000396;                  /* jmp 0x0396 */
L_fn_11C1D_000442:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
    if (cc_e(cpu)) goto L_fn_11C1D_00044C;   /* je 0x044C */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_00044C:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_000457:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp dx, word ss:[bp+0xE] */
    if (cc_g(cpu)) goto L_fn_11C1D_000481;   /* jg 0x0481 */
    if (cc_ne(cpu)) goto L_fn_11C1D_00046D;  /* jne 0x046D */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
    if (cc_a(cpu)) goto L_fn_11C1D_000481;   /* ja 0x0481 */
L_fn_11C1D_00046D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp dx, word ss:[bp+0xE] */
    if (cc_g(cpu)) goto L_fn_11C1D_000487;   /* jg 0x0487 */
    if (cc_ne(cpu)) goto L_fn_11C1D_000481;  /* jne 0x0481 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
    if (cc_a(cpu)) goto L_fn_11C1D_000487;   /* ja 0x0487 */
L_fn_11C1D_000481:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
L_fn_11C1D_000487:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_0004A3:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax & 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA420), 0x0); /* cmp word ds:[0xA420], 0x0 */
    if (cc_ne(cpu)) goto L_fn_11C1D_0004BC;  /* jne 0x04BC */
    goto L_fn_11C1D_00065C;                  /* jmp 0x065C */
L_fn_11C1D_0004BC:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_l(cpu)) goto L_fn_11C1D_0004C9;   /* jl 0x04C9 */
    goto L_fn_11C1D_00065C;                  /* jmp 0x065C */
L_fn_11C1D_0004C9:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    if (cc_g(cpu)) goto L_fn_11C1D_0004E5;   /* jg 0x04E5 */
    goto L_fn_11C1D_000574;                  /* jmp 0x0574 */
L_fn_11C1D_0004E5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
    if (cc_ne(cpu)) goto L_fn_11C1D_000551;  /* jne 0x0551 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA418), 0x0); /* cmp word ds:[0xA418], 0x0 */
    if (cc_ne(cpu)) goto L_fn_11C1D_0004F5;  /* jne 0x04F5 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_0004F5:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
    if (cc_l(cpu)) goto L_fn_11C1D_000507;   /* jl 0x0507 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* sub word ds:[0xA418], ax */
    goto L_fn_11C1D_00050D;                  /* jmp 0x050D */
L_fn_11C1D_000507:;
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(0x0)); /* mov word ds:[0xA418], 0x0 */
L_fn_11C1D_00050D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_127BB(cpu);                           /* call 0x0B9E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_000551:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x42D5)); /* mov word ss:[bp+-0x10], 0x42D5 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0569; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_11C1D_000608;                  /* jmp 0x0608 */
L_fn_11C1D_000574:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
    if (cc_ne(cpu)) goto L_fn_11C1D_0005E2;  /* jne 0x05E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA418)); /* cmp ax, word ds:[0xA418] */
    if (cc_g(cpu)) goto L_fn_11C1D_000587;   /* jg 0x0587 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_000587:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov dx, word ds:[0xA414] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_g(cpu)) goto L_fn_11C1D_0005A4;   /* jg 0x05A4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* add word ds:[0xA418], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
L_fn_11C1D_0005A4:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_127BB(cpu);                           /* call 0x0B9E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_0005E2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x42D7)); /* mov word ss:[bp+-0x10], 0x42D7 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0600; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_11C1D_000608:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x1); /* cmp word ss:[bp+0xA], 0x1 */
    if (cc_ne(cpu)) goto L_fn_11C1D_000615;  /* jne 0x0615 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xFB)); /* mov word ss:[bp+-0x6], 0xFB */
    goto L_fn_11C1D_00061A;                  /* jmp 0x061A */
L_fn_11C1D_000615:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x6], 0xF9 */
L_fn_11C1D_00061A:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xF3FD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_11C1D_0006BF;  /* jne 0x06BF */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_00065C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
    if (cc_ne(cpu)) goto L_fn_11C1D_0006BF;  /* jne 0x06BF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* sub ax, word es:[bx+0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x066E; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov dx, word ds:[0xA418] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->dx)); /* mov word ds:[0xA416], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
    if (cc_l(cpu)) goto L_fn_11C1D_00068B;   /* jl 0x068B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
L_fn_11C1D_00068B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135BA(cpu);                           /* call 0x199D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_127BB(cpu);                           /* call 0x0B9E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
L_fn_11C1D_0006BF:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static int count_calls(const FidEv *ev, int n, uint32_t addr)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        if (ev[i].kind == 'C' && ev[i].a == addr)
            c++;
    return c;
}

int main(void)
{
    static const uint16_t msgs[] = { 0x32, 0x35, 0x36, 0x3C, 1, 2, 3, 0, 4, 0x37 };
    const int nmsg = (int)(sizeof msgs / sizeof msgs[0]);
    int cov[8] = { 0 };
    int cov_sel_scroll = 0, cov_mouse_cb = 0, cov_mouse_arrow = 0, cov_9abb = 0, cov_arrows = 0, cov_trim = 0, cov_modex = 0, cov_title = 0, cov_cb = 0;
    fid_init(0x11C1D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x42A4, ((i / 8) & 1) ? 0x0000 : (uint16_t)(fid_rand16() | 1));
        fid_poke16(c.ds, 0xA27E, ((i / 2) & 1) ? 0x0000 : (uint16_t)(fid_rand16() | 1));
        g_font_h = (uint16_t)(1 + fid_rand() % 12);
        uint16_t rec_off = (uint16_t)(0x1000 + fid_rand() % 0x1000);
        uint16_t rec_seg = (uint16_t)(0x3000 + fid_rand() % 0x800);
        uint16_t msg = (i % 8) == 7 ? fid_rand16() : msgs[i % nmsg];
        uint16_t x = (uint16_t)(fid_rand() % 300);
        uint16_t y = (uint16_t)(fid_rand() % 120);
        uint16_t w = (uint16_t)(30 + fid_rand() % 120);
        uint16_t h = (uint16_t)(12 + fid_rand() % 60);
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x2), fid_rand16());
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x4), x);
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x6), y);
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x8), w);
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0xA), h);
        if ((i % 7) == 3) {
            fid_poke16(rec_seg, (uint16_t)(rec_off + 0x12), 0);
            fid_poke16(rec_seg, (uint16_t)(rec_off + 0x14), 0);
        } else {
            fid_poke16(rec_seg, (uint16_t)(rec_off + 0x12), 0x0100);
            fid_poke16(rec_seg, (uint16_t)(rec_off + 0x14), 0x4800);
        }
        /* Title string. */
        for (int k = 0; k < 6; k++) { fid_poke8(0x4800, (uint16_t)(0x0100 + k), (uint8_t)('A' + k)); }
        fid_poke8(0x4800, 0x0106, 0);

        /* Item array at 5000:0200, strings at 5100:0000 + 0x40 * k. */
        int nitems = (int)(fid_rand() % 12);
        if ((i % 3) == 0) nitems = 0;
        uint16_t arr_seg = 0x5000, arr_off = 0x0200;
        for (int k = 0; k < nitems; k++) {
            uint16_t so = (uint16_t)(0x40 * k);
            fid_poke16(arr_seg, (uint16_t)(arr_off + 4 * k), so);
            fid_poke16(arr_seg, (uint16_t)(arr_off + 4 * k + 2), 0x5100);
            int len = (k % 3 == 0) ? 30 : 3 + (k % 5);
            for (int q = 0; q < len; q++) fid_poke8(0x5100, (uint16_t)(so + q), (uint8_t)('a' + (q % 26)));
            fid_poke8(0x5100, (uint16_t)(so + len), 0);
        }
        fid_poke16(arr_seg, (uint16_t)(arr_off + 4 * nitems), 0);
        fid_poke16(arr_seg, (uint16_t)(arr_off + 4 * nitems + 2), 0);

        int visible = (h - 2) / (g_font_h + 2);
        if (visible < 1) visible = 1;
        int top = nitems ? (int)(fid_rand() % (unsigned)(nitems + 1)) : 0;
        if (msg == 0x35 || (i % 7) == 0) {
            fid_poke16(c.ds, 0xA41C, arr_off);
            fid_poke16(c.ds, 0xA41E, arr_seg);
        } else {
            fid_poke16(c.ds, 0xA41C, arr_off);
            fid_poke16(c.ds, 0xA41E, arr_seg);
        }
        fid_poke16(c.ds, 0xA414, (uint16_t)nitems);
        fid_poke16(c.ds, 0xA41A, (uint16_t)visible);
        fid_poke16(c.ds, 0xA418, (uint16_t)top);
        fid_poke16(c.ds, 0xA416, (uint16_t)(nitems ? fid_rand() % (unsigned)nitems : 0));
        fid_poke16(c.ds, 0xA420, (i % 4) == 1 ? 0 : (uint16_t)(nitems > visible));
        fid_poke16(c.ds, 0xA412, fid_rand16());
        fid_poke16(c.ds, 0x9ABB, 0);

        uint16_t arrows = (uint16_t)(nitems > visible ? 0xD : 0);
        uint16_t di = (uint16_t)(x + w - 0xD);
        (void)di;
        uint16_t d2 = (uint16_t)(x + w - arrows);
        uint16_t arrow_left = (uint16_t)(d2 - 8);
        uint16_t mx;
        switch (i % 3) {
        case 0: mx = (uint16_t)(x + fid_rand() % 10); break;
        case 1: mx = arrow_left; break;
        default: mx = (uint16_t)(arrow_left + 1 + fid_rand() % 16); break;
        }
        uint16_t my;
        switch ((i / 3) % 4) {
        case 0: my = (uint16_t)(y + fid_rand() % 3); break;
        case 1: my = (uint16_t)(y + h / 2 - 1); break;
        case 2: my = (uint16_t)(y + h / 2); break;
        default: my = (uint16_t)(y + h - 1 - fid_rand() % 3); break;
        }
        uint16_t p_lo = mx, p_hi = my;
        if (msg == 0x35) { p_lo = arr_off; p_hi = arr_seg; }
        if (msg == 0x36) {
            int sel = (int)(fid_rand() % (unsigned)(nitems + 3)) - 1;
            p_lo = (uint16_t)sel;
            p_hi = (uint16_t)(sel < 0 ? 0xFFFF : 0);
        }
        uint16_t args[5] = { rec_off, rec_seg, msg, p_lo, p_hi };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x10AE, ret_ip);
        fid_run(fn_11C1D_lifted, CLEANED, &c);

        const FidEv *ev;
        int n = fid_events(0, &ev);
        int idx = msg == 0x32 ? 0 : msg == 0x35 ? 1 : msg == 0x36 ? 2 : msg == 0x3C ? 3 : (msg >= 1 && msg <= 3) ? 4 : 5;
        cov[idx]++;
        if (count_calls(ev, n, 0x12D38)) cov_arrows++;
        if (count_calls(ev, n, 0x05EE3)) cov_trim++;
        if (count_calls(ev, n, 0x127BB)) cov_cb++;
        if (msg == 0x32 && ((i / 2) & 1) == 0) cov_modex++;
        if (msg == 0x32 && count_calls(ev, n, 0x1101A)) cov_title++;
        if (msg == 0x36) {
            uint32_t a = SEG_OFF(c.ds, 0xA418);
            /* top changed? compare against the starting top saved in start_top */
            if ((uint16_t)(fid_mem[0][a] | (fid_mem[0][a + 1] << 8)) != (uint16_t)top) cov_sel_scroll++;
        }
        if (msg >= 1 && msg <= 3) {
            if (count_calls(ev, n, 0x127BB)) cov_mouse_cb++;
            if (count_calls(ev, n, 0x1101A)) cov_mouse_arrow++;
        }
        {
            uint32_t a = SEG_OFF(c.ds, 0x9ABB);
            if (fid_mem[0][a] == 1) cov_9abb++;
        }
    }
    printf("fn_11C1D: coverage init %d set-items %d set-sel %d redraw %d mouse %d other %d | arrows drawn %d trim loops %d callbacks %d modex init %d titled init %d sel-scroll %d mouse cb %d mouse arrow %d 9abb %d\n",
           cov[0], cov[1], cov[2], cov[3], cov[4], cov[5], cov_arrows, cov_trim, cov_cb, cov_modex, cov_title, cov_sel_scroll, cov_mouse_cb, cov_mouse_arrow, cov_9abb);
    printf("fn_11C1D: 4000 cases ok\n");
    return 0;
}
