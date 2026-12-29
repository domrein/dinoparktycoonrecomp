/*
 * poll_skip_or_timeout.c - cleaned body of fn_0C662 (linear 0x0C662).
 *
 * Far, entry 0B29:13D2. No arguments. SI saved. Stack check. Called by
 * play_mecc_card.
 *
 * Polls for a skip key/click or the countdown timer:
 *   - SI = fn_07BA2() (next input event; 0 = none);
 *   - if SI is 0x39 (Space) or 1 (a click): drain fn_07BA2() until it
 *     returns 0, then SI = 2 (skip);
 *   - else if SI is not 0: SI = 0 (other input ignored);
 *   - port hook (kept as in the lift): a click on the MECC card sets
 *     SI = 2 and arms the title;
 *   - if check_timer_expired (fn_0C5DF) != 0 and SI == 0: SI = 1;
 *   - returns AX = SI: 0 nothing, 1 timer expired, 2 skip.
 *
 * The name poll_skip_or_timeout is inferred from behavior. fn_0C662 is a
 * one-line shim.
 *
 * src/recomp/fn_0C662_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C662(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C662");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C662_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C662_00000C:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_0C662_000031;   /* je 0x0031 */
//     flags_cmp16(cpu, cpu->si, 0x39);         /* cmp si, 0x39 */
//     if (cc_e(cpu)) goto L_fn_0C662_000021;   /* je 0x0021 */
//     flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0C662_00002F;  /* jne 0x002F */
// L_fn_0C662_000021:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0C662_000021;  /* jne 0x0021 */
//     cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
//     goto L_fn_0C662_000031;                  /* jmp 0x0031 */
// L_fn_0C662_00002F:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_0C662_000031:;
//     /* A click on the MECC card skips it the way Space does, and skips the
//      * Manley card that follows, so the title is what comes up. */
//     { extern int intro_card_click(void);
//       extern void intro_arm_title(void);
//       if (intro_card_click()) { cpu->si = (uint16_t)(0x2); intro_arm_title(); } }
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C5DF(cpu);                           /* call 0xFF7D */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C662_000040;   /* je 0x0040 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_0C662_000040;  /* jne 0x0040 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_0C662_000040:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define KEY_SPACE        0x39
#define EVENT_CLICK      0x1

void poll_skip_or_timeout(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C662");
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_0B29);
    far_call(cpu, SEG_0B29, fn_07BA2);        /* call 07AC:00E2 */
    cpu->si = cpu->ax;                       /* mov si, ax */
    cpu->si = logic16(cpu, cpu->si | cpu->si); /* or si, si */
    if (!cc_e(cpu)) {
        int skip = 0;
        flags_cmp16(cpu, cpu->si, KEY_SPACE); /* cmp si, 0x39 */
        if (cc_e(cpu)) {
            skip = 1;
        } else {
            flags_cmp16(cpu, cpu->si, EVENT_CLICK); /* cmp si, 0x1 */
            skip = !cc_ne(cpu);
        }
        if (skip) {
            do {
                far_call(cpu, SEG_0B29, fn_07BA2); /* call 07AC:00E2 */
                cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
                RECOMP_TICK(cpu);
            } while (cc_ne(cpu));            /* jne 0x0021 */
            cpu->si = 0x2;                   /* mov si, 0x2 */
        } else {
            cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
        }
    }
    /* A click on the MECC card skips it the way Space does, and skips the
     * Manley card that follows, so the title is what comes up. */
    { extern int intro_card_click(void);
      extern void intro_arm_title(void);
      if (intro_card_click()) { cpu->si = (uint16_t)(0x2); intro_arm_title(); } }
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0C5DF);                /* call 0xFF7D check_timer_expired */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->si = logic16(cpu, cpu->si | cpu->si); /* or si, si */
        if (cc_e(cpu))
            cpu->si = 0x1;                   /* mov si, 0x1 */
    }
    cpu->ax = cpu->si;                       /* mov ax, si */
    cpu->si = pop16(cpu);                    /* pop si */
    far_return(cpu);                         /* retf */
}

/* 0x0C662: address shim for existing call sites. */
void fn_0C662(CPU *cpu) { poll_skip_or_timeout(cpu); }
