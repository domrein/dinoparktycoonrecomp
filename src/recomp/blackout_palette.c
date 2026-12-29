/*
 * blackout_palette.c - cleaned body of fn_0F57D (linear 0x0F57D).
 *
 * Far, entry 0F0B:04CD. No arguments. BP saved; 0x300 bytes of locals: a
 * palette buffer at [bp-0x300]. Stack check. Called from fade_out_palette
 * (fn_0F5C8, near, when the palette colour count is not 0x100), from
 * show_fatal_error, play_mecc_card and fn_17E58 (far).
 *
 * Turns the screen black at once, unless it already is:
 *   - if byte ds:[0x3DF2] (faded flag) == 0:
 *       memset(ss:bp-0x300, 0, 0x300) (fn_05000);
 *       set palette slot ds:[0xA2AA](ss:bp-0x300, 0, 0xFF);
 *       byte ds:[0x3DF2] = 1.
 *
 * The name blackout_palette is inferred from behavior. fn_0F57D is a
 * one-line shim.
 *
 * src/recomp/fn_0F57D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F57D(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F57D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x300)); /* sub sp, 0x300 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F57D_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F57D_000012:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0F57D_000047;  /* jne 0x0047 */
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x300)); /* lea ax, word ss:[bp+-0x300] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x300)); /* lea ax, word ss:[bp+-0x300] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x1)); /* mov byte ds:[0x3DF2], 0x1 */
// L_fn_0F57D_000047:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_BLACK    (-0x300) /* 0x300-byte palette buffer */
#define FRAME_LOCALS   0x300
#define FADED          0x3DF2   /* byte: 1 while the palette is black */
#define SET_PALETTE    0xA2AA   /* far pointer: set palette slot */

void blackout_palette(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F57D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS); /* sub sp, 0x300 */
    stack_check(cpu, SEG_0F0B);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, FADED), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (!cc_ne(cpu)) {
        cpu->ax = 0x300;                     /* mov ax, 0x300 */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BLACK); /* lea ax, word ss:[bp+-0x300] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0F0B, fn_05000);    /* call 0000:5000 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        cpu->ax = 0xFF;                      /* mov ax, 0xFF */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BLACK); /* lea ax, word ss:[bp+-0x300] */
        push16(cpu, cpu->ax);                /* push ax */
        { uint16_t _o = SET_PALETTE; uint16_t _s = cpu->ds; push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); dispatch_far(cpu, mem_read16(cpu, _s, (uint16_t)(_o + 2)), mem_read16(cpu, _s, _o)); } /* call far word ds:[0xA2AA] */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        mem_write8(cpu, cpu->ds, FADED, 0x1); /* mov byte ds:[0x3DF2], 0x1 */
    }
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0F57D: address shim for existing call sites. */
void fn_0F57D(CPU *cpu) { blackout_palette(cpu); }
