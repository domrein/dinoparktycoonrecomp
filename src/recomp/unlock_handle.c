/*
 * unlock_handle.c - cleaned body of fn_2F5A7 (linear 0x2F5A7).
 *
 * Far, entry 2EE1:0797. Argument: far pointer to a handle entry at
 * ss:[bp+6]:[bp+8]. SI and DI are saved; ES is saved in CX and restored.
 * No stack check.
 *
 * The resource memory manager's unlock (companion of lock_handle):
 *   - the handle must be in the handle table (segment ds:[0x7424], offset
 *     below ds:[0x7428]); otherwise error 4 (ds:[0x7430] = 4) and the
 *     error handler far ds:[0x7434], if set, is called with 0:0;
 *   - unless bit 0x08 (moved) is set on the handle, bit 0x20 (locked) is
 *     cleared on the block header (+8 of segment - 1) and on the handle
 *     flags (+4).
 *
 * The name unlock_handle is inferred from behavior (draw_sprite_clipped:
 * "a handle passed to fn_2F498 (lock, returns DX:AX) and fn_2F5A7
 * (unlock)"). fn_2F5A7 is a one-line shim.
 *
 * src/recomp/fn_2F5A7_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF 0x6
#define ARG_HANDLE_SEG 0x8
#define MM_TABLE_SEG   0x7424   /* segment of the handle table */
#define MM_TABLE_END   0x7428   /* end offset of the handle table */
#define MM_ERROR       0x7430   /* last error code */
#define MM_ERR_HANDLER 0x7434   /* far pointer: error handler */
#define H_SEGMENT      0x2      /* handle entry: segment */
#define H_FLAGS        0x4      /* handle entry: flags */
#define H_MOVED        0x08
#define H_LOCKED       0x20
#define BLK_FLAGS      0x8      /* block header: flags */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F5A7(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F5A7");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_e(cpu)) goto L_fn_2F5A7_000015;   /* je 0x0015 */
//     if (cc_ne(cpu)) goto L_fn_2F5A7_00001C;  /* jne 0x001C */
// L_fn_2F5A7_000015:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7428)); /* mov ax, word ds:[0x7428] */
//     flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
//     if (cc_b(cpu)) goto L_fn_2F5A7_000039;   /* jb 0x0039 */
// L_fn_2F5A7_00001C:;
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
//     if (cc_e(cpu)) goto L_fn_2F5A7_000036;   /* je 0x0036 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2F5A7_000036:;
//     goto L_fn_2F5A7_000054;                  /* jmp 0x0054 */
//     /* nop */                                /* nop */
// L_fn_2F5A7_000039:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
//     if (cc_ne(cpu)) goto L_fn_2F5A7_000054;  /* jne 0x0054 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) & 0xDF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* and byte es:[0x8], 0xDF */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xDF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xDF */
// L_fn_2F5A7_000054:;
//     cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void unlock_handle(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F5A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
    { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */

    /* The handle must be inside the handle table */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* mov ax, word ds:[0x7424] */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    int valid = 0;
    if (cc_e(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_END)); /* mov ax, word ds:[0x7428] */
        flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
        valid = cc_b(cpu);
    }
    if (!valid) {
        /* Error 4: not a handle; report through the error handler if set */
        mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_ERR_HANDLER)); /* mov ax, word ds:[0x7434] */
        { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, MM_ERR_HANDLER + 2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
        if (cc_ne(cpu)) {
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o=MM_ERR_HANDLER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
        }
    } else {
        /* Unlock: clear bit 0x20 on the block header and the handle,
         * unless the block was moved (bit 0x08) */
        flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_MOVED); /* test byte es:[di+0x4], 0x8 */
        if (cc_e(cpu)) {
            push16(cpu, cpu->es);                    /* push es */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT))); /* mov dx, word es:[di+0x2] */
            cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
            cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
            { uint8_t _r = mem_read8(cpu, cpu->es, BLK_FLAGS) & (uint8_t)~H_LOCKED; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(_r)); } /* and byte es:[0x8], 0xDF */
            cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
            { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & (uint8_t)~H_LOCKED; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xDF */
        }
    }
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2F5A7(CPU *cpu) { unlock_handle(cpu); }
