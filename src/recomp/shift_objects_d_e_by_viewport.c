/*
 * shift_objects_d_e_by_viewport.c - cleaned body of fn_1EC32 (linear 0x1EC32).
 *
 * Far (callers push cs and make a near call; it returns with retf).
 * Entry 1D0A:FF4E. One word argument [bp+6], a direction flag.
 *
 * For object ids 0xD and then 0xE: fn_0BACC(id) returns a far pointer in
 * DX:AX (the object's record in the table at ds:0x95FD; Ghidra shows it
 * searching ds:0x9605 by id over ds:[0x3C54] entries). The pointer is
 * stored at [bp-4]/[bp-2] and reloaded with les bx. The record's words at
 * +0 and +4 are an x pair (left and right).
 *
 * - flag != 0: if (int16)x > 0x140, both x words -= 0x140.
 * - flag == 0: if (int16)(x - DG_SCROLL) < 0x140, both x words += 0x140.
 *
 * There is no null check on the returned pointer, as in the lift.
 *
 * Exit: AX/DX/ES:BX as the last path left them (the second fn_0BACC
 * result; AX is x - DG_SCROLL on the flag == 0 path). Flags come from the
 * last compare, sub or add on the taken path, as in the lift. SI and BP
 * popped, SP = BP + 2 before the retf.
 *
 * Widescreen: 0x140 is the viewport width (320) used both as the
 * right-side threshold and as the shift; DG_SCROLL (ds:0x3DEE) is the park
 * scroll. Kept as VIEWPORT_W = 0x140, unchanged.
 *
 * The name shift_objects_d_e_by_viewport is inferred from behavior (no symbols or debug info).
 * fn_1EC32 is a one-line shim.
 *
 * src/recomp/fn_1EC32_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1EC32(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1EC32");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1EC32_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1EC32_000015:;
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1EC32_000044;   /* je 0x0044 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
//     if (cc_le(cpu)) goto L_fn_1EC32_00005E;  /* jle 0x005E */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
//     goto L_fn_1EC32_00005E;                  /* jmp 0x005E */
//     goto L_fn_1EC32_00005E;                  /* jmp 0x005E */
// L_fn_1EC32_000044:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_ge(cpu)) goto L_fn_1EC32_00005E;  /* jge 0x005E */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
// L_fn_1EC32_00005E:;
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1EC32_000093;   /* je 0x0093 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
//     if (cc_le(cpu)) goto L_fn_1EC32_0000AD;  /* jle 0x00AD */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1EC32_000093:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_ge(cpu)) goto L_fn_1EC32_0000AD;  /* jge 0x00AD */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
// L_fn_1EC32_0000AD:;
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

/* The 320-pixel viewport width this code shifts by. Widescreen: unchanged. */
#define VIEWPORT_W SCREEN_W

void shift_objects_d_e_by_viewport(CPU *cpu)
{
    uint16_t id, x;

    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("shift_objects_d_e_by_viewport");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 4);         /* far pointer local at [bp-4] */
    push16(cpu, cpu->si);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));    /* direction flag */
    stack_check(cpu, SEG_1D0A);

    for (id = 0xD; id <= 0xE; id++) {
        /* record = fn_0BACC(id) */
        cpu->ax = id;
        push16(cpu, cpu->ax);
        push16(cpu, SEG_1D0A);
        push16(cpu, 0xFFFF);
        fn_0BACC(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 2);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->dx);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->ax);

        flags_logic16(cpu, cpu->si);                    /* or si, si */
        cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4));
        cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2));
        if (cpu->si != 0) {
            /* Right of the viewport: move one viewport left. */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), VIEWPORT_W);
            if (!cc_le(cpu)) {
                x = flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), VIEWPORT_W);
                mem_write16(cpu, cpu->es, cpu->bx, x);
                x = flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4)), VIEWPORT_W);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 4), x);
            }
        } else {
            /* Left of the scrolled view by less than a viewport: move one viewport right. */
            cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
            cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_SCROLL));
            flags_cmp16(cpu, cpu->ax, VIEWPORT_W);
            if (!cc_ge(cpu)) {
                x = flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), VIEWPORT_W);
                mem_write16(cpu, cpu->es, cpu->bx, x);
                x = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4)), VIEWPORT_W);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 4), x);
            }
        }
    }

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1EC32(CPU *cpu) { shift_objects_d_e_by_viewport(cpu); }
