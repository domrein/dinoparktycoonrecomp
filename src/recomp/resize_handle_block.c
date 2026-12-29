/*
 * resize_handle_block.c - cleaned body of fn_2F6A1 (linear 0x2F6A1).
 *
 * Far (retf), entry 2EE1:0891. Arguments:
 *   ss:[bp+6..bp+8]   far pointer to a handle entry
 *   ss:[bp+0xA..0xD]  new size in bytes (32-bit)
 * ES, SI and DI saved. No stack check. Called by fn_2F831.
 * Returns AX = 0xFFFF on success, 0 on failure.
 *
 *   - lock_handle (fn_2F498) is called with the handle;
 *   - size 0: fail;
 *   - paragraphs = size >> 4; if the high word of the shifted size is
 *     not 0: fail; if size & 0xF: paragraphs++, fail on carry;
 *     paragraphs++, fail on carry;
 *   - block = handle segment - 1; compare its size with paragraphs:
 *   - equal: success;
 *   - smaller (grow): if the next block exists, is free, and together
 *     they are >= paragraphs: if together > paragraphs and the excess is
 *     not 1, split the remainder off as a free block (rover = block,
 *     clear_block_header); otherwise take all of it. Then, unless the
 *     block after the grown block is the end, its prev = the grown
 *     block. Success.
 *     Otherwise alloc_heap_block (fn_2F33A) with AX = paragraphs; ZF set:
 *     fail. Else rover = new block; copy_huge_words (fn_2F9E2) copies
 *     old size * 8 + 6 words from old:0004 to new:0004; free_heap_block
 *     (fn_2F40B) frees the old block; handle segment = new block + 1;
 *     success.
 *   - larger (shrink): if size - paragraphs == 1: success. Else
 *     rover = block; the block shrinks to paragraphs; the tail becomes a
 *     free block, merged with the next block if that is free; unless the
 *     block after the tail is the end, its prev = the tail. Success.
 *
 * The name resize_handle_block is inferred from behavior. fn_2F6A1 is a
 * one-line shim.
 *
 * src/recomp/fn_2F6A1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF   0x6
#define ARG_HANDLE_SEG   0x8
#define ARG_SIZE_LO      0xA
#define ARG_SIZE_HI      0xC

#define MM_TABLE_SEG     0x7424  /* segment of the handle table; 0 = not set up */
#define MM_TABLE_END     0x7428  /* end offset of the handle table */
#define MM_RESERVE_PARAS 0x7432  /* paragraphs of DOS memory left free */
#define HEAP_FIRST       0x742A  /* segment of the first heap block */
#define HEAP_ROVER       0x742C  /* segment where the free search starts */
#define HEAP_END         0x742E  /* end marker segment */
#define LOADER_LIST      0x7442  /* active loader descriptors, 0-terminated */
#define BLK_PREV         0x0     /* block header: previous block segment */
#define BLK_SIZE         0x2     /* block header: size in paragraphs */
#define BLK_HANDLE       0x4     /* block header: handle entry offset */
#define BLK_FLAGS        0x8     /* block header: flags */
#define BLK_IN_USE       0x80
#define BLK_LOCKED       0x20
#define H_SEGMENT        0x2     /* handle entry: segment */
#define H_FLAGS          0x4     /* handle entry: flags */
#define H_MOVED          0x08

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F6A1(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F6A1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->di);                    /* push di */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2EE1);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F498(cpu);                           /* call 0xFDF7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     { uint16_t _r = cpu->cx | cpu->dx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, dx */
//     if (cc_ne(cpu)) goto L_fn_2F6A1_000026;  /* jne 0x0026 */
//     goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
// L_fn_2F6A1_000026:;
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F6A1_00004A;  /* jne 0x004A */
//     { uint16_t _r = cpu->cx & 0xF; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0xF */
//     if (cc_e(cpu)) goto L_fn_2F6A1_000047;   /* je 0x0047 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     if (cc_b(cpu)) goto L_fn_2F6A1_00004A;   /* jb 0x004A */
// L_fn_2F6A1_000047:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     if (cc_ae(cpu)) goto L_fn_2F6A1_00004D;  /* jae 0x004D */
// L_fn_2F6A1_00004A:;
//     goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
// L_fn_2F6A1_00004D:;
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_b(cpu)) goto L_fn_2F6A1_000066;   /* jb 0x0066 */
//     if (cc_e(cpu)) goto L_fn_2F6A1_000063;   /* je 0x0063 */
//     goto L_fn_2F6A1_000125;                  /* jmp 0x0125 */
// L_fn_2F6A1_000063:;
//     goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
// L_fn_2F6A1_000066:;
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F6A1_0000D7;   /* je 0x00D7 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F6A1_0000D7;  /* jne 0x00D7 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_b(cpu)) goto L_fn_2F6A1_0000D7;   /* jb 0x00D7 */
//     if (cc_a(cpu)) goto L_fn_2F6A1_00009C;   /* ja 0x009C */
// L_fn_2F6A1_00008D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->ax)); /* mov word es:[0x2], ax */
//     goto L_fn_2F6A1_0000BE;                  /* jmp 0x00BE */
//     /* nop */                                /* nop */
// L_fn_2F6A1_00009C:;
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_2F6A1_00008D;   /* je 0x008D */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->bx)); /* mov word ds:[0x742C], bx */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0xFDE9 */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->ax)); /* mov word es:[0x2], ax */
// L_fn_2F6A1_0000BE:;
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F6A1_0000D4;   /* je 0x00D4 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
// L_fn_2F6A1_0000D4:;
//     goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
// L_fn_2F6A1_0000D7:;
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0xFC99 */
//     if (cc_ne(cpu)) goto L_fn_2F6A1_0000E3;  /* jne 0x00E3 */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     goto L_fn_2F6A1_000181;                  /* jmp 0x0181 */
// L_fn_2F6A1_0000E3:;
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov cx, word ds:[0x2] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x6)); /* add cx, 0x6 */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
//     cpu->si = (uint16_t)(0x4);               /* mov si, 0x4 */
//     cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F9E2(cpu);                           /* call 0x0341 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0xFD6A */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[di+0x2], ax */
//     goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
//     /* nop */                                /* nop */
// L_fn_2F6A1_000125:;
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_2F6A1_000186;   /* je 0x0186 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->bx)); /* mov word ds:[0x742C], bx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->dx)); /* sub cx, dx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_e(cpu)) goto L_fn_2F6A1_00017A;   /* je 0x017A */
// L_fn_2F6A1_00014E:;
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0xFDE9 */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F6A1_000177;   /* je 0x0177 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
// L_fn_2F6A1_000177:;
//     goto L_fn_2F6A1_000186;                  /* jmp 0x0186 */
//     /* nop */                                /* nop */
// L_fn_2F6A1_00017A:;
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F6A1_00014E;                  /* jmp 0x014E */
// L_fn_2F6A1_000181:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_2F6A1_000189;                  /* jmp 0x0189 */
//     /* nop */                                /* nop */
// L_fn_2F6A1_000186:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
// L_fn_2F6A1_000189:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* rcr r16, 1: the lift's expansion. */
static inline uint16_t rcr16_1(CPU *cpu, uint16_t v)
{
    uint64_t val = (uint64_t)v | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t r = ((val >> 1) | (val << 16)) & 0x1FFFFull;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((r >> 16) & 1) ? FLAG_CF : 0) |
                            ((((r >> 15) ^ (r >> 14)) & 1) ? FLAG_OF : 0));
    return (uint16_t)r;
}

