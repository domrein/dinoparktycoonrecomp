/*
 * remove_escaped_pen_dinos.c - cleaned body of fn_2D269 (linear 0x2D269).
 *
 * Near call (the lift pushes cs and 0xFFFF), entry 28FF:4279. One word
 * argument at ss:[bp+0x6]: pen index (kept in SI). Frame of 8 bytes:
 *   ss:[bp-0x4]  far pointer pen   = ds:0x4384 + index * 0x14
 *   ss:[bp-0x8]  far pointer saved = ds:0xB91C + index * 0x14
 * SI is saved.
 *
 *   while pen[+0x10] != 0:  ds:0x6FB0++;  fn_2C75E(index)  (removes one dino)
 *   if saved[+0xA] == pen[+0xA]: saved[+0xA] = -1
 *   if saved[+0xC] == pen[+0xC]: saved[+0xC] = 0
 *   pen[+0xA] = -1; pen[+0xC] = 0
 *
 * ds:0x4384 is the 10-pen table (stride 0x14, +0x10 dino count, balance
 * survey 2c); ds:0xB91C is its saved copy (fn_1DD42, save_period_snapshot).
 * Callers: fn_2D380 (escapes, recomp_014.c), three sites, each right after
 * an escape message: string 0xB2 "... %d of your dinosaurs %s been removed
 * from the park for auctioning.", 0x21 "destroyed the fence and escaped"
 * and 0x22 "escaped due to poor maintenance". The first site then compares
 * ds:0x6FB0 minus a saved value with ds:0xBF63.
 *
 * The name remove_escaped_pen_dinos is inferred from behavior. fn_2D269
 * is a one-line shim.
 *
 * src/recomp/fn_2D269_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define PEN_TABLE        0x4384   /* pen records, stride 0x14 */
#define SAVED_PEN_TABLE  0xB91C   /* saved copy of the pen table */
#define REMOVED_COUNT    0x6FB0   /* dinos removed, counted here (inferred) */
#define PEN_COUNT        0x10     /* dino count in a pen record */
#define PEN_FIELD_A      0x0A     /* pen field, reset to -1 (role not traced) */
#define PEN_FIELD_C      0x0C     /* pen field, reset to 0 (role not traced) */
#define LOCAL_PEN        (-0x4)
#define LOCAL_SAVED      (-0x8)

/* les bx, word ss:[bp+off]: BX = offset, ES = segment of a far pointer local. */
static void les_local(CPU *cpu, int off)
{
    cpu->bx = bp16(cpu, off);
    cpu->es = bp16(cpu, off + 2);
}
// Old lifted code, kept for review:
//
// void fn_2D269(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D269");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D269_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D269_000015:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_2D269_000043;                  /* jmp 0x0043 */
// L_fn_2D269_000037:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FB0] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C75E(cpu);                           /* call 0xF4F5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2D269_000043:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2D269_000037;  /* jne 0x0037 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* cmp ax, word es:[bx+0xA] */
//     if (cc_ne(cpu)) goto L_fn_2D269_000066;  /* jne 0x0066 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
// L_fn_2D269_000066:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* cmp ax, word es:[bx+0xC] */
//     if (cc_ne(cpu)) goto L_fn_2D269_00007F;  /* jne 0x007F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
// L_fn_2D269_00007F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x2D269. */
void remove_escaped_pen_dinos(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D269");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_28FF);

    /* pen = &ds:0x4384[pen_index]; saved = &ds:0xB91C[pen_index] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_TABLE)); /* add ax, 0x4384 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SAVED_PEN_TABLE)); /* add ax, 0xB91C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */

    /* while pen->count (+0x10) != 0: removed counter++, remove one dino */
    for (;;) {
        les_local(cpu, LOCAL_PEN);            /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_COUNT)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
        RECOMP_TICK(cpu);
        if (!cc_ne(cpu))                     /* jne 0x0037 */
            break;
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, REMOVED_COUNT, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, REMOVED_COUNT), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FB0] */
        push16(cpu, cpu->si);                /* push si */
        push16(cpu, SEG_28FF);               /* push cs */
        near_call(cpu, fn_2C75E);            /* call 0xF4F5 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
    }

    /* saved copy: clear +0xA if it still matches the pen's */
    les_local(cpu, LOCAL_SAVED);             /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_A))); /* mov ax, word es:[bx+0xA] */
    les_local(cpu, LOCAL_PEN);               /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_A))); /* cmp ax, word es:[bx+0xA] */
    if (cc_e(cpu)) {                         /* jne 0x0066 */
        les_local(cpu, LOCAL_SAVED);         /* les bx, word ss:[bp+-0x8] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_A), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
    }
    /* saved copy: clear +0xC if it still matches the pen's */
    les_local(cpu, LOCAL_SAVED);             /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_C))); /* mov ax, word es:[bx+0xC] */
    les_local(cpu, LOCAL_PEN);               /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_C))); /* cmp ax, word es:[bx+0xC] */
    if (cc_e(cpu)) {                         /* jne 0x007F */
        les_local(cpu, LOCAL_SAVED);         /* les bx, word ss:[bp+-0x8] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_C), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
    }
    /* the pen itself: +0xA = -1, +0xC = 0 */
    les_local(cpu, LOCAL_PEN);               /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_A), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_C), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */

    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2D269: address shim for existing call sites. */
void fn_2D269(CPU *cpu) { remove_escaped_pen_dinos(cpu); }
