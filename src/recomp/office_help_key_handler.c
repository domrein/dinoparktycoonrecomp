/*
 * office_help_key_handler.c - cleaned body of fn_22964 (linear 0x22964, 202C:26A4).
 *
 * Far. One word argument ss:[bp+6]: the hovered object id. BP, SI and DI saved.
 * Stack check. Installed as ds:[0x97F3] = 202C:26A4 by the office screen
 * setup in office_report_handler (fn_22A6D). park_frame calls ds:[0x97F3](id)
 * for key 0x35.
 *
 *   id != 0: si = 0xFFFF; record = find_object_by_id(id);
 *            show_message_box(record far pointer's +0xA/+0xC, and the three
 *            zero words pushed before the lookup)
 *   id == 0: si = 0x47 if DG_SCROLL ds:[0x3DEE] == 0;
 *            else si = 0x48 if office page ds:[0x6254] == 9, else 0x49
 *   if si != 0xFFFF: show_message_box(get_string(si), 0, 0, 0)
 *
 * The unreachable duplicate "jmp" after si = 0x49 is kept in the commented
 * lifted copy only.
 *
 * The name office_help_key_handler is inferred from behavior. fn_22964 is a one-line shim.
 *
 * src/recomp/fn_22964_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_22964(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_22964");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_22964_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_22964_000013:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_22964_00001B;   /* je 0x001B */
//     goto L_fn_22964_00003A;                  /* jmp 0x003A */
// L_fn_22964_00001B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_22964_000027;  /* jne 0x0027 */
//     cpu->si = (uint16_t)(0x47);              /* mov si, 0x47 */
//     goto L_fn_22964_000061;                  /* jmp 0x0061 */
// L_fn_22964_000027:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x9); /* cmp word ds:[0x6254], 0x9 */
//     if (cc_ne(cpu)) goto L_fn_22964_000033;  /* jne 0x0033 */
//     cpu->si = (uint16_t)(0x48);              /* mov si, 0x48 */
//     goto L_fn_22964_000061;                  /* jmp 0x0061 */
// L_fn_22964_000033:;
//     cpu->si = (uint16_t)(0x49);              /* mov si, 0x49 */
//     goto L_fn_22964_000061;                  /* jmp 0x0061 */
//     goto L_fn_22964_000061;                  /* jmp 0x0061 */
// L_fn_22964_00003A:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_22964_000061:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_22964_000080;   /* je 0x0080 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_22964_000080:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID       0x6
#define DG_SCROLL    0x3DEE
#define OFFICE_PAGE  0x6254

/* Linear 0x22964. */
void office_help_key_handler(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_22964");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_ID);
    stack_check(cpu, SEG_202C);

    cpu->ax = cpu->di;
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL), 0x0);
        if (cc_e(cpu)) {
            cpu->si = 0x47;
        } else {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, OFFICE_PAGE), 0x9);
            if (cc_e(cpu))
                cpu->si = 0x48;
            else
                cpu->si = 0x49;
        }
    } else {
        cpu->si = 0xFFFF;
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->di);
        far_call(cpu, SEG_202C, fn_0BACC);    /* find_object_by_id */
        pop_args(cpu, 0x2);
        cpu->bx = cpu->ax;
        cpu->es = cpu->dx;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)));
        far_call(cpu, SEG_202C, fn_13336);    /* show_message_box */
        pop_args(cpu, 0xA);
    }

    flags_cmp16(cpu, cpu->si, 0xFFFF);
    if (!cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->si);
        far_call(cpu, SEG_202C, fn_195ED);    /* get_string */
        pop_args(cpu, 0x2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_13336);    /* show_message_box */
        pop_args(cpu, 0xA);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x22964: address shim for existing call sites. */
void fn_22964(CPU *cpu) { office_help_key_handler(cpu); }
