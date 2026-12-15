/*
 * tally_table_changes.c - cleaned body of fn_1DD42 (linear 0x1DD42).
 *
 * Far, entry 1D0A:0CA2. One caller: fn_1DFF3.
 *
 * ds:0x4384 holds 10 entries of 0x14 bytes; ds:0xB91C holds the copy saved
 * by the previous call. Steps:
 *   1. ds:[0xBA94] = 0; call fn_13F21.
 *   2. For each entry i: if saved[i].+0xC != 0 and current[i].+0xC == 0,
 *      call fn_176EC(i). If saved[i].+0xA != 0xFFFE, ++ds:[0xBA94].
 *   3. If ds:[0x6FAE] is 0xFFFF it becomes ds:[0xBA96].
 *   4. For each entry whose current +0xA is below the saved +0xA (signed),
 *      the 32-bit ds:[0x585A] += the sign-extended word at
 *      ds:[0x5A3E + 2 * ds:[0x6FAE]].
 *   5. fn_04FB8(ds:0x4384, ds:0xB91C, 0xC8): save the 200-byte table.
 *   6. The 32-bit slot at ds:[0xC21B + 4 * ds:[0xCCFE]] += ds:[0x585A];
 *      ds:[0x5C3A..0x5C3D] = ds:[0xBAD4..0xBAD7].
 * The entry offset is computed with imul si, 0x14 before each access, as
 * in the lift.
 *
 * The name tally_table_changes is inferred from behavior (no symbols or debug info).
 * fn_1DD42 is a one-line shim.
 *
 * src/recomp/fn_1DD42_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1DD42(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1DD42");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1DD42_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1DD42_00000C:;
//     mem_write16(cpu, cpu->ds, 0xBA94, (uint16_t)(0x0)); /* mov word ds:[0xBA94], 0x0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13F21(cpu);                           /* call 13C5:02D1 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DD42_000059;                  /* jmp 0x0059 */
// L_fn_1DD42_00001B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D8)), 0x0); /* cmp word ds:[bx+-0x46D8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1DD42_000044;   /* je 0x0044 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1DD42_000044;  /* jne 0x0044 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_176EC(cpu);                           /* call 13C5:3A9C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1DD42_000044:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+-0x46DA], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_1DD42_000058;   /* je 0x0058 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA94, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA94), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA94] */
// L_fn_1DD42_000058:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DD42_000059:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DD42_00001B;   /* jl 0x001B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1DD42_00006B;  /* jne 0x006B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
// L_fn_1DD42_00006B:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DD42_0000A1;                  /* jmp 0x00A1 */
// L_fn_1DD42_00006F:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA))); /* cmp ax, word ds:[bx+-0x46DA] */
//     if (cc_ge(cpu)) goto L_fn_1DD42_0000A0;  /* jge 0x00A0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->ax))); /* add word ds:[0x585A], ax */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->dx, 16))); /* adc word ds:[0x585C], dx */
// L_fn_1DD42_0000A0:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DD42_0000A1:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DD42_00006F;   /* jl 0x006F */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define TABLE_A      0x438E   /* ds:0x4384 + 0xA: current entry word +0xA */
#define TABLE_C      0x4390   /* ds:0x4384 + 0xC */
#define SAVED_A      0xB926   /* ds:0xB91C + 0xA: saved copy */
#define SAVED_C      0xB928   /* ds:0xB91C + 0xC */

/* BX = SI * 0x14 (imul, AX/DX/flags as the lift). */
static void entry_offset(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = 0x14;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
}

/* cmp si, 10 / jl: true while entries are left. */
static int more_entries(CPU *cpu)
{
    flags_cmp16(cpu, cpu->si, 0xA);
    RECOMP_TICK(cpu);
    return cc_l(cpu);
}

void tally_table_changes(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("tally_table_changes");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1D0A);
    mem_write16(cpu, cpu->ds, 0xBA94, 0x0);
    far_call(cpu, SEG_1D0A, fn_13F21);

    for (cpu->si = and16(cpu, cpu->si, 0) /* xor si, si */; more_entries(cpu); cpu->si = inc16(cpu, cpu->si)) {
        entry_offset(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_C)), 0x0);
        if (!cc_e(cpu)) {
            entry_offset(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + TABLE_C)), 0x0);
            if (cc_e(cpu)) {                       /* +0xC went to 0 */
                push16(cpu, cpu->si);
                far_call(cpu, SEG_1D0A, fn_176EC);
                pop_args(cpu, 0x2);
            }
        }
        entry_offset(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_A)), 0xFFFE);
        if (!cc_e(cpu))
            mem_write16(cpu, cpu->ds, 0xBA94, inc16(cpu, mem_read16(cpu, cpu->ds, 0xBA94)));
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, 0xBA96);
        mem_write16(cpu, cpu->ds, 0x6FAE, cpu->ax);
    }

    for (cpu->si = and16(cpu, cpu->si, 0); more_entries(cpu); cpu->si = inc16(cpu, cpu->si)) {
        entry_offset(cpu);
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + TABLE_A));
        push16(cpu, cpu->ax);
        entry_offset(cpu);
        cpu->ax = pop16(cpu);
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_A)));
        if (cc_l(cpu)) {                           /* +0xA went down */
            cpu->bx = mem_read16(cpu, cpu->ds, 0x6FAE);
            cpu->bx = shl16(cpu, cpu->bx, 1);
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E));
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;   /* cwd */
            mem_write16(cpu, cpu->ds, 0x585A, flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x585A), cpu->ax));
            mem_write16(cpu, cpu->ds, 0x585C, flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x585C), cpu->dx, 16));
        }
    }

    /* fn_04FB8(ds:0x4384, ds:0xB91C, 200): save the table for next time. */
    cpu->ax = 0xC8;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0xB91C;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x4384;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_04FB8);
    pop_args(cpu, 0xA);

    /* ds:[0xC21B + 4 * ds:[0xCCFE]] (32-bit) += ds:[0x585A]. */
    cpu->bx = mem_read16(cpu, cpu->ds, 0xCCFE);
    cpu->cl = 0x2;
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x585C);
    cpu->dx = mem_read16(cpu, cpu->ds, 0x585A);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx));
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16));
    cpu->ax = mem_read16(cpu, cpu->ds, 0xBAD6);
    cpu->dx = mem_read16(cpu, cpu->ds, 0xBAD4);
    mem_write16(cpu, cpu->ds, 0x5C3C, cpu->ax);
    mem_write16(cpu, cpu->ds, 0x5C3A, cpu->dx);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_1DD42(CPU *cpu) { tally_table_changes(cpu); }
