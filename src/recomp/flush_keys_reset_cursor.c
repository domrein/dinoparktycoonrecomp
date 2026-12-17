/*
 * flush_keys_reset_cursor.c - cleaned body of fn_0B299 (linear 0x0B299).
 *
 * Far, entry 0B29:0009, no arguments. Two far call sites, fn_0CCD7 and
 * fn_0CDDB (recomp_007.c:1663, :1886); neither reads AX or flags after the
 * call (clear_fullscreen.c notes the same pair). Also a dispatch table
 * entry, so the test compares everything.
 *
 *   1. Calls fn_07BA2 until it returns 0. fn_07BA2 drains the BIOS
 *      keyboard buffer (int 16h) and pops one code from the game's own
 *      scancode ring at ds:0x144..0x158, returning 0 when the ring is
 *      empty, so this loop empties the key queue. It waits on input
 *      state, not on time.
 *   2. fn_071BA(0xA0, 0x64): put the pointer at (160, 100), the centre of
 *      the 320x200 screen.
 *   3. fn_0765B (set_cursor_rect)(0, 0, 0x140, 0xC8): limit the pointer to
 *      the full 320x200 screen.
 *
 * Widescreen: all four constants are the 320x200 screen (centre 160/100,
 * size 320/200). They are left unchanged.
 *
 * Stack check: cmp ds:[0x3DE4], sp / ja over a far call to fn_031FF.
 *
 * src/recomp/fn_0B299_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_07BA2, fn_071BA and fn_0765B stubbed and recorded.
 *
 * The name flush_keys_reset_cursor is inferred from behavior. fn_0B299 is
 * a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B299(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B299");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B299_00000D;   /* ja 0x000D */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
//     goto L_fn_0B299_00000D;                  /* jmp 0x000D */
// L_fn_0B299_00000D:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0B299_00000D;  /* jne 0x000D */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071BA(cpu);                           /* call 0693:088A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0765B(cpu);                           /* call 0693:0D2B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void flush_keys_reset_cursor(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("flush_keys_reset_cursor");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu))
        far_call(cpu, fn_031FF);

    /* Empty the key queue. */
    do {
        far_call(cpu, fn_07BA2);
        flags_logic16(cpu, cpu->ax);
        RECOMP_TICK(cpu);
    } while (cpu->ax != 0);

    /* Pointer to the screen centre (160, 100). */
    cpu->ax = SCREEN_CY;
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_CX;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_071BA);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);

    /* Pointer limits: the whole 320x200 screen. */
    cpu->ax = SCREEN_H;
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_W;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0765B);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);

    retf_no_cs(cpu);
}

void fn_0B299(CPU *cpu) { flush_keys_reset_cursor(cpu); }
