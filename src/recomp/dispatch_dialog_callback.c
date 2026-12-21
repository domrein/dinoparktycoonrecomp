/*
 * dispatch_dialog_callback.c - cleaned body of fn_127BB (linear 0x127BB).
 *
 * Far, entry 10AE:1CDB, 4 word arguments at ss:[bp+0x6..0xC]:
 * (control_id, message, param_lo, param_hi).
 * Forwards all four arguments to the active dialog's far callback at
 * [ds:[0xA2D6] + 0x1C6], sign-extends AX into DX:AX, and stores DX:AX back
 * into ss:[bp+0xA..0xC].
 *
 * The lifted body in recomp_008.c also held a copy of fn_127EA (10AE:1D0A)
 * after its retf; that code is unreachable from this entry and lives in
 * dialog_enter_noop.c.
 *
 * Callers: run_dialog and checkbox (dialog.c), recomp_008.c, recomp_013.c.
 *
 * The name dispatch_dialog_callback is inferred from behavior (no symbols or
 * debug info). fn_127BB is a one-line shim.
 *
 * src/recomp/fn_127BB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_127BB(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_127BB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_127BB_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_127BB_00000E:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x1C6); uint16_t _s=cpu->es; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x1C6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_127BB_00003A;   /* ja 0x003A */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_127BB_00003A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x127BB. */
void dispatch_dialog_callback(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("dispatch_dialog_callback");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    push16(cpu, bp16(cpu, 0xC));
    push16(cpu, bp16(cpu, 0xA));
    push16(cpu, bp16(cpu, 0x8));
    push16(cpu, bp16(cpu, 0x6));

    cpu->bx = mem_read16(cpu, cpu->ds, 0xA2D6);
    cpu->es = mem_read16(cpu, cpu->ds, 0xA2D8);
    {
        uint16_t cb_off = (uint16_t)(cpu->bx + 0x1C6);
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        dispatch_far(cpu,
            mem_read16(cpu, cpu->es, (uint16_t)(cb_off + 2)),
            mem_read16(cpu, cpu->es, cb_off));
    }

    pop_args(cpu, 0x8);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    set_bp16(cpu, 0xC, cpu->dx);
    set_bp16(cpu, 0xA, cpu->ax);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x127BB: address shim for existing call sites. */
void fn_127BB(CPU *cpu) { dispatch_dialog_callback(cpu); }
