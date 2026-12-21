/*
 * set_text_wrap_width.c - cleaned body of fn_27B39 (linear 0x27B39).
 *
 * Far (SEG_27B0:0039); also reached by near calls. Argument ss:[bp+0x6]:
 * wrap width in pixels. No frame. Called from start_day_report
 * (fn_1BA8F, with 0x60), setup_auction_scene and setup_auction_hotspots.
 *
 *   ds:[0xBE5E] = ss:[bp+0x6]
 *
 * ds:[0xBE5E] is the pixel width wrap_text_into_lines (fn_27C84) compares
 * against. The unreachable tail after the retf (the next routine) is kept
 * verbatim.
 *
 * The name set_text_wrap_width is inferred from behavior. fn_27B39 is kept as a one-line shim.
 *
 * src/recomp/fn_27B39_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27B39(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27B39");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27B39_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27B39_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xBE5E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE5E], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27B39_000021;   /* ja 0x0021 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27B39_000021:;
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments */
#define ARG_WIDTH           0x6         /* wrap width in pixels */

/* DGROUP globals */
#define TEXT_WRAP_WIDTH     0xBE5E      /* pixel width used by wrap_text_into_lines (fn_27C84) */

/* Linear 0x27B39. */
void set_text_wrap_width(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B39");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_27B0);

    cpu->ax = bp16(cpu, ARG_WIDTH);
    mem_write16(cpu, cpu->ds, TEXT_WRAP_WIDTH, cpu->ax);

    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;

    /* Unreachable tail after the retf (the next routine, decoded as part of this body), kept verbatim. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B39_000021;   /* ja 0x0021 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B39_000021:;
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* 0x27B39: address shim for existing call sites. */
void fn_27B39(CPU *cpu) { set_text_wrap_width(cpu); }
