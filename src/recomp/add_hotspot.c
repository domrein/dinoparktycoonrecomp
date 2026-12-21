/*
 * add_hotspot.c - cleaned body of fn_0B977 (linear 0x0B977).
 *
 * Far, entry 0B29:06E7. Arguments: x1 [bp+6], y1 [bp+8], x2 [bp+0xA],
 * y2 [bp+0xC], id [bp+0xE], far callback ss:[bp+0x10]:[bp+0x12].
 * No locals.
 *
 * Appends a hotspot to the table of 16-byte records at ds:0x95FD, whose
 * count is ds:[0x3C54] (callers such as add_hotspot_list forward 7 words
 * each):
 *   +0 x1, +2 y1, +4 x2, +6 y2, +8 id, +0xA callback offset,
 *   +0xC callback segment, +0xE enabled = 1;
 * then increments the count.
 *
 * The name add_hotspot is inferred from behavior. fn_0B977 is a one-line
 * shim.
 *
 * src/recomp/fn_0B977_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_X1       0x6
#define ARG_Y1       0x8
#define ARG_X2       0xA
#define ARG_Y2       0xC
#define ARG_ID       0xE
#define ARG_CB_OFF   0x10
#define ARG_CB_SEG   0x12
#define HOTSPOT_COUNT 0x3C54    /* word: records in the table ds:0x95FD */
#define HOTSPOTS     0x95FD     /* 16-byte hotspot records */
#define HS_X1        0x0
#define HS_Y1        0x2
#define HS_X2        0x4
#define HS_Y2        0x6
#define HS_ID        0x8
#define HS_CB_OFF    0xA
#define HS_CB_SEG    0xC
#define HS_ENABLED   0xE

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B977(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B977");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B977_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B977_00000E:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6A03), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x6A03], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6A01), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x6A01], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FF), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FF], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FD), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FD], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FB], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov dx, word ss:[bp+0x10] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F7), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69F7], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F9), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x69F9], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov bx, word ds:[0x3C54] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F5), (uint16_t)(0x1)); /* mov word ds:[bx+-0x69F5], 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C54), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C54] */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void add_hotspot(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B977");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_0B29);

    /* Append a 16-byte record at ds:0x95FD + count * 16:
     * +0 x1, +2 y1, +4 x2, +6 y2, +8 id, +0xA far callback, +0xE enabled */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_X1); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_X1), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x6A03], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_Y1); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_Y1), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x6A01], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_X2); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_X2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FF], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_Y2); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_Y2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FD], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_ID); /* mov ax, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_ID), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69FB], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    cpu->ax = bp16(cpu, ARG_CB_SEG); /* mov ax, word ss:[bp+0x12] */
    cpu->dx = bp16(cpu, ARG_CB_OFF); /* mov dx, word ss:[bp+0x10] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_CB_SEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x69F7], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_CB_OFF), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x69F9], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* mov bx, word ds:[0x3C54] */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOTS + HS_ENABLED), (uint16_t)(0x1)); /* mov word ds:[bx+-0x69F5], 0x1 */
    mem_write16(cpu, cpu->ds, HOTSPOT_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT))); /* inc word ds:[0x3C54] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0B977(CPU *cpu) { add_hotspot(cpu); }
