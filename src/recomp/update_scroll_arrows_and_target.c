/*
 * update_scroll_arrows_and_target.c - cleaned body of fn_17C46 (linear 0x17C46).
 *
 * Far. Entry 13C5:3F96 (linear 0x17C46). Argument [bp+6] (SI): non-zero
 * hides the arrows (inferred). Names are inferred.
 *
 * 1. ds:[0x97DD] (scroll step) = 0. ds:[0x452A] = 1 when ds:[0x9AAF] != 0
 *    and the argument is 0, else 0.
 * 2. When ds:[0x452A] or ds:[0x9AB9] is non-zero, the step is 8, and 16
 *    when both are.
 * 3. ds:[0x9AAD] (direction) = 1 when the mouse x ds:[0x7BBA] < 160 (left
 *    half of the screen), else 0. Signed.
 * 4. Arrow state ([bp-2], [bp-4]): (0, 0) when the argument is non-zero;
 *    (1, 0) at a scroll limit (DG_SCROLL 0 and moving left, or DG_SCROLL
 *    320 and moving right); otherwise (2, direction). fn_071EF(state,
 *    direction) gets the two low bytes (mov al, [bp-x]; push ax keeps AH).
 * 5. When the step is non-zero: step = min(step, 16) (signed); ds:[0x3C58]
 *    = DG_SCROLL, minus the step when moving left (floored at 0) or plus
 *    the step (capped at 320).
 *
 * Exit: AX = 0, flags from xor ax, ax (AF from the last arithmetic or
 * compare, as in the lift: every compare and add/sub keeps its flag
 * helper). SI and BP popped.
 *
 * Widescreen: 0xA0 is the screen centre x (160); 0x140 is the maximum
 * scroll (320 = world width 640 - screen width 320). Named CENTER_X_160
 * and SCROLL_MAX_320.
 *
 * The name update_scroll_arrows_and_target is inferred from behavior (no symbols or debug info).
 * fn_17C46 is a one-line shim.
 *
 * src/recomp/fn_17C46_test.c runs a verbatim lifted copy beside this body.
 */
