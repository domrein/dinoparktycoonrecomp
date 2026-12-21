/*
 * alloc_handle.c - cleaned body of fn_2EF2B (linear 0x2EF2B).
 *
 * Far, entry 2EE1:011B. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  size in bytes (32-bit)
 *   ss:[bp+0xA]           flags byte
 *   ss:[bp+0xC]:[bp+0xE]  far pointer passed to the error handler
 * ES, SI and DI are saved.
 *
 * The resource memory manager's allocator. The handle table is in the
 * segment ds:[0x7424], 5-byte entries from offset 0 to ds:[0x7428]:
 * +0 offset, +2 segment, +4 flags (bit 0x80 = in use).
 *   - scan from ds:[0x7426] for an entry without bit 0x80, wrapping to
 *     offset 0 at the end; if the scan comes back to the start, error 1
 *     (ds:[0x7430] = 1);
 *   - paragraphs = size / 16, rounded up for a remainder, plus 1 for the
 *     block header; if the size is 1 MB or more, or the rounding
 *     overflows, the allocation fails;
 *   - fn_2F041() finds the paragraphs (ZF = failed);
 *   - on success the block header gets the handle at +4 and flags |= flags
 *     at +8; the handle entry gets offset 0, segment = block + 1, flags |
 *     0x80, and DX:AX = the handle (table segment : entry offset).
 * On failure the error handler far ds:[0x7434] (if set) is called with
 * the argument far pointer, and DX:AX = 0.
 *
 * The name alloc_handle is inferred from behavior (callers such as
 * load_font call it "handle ... from fn_2EF2B"). fn_2EF2B is a one-line
 * shim.
 *
 * src/recomp/fn_2EF2B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_SIZE_OFF   0x6
#define ARG_FLAGS      0xA
#define ARG_ERR_OFF    0xC
#define ARG_ERR_SEG    0xE
#define MM_TABLE_SEG   0x7424   /* segment of the handle table */
#define MM_SCAN        0x7426   /* offset of the next entry to try */
#define MM_TABLE_END   0x7428   /* end offset of the handle table */
#define MM_ERROR       0x7430   /* last error code */
#define MM_ERR_HANDLER 0x7434   /* far pointer: error handler */
#define H_OFFSET       0x0      /* handle entry: offset */
#define H_SEGMENT      0x2      /* handle entry: segment */
#define H_FLAGS        0x4      /* handle entry: flags */
#define H_IN_USE       0x80
#define BLK_HANDLE     0x4      /* block header: handle entry offset */
#define BLK_FLAGS      0x8      /* block header: flags */
#define ENTRY_SIZE     0x5

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EF2B(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2EF2B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7426)); /* mov di, word ds:[0x7426] */
//     cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
// L_fn_2EF2B_000011:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x80); /* test byte es:[di+0x4], 0x80 */
//     if (cc_e(cpu)) goto L_fn_2EF2B_00004B;   /* je 0x004B */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x5)); /* add di, 0x5 */
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7428)); /* cmp di, word ds:[0x7428] */
//     if (cc_b(cpu)) goto L_fn_2EF2B_000023;   /* jb 0x0023 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
// L_fn_2EF2B_000023:;
//     flags_cmp16(cpu, cpu->di, cpu->cx);      /* cmp di, cx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2EF2B_000011;  /* jne 0x0011 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x1)); /* mov word ds:[0x7430], 0x1 */
// L_fn_2EF2B_00002F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
//     if (cc_e(cpu)) goto L_fn_2EF2B_000044;   /* je 0x0044 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0xC] */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2EF2B_000044:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     goto L_fn_2EF2B_0000AF;                  /* jmp 0x00AF */
//     /* nop */                                /* nop */
// L_fn_2EF2B_00004B:;
//     mem_write16(cpu, cpu->ds, 0x7426, (uint16_t)(cpu->di)); /* mov word ds:[0x7426], di */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
//     flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2EF2B_00002F;  /* jne 0x002F */
//     { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
//     if (cc_e(cpu)) goto L_fn_2EF2B_000074;   /* je 0x0074 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_2EF2B_00002F;   /* jb 0x002F */
// L_fn_2EF2B_000074:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_2EF2B_00002F;   /* jb 0x002F */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F041(cpu);                           /* call 0x0116 */
//     if (cc_ne(cpu)) goto L_fn_2EF2B_00007F;  /* jne 0x007F */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EF2B_00002F;                  /* jmp 0x002F */
// L_fn_2EF2B_00007F:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov cx, word ds:[0x7424] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
//     { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], al */
//     cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(cpu->al)); /* mov byte es:[di+0x4], al */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x80; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x80 */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
// L_fn_2EF2B_0000AF:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void alloc_handle(CPU *cpu)
{
    int failed;

    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EF2B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */

    /* Scan the handle table for a free entry, starting at ds:[0x7426] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, MM_SCAN)); /* mov di, word ds:[0x7426] */
    cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
    for (;;) {
        flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_IN_USE); /* test byte es:[di+0x4], 0x80 */
        if (cc_e(cpu))
            break;
        cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, ENTRY_SIZE)); /* add di, 0x5 */
        flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, MM_TABLE_END)); /* cmp di, word ds:[0x7428] */
        if (!cc_b(cpu)) {
            { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
        }
        flags_cmp16(cpu, cpu->di, cpu->cx);      /* cmp di, cx */
        RECOMP_TICK(cpu);
        if (!cc_ne(cpu))
            break;
    }

    failed = 0;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_IN_USE);
    if (!cc_e(cpu)) {
        /* No free entry: error 1 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x1)); /* mov word ds:[0x7430], 0x1 */
        failed = 1;
    } else {
        /* Free entry found: remember it and turn the size into paragraphs */
        mem_write16(cpu, cpu->ds, MM_SCAN, (uint16_t)(cpu->di)); /* mov word ds:[0x7426], di */
        push16(cpu, cpu->di);                    /* push di */
        { uint16_t _o = bp16(cpu, ARG_SIZE_OFF); uint16_t _s = bp16(cpu, ARG_SIZE_OFF + 2); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0x6] */
        cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        /* DX:AX = size >> 4 */
        cpu->dx = shr16(cpu, cpu->dx, 0x1); /* shr dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
        cpu->dx = shr16(cpu, cpu->dx, 0x1); /* shr dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
        cpu->dx = shr16(cpu, cpu->dx, 0x1); /* shr dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
        cpu->dx = shr16(cpu, cpu->dx, 0x1); /* shr dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
        flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
        RECOMP_TICK(cpu);
        if (cc_ne(cpu)) {
            failed = 1;
        } else {
            { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
            if (cc_ne(cpu)) {
                cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                RECOMP_TICK(cpu);
                if (cc_b(cpu))
                    failed = 1;
            }
            if (!failed) {
                cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                RECOMP_TICK(cpu);
                if (cc_b(cpu))
                    failed = 1;
            }
            if (!failed) {
                /* Find a free block of AX paragraphs */
                near_call(cpu, fn_2F041); /* call 0x0116 */
                if (cc_ne(cpu)) {
                    /* Allocated: fill in the block header and the handle */
                    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                    mem_write16(cpu, cpu->es, BLK_HANDLE, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
                    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
                    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* mov cx, word ds:[0x7424] */
                    cpu->al = (uint8_t)(bp8(cpu, ARG_FLAGS)); /* mov al, byte ss:[bp+0xA] */
                    { uint8_t _r = mem_read8(cpu, cpu->es, BLK_FLAGS) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(_r)); } /* or byte es:[0x8], al */
                    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
                    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
                    cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
                    cpu->al = (uint8_t)(bp8(cpu, ARG_FLAGS)); /* mov al, byte ss:[bp+0xA] */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(cpu->al)); /* mov byte es:[di+0x4], al */
                    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) | H_IN_USE; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x80 */
                    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
                    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                } else {
                    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                    RECOMP_TICK(cpu);
                    failed = 1;
                }
            }
        }
    }

    if (failed) {
        /* Failure: call the error handler if one is set, return 0:0 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_ERR_HANDLER)); /* mov ax, word ds:[0x7434] */
        { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, MM_ERR_HANDLER + 2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
        if (cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, ARG_ERR_OFF); uint16_t _s = bp16(cpu, ARG_ERR_SEG); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0xC] */
            push16(cpu, cpu->es);                    /* push es */
            push16(cpu, cpu->dx);                    /* push dx */
            { uint16_t _o=MM_ERR_HANDLER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
        }
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2EF2B(CPU *cpu) { alloc_handle(cpu); }
