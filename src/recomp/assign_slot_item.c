/*
 * assign_slot_item.c - cleaned body of fn_24ECF (linear 0x24ECF).
 *
 * Far. Entry 234B:199F (linear 0x24ECF). Arguments: [bp+6] slot (DI),
 * [bp+8] item (SI, 0xFFFF = remove). Returns AX = the item that left the
 * slot or was added for display (0xFFFF = none). Names are inferred.
 *
 * The slot record is ds:0xB91C + slot * 0x14 (far pointer in [bp-6]/[bp-4]);
 * +0xE is the item, +0x10 a count.
 * - item 0xFFFF: when the count is non-zero, SI = slot item, the count is
 *   decremented, and at 0 the slot item becomes 0xFFFF.
 * - item differs from the slot item: count > 1 (signed) shows message
 *   0x68; otherwise the items are swapped (SI = old slot item) and the
 *   count becomes 0 if the new slot item is 0xFFFF, else 1.
 * - same item: count < 2 (signed) increments it and SI = 0xFFFF; else
 *   message 0xC8.
 * A message is show_message_box (fn_13336)(fn_195ED(id), 0, 0, 0).
 * Then when SI != 0xFFFF: fn_05BE8 (sprintf) formats fn_195ED(0xDF) with
 * the far item name ds:[SI * 0x1A + 0x453A] into the local buffer
 * [bp-0x6A], and draw_page2_message_panel (fn_24DF9)(5, buffer); else
 * fn_24DF9(0xFFFF, 0:0). Finally fn_1D253(slot).
 *
 * Exit: AX = SI; flags from add sp, 2 after fn_1D253. DI, SI, BP popped.
 *
 * Widescreen: no screen constant. The survey hit 0xC8 is a message
 * number (string 200 through fn_195ED), named MSG_SLOT_FULL.
 *
 * The name assign_slot_item is inferred from behavior (no symbols or debug info).
 * fn_24ECF is a one-line shim.
 *
 * src/recomp/fn_24ECF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_24ECF(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24ECF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6A)); /* sub sp, 0x6A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24ECF_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24ECF_000019:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x4], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_24ECF_000059;  /* jne 0x0059 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_24ECF_00003B;  /* jne 0x003B */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_00003B:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov si, word es:[bx+0xE] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x10] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_24ECF_00004D;   /* je 0x004D */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_00004D:;
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_000059:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), cpu->si); /* cmp word es:[bx+0xE], si */
//     if (cc_e(cpu)) goto L_fn_24ECF_0000B5;   /* je 0x00B5 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x1); /* cmp word es:[bx+0x10], 0x1 */
//     if (cc_le(cpu)) goto L_fn_24ECF_000088;  /* jle 0x0088 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_000088:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->si)); /* mov word es:[bx+0xE], si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov si, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_24ECF_0000A8;  /* jne 0x00A8 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_0000A8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x1)); /* mov word es:[bx+0x10], 0x1 */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_0000B5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x2); /* cmp word es:[bx+0x10], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_24ECF_0000C8;  /* jge 0x00C8 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x10] */
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
//     goto L_fn_24ECF_0000E5;                  /* jmp 0x00E5 */
// L_fn_24ECF_0000C8:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_24ECF_0000E5:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_24ECF_000128;   /* je 0x0128 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
//     cpu->ax = (uint16_t)(0xDF);              /* mov ax, 0xDF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6A)); /* lea ax, word ss:[bp+-0x6A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6A)); /* lea ax, word ss:[bp+-0x6A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24DF9(cpu);                           /* call 0xFF2A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     goto L_fn_24ECF_000139;                  /* jmp 0x0139 */
// L_fn_24ECF_000128:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24DF9(cpu);                           /* call 0xFF2A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
// L_fn_24ECF_000139:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D253(cpu);                           /* call 1D0A:01B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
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

/* Message numbers for fn_195ED (string table), not screen constants. */
#define MSG_SLOT_TAKEN 0x68   /* 104: slot holds another item twice (inferred) */
#define MSG_SLOT_FULL  0xC8   /* 200: message number, not the screen height 200 */
#define MSG_ITEM_FMT   0xDF   /* 223: format string for the panel text */

