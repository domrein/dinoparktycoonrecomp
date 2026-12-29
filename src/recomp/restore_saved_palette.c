/*
 * restore_saved_palette.c - cleaned body of fn_0F659 (linear 0x0F659).
 *
 * Far, entry 0F0B:05A9. No arguments, no BP frame. Stack check. Called by
 * far calls from show_fatal_error and step_credits_slide (fn_1941C). The
 * lifted fade_out_palette body continues past its retf into a copy of this
 * function.
 *
 * Brings back the saved palette after blackout_palette, only while byte
 * ds:[0x3DF2] (faded flag) is set:
 *   - copy 0x300 bytes from the source palette ds:0x9ABF to the current
 *     palette ds:0x9DBF (fn_04FB8);
 *   - if word ds:[0xA280] (palette colour count) == 0x100:
 *       set palette slot ds:[0xA2AA](ds:0x9DBF, 0, 0xFF);
 *   - byte ds:[0x3DF2] = 0.
 *
 * The name restore_saved_palette is inferred from behavior. fn_0F659 is a
 * one-line shim.
 *
 * src/recomp/fn_0F659_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F659(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F659");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F659_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F659_00000B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0F659_00004A;   /* je 0x004A */
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA280), 0x100); /* cmp word ds:[0xA280], 0x100 */
//     if (cc_ne(cpu)) goto L_fn_0F659_000045;  /* jne 0x0045 */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0F659_000045:;
//     mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x0)); /* mov byte ds:[0x3DF2], 0x0 */
// L_fn_0F659_00004A:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define FADED           0x3DF2   /* byte: 1 while the palette is black */
#define PALETTE_COLORS  0xA280   /* word: palette colour count, 0x100 = 256 */
#define SRC_PALETTE     0x9ABF   /* source palette, 0x300 bytes */
#define CUR_PALETTE     0x9DBF   /* current palette, 0x300 bytes */
#define SET_PALETTE     0xA2AA   /* far pointer: set palette slot */

void restore_saved_palette(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F659");
    stack_check(cpu, SEG_0F0B);
    cpu->al = mem_read8(cpu, cpu->ds, FADED); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->ax = 0x300;                     /* mov ax, 0x300 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = SRC_PALETTE;               /* mov ax, 0x9ABF */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = CUR_PALETTE;               /* mov ax, 0x9DBF */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0F0B, fn_04FB8);    /* call 0000:4FB8 */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PALETTE_COLORS), 0x100); /* cmp word ds:[0xA280], 0x100 */
        if (cc_e(cpu)) {
            cpu->ax = 0xFF;                  /* mov ax, 0xFF */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = CUR_PALETTE;           /* mov ax, 0x9DBF */
            push16(cpu, cpu->ax);            /* push ax */
            { uint16_t _o = SET_PALETTE; uint16_t _s = cpu->ds; push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); dispatch_far(cpu, mem_read16(cpu, _s, (uint16_t)(_o + 2)), mem_read16(cpu, _s, _o)); } /* call far word ds:[0xA2AA] */
            pop_args(cpu, 0x8);              /* add sp, 0x8 */
        }
        mem_write8(cpu, cpu->ds, FADED, 0x0); /* mov byte ds:[0x3DF2], 0x0 */
    }
    far_return(cpu);                         /* retf */
}

/* 0x0F659: address shim for existing call sites. */
void fn_0F659(CPU *cpu) { restore_saved_palette(cpu); }
