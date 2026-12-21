/*
 * load_source_palette.c - cleaned body of fn_0EC2D (linear 0x0EC2D).
 *
 * Far, entry 0D88:13AD. One far pointer argument ss:[bp+6]:[bp+8].
 * No saved registers, no locals. Stack check.
 *
 * Copies a 0x300-byte (256 * RGB) palette from the far argument into the
 * source palette buffer ds:0x9ABF via memcpy (fn_04FB8), then zeroes the
 * first entry (3 bytes at ds:0x9ABF) via memset (fn_05000).
 *
 * The name load_source_palette is inferred from behavior. fn_0EC2D is a
 * one-line shim.
 *
 * src/recomp/fn_0EC2D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PAL_OFF     0x6
#define ARG_PAL_SEG     0x8
#define SRC_PALETTE     0x9ABF  /* source palette buffer, 0x300 bytes */
#define PALETTE_BYTES   0x300
#define ENTRY0_BYTES    0x3


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0EC2D(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EC2D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EC2D_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EC2D_00000E:;
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void load_source_palette(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0EC2D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0D88);

    /* Copy 0x300 palette bytes into ds:0x9ABF */
    cpu->ax = PALETTE_BYTES;                 /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, ARG_PAL_SEG));     /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_PAL_OFF));     /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SRC_PALETTE;                   /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* Force palette entry 0 (3 bytes) to black */
    cpu->ax = ENTRY0_BYTES;                  /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SRC_PALETTE;                   /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0EC2D(CPU *cpu) { load_source_palette(cpu); }
