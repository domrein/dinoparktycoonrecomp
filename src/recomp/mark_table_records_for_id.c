/*
 * mark_table_records_for_id.c - cleaned body of fn_176EC (linear 0x176EC).
 *
 * Far, entry 13C5:3A9C. One word argument: id ss:[bp+6] (DI). SI and DI
 * are saved; a 4-byte frame holds a far pointer. Stack check.
 *
 * Walks the ds:[0x4524] records of 0xC bytes at ds:0x4458. For each
 * record whose byte +4 or byte +5 equals the id (compared as unsigned
 * bytes against the whole argument word):
 *   word +8 = 1
 *   word +0xA = rand() % 9            (fn_01B4D)
 * Called from tally_table_changes (fn_1DD42) with the index of a
 * 0x14-byte entry whose +0xC just became 0, and from fn_1DBE5.
 *
 * The lifted body continues after the retf with the next routine (clear word
 * +8 of every record), which has no dispatch entry of its own. It
 * is not reached from this entry and stays unchanged in the commented
 * lifted copy.
 *
 * The name mark_table_records_for_id is inferred from behavior.
 * fn_176EC is a one-line shim.
 *
 * src/recomp/fn_176EC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID          0x6
#define LOCAL_REC_SEG   (-0x2)
#define LOCAL_REC_OFF   (-0x4)
#define TABLE_RECORDS   0x4458  /* 0xC-byte records */
#define TABLE_COUNT     0x4524  /* word: number of records */


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_176EC(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_176EC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_176EC_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_176EC_000016:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x4458)); /* mov word ss:[bp+-0x4], 0x4458 */
//     goto L_fn_176EC_000059;                  /* jmp 0x0059 */
// L_fn_176EC_000022:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_e(cpu)) goto L_fn_176EC_000039;   /* je 0x0039 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5))); /* mov al, byte es:[bx+0x5] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_ne(cpu)) goto L_fn_176EC_000054;  /* jne 0x0054 */
// L_fn_176EC_000039:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x004B; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
// L_fn_176EC_000054:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xC))); /* add word ss:[bp+-0x4], 0xC */
// L_fn_176EC_000059:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp si, word ds:[0x4524] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_176EC_000022;   /* jl 0x0022 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_176EC_000070;   /* ja 0x0070 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_176EC_000070:;
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_176EC_000084;                  /* jmp 0x0084 */
// L_fn_176EC_000074:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4460), (uint16_t)(0x0)); /* mov word ds:[bx+0x4460], 0x0 */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_176EC_000084:;
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp cx, word ds:[0x4524] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_176EC_000074;   /* jl 0x0074 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
void mark_table_records_for_id(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_176EC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_ID);             /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);

    /* Records of 0xC bytes at ds:0x4458, count ds:[0x4524] */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
    set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(TABLE_RECORDS)); /* mov word ss:[bp+-0x4], 0x4458 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, TABLE_COUNT)); /* cmp si, word ds:[0x4524] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) break;               /* jl 0x0022 */

        /* byte +4 == id or byte +5 == id */
        { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
        cpu->ah = (uint8_t)(0x0);            /* mov ah, 0x0 */
        flags_cmp16(cpu, cpu->ax, cpu->di);  /* cmp ax, di */
        if (!cc_e(cpu)) {                    /* je 0x0039 */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5))); /* mov al, byte es:[bx+0x5] */
            cpu->ah = (uint8_t)(0x0);        /* mov ah, 0x0 */
            flags_cmp16(cpu, cpu->ax, cpu->di); /* cmp ax, di */
        }
        if (cc_e(cpu)) {                     /* jne 0x0054 */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
            far_call(cpu, SEG_13C5, fn_01B4D); /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x9);       /* mov bx, 0x9 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x004B; recomp_div0("idiv16"); } } /* idiv bx */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA], dx */
        }

        cpu->si = inc16(cpu, cpu->si);       /* inc si */
        set_bp16(cpu, LOCAL_REC_OFF, flags_add16(cpu, bp16(cpu, LOCAL_REC_OFF), 0xC)); /* add word ss:[bp+-0x4], 0xC */
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_176EC(CPU *cpu) { mark_table_records_for_id(cpu); }
