/*
 * wait_key_blink_cursor.c - cleaned body of fn_13916 (linear 0x13916).
 *
 * Far, entry 10AE:2E36; reached by near call that pushes CS and 0xFFFF.
 * Three word arguments: ss:[bp+6], ss:[bp+8], ss:[bp+0xA] (cursor box
 * coordinates passed to fn_0FA1E). SI and DI are saved; 4-byte frame holds
 * the 32-bit next-blink tick (hi at [bp-2], lo at [bp-4]). Stack check.
 *
 * Polls fn_02B85() for a key and reads it via read_key_extended (fn_138F1)
 * until the returned key code (DI) is not 0xFFFF. Whenever the 32-bit tick
 * counter ds:[0x25A]:ds:[0x258] reaches or passes [bp-2]:[bp-4], draws the
 * 1-pixel cursor bar via fn_0FA1E(0, arg0, arg1, arg2, 1, phase ? 0xF5 : 0xF9),
 * toggles phase SI (0 <-> 1), and schedules the next blink 9 ticks later.
 * Returns the key code in AX.
 *
 * The name wait_key_blink_cursor is inferred from behavior. fn_13916 is a
 * one-line shim.
 *
 * src/recomp/fn_13916_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_X               0x6
#define ARG_Y               0x8
#define ARG_LEN             0xA
#define LOCAL_NEXT_HI       (-0x2)
#define LOCAL_NEXT_LO       (-0x4)
#define DG_TIMER_LO         0x258
#define DG_TIMER_HI         0x25A
#define CURSOR_COLOR_ON     0xF5
#define CURSOR_COLOR_OFF    0xF9
#define BLINK_TICKS         0x9


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_13916(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_13916");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13916_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13916_000013:;
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_13916_000089;                  /* jmp 0x0089 */
// L_fn_13916_000027:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
//     if (cc_g(cpu)) goto L_fn_13916_00007A;   /* jg 0x007A */
//     if (cc_ne(cpu)) goto L_fn_13916_00003B;  /* jne 0x003B */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
//     if (cc_a(cpu)) goto L_fn_13916_00007A;   /* ja 0x007A */
// L_fn_13916_00003B:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_13916_000043;   /* je 0x0043 */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     goto L_fn_13916_000045;                  /* jmp 0x0045 */
// L_fn_13916_000043:;
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
// L_fn_13916_000045:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x9)); /* add dx, 0x9 */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x0, 16)); /* adc ax, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_13916_00007A:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02B85(cpu);                           /* call 0000:2B85 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_13916_000089;   /* je 0x0089 */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_138F1(cpu);                           /* call 0xFFDB */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_13916_000089:;
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_13916_000027;   /* je 0x0027 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void wait_key_blink_cursor(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13916");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_10AE);

    /* DI = pending key (-1 while waiting), SI = blink phase (0), next blink = now */
    cpu->di = 0xFFFF;                        /* mov di, 0xFFFF */
    cpu->si = logic16(cpu, 0);               /* xor si, si */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_TIMER_HI); /* mov ax, word ds:[0x25A] */
    cpu->dx = mem_read16(cpu, cpu->ds, DG_TIMER_LO); /* mov dx, word ds:[0x258] */
    set_bp16(cpu, LOCAL_NEXT_HI, cpu->ax);   /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, LOCAL_NEXT_LO, cpu->dx);   /* mov word ss:[bp+-0x4], dx */

    for (;;) {
        flags_cmp16(cpu, cpu->di, 0xFFFF);   /* cmp di, 0xFFFF */
        RECOMP_TICK(cpu);
        if (!cc_e(cpu))
            break;

        /* Blink cursor when timer >= next_blink (signed hi, unsigned lo) */
        cpu->ax = bp16(cpu, LOCAL_NEXT_HI);  /* mov ax, word ss:[bp+-0x2] */
        cpu->dx = bp16(cpu, LOCAL_NEXT_LO);  /* mov dx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_TIMER_HI)); /* cmp ax, word ds:[0x25A] */
        int due = 0;
        if (!cc_g(cpu)) {
            if (!cc_ne(cpu)) {
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, DG_TIMER_LO)); /* cmp dx, word ds:[0x258] */
                due = !cc_a(cpu);
            } else {
                due = 1;
            }
        }
        if (due) {
            cpu->si = logic16(cpu, cpu->si); /* or si, si */
            cpu->al = cc_e(cpu) ? CURSOR_COLOR_OFF : CURSOR_COLOR_ON;
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = 0x1;                   /* mov ax, 0x1 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, bp16(cpu, ARG_LEN)); /* push word ss:[bp+0xA] */
            push16(cpu, bp16(cpu, ARG_Y));   /* push word ss:[bp+0x8] */
            push16(cpu, bp16(cpu, ARG_X));   /* push word ss:[bp+0x6] */
            cpu->al = 0x0;                   /* mov al, 0x0 */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_10AE, fn_0FA1E); /* call 0F0B:096E */
            pop_args(cpu, 0xC);              /* add sp, 0xC */

            /* Toggle SI between 0 and 1 */
            cpu->ax = cpu->si;               /* mov ax, si */
            cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
            cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
            cpu->ax = inc16(cpu, cpu->ax);   /* inc ax */
            cpu->si = cpu->ax;               /* mov si, ax */

            /* Schedule next blink 9 ticks from now */
            cpu->ax = mem_read16(cpu, cpu->ds, DG_TIMER_HI); /* mov ax, word ds:[0x25A] */
            cpu->dx = mem_read16(cpu, cpu->ds, DG_TIMER_LO); /* mov dx, word ds:[0x258] */
            cpu->dx = flags_add16(cpu, cpu->dx, BLINK_TICKS); /* add dx, 0x9 */
            cpu->ax = flags_adc(cpu, cpu->ax, 0x0, 16); /* adc ax, 0x0 */
            set_bp16(cpu, LOCAL_NEXT_HI, cpu->ax); /* mov word ss:[bp+-0x2], ax */
            set_bp16(cpu, LOCAL_NEXT_LO, cpu->dx); /* mov word ss:[bp+-0x4], dx */
        }

        /* Poll keyboard; read extended key when available */
        far_call(cpu, SEG_10AE, fn_02B85);   /* call 0000:2B85 */
        cpu->ax = logic16(cpu, cpu->ax);     /* or ax, ax */
        if (!cc_e(cpu)) {
            far_call(cpu, SEG_10AE, read_key_extended); /* push cs + call 0xFFDB */
            cpu->di = cpu->ax;               /* mov di, ax */
        }
    }

    cpu->ax = cpu->di;                       /* mov ax, di */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_13916(CPU *cpu) { wait_key_blink_cursor(cpu); }
