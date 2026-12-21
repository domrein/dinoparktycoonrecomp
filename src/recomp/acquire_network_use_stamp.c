/*
 * acquire_network_use_stamp.c - cleaned body of fn_2E89F (linear 0x2E89F).
 *
 * Far (retf), entry 2E79:010F; also reached by near calls that push CS and
 * 0xFFFF. No arguments. SI saved; no BP frame. Stack check.
 *
 * Checks whether this machine may run from a single-user network install:
 *   - Calls default_drive_is_remote (fn_2EA04). If 0 (local drive), returns 1.
 *   - Otherwise calls check_network_use_stamp (fn_2EA5D). If nonzero (stamp
 *     is stale / slot available), calls write_network_use_stamp (fn_2E927)
 *     to claim the slot, then returns that result.
 *
 * The lifted body continues past its retf into the next routine (0x2E8CC:
 * restore ds:0xCD60 timestamp on ds:0xCD10 if drive is remote), which
 * nothing in this body reaches. That dead tail is kept only in the
 * commented lifted copy.
 *
 * The name acquire_network_use_stamp is inferred from behavior. fn_2E89F
 * is a one-line shim.
 *
 * src/recomp/fn_2E89F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E89F(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2E89F");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E89F_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E89F_00000C:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA04(cpu);                           /* call 0x0165 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2E89F_000029;   /* je 0x0029 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA5D(cpu);                           /* call 0x01BE */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E89F_000025;   /* je 0x0025 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E927(cpu);                           /* call 0x0088 */
// L_fn_2E89F_000025:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E89F_000029:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E89F_00003A;   /* ja 0x003A */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E89F_00003A:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA04(cpu);                           /* call 0x0165 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2E89F_000086;   /* je 0x0086 */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E89F_000086;  /* jne 0x0086 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_l(cpu)) goto L_fn_2E89F_000086;   /* jl 0x0086 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD60);            /* mov ax, 0xCD60 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01BEC(cpu);                           /* call 0000:1BEC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2E89F_000086:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void acquire_network_use_stamp(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2E89F");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2E79);

    far_call(cpu, SEG_2E79, fn_2EA04); /* default_drive_is_remote */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (cc_e(cpu)) {
        cpu->ax = 0x1;
        cpu->si = pop16(cpu);
        far_return(cpu);
        return;
    }

    far_call(cpu, SEG_2E79, fn_2EA5D); /* check_network_use_stamp */
    cpu->si = cpu->ax;
    cpu->si = logic16(cpu, cpu->si | cpu->si);
    if (!cc_e(cpu))
        far_call(cpu, SEG_2E79, fn_2E927); /* write_network_use_stamp */

    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_2E89F(CPU *cpu) { acquire_network_use_stamp(cpu); }
