/*
 * free_mem.c - cleaned body of fn_2F30B (linear 0x2F30B).
 *
 * Far, entry 2EE1:04FB. One far pointer argument: ss:[bp+6]:[bp+8], a
 * block returned by alloc_mem. ES, SI and DI are saved. No stack check.
 *
 * The companion of alloc_mem (fn_2EFE1), which returns block segment + 1 : 0
 * (the data after the 16-byte header paragraph):
 *   - if the handle table segment ds:[0x7424] == 0 (memory manager not set
 *     up), or the pointer's segment is below it, or the pointer is 0:0:
 *     do nothing;
 *   - otherwise ES = pointer segment - 1 and free_heap_block (fn_2F40B)
 *     frees the block with coalescing.
 * Called from the C runtime (fn_03F37, fn_03211, fn_05C2B) and fn_08671.
 *
 * The lifted body runs past its retf into fn_2F33A (0x2F33A), fn_2F3C6 and
 * clear_block_header; that stays only in the commented lifted copy.
 *
 * The name free_mem is inferred from behavior. fn_2F30B is a one-line
 * shim.
 *
 * src/recomp/fn_2F30B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PTR_OFF    0x6     /* far pointer to free: offset */
#define MM_TABLE_SEG   0x7424  /* segment of the handle table; 0 = not set up */


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F30B(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F30B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov bx, word ds:[0x7424] */
//     flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2F30B_000028;   /* je 0x0028 */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_b(cpu)) goto L_fn_2F30B_000028;   /* jb 0x0028 */
//     flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F30B_000022;  /* jne 0x0022 */
//     flags_cmp16(cpu, cpu->di, 0x0);          /* cmp di, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2F30B_000028;   /* je 0x0028 */
// L_fn_2F30B_000022:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0x0100 */
// L_fn_2F30B_000028:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742C)); /* mov dx, word ds:[0x742C] */
//     cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_2F30B_000037:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F30B_000046;  /* jne 0x0046 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_be(cpu)) goto L_fn_2F30B_00005D;  /* jbe 0x005D */
// L_fn_2F30B_000046:;
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F30B_000055;  /* jne 0x0055 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov dx, word ds:[0x742A] */
// L_fn_2F30B_000055:;
//     flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
//     if (cc_e(cpu)) goto L_fn_2F30B_0000BA;   /* je 0x00BA */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F30B_000037;                  /* jmp 0x0037 */
// L_fn_2F30B_00005D:;
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_e(cpu)) goto L_fn_2F30B_0000A6;   /* je 0x00A6 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_e(cpu)) goto L_fn_2F30B_0000A6;   /* je 0x00A6 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov bx, word es:[0x2] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0x017F */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F30B_00009F;   /* je 0x009F */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
// L_fn_2F30B_00009F:;
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
// L_fn_2F30B_0000A6:;
//     mem_write16(cpu, cpu->es, 0x4, (uint16_t)(0x0)); /* mov word es:[0x4], 0x0 */
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x80)); /* mov byte es:[0x8], 0x80 */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     { uint16_t _r = cpu->ax & cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, ax */
// L_fn_2F30B_0000BA:;
//     cpu->sp += 2; return;                    /* ret */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
// L_fn_2F30B_0000C3:;
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x40); /* test byte es:[0x8], 0x40 */
//     if (cc_e(cpu)) goto L_fn_2F30B_0000F1;   /* je 0x00F1 */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
//     if (cc_ne(cpu)) goto L_fn_2F30B_0000F1;  /* jne 0x00F1 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov dx, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x10; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x10 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0x0100 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F30B_0000C3;                  /* jmp 0x00C3 */
// L_fn_2F30B_0000F1:;
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2F30B_0000C3;  /* jne 0x00C3 */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     cpu->sp += 2; return;                    /* ret */
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F30B_000143;   /* je 0x0143 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F30B_000143;  /* jne 0x0143 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F30B_000143;   /* je 0x0143 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
// L_fn_2F30B_000143:;
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742A)); /* cmp bx, word ds:[0x742A] */
//     if (cc_e(cpu)) goto L_fn_2F30B_00017E;   /* je 0x017E */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov dx, word es:[0x0] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F30B_00017E;  /* jne 0x017E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp cx, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F30B_00017E;   /* je 0x017E */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_2F30B_00017E:;
//     cpu->sp += 2; return;                    /* ret */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->cx = (uint16_t)(0x8);               /* mov cx, 0x8 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->sp += 2; return;                    /* ret */
// }

void free_mem(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F30B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */

    /* AX:DI = the far pointer to free; BX = handle table segment */
    { uint16_t _o = bp16(cpu, ARG_PTR_OFF); uint16_t _s = bp16(cpu, ARG_PTR_OFF + 2); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* mov bx, word ds:[0x7424] */

    /* Free only when the memory manager is set up, the pointer's segment
     * is at or above the handle table segment, and the pointer is not 0:0 */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x0028 */
        flags_cmp16(cpu, cpu->ax, cpu->bx);  /* cmp ax, bx */
        if (!cc_b(cpu)) {                    /* jb 0x0028 */
            int is_null = 0;
            flags_cmp16(cpu, cpu->ax, 0x0);  /* cmp ax, 0x0 */
            if (cc_e(cpu)) {                 /* jne 0x0022 */
                flags_cmp16(cpu, cpu->di, 0x0); /* cmp di, 0x0 */
                is_null = cc_e(cpu);         /* je 0x0028 */
            }
            if (!is_null) {
                /* The block header is the paragraph before the data */
                cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                cpu->es = (uint16_t)(cpu->ax); /* mov es, ax */
                near_call(cpu, free_heap_block); /* call 0x0100 */
            }
        }
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2F30B(CPU *cpu) { free_mem(cpu); }
