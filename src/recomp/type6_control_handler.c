/*
 * type6_control_handler.c - cleaned body of fn_1231F (linear 0x1231F).
 *
 * Far, entry 10AE:183F. Control type handler in the DG_CTRLS table
 * (ds:[0x42A8 + 4 * type], type 6). Arguments at ss:[bp+0x6..0xE]:
 * (record_off, record_seg, message, param_lo, param_hi). The record far
 * pointer is loaded from ss:[bp+0x6] (les bx) before each use.
 * Message dispatch on ss:[bp+0xA] (signed compare tree):
 * - 0x32 (paint): fn_0BBF0(record[+2] (id), record[+4], record[+6]), then
 *   fn_0BA53(record[+2], record[+4], record[+6], 1).
 * - 1: fn_06A12 (restore_cursor), then fn_0BF31(record[+2], 2).
 * - 2: fn_06A12 (restore_cursor), then fn_0BF31(record[+2], 1).
 * - 3: fn_127BB (dispatch_dialog_callback)(record[+2] (id), 3, 0, 0).
 * - anything else: nothing.
 * Returns DX:AX = 0.
 *
 * Callers: only through the DG_CTRLS table (entry 6) and the dispatch
 * entry 0x1231F; no direct call sites.
 *
 * The name type6_control_handler is inferred from its DG_CTRLS slot (no
 * symbols or debug info). fn_1231F is a one-line shim.
 *
 * src/recomp/fn_1231F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1231F(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1231F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1231F_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1231F_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1231F_000019;  /* jne 0x0019 */
//     goto L_fn_1231F_000098;                  /* jmp 0x0098 */
// L_fn_1231F_000019:;
//     if (cc_g(cpu)) goto L_fn_1231F_000028;   /* jg 0x0028 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1231F_000064;   /* je 0x0064 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1231F_00007E;   /* je 0x007E */
//     goto L_fn_1231F_0000B1;                  /* jmp 0x00B1 */
// L_fn_1231F_000028:;
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_1231F_000030;   /* je 0x0030 */
//     goto L_fn_1231F_0000B1;                  /* jmp 0x00B1 */
// L_fn_1231F_000030:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBF0(cpu);                           /* call 0B29:0960 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1231F_0000B1;                  /* jmp 0x00B1 */
// L_fn_1231F_000064:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1231F_0000B1;                  /* jmp 0x00B1 */
// L_fn_1231F_00007E:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1231F_0000B1;                  /* jmp 0x00B1 */
// L_fn_1231F_000098:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x049C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1231F_0000B1:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1231F. */
void type6_control_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("type6_control_handler");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0xA);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (cc_e(cpu)) {
        /* Message 3: notify the dialog callback. */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx));
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        cpu->ax = 0x3;
        push16(cpu, cpu->ax);
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
        /* nop */
        far_call(cpu, SEG_10AE, fn_127BB);
        pop_args(cpu, 0x8);
    } else if (cc_g(cpu)) {
        flags_cmp16(cpu, cpu->ax, 0x32);
        if (cc_e(cpu)) {
            /* Message 0x32: paint. */
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)));
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)));
            far_call(cpu, SEG_10AE, fn_0BBF0);
            pop_args(cpu, 0x6);
            cpu->ax = 0x1;
            push16(cpu, cpu->ax);
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)));
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)));
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
            far_call(cpu, SEG_10AE, fn_0BA53);
            pop_args(cpu, 0x8);
        }
    } else {
        flags_cmp16(cpu, cpu->ax, 0x1);
        if (cc_e(cpu)) {
            far_call(cpu, SEG_10AE, fn_06A12);
            cpu->ax = 0x2;
            push16(cpu, cpu->ax);
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
            far_call(cpu, SEG_10AE, fn_0BF31);
            pop_args(cpu, 0x4);
        } else {
            flags_cmp16(cpu, cpu->ax, 0x2);
            if (cc_e(cpu)) {
                far_call(cpu, SEG_10AE, fn_06A12);
                cpu->ax = 0x1;
                push16(cpu, cpu->ax);
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
                far_call(cpu, SEG_10AE, fn_0BF31);
                pop_args(cpu, 0x4);
            }
        }
    }

    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx));
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1231F: address shim for existing call sites. */
void fn_1231F(CPU *cpu) { type6_control_handler(cpu); }
