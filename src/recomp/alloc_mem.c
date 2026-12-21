/*
 * alloc_mem.c - cleaned body of fn_2EFE1 (linear 0x2EFE1).
 *
 * Far, entry 2EE1:01D1. One word argument: ss:[bp+6] size in bytes.
 * ES, SI and DI are saved.
 *
 * Allocates a memory block of the given size and returns a far pointer
 * in DX:AX (0:0 on failure):
 *   - size 0: return 0:0;
 *   - paragraphs = size / 16, rounded up, plus 1 for a block header;
 *   - if the handle table segment ds:[0x7424] == 0 (memory manager not
 *     set up): INT 21h AH=48h with BX = paragraphs - 1; CF set -> failure,
 *     else DX:AX = allocated segment : 0;
 *   - otherwise fn_2F041() finds the paragraphs in the game's own heap
 *     (ZF set -> failure); on success the block header gets 0 at +4 and
 *     flags |= 0x20 at +8, and DX:AX = block segment + 1 : 0 (the data
 *     after the header paragraph);
 *   - failure: ds:[0x7430] = 2, DX:AX = 0:0.
 *
 * The lifted body runs past its retf into fn_2F041 (offset 0x60, the
 * callee above); that stays only in the commented lifted copy.
 *
 * The name alloc_mem is inferred from behavior. fn_2EFE1 is a one-line
 * shim.
 *
 * src/recomp/fn_2EFE1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "runtime16.h"

#define ARG_SIZE      0x6     /* size in bytes */
#define MM_TABLE_SEG  0x7424  /* segment of the handle table; 0 = not set up */
#define MM_ERROR      0x7430  /* last error code */
#define ERR_NO_MEM    0x2
#define BLK_HANDLE    0x4     /* block header: handle entry offset */
#define BLK_FLAGS     0x8     /* block header: flags */
#define BLK_FLAG_20   0x20
#define DOS_ALLOC     0x48    /* INT 21h AH=48h: allocate memory */


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EFE1(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2EFE1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000013;  /* jne 0x0013 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
//     /* nop */                                /* nop */
// L_fn_2EFE1_000013:;
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
//     if (cc_e(cpu)) goto L_fn_2EFE1_00001F;   /* je 0x001F */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
// L_fn_2EFE1_00001F:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7424), 0x0); /* cmp word ds:[0x7424], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EFE1_000051;   /* je 0x0051 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F041(cpu);                           /* call 0x0060 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000039;  /* jne 0x0039 */
// L_fn_2EFE1_00002C:;
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
//     /* nop */                                /* nop */
// L_fn_2EFE1_000039:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->ax)); /* mov word es:[0x4], ax */
//     { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_2EFE1_00004A:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EFE1_000051:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
//     dos_int21(cpu);                          /* int 0x21 */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_2EFE1_00002C;   /* jb 0x002C */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
// L_fn_2EFE1_000060:;
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x0359 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F0CD(cpu);                           /* call 0x00EC */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x0359 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F3C6(cpu);                           /* call 0x03E5 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     if (cc_e(cpu)) goto L_fn_2EFE1_000085;   /* je 0x0085 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x0359 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F0CD(cpu);                           /* call 0x00EC */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x0359 */
//     if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
// L_fn_2EFE1_000085:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F87F(cpu);                           /* call 0x089E */
//     if (cc_b(cpu)) goto L_fn_2EFE1_00008E;   /* jb 0x008E */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EFE1_000060;                  /* jmp 0x0060 */
// L_fn_2EFE1_00008E:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
//     flags_cmp8(cpu, cpu->al, cpu->al);       /* cmp al, al */
// L_fn_2EFE1_000097:;
//     cpu->sp += 2; return;                    /* ret */
// }

void alloc_mem(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EFE1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */

    cpu->ax = (uint16_t)(bp16(cpu, ARG_SIZE)); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_e(cpu)) {
        /* Size 0: return 0:0 */
        cpu->dx = (uint16_t)(cpu->ax);       /* mov dx, ax */
    } else {
        /* Paragraphs = ceil(size / 16) + 1 header paragraph */
        cpu->bx = (uint16_t)(cpu->ax);       /* mov bx, ax */
        cpu->cl = (uint8_t)(0x4);            /* mov cl, 0x4 */
        cpu->ax = shr16(cpu, cpu->ax, cpu->cl); /* shr ax, cl */
        cpu->bx = and16(cpu, cpu->bx, 0xF);  /* and bx, 0xF */
        if (!cc_e(cpu))                      /* je 0x001F */
            cpu->ax = inc16(cpu, cpu->ax);   /* inc ax */
        cpu->ax = inc16(cpu, cpu->ax);       /* inc ax */

        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MM_TABLE_SEG), 0x0); /* cmp word ds:[0x7424], 0x0 */
        if (cc_e(cpu)) {
            /* Memory manager not set up: ask DOS (no header paragraph) */
            cpu->ax = dec16(cpu, cpu->ax);   /* dec ax */
            cpu->bx = (uint16_t)(cpu->ax);   /* mov bx, ax */
            cpu->ah = (uint8_t)(DOS_ALLOC);  /* mov ah, 0x48 */
            dos_int21(cpu);                  /* int 0x21 */
            RECOMP_TICK(cpu);
            if (cc_b(cpu)) {                 /* jb 0x002C: failed */
                mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(ERR_NO_MEM)); /* mov word ds:[0x7430], 0x2 */
                cpu->ax = (uint16_t)(cpu->ax ^ cpu->ax); flags_logic16(cpu, cpu->ax); /* xor ax, ax */
                cpu->dx = (uint16_t)(cpu->dx ^ cpu->dx); flags_logic16(cpu, cpu->dx); /* xor dx, dx */
            } else {
                cpu->dx = (uint16_t)(cpu->ax); /* mov dx, ax */
                cpu->ax = (uint16_t)(cpu->ax ^ cpu->ax); flags_logic16(cpu, cpu->ax); /* xor ax, ax */
                RECOMP_TICK(cpu);
            }
        } else {
            /* Find the paragraphs in the game's heap */
            near_call(cpu, fn_2F041);        /* call 0x0060 */
            if (cc_e(cpu)) {                 /* jne 0x0039: ZF = failed */
                mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(ERR_NO_MEM)); /* mov word ds:[0x7430], 0x2 */
                cpu->ax = (uint16_t)(cpu->ax ^ cpu->ax); flags_logic16(cpu, cpu->ax); /* xor ax, ax */
                cpu->dx = (uint16_t)(cpu->dx ^ cpu->dx); flags_logic16(cpu, cpu->dx); /* xor dx, dx */
            } else {
                /* Mark the block and return the data paragraph after the header */
                cpu->ax = (uint16_t)(cpu->ax ^ cpu->ax); flags_logic16(cpu, cpu->ax); /* xor ax, ax */
                mem_write16(cpu, cpu->es, BLK_HANDLE, (uint16_t)(cpu->ax)); /* mov word es:[0x4], ax */
                { uint8_t _r = mem_read8(cpu, cpu->es, BLK_FLAGS) | BLK_FLAG_20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
                cpu->dx = (uint16_t)(cpu->es); /* mov dx, es */
                cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
                cpu->ax = (uint16_t)(cpu->ax ^ cpu->ax); flags_logic16(cpu, cpu->ax); /* xor ax, ax */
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

void fn_2EFE1(CPU *cpu) { alloc_mem(cpu); }
