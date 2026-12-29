/*
 * advance_pen_field_a.c - cleaned body of fn_13C59 (linear 0x13C59).
 *
 * One word argument: pen index [bp+6] (SI). For the 0x14-byte pen record ds:0x4384[pen]: if word +0x0A (ds:[bx+0x438E]) != 2, increment it; otherwise if word +0x0C (ds:[bx+0x4390]) == 0 call mark_table_records_for_id (fn_176EC)(pen). No direct call, jump or relocated pointer to this entry was found in DINOPARK.EXE.
 * *
 * The name advance_pen_field_a is inferred from behavior. fn_13C59 is a
 * one-line shim.
 *
 * src/recomp/fn_13C59_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_13C59(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_13C59");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13C59_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13C59_000012:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0x2); /* cmp word ds:[bx+0x438E], 0x2 */
//     if (cc_e(cpu)) goto L_fn_13C59_000032;   /* je 0x0032 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x438E] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_13C59_000032:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_13C59_00004B;  /* jne 0x004B */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_176EC(cpu);                           /* call 0x3A93 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_13C59_00004B:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
#define ARG_PEN        0x6
#define PEN_STRIDE     0x14
#define PEN_FIELD_A    0x438E   /* ds:0x4384[pen] + 0x0A */
#define PEN_FIELD_C    0x4390   /* ds:0x4384[pen] + 0x0C */

/* BX = SI * 0x14 (signed imul, DX = high half). */
static void pen_times_stride(CPU *cpu)
{
    cpu->ax = cpu->si;                       /* mov ax, si */
    cpu->dx = PEN_STRIDE;                    /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->bx = cpu->ax;                       /* mov bx, ax */
}

void advance_pen_field_a(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_13C59");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_PEN);            /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);

    pen_times_stride(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_FIELD_A)), 0x2); /* cmp word ds:[bx+0x438E], 0x2 */
    if (!cc_e(cpu)) {                        /* je 0x0032 */
        pen_times_stride(cpu);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_FIELD_A),
                    inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_FIELD_A)))); /* inc word ds:[bx+0x438E] */
        cpu->si = pop16(cpu);                /* pop si */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }
    pen_times_stride(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_FIELD_C)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
    if (cc_e(cpu)) {                         /* jne 0x004B */
        push16(cpu, cpu->si);                /* push si */
        /* nop */                            /* nop */
        far_call(cpu, SEG_13C5, fn_176EC);   /* push cs; call 0x3A93 mark_table_records_for_id */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
    }
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x13C59: address shim for existing call sites. */
void fn_13C59(CPU *cpu) { advance_pen_field_a(cpu); }
