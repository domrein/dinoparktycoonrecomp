/*
 * remove_hotspot_by_id (inferred) - linear 0x0B9EE (0B29:075E).
 *
 * Far call. One word argument ss:[bp+0x6]: the hotspot id (DI). BP, SI and
 * DI are saved. Stack check. No direct caller was found in the executable
 * (no near/far call and no stored far pointer to 0B29:075E); it is reached
 * through the dispatch table only.
 *
 * Removes the first hotspot with the given id from the table of 16-byte
 * records at ds:0x95FD (count ds:[0x3C54], id at +8):
 *   SI = 0; while SI < count (signed) and record SI's id != argument: SI++
 *   SI == count: not found, nothing to do
 *   otherwise, if SI < count - 1 (signed): move the records after SI down
 *     by one record: fn_04FB8(ds:0x95FD + SI*16, ds, ds:0x960D + SI*16, ds,
 *     (count - SI - 1) * 16)   (the later records start at +0x10)
 *   count--
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B9EE(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B9EE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B9EE_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B9EE_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0B9EE_000024;                  /* jmp 0x0024 */
// L_fn_0B9EE_000017:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB)), cpu->di); /* cmp word ds:[bx+-0x69FB], di */
//     if (cc_e(cpu)) goto L_fn_0B9EE_00002A;   /* je 0x002A */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0B9EE_000024:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp si, word ds:[0x3C54] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0B9EE_000017;   /* jl 0x0017 */
// L_fn_0B9EE_00002A:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp si, word ds:[0x3C54] */
//     if (cc_e(cpu)) goto L_fn_0B9EE_000061;   /* je 0x0061 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_le(cpu)) goto L_fn_0B9EE_00005D;  /* jle 0x005D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x960D)); /* add ax, 0x960D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_0B9EE_00005D:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3C54), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3C54] */
// L_fn_0B9EE_000061:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID          0x6
#define HOTSPOT_COUNT   0x3C54  /* word: records in the table ds:0x95FD */
#define HOTSPOT_ID_0    0x9605  /* id word (+8) of record 0 (ds:[bx-0x69FB]) */
#define HOTSPOTS        0x95FD  /* 16-byte hotspot records */
#define HOTSPOTS_NEXT   0x960D  /* record 1 */
#define RECORD_SHIFT    0x4     /* 16 bytes per record */

/* Linear 0x0B9EE. */
void remove_hotspot_by_id(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B9EE");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_ID);
    stack_check(cpu, SEG_0B29);

    /* Find the first record with this id. */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->bx = cpu->si;
        cpu->cl = 0x4;
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_ID_0)), cpu->di);
        if (cc_e(cpu))
            break;
        cpu->si = inc16(cpu, cpu->si);
    }

    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT));
    if (!cc_e(cpu)) {
        /* Found: shift the later records down unless it is the last one. */
        cpu->ax = mem_read16(cpu, cpu->ds, HOTSPOT_COUNT);
        cpu->ax = dec16(cpu, cpu->ax);
        flags_cmp16(cpu, cpu->ax, cpu->si);
        if (!cc_le(cpu)) {
            cpu->ax = mem_read16(cpu, cpu->ds, HOTSPOT_COUNT);
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si);
            cpu->ax = dec16(cpu, cpu->ax);
            cpu->cl = 0x4;
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
            push16(cpu, cpu->ax);                /* byte count */
            push16(cpu, cpu->ds);
            cpu->ax = cpu->si;
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
            cpu->ax = flags_add16(cpu, cpu->ax, HOTSPOTS_NEXT);
            push16(cpu, cpu->ax);                /* source: record SI + 1 */
            push16(cpu, cpu->ds);
            cpu->ax = cpu->si;
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
            cpu->ax = flags_add16(cpu, cpu->ax, HOTSPOTS);
            push16(cpu, cpu->ax);                /* destination: record SI */
            far_call(cpu, SEG_0B29, fn_04FB8);
            pop_args(cpu, 0xA);
        }
        mem_write16(cpu, cpu->ds, HOTSPOT_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)));
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0B9EE: address shim for existing call sites. */
void fn_0B9EE(CPU *cpu) { remove_hotspot_by_id(cpu); }
