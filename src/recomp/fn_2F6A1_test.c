/*
 * Fidelity test for resize_handle_block (fn_2F6A1).
 * Far function. Arguments: handle pointer (usually 2800:0010, the
 * handle table at segment 0x2800), new size as a 32-bit value: 0 on some
 * cases, high word nonzero on some (sometimes >= 1 MB), otherwise 0..0x400 with varying low
 * nibbles, and on some cases just under 1 MB so the paragraph rounding
 * carries out of 16 bits.
 * On every third case the blocks are large (0x2000..0x7FFF paragraphs) so
 * the copy count shift carries into DX.
 * Heap setup: DS 0x2000; 2..6 blocks from segment 0x3100 chained by
 * segment, 1..8 paragraphs each (never 0), flags in use / free /
 * locked. The handle's segment word (+2) is block k + 1 for a random
 * block k, so the block being resized is anywhere in the chain.
 * Stub quirks:
 *  - lock_handle (fn_2F498) is recorded as a near call (the caller
 *    pushes CS and 0xFFFF) and pops that 4-byte frame; it keeps the
 *    registers. On 1/8 of calls it rewrites the handle's segment word
 *    to another block + 1, as a reload of a moved block would.
 *  - alloc_heap_block (fn_2F33A) is a near recording stub: ZF set
 *    (failure) on 1/4 of calls; otherwise ES = 0x3800, a scratch block
 *    whose size word is the requested AX, and ZF clear.
 *  - clear_block_header (fn_2F48A), copy_huge_words (fn_2F9E2) and
 *    free_heap_block (fn_2F40B) are near recording stubs that keep AX,
 *    BX, CX, DX, SI, DI, ES and DS, except copy_huge_words leaves ES as
 *    the destination it was given.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void resize_handle_block(CPU *cpu);

static uint16_t g_blocks[8];
static int g_nblocks;

void fn_2F498(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x2F498, cpu->sp);
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint16_t off = mem_read16(cpu, cpu->ss, cpu->sp);
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2));
    if (fid_input() % 8 == 0 && g_nblocks)
        mem_write16(cpu, seg, (uint16_t)(off + 2), (uint16_t)(g_blocks[fid_input() % (uint32_t)g_nblocks] + 1));
}

void fn_2F33A(CPU *cpu)
{
    uint16_t want = cpu->ax;
    uint16_t bx = cpu->bx, cx = cpu->cx, dx = cpu->dx, si = cpu->si, di = cpu->di;
    fid_stub(cpu, 0x2F33A, 0);
    cpu->bx = bx; cpu->cx = cx; cpu->dx = dx; cpu->si = si; cpu->di = di;
    if (fid_input() % 4 == 0) {
        cpu->flags |= FLAG_ZF;
    } else {
        cpu->es = 0x3800;
        mem_write16(cpu, 0x3800, 0x2, want ? want : 1);
        cpu->flags &= (uint16_t)~FLAG_ZF;
    }
}

static void keep_stub(CPU *cpu, uint32_t addr)
{
    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, es = cpu->es, ds = cpu->ds;
    fid_stub(cpu, addr, 0);
    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->es = es; cpu->ds = ds;
}

void fn_2F48A(CPU *cpu) { keep_stub(cpu, 0x2F48A); }
void fn_2F40B(CPU *cpu) { keep_stub(cpu, 0x2F40B); }
void fn_2F9E2(CPU *cpu)
{
    uint16_t es = cpu->es;
    keep_stub(cpu, 0x2F9E2);
    cpu->es = es;
}

static void fn_2F6A1_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F6A1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_2EE1);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F498(cpu);                           /* call 0xFDF7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    { uint16_t _r = cpu->cx | cpu->dx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, dx */
    if (cc_ne(cpu)) goto L_fn_2F6A1_000026;  /* jne 0x0026 */
    goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
L_fn_2F6A1_000026:;
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F6A1_00004A;  /* jne 0x004A */
    { uint16_t _r = cpu->cx & 0xF; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0xF */
    if (cc_e(cpu)) goto L_fn_2F6A1_000047;   /* je 0x0047 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    if (cc_b(cpu)) goto L_fn_2F6A1_00004A;   /* jb 0x004A */
L_fn_2F6A1_000047:;
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    if (cc_ae(cpu)) goto L_fn_2F6A1_00004D;  /* jae 0x004D */
L_fn_2F6A1_00004A:;
    goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
L_fn_2F6A1_00004D:;
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_b(cpu)) goto L_fn_2F6A1_000066;   /* jb 0x0066 */
    if (cc_e(cpu)) goto L_fn_2F6A1_000063;   /* je 0x0063 */
    goto L_fn_2F6A1_000125;                  /* jmp 0x0125 */