#include "screen.h"
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17C46(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17C46");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17C46_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17C46_000015:;
//     mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x0)); /* mov word ds:[0x97DD], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_00002E;   /* je 0x002E */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_17C46_00002E;  /* jne 0x002E */
//     mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x1)); /* mov word ds:[0x452A], 0x1 */
//     goto L_fn_17C46_000034;                  /* jmp 0x0034 */
// L_fn_17C46_00002E:;
//     mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
// L_fn_17C46_000034:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452A), 0x0); /* cmp word ds:[0x452A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17C46_000042;  /* jne 0x0042 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB9), 0x0); /* cmp word ds:[0x9AB9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
// L_fn_17C46_000042:;
//     mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x8)); /* mov word ds:[0x97DD], 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452A), 0x0); /* cmp word ds:[0x452A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB9), 0x0); /* cmp word ds:[0x9AB9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
//     mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x10)); /* mov word ds:[0x97DD], 0x10 */
// L_fn_17C46_00005C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), 0xA0); /* cmp word ds:[0x7BBA], 0xA0 */
//     if (cc_ge(cpu)) goto L_fn_17C46_000069;  /* jge 0x0069 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_17C46_00006B;                  /* jmp 0x006B */
// L_fn_17C46_000069:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_17C46_00006B:;
//     mem_write16(cpu, cpu->ds, 0x9AAD, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAD], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_17C46_00007E;   /* je 0x007E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_17C46_0000B2;                  /* jmp 0x00B2 */
// L_fn_17C46_00007E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17C46_00008C;  /* jne 0x008C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17C46_00009B;  /* jne 0x009B */
// L_fn_17C46_00008C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_17C46_0000A7;  /* jne 0x00A7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17C46_0000A7;  /* jne 0x00A7 */
// L_fn_17C46_00009B:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_17C46_0000B2;                  /* jmp 0x00B2 */
// L_fn_17C46_0000A7:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AAD)); /* mov ax, word ds:[0x9AAD] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
// L_fn_17C46_0000B2:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x97DD), 0x0); /* cmp word ds:[0x97DD], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_000115;   /* je 0x0115 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x97DD), 0x10); /* cmp word ds:[0x97DD], 0x10 */
//     if (cc_ge(cpu)) goto L_fn_17C46_0000D5;  /* jge 0x00D5 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
//     goto L_fn_17C46_0000D8;                  /* jmp 0x00D8 */
// L_fn_17C46_0000D5:;
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
// L_fn_17C46_0000D8:;
//     mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(cpu->ax)); /* mov word ds:[0x97DD], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17C46_000100;   /* je 0x0100 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), cpu->ax))); /* sub word ds:[0x3C58], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), 0x0); /* cmp word ds:[0x3C58], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_17C46_000115;  /* jge 0x0115 */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x0)); /* mov word ds:[0x3C58], 0x0 */
//     goto L_fn_17C46_000115;                  /* jmp 0x0115 */
//     goto L_fn_17C46_000115;                  /* jmp 0x0115 */
// L_fn_17C46_000100:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), cpu->ax))); /* add word ds:[0x3C58], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), 0x140); /* cmp word ds:[0x3C58], 0x140 */
//     if (cc_le(cpu)) goto L_fn_17C46_000115;  /* jle 0x0115 */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x140)); /* mov word ds:[0x3C58], 0x140 */
// L_fn_17C46_000115:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

/* Screen constants (step 3 routes these through screen.h). */
#define CENTER_X_160   SCREEN_CX /* screen centre x (160 at 320px): left/right half picks the direction */
#define SCROLL_MAX_320 SCROLL_MAX   /* maximum horizontal scroll 320 (world 640 - screen 320) */

#define SCROLL_STEP   0x97DD   /* word: scroll step this frame (inferred) */
#define SCROLL_TARGET 0x3C58   /* word: scroll target / mirror of DG_SCROLL */
#define SCROLL_LEFT   0x9AAD   /* word: 1 = moving left (mouse in left half) */
#define MOUSE_X       0x7BBA   /* word: mouse x */
#define L_STATE 0x2            /* [bp-2] arrow state */
#define L_DIR   0x4            /* [bp-4] direction passed on */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }

/* At a scroll limit for the current direction: DG_SCROLL 0 moving
 * left, or DG_SCROLL 320 moving right. Compares as in the lift. */
static int at_scroll_limit(CPU *cpu)
{
    flags_cmp16(cpu, dsw(cpu, DG_SCROLL), 0);
    if (dsw(cpu, DG_SCROLL) == 0) {
        flags_cmp16(cpu, dsw(cpu, SCROLL_LEFT), 0);
        if (dsw(cpu, SCROLL_LEFT) != 0)
            return 1;
    }
    flags_cmp16(cpu, dsw(cpu, DG_SCROLL), SCROLL_MAX_320);
    if (dsw(cpu, DG_SCROLL) != SCROLL_MAX_320)
        return 0;
    flags_cmp16(cpu, dsw(cpu, SCROLL_LEFT), 0);
    return dsw(cpu, SCROLL_LEFT) == 0;
}

void update_scroll_arrows_and_target(CPU *cpu)
{
    int go;
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("update_scroll_arrows_and_target");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x4);
    push16(cpu, cpu->si);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    stack_check(cpu, SEG_13C5);

    set_ds(cpu, SCROLL_STEP, 0);
    flags_cmp16(cpu, dsw(cpu, 0x9AAF), 0);
    go = 0;
    if (dsw(cpu, 0x9AAF) != 0) {
        flags_logic16(cpu, cpu->si);                 /* or si, si */
        go = (cpu->si == 0);
    }
    set_ds(cpu, 0x452A, go ? 1 : 0);

    flags_cmp16(cpu, dsw(cpu, 0x452A), 0);
    go = dsw(cpu, 0x452A) != 0;
    if (!go) {
        flags_cmp16(cpu, dsw(cpu, 0x9AB9), 0);
        go = dsw(cpu, 0x9AB9) != 0;
    }
    if (go) {
        set_ds(cpu, SCROLL_STEP, 8);
        flags_cmp16(cpu, dsw(cpu, 0x452A), 0);
        if (dsw(cpu, 0x452A) != 0) {
            flags_cmp16(cpu, dsw(cpu, 0x9AB9), 0);
            if (dsw(cpu, 0x9AB9) != 0)
                set_ds(cpu, SCROLL_STEP, 0x10);
        }
    }

    flags_cmp16(cpu, dsw(cpu, MOUSE_X), CENTER_X_160);
    if (!cc_ge(cpu)) {
        cpu->ax = 1;
    } else {
        cpu->ax = 0;
        flags_logic16(cpu, cpu->ax);                 /* xor ax, ax */
    }
    set_ds(cpu, SCROLL_LEFT, cpu->ax);

    flags_logic16(cpu, cpu->si);                     /* or si, si */
    if (cpu->si != 0) {
        set_loc(cpu, L_STATE, 0);
        set_loc(cpu, L_DIR, 0);
    } else if (at_scroll_limit(cpu)) {
        set_loc(cpu, L_STATE, 1);
        set_loc(cpu, L_DIR, 0);
    } else {
        set_loc(cpu, L_STATE, 2);
        cpu->ax = dsw(cpu, SCROLL_LEFT);
        set_loc(cpu, L_DIR, cpu->ax);
    }

    /* fn_071EF(state, direction); byte pushes keep AH */
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - L_DIR));
    push16(cpu, cpu->ax);
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - L_STATE));
    push16(cpu, cpu->ax);
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn_071EF(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);

    flags_cmp16(cpu, dsw(cpu, SCROLL_STEP), 0);
    if (dsw(cpu, SCROLL_STEP) != 0) {
        flags_cmp16(cpu, dsw(cpu, SCROLL_STEP), 0x10);
        cpu->ax = cc_ge(cpu) ? 0x10 : dsw(cpu, SCROLL_STEP);
        set_ds(cpu, SCROLL_STEP, cpu->ax);
        cpu->ax = dsw(cpu, DG_SCROLL);
        set_ds(cpu, SCROLL_TARGET, cpu->ax);
        flags_cmp16(cpu, dsw(cpu, SCROLL_LEFT), 0);
        if (dsw(cpu, SCROLL_LEFT) != 0) {
            cpu->ax = dsw(cpu, SCROLL_STEP);
            set_ds(cpu, SCROLL_TARGET, flags_sub16(cpu, dsw(cpu, SCROLL_TARGET), cpu->ax));
            flags_cmp16(cpu, dsw(cpu, SCROLL_TARGET), 0);
            if (!cc_ge(cpu))
                set_ds(cpu, SCROLL_TARGET, 0);
        } else {
            cpu->ax = dsw(cpu, SCROLL_STEP);
            set_ds(cpu, SCROLL_TARGET, flags_add16(cpu, dsw(cpu, SCROLL_TARGET), cpu->ax));
            flags_cmp16(cpu, dsw(cpu, SCROLL_TARGET), SCROLL_MAX_320);
            if (!cc_le(cpu))
                set_ds(cpu, SCROLL_TARGET, SCROLL_MAX_320);
        }
    }

    cpu->ax = 0;
    flags_logic16(cpu, cpu->ax);                     /* xor ax, ax */
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_17C46(CPU *cpu) { update_scroll_arrows_and_target(cpu); }
