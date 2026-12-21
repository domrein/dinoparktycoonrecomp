/*
 * compact_heap.c - cleaned body of fn_2F0CD (linear 0x2F0CD).
 *
 * Near (ret), entry 2EE1:02BD. No arguments. Called from alloc_mem's
 * search (fn_2F041 area) when a plain search of the heap fails.
 *
 * Compacts the game heap. Blocks are chained by segment: next = segment
 * + size (word +2, paragraphs); word +0 previous block; word +4 handle
 * entry offset in the table at ds:[0x7424]; byte +8 flags (0x80 in use,
 * 0x20 not movable). Bounds ds:[0x742A] first block, ds:[0x742E] end.
 *
 * From the first block:
 *   - in use (bit 0x80): go to the next block;
 *   - free: if it or its next block is the end, stop; look at the next
 *     block (BX):
 *     - next not movable-locked (bit 0x20 clear): move the next block's
 *       contents down into this block with copy_huge_words (DX:CX =
 *       size * 8 - 1 words, from/to offset 2), point its handle at the
 *       new segment + 1, rebuild the moved block's header here (prev =
 *       this, size = next's size, flags 0); if the block after the moved
 *       one exists: if it is free, merge it (add its size; fix the
 *       following block's prev), else set its prev to the moved block.
 *       Repeat on the block now following (the old next position);
 *     - next has bit 0x20: scan the blocks after it for the largest block
 *       with flags & 0xA0 == 0x80 whose size <= the next block's size.
 *       None: skip past the next block. Otherwise move that block's
 *       contents into the next block's place (copy_huge_words), update
 *       its handle, free the moved block's old place (free_heap_block
 *       fn_2F40B on ES = old place), then: same size -> restart the walk;
 *       old size == new size + 1 -> grow the target by one paragraph;
 *       otherwise split the remainder off as a free block after the
 *       target and repeat the scan from there.
 * At the end ds:[0x742C] = ds:[0x742A].
 *
 * The name compact_heap is inferred from behavior. fn_2F0CD is a
 * one-line shim.
 *
 * src/recomp/fn_2F0CD_test.c runs a verbatim lifted copy beside this
 * body, linking the real copy_huge_words and free_heap_block.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define HEAP_FIRST   0x742A
#define HEAP_ROVER   0x742C
#define HEAP_END     0x742E
#define MM_TABLE_SEG 0x7424
#define BLK_PREV     0x0
#define BLK_SIZE     0x2
#define BLK_HANDLE   0x4
#define BLK_FLAGS    0x8
#define BLK_IN_USE   0x80
#define BLK_FIXED    0x20

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F0CD(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F0CD");
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
// L_fn_2F0CD_000003:;
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F0CD_00000E;  /* jne 0x000E */
//     goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
// L_fn_2F0CD_00000E:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_e(cpu)) goto L_fn_2F0CD_00001D;   /* je 0x001D */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
// L_fn_2F0CD_00001D:;
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F0CD_000026;  /* jne 0x0026 */
//     goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
// L_fn_2F0CD_000026:;
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp bx, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F0CD_000036;  /* jne 0x0036 */
//     goto L_fn_2F0CD_0001B8;                  /* jmp 0x01B8 */
// L_fn_2F0CD_000036:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->ds, 0x8) & 0x20); /* test byte ds:[0x8], 0x20 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     if (cc_e(cpu)) goto L_fn_2F0CD_000044;   /* je 0x0044 */
//     goto L_fn_2F0CD_0000E4;                  /* jmp 0x00E4 */
// L_fn_2F0CD_000044:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
//     cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
//     cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov cx, word ds:[0x2] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
//     cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F9E2(cpu);                           /* call 0x0915 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->si)); /* mov word es:[0x0], si */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F0CD_0000DD;   /* je 0x00DD */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_e(cpu)) goto L_fn_2F0CD_0000BC;   /* je 0x00BC */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
//     goto L_fn_2F0CD_0000DD;                  /* jmp 0x00DD */
//     /* nop */                                /* nop */
// L_fn_2F0CD_0000BC:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F0CD_0000DD;   /* je 0x00DD */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->cx)); /* mov word es:[0x0], cx */
// L_fn_2F0CD_0000DD:;
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_00001D;                  /* jmp 0x001D */
// L_fn_2F0CD_0000E4:;
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
// L_fn_2F0CD_0000EC:;
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F0CD_000117;   /* je 0x0117 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, 0x8)); /* mov al, byte es:[0x8] */
//     { uint8_t _r = cpu->al & 0xA0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xA0 */
//     flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2F0CD_0000EC;  /* jne 0x00EC */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_2F0CD_0000EC;   /* ja 0x00EC */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_2F0CD_0000EC;   /* jb 0x00EC */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_0000EC;                  /* jmp 0x00EC */
// L_fn_2F0CD_000117:;
//     flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F0CD_000129;  /* jne 0x0129 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
// L_fn_2F0CD_000129:;
//     cpu->es = (uint16_t)(cpu->si);           /* mov es, si */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->cx);                    /* push cx */
//     push16(cpu, mem_read16(cpu, cpu->es, 0x2)); /* push word es:[0x2] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
//     cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
//     cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
//     cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F9E2(cpu);                           /* call 0x0915 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0x033E */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
//     if (cc_e(cpu)) goto L_fn_2F0CD_00018B;   /* je 0x018B */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
//     flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
//     if (cc_ne(cpu)) goto L_fn_2F0CD_000190;  /* jne 0x0190 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[0x2] */
// L_fn_2F0CD_00018B:;
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_000003;                  /* jmp 0x0003 */
// L_fn_2F0CD_000190:;
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F0CD_0000E4;                  /* jmp 0x00E4 */
// L_fn_2F0CD_0001B8:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->sp += 2; return;                    /* ret */
// }
/* DX:CX = CX * 8 - 1: shl cx / rcl dx three times, sub cx, 1, sbb dx, 0. */
#define WORDS_FOR_PARAS() do { \
    cpu->dx = logic16(cpu, 0);               /* xor dx, dx */ \
    for (int _k = 0; _k < 3; _k++) { \
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */ \
        cpu->dx = rcl16_1(cpu, cpu->dx);    /* rcl dx, 0x1 */ \
    } \
    cpu->cx = flags_sub16(cpu, cpu->cx, 0x1); /* sub cx, 0x1 */ \
    cpu->dx = flags_sbb(cpu, cpu->dx, 0x0, 16); /* sbb dx, 0x0 */ \
} while (0)

