/*
 * handle_block_size.c - cleaned body of fn_2F576 (linear 0x2F576).
 *
 * Far (retf), entry 2EE1:0766. Argument: far pointer to a handle entry
 * [bp+6]:[bp+8]. ES, SI and DI saved (CX gets the entry ES
 * and is not restored). No stack check. No direct caller was found in the
 * image; it is in the dispatch table.
 *
 * If handle flags & 0x08 (moved/discarded): DX:AX = 0. Otherwise the block
 * header is at segment - 1; DX:AX = (header size - 1) * 16, the data size
 * in bytes.
 *
 * The name handle_block_size is inferred from behavior.
 *
 * fn_2F576 is a one-line shim.
 *
 * src/recomp/fn_2F576_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF 0x6   /* far pointer to a handle entry */
#define ARG_HANDLE_SEG 0x8
#define H_SEGMENT      0x2   /* handle entry +2: block segment */
#define H_FLAGS        0x4   /* handle entry +4: flags */
#define BLK_SIZE       0x2   /* block header +2: size in paragraphs */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F576(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F576");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
//     if (cc_e(cpu)) goto L_fn_2F576_000019;   /* je 0x0019 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     goto L_fn_2F576_00002A;                  /* jmp 0x002A */
//     /* nop */                                /* nop */
// L_fn_2F576_000019:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(0x10);              /* mov bx, 0x10 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
// L_fn_2F576_00002A:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void handle_block_size(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F576");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = cpu->es;                       /* mov cx, es */
    { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & 0x8); /* test byte es:[di+0x4], 0x8 */
    if (cc_ne(cpu)) {                        /* je 0x0019 */
        /* Moved / discarded: no block */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        cpu->dx = cpu->ax;                   /* mov dx, ax */
    } else {
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT)); /* mov ax, word es:[di+0x2] */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        cpu->es = cpu->ax;                   /* mov es, ax */
        cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE); /* mov ax, word es:[0x2] */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        cpu->bx = 0x10;                      /* mov bx, 0x10 */
        mul16(cpu, cpu->bx);                 /* mul bx */
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->es = pop16(cpu);                    /* pop es */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2F576: address shim for existing call sites. */
void fn_2F576(CPU *cpu) { handle_block_size(cpu); }
