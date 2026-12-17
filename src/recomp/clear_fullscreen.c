/*
 * clear_fullscreen.c - cleaned body of fn_0FD31 (linear 0x0FD31).
 *
 * Far, no arguments, no push bp. Entry 0F0B:0C81. fn_0CCD7 and fn_0CDDB
 * call it, then fn_0B299, and neither reads AX.
 *
 * The prologue calls fn_031FF when ds:[DG_STACK_LIM] is at or below SP.
 * ds:[0xA27E] != 0 stores 0 at ds:[0x4292], then calls slot ds:[0xA296]
 * three times. The words pushed, last first, are the window (0, then 1,
 * then 2), the row 0, and the row 0xC7. ds:[0xA27E] == 0 calls that slot
 * once, for window 0 and the same rows, then calls slot ds:[0xA292] with
 * the far pointer at ds:[0xA0C3]/ds:[0xA0C5] and the words 0 and 0xC7.
 * When ds:[0xA0BF] and ds:[0xA0C1] are not both zero, it calls ds:[0xA292]
 * again with that pointer and the same two words.
 *
 * 0xC7 is the image's bottom row. It was not widened. The slot targets
 * are whatever those words hold. This file does not name ds:[0xA292].
 *
 * AX is 2 on the nonzero-mode path and 0 on the zero-mode path. BX, CX,
 * DX, SI, DI, BP, ES, and DS are left alone. CS stays SEG_0F0B because
 * retf does not write cpu->cs. On the stack-check path the sentinel stays
 * until retf, so SP ends where it entered. Otherwise SP is entry + 4.
 *
 * src/recomp/fn_0FD31_test.c runs a verbatim lifted copy beside this body.
 *
 * The name clear_fullscreen is inferred from the row-clear calls of rows
 * 0 through 0xC7. fn_0FD31 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0FD31(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FD31");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FD31_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FD31_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0FD31_00004B;   /* je 0x004B */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(0x0)); /* mov byte ds:[0x4292], 0x0 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FD31_00004B:;
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov ax, word ds:[0xA0BF] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xA0C1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xA0C1] */
//     if (cc_e(cpu)) goto L_fn_0FD31_00008F;   /* je 0x008F */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0FD31_00008F:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void call_slot(CPU *cpu, uint16_t slot)
{
    uint16_t s = cpu->ds;
    uint16_t off = mem_read16(cpu, s, slot);
    uint16_t seg = mem_read16(cpu, s, (uint16_t)(slot + 2));
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, seg, off);
}

/* Window, row 0, row 0xC7 through ds:[0xA296]. A window of 0 is the xor
 * result pushed again; the image has no extra mov on that call. */
static void clear_rows(CPU *cpu, uint16_t window)
{
    cpu->ax = SCREEN_BOTTOM;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    if (window != 0)
        cpu->ax = window;
    push16(cpu, cpu->ax);
    call_slot(cpu, 0xA296);
    cpu->sp = (uint16_t)flags_add16(cpu, cpu->sp, 6);
}

/* Far pointer (segment pushed before offset) then 0 and 0xC7, through
 * ds:[0xA292]. */
static void call_buffer(CPU *cpu, uint16_t off, uint16_t seg)
{
    cpu->ax = SCREEN_BOTTOM;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, seg);
    push16(cpu, off);
    call_slot(cpu, 0xA292);
    cpu->sp = (uint16_t)flags_add16(cpu, cpu->sp, 8);
}

void clear_fullscreen(CPU *cpu)
{
    uint16_t combined;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("clear_fullscreen");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0F0B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0);
    if (!cc_e(cpu)) {
        mem_write8(cpu, cpu->ds, 0x4292, 0);
        clear_rows(cpu, 0);
        clear_rows(cpu, 1);
        clear_rows(cpu, 2);
        retf_no_cs(cpu);
        return;
    }

    clear_rows(cpu, 0);
    call_buffer(cpu,
        mem_read16(cpu, cpu->ds, 0xA0C3),
        mem_read16(cpu, cpu->ds, 0xA0C5));
    cpu->ax = mem_read16(cpu, cpu->ds, 0xA0BF);
    combined = (uint16_t)(cpu->ax | mem_read16(cpu, cpu->ds, 0xA0C1));
    flags_logic16(cpu, combined);
    cpu->ax = combined;
    if (!cc_e(cpu)) {
        call_buffer(cpu,
            mem_read16(cpu, cpu->ds, 0xA0BF),
            mem_read16(cpu, cpu->ds, 0xA0C1));
    }
    retf_no_cs(cpu);
}

void fn_0FD31(CPU *cpu) { clear_fullscreen(cpu); }
