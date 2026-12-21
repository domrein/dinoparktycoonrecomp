/*
 * find_object_by_id.c - cleaned body of fn_0BACC (linear 0x0BACC).
 *
 * Far, entry 0B29:083C. One word argument: the object id at [bp+6] (DI).
 * SI = index. No locals. No frame pointer reset (mov sp, bp) because
 * nothing is allocated.
 *
 * Looks up an object record by id in the table of 16-byte records at
 * ds:0x95FD (ds:[0x3C54] entries):
 *   for i = 0; i < ds:[0x3C54] (signed); i++
 *     if the id word at +8 of record i equals the argument:
 *       return DX:AX = ds : (ds:0x95FD + i * 16);
 *   return DX:AX = 0:0 when no record matches.
 * Used by the store, icon bar and object panel code (e.g. ids 0xC9 +
 * selection).
 *
 * The lifted body runs past its last retf into reset_object_tables
 * (fn_0BB0B), a separate dispatch entry cleaned in reset_object_tables.c;
 * it stays only in the commented lifted copy.
 *
 * The name find_object_by_id is inferred from behavior. fn_0BACC is a
 * one-line shim.
 *
 * src/recomp/fn_0BACC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID        0x6     /* object id */
#define OBJ_COUNT     0x3C54  /* word: objects in the table ds:0x95FD */
#define OBJ_TABLE     0x95FD  /* 16-byte object records */
#define OBJ_ID_FIELD  0x9605  /* OBJ_TABLE + 8: id word of record 0 */
#define OBJ_RECORD_SHIFT 0x4  /* 16 bytes per record */


// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BACC(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BACC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BACC_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BACC_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0BACC_000031;                  /* jmp 0x0031 */
// L_fn_0BACC_000017:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB)), cpu->di); /* cmp word ds:[bx+-0x69FB], di */
//     if (cc_ne(cpu)) goto L_fn_0BACC_000030;  /* jne 0x0030 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0BACC_000030:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0BACC_000031:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp si, word ds:[0x3C54] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BACC_000017;   /* jl 0x0017 */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BACC_00004A;   /* ja 0x004A */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BACC_00004A:;
//     mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(0x0)); /* mov word ds:[0x3C54], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(0x0)); /* mov word ds:[0x3C56], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(0xFFFF)); /* mov word ds:[0x95F3], 0xFFFF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void find_object_by_id(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BACC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(bp16(cpu, ARG_ID)); /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0B29);

    /* Scan records 0 .. ds:[0x3C54] - 1 for the id */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, OBJ_COUNT)); /* cmp si, word ds:[0x3C54] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x0017 */
            break;
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(OBJ_RECORD_SHIFT);   /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ID_FIELD)), cpu->di); /* cmp word ds:[bx+-0x69FB], di */
        if (cc_e(cpu)) {                     /* jne 0x0030 */
            /* Found: DX:AX = ds:0x95FD + i * 16 */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, OBJ_TABLE)); /* add ax, 0x95FD */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }

    /* Not found: 0:0 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0BACC(CPU *cpu) { find_object_by_id(cpu); }
