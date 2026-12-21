/*
 * set_icon_state.c - cleaned body of fn_0BF31 (linear 0x0BF31).
 *
 * Far, entry 0B29:0CA1. Arguments: icon id at ss:[bp+0x6], new state at
 * ss:[bp+0x8]. SI and DI are saved; one local far pointer.
 *
 * Changes the state of a bottom-bar icon:
 *   - DI = fn_0BBB0(id): index of the id in the 10-byte icon records at
 *     ds:0x9139 (count ds:[0x3C56]); -1 (not found): nothing to do;
 *   - if id == 9, byte ds:[0x6866] = state;
 *   - if the record's state word (+4, ds:0x913D + index * 10) already
 *     equals the new state, nothing to do;
 *   - store the new state; fn_0BA53(id, -1, -1, state != 0) enables or
 *     disables the hotspot;
 *   - only while the game state ds:[0x3C5C] == 0xFFFF (park view):
 *       record = fn_0BACC(id) (object record, far pointer);
 *       if word ds:[0xAF] is not 0 or 2: restore_cursor();
 *       draw_park_item(0, id, record x, record y, state);
 *       draw_park_item(3, id, record x, record y, state);
 *       if word ds:[0xAF] == 0: save_under_cursor();
 *       fn_0C3F6(record x, record y, ds:[0x95F7], ds:[0x95F5]).
 *
 * The name set_icon_state is inferred from behavior. fn_0BF31 is a
 * one-line shim.
 *
 * src/recomp/fn_0BF31_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID         0x6
#define ARG_STATE      0x8
#define LOCAL_REC_SEG  (-0x2)  /* far pointer to the object record */
#define LOCAL_REC_OFF  (-0x4)
#define ICON_STATE     0x913D  /* state word (+4) of icon record 0, stride 10 */
#define ICON_RECORD    0xA     /* icon record size */
#define ID9_STATE      0x6866  /* byte: state of icon 9 */
#define GAME_STATE     0x3C5C  /* word: 0xFFFF in the park view */
#define CURSOR_MODE    0xAF    /* word: mouse cursor state */
#define BAR_HEIGHT     0x95F5
#define BAR_SLOT_W     0x95F7

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BF31(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BF31");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BF31_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BF31_000016:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BBB0(cpu);                           /* call 0xFC7F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0BF31_000028;  /* jne 0x0028 */
//     goto L_fn_0BF31_0000F2;                  /* jmp 0x00F2 */
// L_fn_0BF31_000028:;
//     flags_cmp16(cpu, cpu->si, 0x9);          /* cmp si, 0x9 */
//     if (cc_ne(cpu)) goto L_fn_0BF31_000033;  /* jne 0x0033 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
//     mem_write8(cpu, cpu->ds, 0x6866, (uint8_t)(cpu->al)); /* mov byte ds:[0x6866], al */
// L_fn_0BF31_000033:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC3))); /* mov ax, word ds:[bx+-0x6EC3] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
//     if (cc_ne(cpu)) goto L_fn_0BF31_000048;  /* jne 0x0048 */
//     goto L_fn_0BF31_0000F2;                  /* jmp 0x00F2 */
// L_fn_0BF31_000048:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC3), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x6EC3], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0BF31_000063;   /* je 0x0063 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_0BF31_000065;                  /* jmp 0x0065 */
// L_fn_0BF31_000063:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_0BF31_000065:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BA53(cpu);                           /* call 0xFB22 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0BF31_0000F2;  /* jne 0x00F2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BACC(cpu);                           /* call 0xFB9B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0BF31_00009B;   /* je 0x009B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x2); /* cmp word ds:[0xAF], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0BF31_00009B;   /* je 0x009B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
// L_fn_0BF31_00009B:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BDD6(cpu);                           /* call 0xFEA5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BDD6(cpu);                           /* call 0xFEA5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BF31_0000D8;  /* jne 0x00D8 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
// L_fn_0BF31_0000D8:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95F5)); /* push word ds:[0x95F5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95F7)); /* push word ds:[0x95F7] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C3F6(cpu);                           /* call 0x04C5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0BF31_0000F2:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_icon_state(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BF31");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(bp16(cpu, ARG_ID)); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0B29);

    /* DI = index of the icon id, -1 if not found */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0B29, fn_0BBB0); /* push cs / call near 0xFC7F */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_ne(cpu)) {
        /* Icon 9 also keeps its state in byte ds:[0x6866] */
        flags_cmp16(cpu, cpu->si, 0x9);          /* cmp si, 0x9 */
        if (cc_e(cpu)) {
            cpu->al = (uint8_t)(bp8(cpu, ARG_STATE)); /* mov al, byte ss:[bp+0x8] */
            mem_write8(cpu, cpu->ds, ID9_STATE, (uint8_t)(cpu->al)); /* mov byte ds:[0x6866], al */
        }

        /* Only act when the state changes */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->dx = (uint16_t)(ICON_RECORD);       /* mov dx, 0xA */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ICON_STATE))); /* mov ax, word ds:[bx+-0x6EC3] */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_STATE)); /* cmp ax, word ss:[bp+0x8] */
        if (cc_ne(cpu)) {
            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
            cpu->dx = (uint16_t)(ICON_RECORD);       /* mov dx, 0xA */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->dx = (uint16_t)(bp16(cpu, ARG_STATE)); /* mov dx, word ss:[bp+0x8] */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ICON_STATE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x6EC3], dx */

            /* Enable (state != 0) or disable the hotspot */
            flags_cmp16(cpu, bp16(cpu, ARG_STATE), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
            if (cc_ne(cpu)) {
                cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
            } else {
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            }
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->si);                    /* push si */
            far_call(cpu, SEG_0B29, fn_0BA53); /* push cs / call near 0xFB22 */
            pop_args(cpu, 0x8); /* add sp, 0x8 */

            /* In the park view, redraw the icon's object */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, GAME_STATE), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
            if (cc_e(cpu)) {
                push16(cpu, cpu->si);                    /* push si */
                far_call(cpu, SEG_0B29, fn_0BACC); /* push cs / call near 0xFB9B */
                pop_args(cpu, 0x2); /* add sp, 0x2 */
                set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
                set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CURSOR_MODE), 0x0); /* cmp word ds:[0xAF], 0x0 */
                if (cc_ne(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CURSOR_MODE), 0x2); /* cmp word ds:[0xAF], 0x2 */
                    if (cc_ne(cpu))
                        far_call(cpu, SEG_0B29, fn_06A12); /* call 0693:00E2 */
                }

                /* draw_park_item(0, ...) then draw_park_item(3, ...) */
                push16(cpu, bp16(cpu, ARG_STATE)); /* push word ss:[bp+0x8] */
                { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                push16(cpu, cpu->si);                    /* push si */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_0B29, fn_0BDD6); /* push cs / call near 0xFEA5 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                push16(cpu, bp16(cpu, ARG_STATE)); /* push word ss:[bp+0x8] */
                { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                push16(cpu, cpu->si);                    /* push si */
                cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_0B29, fn_0BDD6); /* push cs / call near 0xFEA5 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CURSOR_MODE), 0x0); /* cmp word ds:[0xAF], 0x0 */
                if (cc_e(cpu))
                    far_call(cpu, SEG_0B29, fn_06939); /* call 0693:0009 */
                push16(cpu, mem_read16(cpu, cpu->ds, BAR_HEIGHT)); /* push word ds:[0x95F5] */
                push16(cpu, mem_read16(cpu, cpu->ds, BAR_SLOT_W)); /* push word ds:[0x95F7] */
                { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                /* nop */                                /* nop */
                far_call(cpu, SEG_0B29, fn_0C3F6); /* push cs / call near 0x04C5 */
                pop_args(cpu, 0x8); /* add sp, 0x8 */
            }
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0BF31(CPU *cpu) { set_icon_state(cpu); }