/* rcl r16, 1: the lift's expansion. */
static inline uint16_t rcl16_1(CPU *cpu, uint16_t v)
{
    uint64_t val = (uint64_t)v | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t r = ((val << 1) | (val >> 16)) & 0x1FFFFull;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((r >> 16) & 1) ? FLAG_CF : 0) |
                            ((((r >> 15) ^ (r >> 16)) & 1) ? FLAG_OF : 0));
    return (uint16_t)r;
}

/* les di, ss:[bp+6]: the handle pointer argument. */
static inline void les_handle(CPU *cpu)
{
    cpu->di = bp16(cpu, ARG_HANDLE_OFF);
    cpu->es = bp16(cpu, ARG_HANDLE_SEG);
}

void resize_handle_block(CPU *cpu)
{
    int ok = 0;

    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F6A1");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);

    les_handle(cpu);
    push16(cpu, cpu->es);
    push16(cpu, cpu->di);
    /* nop */
    push16(cpu, SEG_2EE1); /* push cs: near call */
    near_call(cpu, fn_2F498); /* lock_handle */
    pop_args(cpu, 0x4);

    les_handle(cpu);
    push16(cpu, cpu->es);
    cpu->ax = bp16(cpu, ARG_SIZE_LO);
    cpu->es = bp16(cpu, ARG_SIZE_HI);
    cpu->dx = cpu->es;
    cpu->es = pop16(cpu);
    cpu->cx = cpu->ax;
    cpu->cx = logic16(cpu, cpu->cx | cpu->dx);
    if (!cc_e(cpu)) {
        /* Paragraphs needed: size / 16, rounded up, plus the header. */
        cpu->bx = cpu->es;
        cpu->cx = cpu->ax;
        cpu->dx = shr16(cpu, cpu->dx, 0x1);
        cpu->ax = rcr16_1(cpu, cpu->ax);
        cpu->dx = shr16(cpu, cpu->dx, 0x1);
        cpu->ax = rcr16_1(cpu, cpu->ax);
        cpu->dx = shr16(cpu, cpu->dx, 0x1);
        cpu->ax = rcr16_1(cpu, cpu->ax);
        cpu->dx = shr16(cpu, cpu->dx, 0x1);
        cpu->ax = rcr16_1(cpu, cpu->ax);
        flags_cmp16(cpu, cpu->dx, 0x0);
        if (cc_e(cpu)) {
            int too_big = 0;
            cpu->cx = and16(cpu, cpu->cx, 0xF);
            if (!cc_e(cpu)) {
                cpu->ax = inc16(cpu, cpu->ax);
                if (cc_b(cpu))
                    too_big = 1;
            }
            if (!too_big) {
                cpu->ax = inc16(cpu, cpu->ax);
                if (cc_ae(cpu)) {
                    cpu->dx = cpu->ax; /* DX = paragraphs needed */
                    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT));
                    cpu->ax = dec16(cpu, cpu->ax);
                    cpu->es = cpu->ax;
                    cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE);
                    flags_cmp16(cpu, cpu->ax, cpu->dx);
                    if (cc_b(cpu)) {
                        /* Grow. */
                        int relocate = 0;
                        cpu->bx = cpu->es;
                        cpu->cx = mem_read16(cpu, cpu->es, BLK_SIZE);
                        cpu->ax = cpu->es;
                        cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END));
                        if (cc_e(cpu)) {
                            relocate = 1;
                        } else {
                            cpu->es = cpu->ax;
                            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
                            if (!cc_e(cpu)) {
                                relocate = 1;
                            } else {
                                cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE);
                                cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
                                flags_cmp16(cpu, cpu->ax, cpu->dx);
                                if (cc_b(cpu))
                                    relocate = 1;
                            }
                        }
                        if (!relocate) {
                            /* The next block is free and big enough: absorb it. */
                            int split = 0;
                            flags_cmp16(cpu, cpu->ax, cpu->dx);
                            if (cc_a(cpu)) {
                                cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
                                flags_cmp16(cpu, cpu->ax, 0x1);
                                RECOMP_TICK(cpu);
                                split = !cc_e(cpu);
                            }
                            if (split) {
                                /* Split: the remainder becomes a free block. */
                                mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->bx);
                                cpu->es = cpu->bx;
                                mem_write16(cpu, cpu->es, BLK_SIZE, cpu->dx);
                                cpu->dx = flags_add16(cpu, cpu->dx, cpu->bx);
                                cpu->es = cpu->dx;
                                near_call(cpu, fn_2F48A); /* clear_block_header */
                                mem_write16(cpu, cpu->es, BLK_PREV, cpu->bx);
                                mem_write16(cpu, cpu->es, BLK_SIZE, cpu->ax);
                            } else {
                                /* Exact fit, or one paragraph over: take it all. */
                                cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE);
                                cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
                                cpu->es = cpu->bx;
                                mem_write16(cpu, cpu->es, BLK_SIZE, cpu->ax);
                            }
                            cpu->ax = cpu->es;
                            cpu->dx = cpu->ax;
                            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE));
                            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END));
                            if (!cc_e(cpu)) {
                                cpu->es = cpu->ax;
                                mem_write16(cpu, cpu->es, BLK_PREV, cpu->dx);
                            }
                            ok = 1;
                        } else {
                            /* Allocate a new block, copy, free the old one. */
                            push16(cpu, cpu->bx);
                            cpu->ax = cpu->dx;
                            near_call(cpu, fn_2F33A); /* alloc_heap_block */
                            if (cc_e(cpu)) {
                                cpu->bx = pop16(cpu);
                            } else {
                                cpu->ax = cpu->es;
                                mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->ax);
                                cpu->ax = pop16(cpu);
                                push16(cpu, cpu->ds);
                                cpu->ds = cpu->ax;
                                cpu->cx = mem_read16(cpu, cpu->ds, BLK_SIZE);
                                push16(cpu, cpu->dx);
                                cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
                                cpu->cx = shl16(cpu, cpu->cx, 0x1);
                                cpu->dx = rcl16_1(cpu, cpu->dx);
                                cpu->cx = shl16(cpu, cpu->cx, 0x1);
                                cpu->dx = rcl16_1(cpu, cpu->dx);
                                cpu->cx = shl16(cpu, cpu->cx, 0x1);
                                cpu->dx = rcl16_1(cpu, cpu->dx);
                                cpu->cx = flags_add16(cpu, cpu->cx, 0x6);
                                cpu->dx = (uint16_t)flags_adc(cpu, cpu->dx, 0x0, 16);
                                cpu->si = 0x4;
                                cpu->di = cpu->si;
                                near_call(cpu, fn_2F9E2); /* copy_huge_words */
                                cpu->dx = pop16(cpu);
                                cpu->ax = cpu->es;
                                cpu->bx = cpu->ds;
                                cpu->es = cpu->bx;
                                cpu->ds = pop16(cpu);
                                push16(cpu, cpu->ax);
                                near_call(cpu, fn_2F40B); /* free_heap_block */
                                cpu->ax = pop16(cpu);
                                les_handle(cpu);
                                cpu->ax = inc16(cpu, cpu->ax);
                                mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT), cpu->ax);
                                ok = 1;
                            }
                        }
                    } else if (cc_e(cpu)) {
                        ok = 1; /* already the right size */
                    } else {
                        /* Shrink. */
                        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
                        flags_cmp16(cpu, cpu->ax, 0x1);
                        if (cc_e(cpu)) {
                            ok = 1; /* one paragraph over: keep it */
                        } else {
                            cpu->dx = cpu->ax; /* DX = paragraphs freed */
                            cpu->bx = cpu->es;
                            mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->bx);
                            cpu->cx = mem_read16(cpu, cpu->es, BLK_SIZE);
                            cpu->ax = cpu->es;
                            cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
                            cpu->cx = flags_sub16(cpu, cpu->cx, cpu->dx);
                            mem_write16(cpu, cpu->es, BLK_SIZE, cpu->cx);
                            cpu->es = cpu->ax;
                            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
                            if (cc_e(cpu)) {
                                /* Next block is free: merge the tail into it. */
                                cpu->dx = flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, BLK_SIZE));
                                RECOMP_TICK(cpu);
                            }
                            cpu->ax = cpu->bx;
                            cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
                            cpu->es = cpu->ax;
                            near_call(cpu, fn_2F48A); /* clear_block_header */
                            mem_write16(cpu, cpu->es, BLK_PREV, cpu->bx);
                            mem_write16(cpu, cpu->es, BLK_SIZE, cpu->dx);
                            cpu->ax = cpu->es;
                            cpu->dx = cpu->ax;
                            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE));
                            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END));
                            if (!cc_e(cpu)) {
                                cpu->es = cpu->ax;
                                mem_write16(cpu, cpu->es, BLK_PREV, cpu->dx);
                            }
                            ok = 1;
                        }
                    }
                }
            }
        }
    }

    if (ok)
        cpu->ax = 0xFFFF;
    else
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2F6A1: address shim for existing call sites. */
void fn_2F6A1(CPU *cpu) { resize_handle_block(cpu); }
