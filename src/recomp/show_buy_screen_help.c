/*
 * show_buy_screen_help.c - cleaned body of fn_202CA (linear 0x202CA).
 *
 * Far (retf), entry 1D0A:322A. One word argument ss:[bp+6]. Frame of 4
 * bytes: a far pointer [bp-0x4]:[bp-0x2]. Stack check. No near call, far
 * call or relocated far pointer to this entry was found in DINOPARK.EXE;
 * it is in the dispatch table.
 *
 *   id == 0: pointer = ds:0x644C, "This screen lets you see all of the
 *            things you can buy for your park at once"
 *   otherwise pointer = 0:0
 *   if the pointer is not 0:0: show_message_box(pointer, 0, 0, 0)
 *
 * The lifted body continues after the retf with draw_cash_caption
 * (fn_20319, linear 0x20319), which is cleaned in its own file. Nothing
 * here jumps there; it stays in the commented lifted copy.
 *
 * The name show_buy_screen_help is inferred from behavior.
 * fn_202CA is a one-line shim.
 *
 * src/recomp/fn_202CA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID        0x6
#define LOCAL_OFF     (-0x4)
#define LOCAL_SEG     (-0x2)
#define STR_BUY_HELP  0x644C

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_202CA(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_202CA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_202CA_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_202CA_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_202CA_00001A;   /* je 0x001A */
//     goto L_fn_202CA_000024;                  /* jmp 0x0024 */
// L_fn_202CA_00001A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x644C)); /* mov word ss:[bp+-0x4], 0x644C */
//     goto L_fn_202CA_00002E;                  /* jmp 0x002E */
// L_fn_202CA_000024:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
// L_fn_202CA_00002E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_202CA_00004B;   /* je 0x004B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_202CA_00004B:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_202CA_00005A;   /* ja 0x005A */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_202CA_00005A:;
//     cpu->ax = (uint16_t)(0x49);              /* mov ax, 0x49 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E47D(cpu);                           /* call 1D0A:13DD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void show_buy_screen_help(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_202CA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    stack_check(cpu, SEG_1D0A);

    cpu->ax = bp16(cpu, ARG_ID);             /* mov ax, word ss:[bp+0x6] */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | cpu->ax)); /* or ax, ax */
    if (cc_e(cpu)) {                         /* je 0x001A: id 0 */
        set_bp16(cpu, LOCAL_SEG, cpu->ds);   /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, LOCAL_OFF, STR_BUY_HELP); /* mov word ss:[bp+-0x4], 0x644C */
    } else {
        set_bp16(cpu, LOCAL_SEG, 0x0);       /* mov word ss:[bp+-0x2], 0x0 */
        set_bp16(cpu, LOCAL_OFF, 0x0);       /* mov word ss:[bp+-0x4], 0x0 */
    }
    cpu->ax = bp16(cpu, LOCAL_OFF);          /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | bp16(cpu, LOCAL_SEG))); /* or ax, word ss:[bp+-0x2] */
    if (!cc_e(cpu)) {                        /* je 0x004B */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, bp16(cpu, LOCAL_SEG));   /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, LOCAL_OFF));   /* push word ss:[bp+-0x4] */
        far_call(cpu, SEG_1D0A, fn_13336);    /* call 10AE:2856 show_message_box */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    }
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x202CA: address shim for existing call sites. */
void fn_202CA(CPU *cpu) { show_buy_screen_help(cpu); }
