/*
 * get_heap_stats.c - cleaned body of fn_2F603 (linear 0x2F603).
 *
 * Far (retf), entry 2EE1:07F3. Three far pointer arguments, each to a
 * 32-bit long: ss:[bp+6] free bytes, ss:[bp+0xA] largest free block,
 * ss:[bp+0xE] locked bytes. ES, SI and DI saved. No stack check.
 * Called by fn_2E5C1, which prints
 * "memory err %d at %ld... bytes=%ld maxblk=%ld lokd=%ld".
 *
 * Walks the heap from ds:[0x742A] to ds:[0x742E]; for each block
 * n = size - 1 (paragraphs without the header):
 *   free (bit 0x80 clear): free total += n; largest = max(largest, n);
 *   in use with bit 0x20: locked total += n.
 * Each total is stored as a 32-bit value * 16 (bytes).
 *
 * The name get_heap_stats is inferred from behavior. fn_2F603 is a
 * one-line shim.
 *
 * src/recomp/fn_2F603_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FREE_BYTES   0x6
#define ARG_LARGEST_FREE 0xA
#define ARG_LOCKED_BYTES 0xE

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
// void fn_2F603(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F603");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov bx, word ds:[0x742A] */
// L_fn_2F603_000010:;
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F603_00002A;  /* jne 0x002A */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
//     if (cc_a(cpu)) goto L_fn_2F603_000034;   /* ja 0x0034 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     goto L_fn_2F603_000034;                  /* jmp 0x0034 */
//     /* nop */                                /* nop */
// L_fn_2F603_00002A:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
//     if (cc_e(cpu)) goto L_fn_2F603_000034;   /* je 0x0034 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
// L_fn_2F603_000034:;
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp bx, word ds:[0x742E] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2F603_000010;  /* jne 0x0010 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->bx)); /* mov word es:[di+0x2], bx */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->bx)); /* mov word es:[di+0x2], bx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->bx)); /* mov word es:[di+0x2], bx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* rcl r16, 1: the lift's expansion. */
static inline uint16_t rcl16_1(CPU *cpu, uint16_t v)
{
    uint64_t val = (uint64_t)v | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t r = ((val << 1) | (val >> 16)) & 0x1FFFFull;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((r >> 16) & 1) ? FLAG_CF : 0) |
                            ((((r >> 15) ^ (r >> 16)) & 1) ? FLAG_OF : 0));
    return (uint16_t)r;
}

/* Store value * 16 as a 32-bit long at the far pointer ss:[bp+arg]. */
static inline void store_paras_as_bytes(CPU *cpu, uint16_t value, int arg)
{
    uint16_t off, seg;
    cpu->ax = value;
    cpu->bx = logic16(cpu, cpu->bx ^ cpu->bx);
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->bx = rcl16_1(cpu, cpu->bx);
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->bx = rcl16_1(cpu, cpu->bx);
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->bx = rcl16_1(cpu, cpu->bx);
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->bx = rcl16_1(cpu, cpu->bx);
    off = bp16(cpu, arg);
    seg = bp16(cpu, arg + 2);
    cpu->di = off;
    cpu->es = seg;
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), cpu->bx);
}

void get_heap_stats(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F603");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* largest free block */
    cpu->cx = logic16(cpu, cpu->cx ^ cpu->cx); /* total free */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* locked blocks */
    cpu->bx = mem_read16(cpu, cpu->ds, HEAP_FIRST);
    for (;;) {
        uint16_t size;
        cpu->es = cpu->bx;
        cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE);
        cpu->ax = dec16(cpu, cpu->ax);
        size = cpu->ax;
        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
        if (cc_e(cpu)) {
            cpu->cx = flags_add16(cpu, cpu->cx, cpu->ax);
            flags_cmp16(cpu, cpu->dx, cpu->ax);
            if (!cc_a(cpu))
                cpu->dx = cpu->ax;
        } else {
            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_LOCKED);
            if (!cc_e(cpu))
                cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
        }
        cpu->bx = flags_add16(cpu, cpu->bx, size);
        cpu->bx = inc16(cpu, cpu->bx);
        flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, HEAP_END));
        RECOMP_TICK(cpu);
        if (cc_e(cpu))
            break;
    }

    store_paras_as_bytes(cpu, cpu->cx, ARG_FREE_BYTES);
    store_paras_as_bytes(cpu, cpu->dx, ARG_LARGEST_FREE);
    store_paras_as_bytes(cpu, cpu->si, ARG_LOCKED_BYTES);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2F603: address shim for existing call sites. */
void fn_2F603(CPU *cpu) { get_heap_stats(cpu); }
