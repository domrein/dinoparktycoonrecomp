/*
 * Fidelity test for compact_heap (fn_2F0CD).
 * Near routine, no arguments. The real copy_huge_words (fn_2F9E2) and
 * free_heap_block (fn_2F40B) are linked, since stubs that leave the
 * blocks in place could make the compaction loop forever.
 * Heap setup: DS 0x2000; blocks start at segment 0x3000 and are chained
 * by segment (next = segment + size). 2..9 blocks, each 1..6 paragraphs,
 * sizes never 0 (a zero size would loop the chain on itself). Each block
 * gets flags 0x80 (in use), 0x20 (fixed), both, or free, a prev link and
 * a handle offset; the handle table is at segment 0x2800 (ds:[0x7424]).
 * ds:[0x742A] first, ds:[0x742E] end, ds:[0x742C] rover random. The stack
 * is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"
static void fn_2F0CD_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F0CD");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
L_fn_2F0CD_000003:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F0CD_00000E;  /* jne 0x000E */
    goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
L_fn_2F0CD_00000E:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F0CD_00001D;   /* je 0x001D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
L_fn_2F0CD_00001D:;
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F0CD_000026;  /* jne 0x0026 */
    goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
L_fn_2F0CD_000026:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp bx, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F0CD_000036;  /* jne 0x0036 */
    goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
L_fn_2F0CD_000036:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, 0x8) & 0x20); /* test byte ds:[0x8], 0x20 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_e(cpu)) goto L_fn_2F0CD_000044;   /* je 0x0044 */
    goto L_fn_2F0CD_0000E4;                  /* jmp 0x00E4 */
L_fn_2F0CD_000044:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov cx, word ds:[0x2] */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9E2(cpu);                           /* call 0x0915 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->si)); /* mov word es:[0x0], si */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F0CD_0000DD;   /* je 0x00DD */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F0CD_0000BC;   /* je 0x00BC */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
    goto L_fn_2F0CD_0000DD;                  /* jmp 0x00DD */
    /* nop */                                /* nop */
L_fn_2F0CD_0000BC:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F0CD_0000DD;   /* je 0x00DD */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->cx)); /* mov word es:[0x0], cx */
L_fn_2F0CD_0000DD:;
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_00001D;                  /* jmp 0x001D */
L_fn_2F0CD_0000E4:;
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
L_fn_2F0CD_0000EC:;
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F0CD_000117;   /* je 0x0117 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, 0x8)); /* mov al, byte es:[0x8] */
    { uint8_t _r = cpu->al & 0xA0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xA0 */
    flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2F0CD_0000EC;  /* jne 0x00EC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_2F0CD_0000EC;   /* ja 0x00EC */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_2F0CD_0000EC;   /* jb 0x00EC */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_0000EC;                  /* jmp 0x00EC */
L_fn_2F0CD_000117:;
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F0CD_000129;  /* jne 0x0129 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
L_fn_2F0CD_000129:;
    cpu->es = (uint16_t)(cpu->si);           /* mov es, si */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, mem_read16(cpu, cpu->es, 0x2)); /* push word es:[0x2] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9E2(cpu);                           /* call 0x0915 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0x033E */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_e(cpu)) goto L_fn_2F0CD_00018B;   /* je 0x018B */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_ne(cpu)) goto L_fn_2F0CD_000190;  /* jne 0x0190 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[0x2] */
L_fn_2F0CD_00018B:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
L_fn_2F0CD_000190:;
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F0CD_0000E4;                  /* jmp 0x00E4 */
L_fn_2F0CD_0001B8:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->sp += 2; return;                    /* ret */
}

void compact_heap(CPU *cpu);

int main(void)
{
    static const uint8_t fl[] = { 0x80, 0xA0, 0x00, 0x20, 0x81, 0x01 };
    fid_init(0x2F0CD0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = 2 + (int)(fid_rand() % 8);
        uint16_t seg = 0x3000, prev = 0x2FFF;
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7424, 0x2800);
        fid_poke16(c.ds, 0x742A, seg);
        for (int k = 0; k < n; k++) {
            uint16_t size = (uint16_t)(1 + fid_rand() % 6);
            uint16_t h = (uint16_t)(k * 6);
            fid_poke16(seg, 0x0, prev);
            fid_poke16(seg, 0x2, size);
            fid_poke16(seg, 0x4, h);
            fid_poke16(seg, 0x6, fid_rand16());
            fid_poke8(seg, 0x8, fl[fid_rand() % 6]);
            fid_poke16(0x2800, (uint16_t)(h + 2), (uint16_t)(seg + 1));
            prev = seg;
            seg = (uint16_t)(seg + size);
        }
        fid_poke16(c.ds, 0x742E, seg);
        fid_poke16(c.ds, 0x742C, (i & 1) ? 0x3000 : fid_rand16());
        fid_near_frame(&c, NULL, 0, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2F0CD_lifted, compact_heap, &c);
    }
    fid_done("fn_2F0CD");
    return 0;
}
