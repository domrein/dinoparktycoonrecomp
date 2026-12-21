/*
 * find_dialog_control.c - cleaned body of fn_1277C (linear 0x1277C).
 *
 * Far, entry 10AE:1C9C, 1 word argument: control_id at ss:[bp+0x6].
 * Calls fn_1273E(control_id) to find the control's index in the active dialog
 * at ds:[0xA2D6]. Returns a far pointer (DX:AX) to the 22-byte control record
 * (base + 0x0E + index * 0x16), or 0000:0000 if not found.
 *
 * Callers: fn_1280E (recomp_008.c), recomp_013.c.
 *
 * The name find_dialog_control is inferred from behavior (no symbols or debug
 * info). fn_1277C is a one-line shim.
 *
 * src/recomp/fn_1277C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1277C(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1277C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1277C_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1277C_00000F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1273E(cpu);                           /* call 0xFFC2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1277C_000027;  /* jne 0x0027 */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1277C_000027:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D8)); /* mov dx, word ds:[0xA2D8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D6)); /* mov ax, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xE)); /* add ax, 0xE */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1277C. */
void find_dialog_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("find_dialog_control");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_10AE);

    push16(cpu, bp16(cpu, 0x6));
    far_call(cpu, SEG_10AE, fn_1273E);
    pop_args(cpu, 0x2);

    cpu->si = cpu->ax;
    flags_cmp16(cpu, cpu->si, 0xFFFF);
    if (cc_e(cpu)) {
        cpu->dx = logic16(cpu, 0);
        cpu->ax = logic16(cpu, 0);
    } else {
        cpu->ax = cpu->si;
        cpu->dx = 0x16;
        imul16(cpu, cpu->dx);
        cpu->dx = mem_read16(cpu, cpu->ds, 0xA2D8);
        push16(cpu, cpu->ax);
        cpu->ax = mem_read16(cpu, cpu->ds, 0xA2D6);
        cpu->bx = pop16(cpu);
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
        cpu->ax = flags_add16(cpu, cpu->ax, 0xE);
    }

    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1277C: address shim for existing call sites. */
void fn_1277C(CPU *cpu) { find_dialog_control(cpu); }
