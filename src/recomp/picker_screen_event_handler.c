/*
 * picker_screen_event_handler.c - cleaned body of fn_2710D (linear 0x2710D, 2619:0F7D).
 *
 * Far. Two word arguments: ss:[bp+6] control id, ss:[bp+8] event type.
 * BP saved, no locals. Stack check.
 * Event handler installed as ds:[0x97EB] = 2619:0F7D by run_picker_screen
 * (fn_271F1). park_frame calls that slot.
 *
 *   event 3 (activate):
 *     id 0x64..0x76: ds:[0x6A08] = -1; ds:[0xBB3E] = id - 0x64; ds:[0x3C5C] = 0x63
 *     id 2: if ds:[0xBB3E] == -1 or ds:[0xBB3C] != -1: ds:[0x3C5C] = ds:[0xBE44]
 *           else ds:[0xBB3E] = -1; ds:[0x3C5C] = 0x63
 *     id 6 (previous): if ds:[0xBB3E] == 0: ds:[0xBB3E] = ds:[0x4742] - 1,
 *           and if that is 0x13, decrement it again; else decrement ds:[0xBB3E]
 *           ds:[0x3C5C] = 0x63
 *     id 7 (next): increment ds:[0xBB3E]; if ds:[0x4742] - 1 <= ds:[0xBB3E]
 *           (signed) ds:[0xBB3E] = 0; ds:[0x3C5C] = 0x63
 *   event 1 (hover enter): if id 0x64..0x76: ds:[0x6A08] = id
 *   event 2 (hover leave): ds:[0x6A08] = -1
 *   returns 0
 *
 * Four duplicate jmp instructions after unconditional jmps are unreachable
 * and stay only in the commented lifted copy.
 *
 * The name picker_screen_event_handler is inferred from behavior. fn_2710D is a one-line shim.
 *
 * src/recomp/fn_2710D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2710D(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2710D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2710D_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2710D_000014:;
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_2710D_00001C;   /* je 0x001C */
//     goto L_fn_2710D_0000BE;                  /* jmp 0x00BE */
// L_fn_2710D_00001C:;
//     flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
//     if (cc_l(cpu)) goto L_fn_2710D_00003D;   /* jl 0x003D */
//     flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
//     if (cc_g(cpu)) goto L_fn_2710D_00003D;   /* jg 0x003D */
//     mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
//     mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_00003D:;
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_2710D_000051;   /* je 0x0051 */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_2710D_000077;   /* je 0x0077 */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_2710D_0000A0;   /* je 0x00A0 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_000051:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2710D_00005F;   /* je 0x005F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3C), 0xFFFF); /* cmp word ds:[0xBB3C], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2710D_000067;   /* je 0x0067 */
// L_fn_2710D_00005F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_000067:;
//     mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB3E], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_000077:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x0); /* cmp word ds:[0xBB3E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2710D_000094;  /* jne 0x0094 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_2710D_000098;  /* jne 0x0098 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
//     goto L_fn_2710D_000098;                  /* jmp 0x0098 */
//     goto L_fn_2710D_000098;                  /* jmp 0x0098 */
// L_fn_2710D_000094:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
// L_fn_2710D_000098:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_0000A0:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB3E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB3E)); /* cmp ax, word ds:[0xBB3E] */
//     if (cc_g(cpu)) goto L_fn_2710D_0000B4;   /* jg 0x00B4 */
//     mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0x0)); /* mov word ds:[0xBB3E], 0x0 */
// L_fn_2710D_0000B4:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_0000BE:;
//     flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_2710D_0000D5;  /* jne 0x00D5 */
//     flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
//     if (cc_l(cpu)) goto L_fn_2710D_0000E0;   /* jl 0x00E0 */
//     flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
//     if (cc_g(cpu)) goto L_fn_2710D_0000E0;   /* jg 0x00E0 */
//     mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(cpu->dx)); /* mov word ds:[0x6A08], dx */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
//     goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
// L_fn_2710D_0000D5:;
//     flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_2710D_0000E0;  /* jne 0x00E0 */
//     mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
// L_fn_2710D_0000E0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID       0x6
#define ARG_EVENT    0x8
#define HOVER_ID     0x6A08  /* hovered picker hotspot id, -1 = none (inferred) */
#define SELECTION    0xBB3E  /* picker selection */
#define SEL_COPY     0xBB3C  /* selection argument copy */
#define SAVED_STATE  0xBE44
#define GAME_STATE   0x3C5C
#define SPECIES_COUNT 0x4742
#define FIRST_ID     0x64
#define LAST_ID      0x76