L_fn_2F6A1_000063:;
    goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
L_fn_2F6A1_000066:;
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F6A1_0000D7;   /* je 0x00D7 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F6A1_0000D7;  /* jne 0x00D7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_b(cpu)) goto L_fn_2F6A1_0000D7;   /* jb 0x00D7 */
    if (cc_a(cpu)) goto L_fn_2F6A1_00009C;   /* ja 0x009C */
L_fn_2F6A1_00008D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->ax)); /* mov word es:[0x2], ax */
    goto L_fn_2F6A1_0000BE;                  /* jmp 0x00BE */
    /* nop */                                /* nop */
L_fn_2F6A1_00009C:;
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_2F6A1_00008D;   /* je 0x008D */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->bx)); /* mov word ds:[0x742C], bx */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F48A(cpu);                           /* call 0xFDE9 */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->ax)); /* mov word es:[0x2], ax */
L_fn_2F6A1_0000BE:;
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F6A1_0000D4;   /* je 0x00D4 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
L_fn_2F6A1_0000D4:;
    goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
L_fn_2F6A1_0000D7:;
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0xFC99 */
    if (cc_ne(cpu)) goto L_fn_2F6A1_0000E3;  /* jne 0x00E3 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
L_fn_2F6A1_0000E3:;
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov cx, word ds:[0x2] */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x6)); /* add cx, 0x6 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    cpu->si = (uint16_t)(0x4);               /* mov si, 0x4 */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9E2(cpu);                           /* call 0x0341 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0xFD6A */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[di+0x2], ax */
    goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
    /* nop */                                /* nop */
L_fn_2F6A1_000125:;
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_2F6A1_000186;   /* je 0x0186 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->bx)); /* mov word ds:[0x742C], bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->dx)); /* sub cx, dx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F6A1_00017A;   /* je 0x017A */
L_fn_2F6A1_00014E:;
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F48A(cpu);                           /* call 0xFDE9 */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F6A1_000177;   /* je 0x0177 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
L_fn_2F6A1_000177:;
    goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
    /* nop */                                /* nop */
L_fn_2F6A1_00017A:;
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
    RECOMP_TICK(cpu);
    goto L_fn_2F6A1_00014E;                  /* jmp 0x014E */
L_fn_2F6A1_000181:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_2F6A1_000189;                  /* jmp 0x0189 */
    /* nop */                                /* nop */
L_fn_2F6A1_000186:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_2F6A1_000189:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    static const uint8_t fl[] = { 0x80, 0x00, 0xA0, 0x20, 0xC0 };
    fid_init(0x2F6A1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = 2 + (int)(fid_rand() % 5);
        uint16_t seg = 0x3100, prev = 0;
        uint16_t args[4];
        uint32_t size;
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7424, 0x2800);
        fid_poke16(c.ds, 0x742A, seg);
        g_nblocks = n;
        for (int k = 0; k < n; k++) {
            uint16_t bs = (i % 3 == 0) ? (uint16_t)(0x2000 + fid_rand() % 0x6000) : (uint16_t)(1 + fid_rand() % 8);
            g_blocks[k] = seg;
            fid_poke16(seg, 0x0, prev);
            fid_poke16(seg, 0x2, bs);
            fid_poke16(seg, 0x4, 0x0010);
            fid_poke8(seg, 0x8, (k == 0) ? 0x80 : fl[fid_rand() % 5]);
            prev = seg;
            seg = (uint16_t)(seg + bs);
        }
        fid_poke16(c.ds, 0x742E, seg);
        fid_poke16(c.ds, 0x742C, g_blocks[fid_rand() % (uint32_t)n]);
        fid_poke16(0x2800, 0x0010, 0);
        fid_poke16(0x2800, 0x0012, (uint16_t)(g_blocks[fid_rand() % (uint32_t)n] + 1));
        fid_poke8(0x2800, 0x0014, 0xA0);
        fid_poke16(0x3800, 0x0, 0);
        fid_poke8(0x3800, 0x8, 0x80);
        switch (i % 6) {
        case 0: size = 0; break;
        case 1: size = (fid_rand() & 1) ? 0x100000u + (fid_rand() % 0x10000) : 0x10000u + (fid_rand() & 0xFFFF); break;
        case 2: size = 0xFFF00u + (fid_rand() % 0x100); break; /* just under 1 MB: rounding carry */
        default: size = fid_rand() % 0x180; break;
        }
        args[0] = 0x0010;
        args[1] = 0x2800;
        args[2] = (uint16_t)size;
        args[3] = (uint16_t)(size >> 16);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x2EE1, ret_ip);
        fid_run(fn_2F6A1_lifted, resize_handle_block, &c);
    }
    fid_done("fn_2F6A1");
    return 0;
}
