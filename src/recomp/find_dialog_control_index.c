/*
 * find_dialog_control_index.c - cleaned body of fn_1273E (linear 0x1273E).
 *
 * Far, entry 10AE:1C5E, 1 word argument: control_id at ss:[bp+0x6].
 * Scans the active dialog's control array (far pointer at ds:[0xA2D6];
 * count at [0], 22-byte items starting at +0x0E with control ID at +0x10).
 * Returns the 0-based index in AX, or 0xFFFF (-1) if no control matches.
 *
 * Callers: set_control (dialog.c), fn_1277C (find_dialog_control), fn_135BA.
 *
 * The name find_dialog_control_index is inferred from behavior (no symbols
 * or debug info). fn_1273E is a one-line shim.
 *
 * src/recomp/fn_1273E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1273E(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1273E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1273E_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1273E_000012:;
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_1273E_00002F;                  /* jmp 0x002F */
// L_fn_1273E_000016:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), cpu->si); /* cmp word es:[bx+0x10], si */
//     if (cc_ne(cpu)) goto L_fn_1273E_00002E;  /* jne 0x002E */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1273E_00002E:;
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_1273E_00002F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx); /* cmp word es:[bx], cx */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1273E_000016;   /* jg 0x0016 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1273E. */
void find_dialog_control_index(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("find_dialog_control_index");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, 0x6); /* control_id */
    stack_check(cpu, SEG_10AE);

    cpu->cx = logic16(cpu, 0);
    for (;;) {
        cpu->bx = mem_read16(cpu, cpu->ds, 0xA2D6);
        cpu->es = mem_read16(cpu, cpu->ds, 0xA2D8);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx);
        RECOMP_TICK(cpu);
        if (!cc_g(cpu))
            break;

        cpu->ax = cpu->cx;
        cpu->dx = 0x16;
        imul16(cpu, cpu->dx);

        cpu->bx = mem_read16(cpu, cpu->ds, 0xA2D6);
        cpu->es = mem_read16(cpu, cpu->ds, 0xA2D8);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), cpu->si);
        if (cc_e(cpu)) {
            cpu->ax = cpu->cx;
            cpu->si = pop16(cpu);
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
        cpu->cx = inc16(cpu, cpu->cx);
    }

    cpu->ax = 0xFFFF;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1273E: address shim for existing call sites. */
void fn_1273E(CPU *cpu) { find_dialog_control_index(cpu); }
