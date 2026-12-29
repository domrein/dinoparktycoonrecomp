/*
 * format_count_or_article.c - cleaned body of fn_2D2FC (linear 0x2D2FC).
 *
 * Far (retf), entry 28FF:430C. Called by check_dino_escapes (fn_2D380) with
 * push cs / near call, three times. Arguments: destination far pointer
 * [bp+6]:[bp+8], species name far pointer [bp+0xA]:[bp+0xC], count [bp+0xE].
 * SI saved. Stack check.
 *
 * If count == 1: sprintf(dest, article_for_noun(name)) writes "a" or "an";
 * otherwise itoa(count, dest, 10) writes the count in decimal. The caller
 * then formats the escape message with this text and the species name.
 *
 * The name format_count_or_article is inferred from behavior.
 *
 * fn_2D2FC is a one-line shim.
 *
 * src/recomp/fn_2D2FC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_DEST_OFF 0x6   /* far pointer to the destination text, offset */
#define ARG_DEST_SEG 0x8
#define ARG_NAME_OFF 0xA   /* far pointer to the species name, offset */
#define ARG_NAME_SEG 0xC
#define ARG_COUNT    0xE   /* dino count */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D2FC(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D2FC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov si, word ss:[bp+0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D2FC_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D2FC_000012:;
//     flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_2D2FC_000038;  /* jne 0x0038 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17E0D(cpu);                           /* call 13C5:41BD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2D2FC_000038:;
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04E4F(cpu);                           /* call 0000:4E4F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void format_count_or_article(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D2FC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_COUNT);          /* mov si, word ss:[bp+0xE] */
    stack_check(cpu, SEG_28FF);

    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_e(cpu)) {                         /* jne 0x0038 */
        /* One dino: write "a" or "an" for the species name */
        push16(cpu, bp16(cpu, ARG_NAME_SEG)); /* push word ss:[bp+0xC] */
        push16(cpu, bp16(cpu, ARG_NAME_OFF)); /* push word ss:[bp+0xA] */
        far_call(cpu, SEG_28FF, fn_17E0D);    /* call 13C5:41BD article_for_noun */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, ARG_DEST_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_DEST_OFF)); /* push word ss:[bp+0x6] */
        far_call(cpu, SEG_28FF, fn_05BE8);    /* call 0000:5BE8 sprintf */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
    } else {
        /* Several dinos: write the count in decimal */
        cpu->ax = 0xA;                       /* mov ax, 0xA */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, ARG_DEST_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_DEST_OFF)); /* push word ss:[bp+0x6] */
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_28FF, fn_04E4F);    /* call 0000:4E4F itoa */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
    }
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2D2FC: address shim for existing call sites. */
void fn_2D2FC(CPU *cpu) { format_count_or_article(cpu); }
