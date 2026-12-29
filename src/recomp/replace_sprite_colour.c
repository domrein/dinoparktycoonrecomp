/*
 * replace_sprite_colour (inferred) - linear 0x0FEF3 (0F0B:0E43).
 *
 * Far call. Arguments: far pointer to a sprite record ss:[bp+0x6]:[bp+0x8],
 * old colour byte ss:[bp+0xA], new colour byte ss:[bp+0xC]. BP and SI
 * saved. Stack check. No direct call in the image; reached through the
 * dispatch table.
 *
 * Sprite record (see draw_sprite_clipped, fn_10606): +0xD far data
 * pointer, +0x11 offset added to it, +0x13 length word, +0x15/+0x17
 * handle.
 *   lock_handle fn_2F498(handle) -> DX:AX stored at +0xF:+0xD
 *   word +0xD += word +0x11
 *   for SI = 0; word +0x13 > SI (unsigned); SI++:
 *     if byte [ptr + SI] == old: byte [ptr + SI] = new
 *   unlock_handle fn_2F5A7(handle)
 * The record pointer is reloaded from the stack before every access, as
 * in the lift.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_0FEF3(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FEF3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FEF3_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FEF3_00000F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xF], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11))); /* mov ax, word es:[bx+0x11] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0FEF3_00005A;                  /* jmp 0x005A */
// L_fn_0FEF3_000039:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xD] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp al, byte ss:[bp+0xA] */
//     if (cc_ne(cpu)) goto L_fn_0FEF3_000059;  /* jne 0x0059 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xD] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
// L_fn_0FEF3_000059:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0FEF3_00005A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13)), cpu->si); /* cmp word es:[bx+0x13], si */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_0FEF3_000039;   /* ja 0x0039 */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_REC_OFF  0x6
#define ARG_OLD      0xA
#define ARG_NEW      0xC
#define REC_DATA     0xD    /* far pointer: locked data */
#define REC_SKIP     0x11   /* word: offset added to the data pointer */
#define REC_LEN      0x13   /* word: byte count */
#define REC_HANDLE   0x15   /* far handle */

/* les bx, word ss:[bp+off] */
static void les_bp(CPU *cpu, int off)
{
    cpu->bx = bp16(cpu, off);
    cpu->es = bp16(cpu, off + 2);
}

/* les bx, word es:[bx+off] */
static void les_es(CPU *cpu, uint16_t off)
{
    uint16_t o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + off));
    uint16_t s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + off) + 2));
    cpu->bx = o;
    cpu->es = s;
}

/* push the record's handle (segment word first) and far-call fn. */
static void call_with_handle(CPU *cpu, void (*fn)(CPU *))
{
    les_bp(cpu, ARG_REC_OFF);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_HANDLE + 2)));
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_HANDLE)));
    far_call(cpu, SEG_0F0B, fn);
    pop_args(cpu, 0x4);
}

/* Linear 0x0FEF3. */
void replace_sprite_colour(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FEF3");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_0F0B);

    call_with_handle(cpu, fn_2F498);
    les_bp(cpu, ARG_REC_OFF);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DATA + 2), cpu->dx);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DATA), cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_SKIP));
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DATA),
                flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_DATA)), cpu->ax));
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);

    for (;;) {
        les_bp(cpu, ARG_REC_OFF);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LEN)), cpu->si);
        RECOMP_TICK(cpu);
        if (!cc_a(cpu))
            break;
        les_bp(cpu, ARG_REC_OFF);
        les_es(cpu, REC_DATA);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
        cpu->al = mem_read8(cpu, cpu->es, cpu->bx);
        flags_cmp8(cpu, cpu->al, bp8(cpu, ARG_OLD));
        if (cc_e(cpu)) {
            les_bp(cpu, ARG_REC_OFF);
            les_es(cpu, REC_DATA);
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
            cpu->al = bp8(cpu, ARG_NEW);
            mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
        }
        cpu->si = inc16(cpu, cpu->si);
    }

    call_with_handle(cpu, fn_2F5A7);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0FEF3: address shim for existing call sites. */
void fn_0FEF3(CPU *cpu) { replace_sprite_colour(cpu); }