/* Linear 0x2710D. */
void picker_screen_event_handler(CPU *cpu)
{
    uint16_t id, event;
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2710D");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->dx = bp16(cpu, ARG_ID);
    cpu->bx = bp16(cpu, ARG_EVENT);
    stack_check(cpu, SEG_2619);
    /* DX and BX are read after the stack check, as the lifted compares read the registers. */
    id = cpu->dx;
    event = cpu->bx;

    flags_cmp16(cpu, event, 0x3);
    if (cc_e(cpu)) {
        int in_range;
        flags_cmp16(cpu, id, FIRST_ID);
        in_range = !cc_l(cpu);
        if (in_range) {
            flags_cmp16(cpu, id, LAST_ID);
            in_range = !cc_g(cpu);
        }
        if (in_range) {
            mem_write16(cpu, cpu->ds, HOVER_ID, 0xFFFF);
            cpu->ax = id;
            cpu->ax = flags_add16(cpu, cpu->ax, 0xFF9C); /* add ax, -0x64 */
            mem_write16(cpu, cpu->ds, SELECTION, cpu->ax);
            mem_write16(cpu, cpu->ds, GAME_STATE, 0x63);
        } else {
            cpu->ax = id;
            flags_cmp16(cpu, cpu->ax, 0x2);
            if (cc_e(cpu)) {
                int restore;
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTION), 0xFFFF);
                restore = cc_e(cpu);
                if (!restore) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SEL_COPY), 0xFFFF);
                    restore = !cc_e(cpu);
                }
                if (restore) {
                    cpu->ax = mem_read16(cpu, cpu->ds, SAVED_STATE);
                    mem_write16(cpu, cpu->ds, GAME_STATE, cpu->ax);
                } else {
                    mem_write16(cpu, cpu->ds, SELECTION, 0xFFFF);
                    mem_write16(cpu, cpu->ds, GAME_STATE, 0x63);
                }
            } else {
                flags_cmp16(cpu, cpu->ax, 0x6);
                if (cc_e(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTION), 0x0);
                    if (cc_ne(cpu)) {
                        mem_write16(cpu, cpu->ds, SELECTION, dec16(cpu, mem_read16(cpu, cpu->ds, SELECTION)));
                    } else {
                        cpu->ax = mem_read16(cpu, cpu->ds, SPECIES_COUNT);
                        cpu->ax = dec16(cpu, cpu->ax);
                        mem_write16(cpu, cpu->ds, SELECTION, cpu->ax);
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTION), 0x13);
                        if (cc_e(cpu))
                            mem_write16(cpu, cpu->ds, SELECTION, dec16(cpu, mem_read16(cpu, cpu->ds, SELECTION)));
                    }
                    mem_write16(cpu, cpu->ds, GAME_STATE, 0x63);
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x7);
                    if (cc_e(cpu)) {
                        mem_write16(cpu, cpu->ds, SELECTION, inc16(cpu, mem_read16(cpu, cpu->ds, SELECTION)));
                        cpu->ax = mem_read16(cpu, cpu->ds, SPECIES_COUNT);
                        cpu->ax = dec16(cpu, cpu->ax);
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SELECTION));
                        if (!cc_g(cpu))
                            mem_write16(cpu, cpu->ds, SELECTION, 0x0);
                        mem_write16(cpu, cpu->ds, GAME_STATE, 0x63);
                    }
                }
            }
        }
    } else {
        flags_cmp16(cpu, event, 0x1);
        if (cc_e(cpu)) {
            flags_cmp16(cpu, id, FIRST_ID);
            if (!cc_l(cpu)) {
                flags_cmp16(cpu, id, LAST_ID);
                if (!cc_g(cpu))
                    mem_write16(cpu, cpu->ds, HOVER_ID, id);
            }
        } else {
            flags_cmp16(cpu, event, 0x2);
            if (cc_e(cpu))
                mem_write16(cpu, cpu->ds, HOVER_ID, 0xFFFF);
        }
    }
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2710D: address shim for existing call sites. */
void fn_2710D(CPU *cpu) { picker_screen_event_handler(cpu); }
