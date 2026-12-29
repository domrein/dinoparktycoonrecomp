/*
 * write_be16.c - cleaned body of fn_0CF9D (linear 0x0CF9D).
 *
 * Far, entry 0C6A:08FD. Arguments: far pointer [bp+6]:[bp+8] and a
 * 16-bit value [bp+0xA]. BP saved. Stack check. No direct call, jump or
 * data pointer to this entry was found in DINOPARK.EXE.
 *
 * Writes the value as two big-endian bytes at the pointer (the companion
 * of read_be16, fn_0CF75, which sits just before it):
 *   - DX = value (loaded before the stack check);
 *   - ptr[0] = high byte (DX & 0xFF00) >> 8;
 *   - the offset word ss:[bp+6] is incremented (visible in the caller's
 *     argument slot);
 *   - ptr[1] = low byte (DL & 0xFF), through the incremented pointer.
 * The pointer is not advanced past the second byte.
 *
 * The name write_be16 is inferred from behavior. fn_0CF9D is a one-line
 * shim.
 *
 * src/recomp/fn_0CF9D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0CF9D(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CF9D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CF9D_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CF9D_000011:;
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { uint16_t _r = cpu->ax & 0xFF00; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFF00 */
//     cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
//     { uint8_t _r = cpu->al & 0xFF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_PTR_OFF  0x6
#define ARG_VALUE    0xA

/* les bx, ss:[bp+6] */
#define LES_BX_PTR() do { \
    cpu->bx = bp16(cpu, ARG_PTR_OFF); \
    cpu->es = bp16(cpu, ARG_PTR_OFF + 2); \
} while (0)

void write_be16(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CF9D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->dx = bp16(cpu, ARG_VALUE);          /* mov dx, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0C6A);
    cpu->ax = cpu->dx;                       /* mov ax, dx */
    cpu->ax = logic16(cpu, cpu->ax & 0xFF00); /* and ax, 0xFF00 */
    cpu->cl = 0x8;                           /* mov cl, 0x8 */
    cpu->ax = shr16(cpu, cpu->ax, cpu->cl);  /* shr ax, cl */
    LES_BX_PTR();                            /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, cpu->al); /* mov byte es:[bx], al */
    set_bp16(cpu, ARG_PTR_OFF, inc16(cpu, bp16(cpu, ARG_PTR_OFF))); /* inc word ss:[bp+0x6] */
    cpu->al = cpu->dl;                       /* mov al, dl */
    cpu->al = logic8(cpu, cpu->al & 0xFF);   /* and al, 0xFF */
    LES_BX_PTR();                            /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, cpu->al); /* mov byte es:[bx], al */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0CF9D: address shim for existing call sites. */
void fn_0CF9D(CPU *cpu) { write_be16(cpu); }