/* rcl r16, 1, as the lift expands it. */
static uint16_t rcl16_1(CPU *cpu, uint16_t v)
{
    uint64_t val = (uint64_t)v | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t r = ((val << 1) | (val >> 16)) & 0x1FFFFull;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((r >> 16) & 1) ? FLAG_CF : 0) |
        (((((r >> 15) & 1) ^ ((r >> 16) & 1))) ? FLAG_OF : 0));
    return (uint16_t)r;
}

/* Move the handle table entry of the block at ES to ES + 1; SI = ES + 1. */
static void relocate_handle(CPU *cpu)
{
    cpu->si = cpu->es;                       /* mov si, es */
    cpu->si = inc16(cpu, cpu->si);           /* inc si */
    cpu->di = mem_read16(cpu, cpu->es, BLK_HANDLE); /* mov di, es:[0x4] */
    cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG); /* mov ax, ds:[0x7424] */
    cpu->es = cpu->ax;                       /* mov es, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), cpu->si); /* mov es:[di+0x2], si */
}

void compact_heap(CPU *cpu)
{
    int done = 0;
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F0CD");
    cpu->ax = mem_read16(cpu, cpu->ds, HEAP_FIRST); /* mov ax, ds:[0x742A] */
    while (!done) {
        /* Walk over blocks in use */
        for (;;) {
            cpu->es = cpu->ax;               /* mov es, ax */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, ds:[0x742E] */
            if (cc_e(cpu)) { done = 1; break; }
            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE); /* test byte es:[0x8], 0x80 */
            if (cc_e(cpu))
                break;
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
            RECOMP_TICK(cpu);
        }
        if (done)
            break;

        /* Free block at ES: slide the following blocks down */
        for (;;) {
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, ds:[0x742E] */
            if (cc_e(cpu)) { done = 1; break; }
            cpu->bx = cpu->ax;               /* mov bx, ax */
            cpu->bx = flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add bx, es:[0x2] */
            flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp bx, ds:[0x742E] */
            if (cc_e(cpu)) { done = 1; break; }
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ds = cpu->bx;               /* mov ds, bx */
            flags_logic8(cpu, mem_read8(cpu, cpu->ds, BLK_FLAGS) & BLK_FIXED); /* test byte ds:[0x8], 0x20 */
            cpu->ds = pop16(cpu);            /* pop ds */
            if (cc_ne(cpu))
                break;                       /* next block is fixed: compaction scan */

            /* Move the next block down into this free block */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->dx = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov dx, es:[0x2] */
            cpu->di = 0x2;                   /* mov di, 0x2 */
            cpu->si = 0x2;                   /* mov si, 0x2 */
            cpu->ds = cpu->bx;               /* mov ds, bx */
            cpu->cx = mem_read16(cpu, cpu->ds, BLK_SIZE); /* mov cx, ds:[0x2] */
            push16(cpu, cpu->dx);            /* push dx */
            cpu->dx = logic16(cpu, 0);       /* xor dx, dx */
            cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
            cpu->dx = rcl16_1(cpu, cpu->dx); /* rcl dx, 0x1 */
            cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
            cpu->dx = rcl16_1(cpu, cpu->dx); /* rcl dx, 0x1 */
            cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
            cpu->dx = rcl16_1(cpu, cpu->dx); /* rcl dx, 0x1 */
            cpu->cx = flags_sub16(cpu, cpu->cx, 0x1); /* sub cx, 0x1 */
            cpu->dx = flags_sbb(cpu, cpu->dx, 0x0, 16); /* sbb dx, 0x0 */
            near_call(cpu, fn_2F9E2);        /* call copy_huge_words */
            cpu->dx = pop16(cpu);            /* pop dx */
            cpu->ds = pop16(cpu);            /* pop ds */
            relocate_handle(cpu);
            cpu->si = dec16(cpu, cpu->si);   /* dec si */
            cpu->ax = cpu->si;               /* mov ax, si */
            cpu->es = cpu->ax;               /* mov es, ax */
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
            cpu->es = cpu->ax;               /* mov es, ax */
            mem_write16(cpu, cpu->es, BLK_PREV, cpu->si); /* mov es:[0x0], si */
            mem_write16(cpu, cpu->es, BLK_SIZE, cpu->dx); /* mov es:[0x2], dx */
            mem_write8(cpu, cpu->es, BLK_FLAGS, 0x0); /* mov byte es:[0x8], 0x0 */
            cpu->dx = cpu->ax;               /* mov dx, ax */
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, ds:[0x742E] */
            if (cc_ne(cpu)) {
                cpu->es = cpu->ax;           /* mov es, ax */
                flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE); /* test byte es:[0x8], 0x80 */
                if (cc_ne(cpu)) {
                    mem_write16(cpu, cpu->es, BLK_PREV, cpu->dx); /* mov es:[0x0], dx */
                } else {
                    cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov ax, es:[0x2] */
                    cpu->es = cpu->dx;       /* mov es, dx */
                    mem_write16(cpu, cpu->es, BLK_SIZE, flags_add16(cpu, mem_read16(cpu, cpu->es, BLK_SIZE), cpu->ax)); /* add es:[0x2], ax */
                    cpu->ax = cpu->es;       /* mov ax, es */
                    cpu->cx = cpu->ax;       /* mov cx, ax */
                    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, ds:[0x742E] */
                    if (cc_ne(cpu)) {
                        cpu->es = cpu->ax;   /* mov es, ax */
                        mem_write16(cpu, cpu->es, BLK_PREV, cpu->cx); /* mov es:[0x0], cx */
                    }
                }
            }
            cpu->es = cpu->dx;               /* mov es, dx */
            cpu->ax = cpu->es;               /* mov ax, es */
            RECOMP_TICK(cpu);
        }
        if (done)
            break;

        /* Next block is fixed: find a movable block to bring forward */
        for (;;) {
            push16(cpu, cpu->es);            /* push es */
            cpu->cx = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov cx, es:[0x2] */
            cpu->dx = logic16(cpu, 0);       /* xor dx, dx */
            for (;;) {
                cpu->ax = cpu->es;           /* mov ax, es */
                cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, ds:[0x742E] */
                if (cc_e(cpu))
                    break;
                cpu->es = cpu->ax;           /* mov es, ax */
                cpu->al = mem_read8(cpu, cpu->es, BLK_FLAGS); /* mov al, es:[0x8] */
                cpu->al = logic8(cpu, cpu->al & 0xA0); /* and al, 0xA0 */
                flags_cmp8(cpu, cpu->al, 0x80); /* cmp al, 0x80 */
                RECOMP_TICK(cpu);
                if (cc_ne(cpu))
                    continue;
                cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov ax, es:[0x2] */
                flags_cmp16(cpu, cpu->ax, cpu->cx); /* cmp ax, cx */
                RECOMP_TICK(cpu);
                if (cc_a(cpu))
                    continue;
                flags_cmp16(cpu, cpu->ax, cpu->dx); /* cmp ax, dx */
                RECOMP_TICK(cpu);
                if (cc_b(cpu))
                    continue;
                cpu->dx = cpu->ax;           /* mov dx, ax */
                cpu->si = cpu->es;           /* mov si, es */
                RECOMP_TICK(cpu);
            }
            flags_cmp16(cpu, cpu->dx, 0x0);  /* cmp dx, 0x0 */
            if (cc_e(cpu)) {
                cpu->es = pop16(cpu);        /* pop es */
                cpu->ax = cpu->es;           /* mov ax, es */
                cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* add ax, es:[0x2] */
                cpu->es = cpu->ax;           /* mov es, ax */
                RECOMP_TICK(cpu);
                break;                       /* continue the outer walk */
            }
            cpu->es = cpu->si;               /* mov es, si */
            cpu->cx = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov cx, es:[0x2] */
            cpu->es = pop16(cpu);            /* pop es */
            push16(cpu, cpu->es);            /* push es */
            push16(cpu, cpu->cx);            /* push cx */
            push16(cpu, mem_read16(cpu, cpu->es, BLK_SIZE)); /* push word es:[0x2] */
            push16(cpu, cpu->si);            /* push si */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->dx = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov dx, es:[0x2] */
            cpu->ds = cpu->si;               /* mov ds, si */
            cpu->di = 0x2;                   /* mov di, 0x2 */
            cpu->si = 0x2;                   /* mov si, 0x2 */
            push16(cpu, cpu->dx);            /* push dx */
            WORDS_FOR_PARAS();
            near_call(cpu, fn_2F9E2);        /* call copy_huge_words */
            cpu->dx = pop16(cpu);            /* pop dx */
            cpu->ds = pop16(cpu);            /* pop ds */
            relocate_handle(cpu);
            cpu->ax = pop16(cpu);            /* pop ax */
            cpu->es = cpu->ax;               /* mov es, ax */
            near_call(cpu, fn_2F40B);        /* call free_heap_block */
            cpu->bx = pop16(cpu);            /* pop bx */
            cpu->cx = pop16(cpu);            /* pop cx */
            cpu->ax = pop16(cpu);            /* pop ax */
            cpu->es = cpu->ax;               /* mov es, ax */
            flags_cmp16(cpu, cpu->cx, cpu->bx); /* cmp cx, bx */
            if (cc_e(cpu)) {
                cpu->es = cpu->ax;           /* mov es, ax */
                RECOMP_TICK(cpu);
                break;                       /* restart the outer walk */
            }
            cpu->cx = inc16(cpu, cpu->cx);   /* inc cx */
            flags_cmp16(cpu, cpu->cx, cpu->bx); /* cmp cx, bx */
            if (cc_e(cpu)) {
                mem_write16(cpu, cpu->es, BLK_SIZE, inc16(cpu, mem_read16(cpu, cpu->es, BLK_SIZE))); /* inc word es:[0x2] */
                cpu->es = cpu->ax;           /* mov es, ax */
                RECOMP_TICK(cpu);
                break;                       /* restart the outer walk */
            }
            /* Split the remainder off as a free block after the target */
            cpu->cx = dec16(cpu, cpu->cx);   /* dec cx */
            cpu->dx = cpu->ax;               /* mov dx, ax */
            cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx); /* add ax, cx */
            cpu->es = cpu->ax;               /* mov es, ax */
            mem_write16(cpu, cpu->es, BLK_PREV, cpu->dx); /* mov es:[0x0], dx */
            cpu->bx = flags_sub16(cpu, cpu->bx, cpu->cx); /* sub bx, cx */
            mem_write16(cpu, cpu->es, BLK_SIZE, cpu->bx); /* mov es:[0x2], bx */
            mem_write8(cpu, cpu->es, BLK_FLAGS, 0x0); /* mov byte es:[0x8], 0x0 */
            cpu->dx = cpu->ax;               /* mov dx, ax */
            cpu->dx = flags_add16(cpu, cpu->dx, cpu->bx); /* add dx, bx */
            cpu->es = cpu->dx;               /* mov es, dx */
            mem_write16(cpu, cpu->es, BLK_PREV, cpu->ax); /* mov es:[0x0], ax */
            cpu->es = cpu->ax;               /* mov es, ax */
            RECOMP_TICK(cpu);
        }
    }
    cpu->ax = mem_read16(cpu, cpu->ds, HEAP_FIRST); /* mov ax, ds:[0x742A] */
    mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->ax); /* mov ds:[0x742C], ax */
    near_return(cpu);                        /* ret */
}

void fn_2F0CD(CPU *cpu) { compact_heap(cpu); }