#define SLOT_BASE 0xB91C      /* 20-byte slot records (inferred) */
#define ITEM_NAME 0x453A      /* far name pointers, 0x1A bytes per item (inferred) */
#define L_SWAP 0x2            /* [bp-2] old slot item during a swap */
#define L_SLOT 0x6            /* [bp-6]/[bp-4] far pointer to the slot record */
#define L_BUF  0x6A           /* [bp-0x6A] text buffer */

static uint16_t loc(CPU *cpu, uint16_t neg) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg)); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }

/* les bx, [bp-6] */
static void load_slot(CPU *cpu)
{
    cpu->bx = loc(cpu, L_SLOT);
    cpu->es = loc(cpu, L_SLOT - 2);
}
static uint16_t slotw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + off)); }
static void set_slotw(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_234B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}
static void drop(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }

/* imul by a constant: AX = low word, DX = high word */
static void imul_const(CPU *cpu, uint16_t v, int16_t k)
{
    int32_t p = (int32_t)(int16_t)v * k;
    cpu->ax = (uint16_t)p;
    cpu->dx = (uint16_t)((uint32_t)p >> 16);
}

/* show_message_box(fn_195ED(id), 0, 0, 0) */
static void show_message(CPU *cpu, uint16_t id)
{
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    cpu->dx = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = id;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_195ED);
    drop(cpu, 2);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_13336);
    drop(cpu, 0xA);
}

void assign_slot_item(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("assign_slot_item");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x6A);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));   /* slot */
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));   /* item */
    stack_check(cpu, SEG_234B);

    imul_const(cpu, cpu->di, 0x14);
    cpu->ax = (uint16_t)(cpu->ax + SLOT_BASE);
    set_loc(cpu, L_SLOT - 2, cpu->ds);
    set_loc(cpu, L_SLOT, cpu->ax);

    if (cpu->si == 0xFFFF) {
        /* remove one */
        load_slot(cpu);
        if (slotw(cpu, 0x10) != 0) {
            cpu->si = slotw(cpu, 0xE);
            set_slotw(cpu, 0x10, (uint16_t)(slotw(cpu, 0x10) - 1));
            if (slotw(cpu, 0x10) == 0)
                set_slotw(cpu, 0xE, 0xFFFF);
        }
    } else {
        load_slot(cpu);
        if (slotw(cpu, 0xE) != cpu->si) {
            if ((int16_t)slotw(cpu, 0x10) > 1) {
                show_message(cpu, MSG_SLOT_TAKEN);
            } else {
                /* swap */
                load_slot(cpu);
                cpu->ax = slotw(cpu, 0xE);
                set_loc(cpu, L_SWAP, cpu->ax);
                set_slotw(cpu, 0xE, cpu->si);
                cpu->si = loc(cpu, L_SWAP);
                if (slotw(cpu, 0xE) == 0xFFFF) {
                    set_slotw(cpu, 0x10, 0);
                } else {
                    load_slot(cpu);
                    set_slotw(cpu, 0x10, 1);
                }
            }
        } else {
            load_slot(cpu);
            if ((int16_t)slotw(cpu, 0x10) < 2) {
                set_slotw(cpu, 0x10, (uint16_t)(slotw(cpu, 0x10) + 1));
                cpu->si = 0xFFFF;
            } else {
                show_message(cpu, MSG_SLOT_FULL);
            }
        }
    }

    if (cpu->si != 0xFFFF) {
        imul_const(cpu, cpu->si, 0x1A);
        cpu->bx = cpu->ax;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_NAME + 2)));
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_NAME)));
        cpu->ax = MSG_ITEM_FMT;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_195ED);
        drop(cpu, 2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - L_BUF);
        push16(cpu, cpu->ax);
        far_call(cpu, fn_05BE8);                    /* sprintf(buffer, fmt, name) */
        drop(cpu, 0xC);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - L_BUF);
        push16(cpu, cpu->ax);
        cpu->ax = 5;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_24DF9);                    /* push cs; near call */
        drop(cpu, 6);
    } else {
        cpu->ax = 0;
        cpu->dx = 0;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        cpu->ax = 0xFFFF;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_24DF9);                    /* push cs; near call */
        drop(cpu, 6);
    }

    push16(cpu, cpu->di);
    far_call(cpu, fn_1D253);
    drop(cpu, 2);
    cpu->ax = cpu->si;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_24ECF(CPU *cpu) { assign_slot_item(cpu); }
