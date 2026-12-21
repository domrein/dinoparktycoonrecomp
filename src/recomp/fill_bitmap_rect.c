/*
 * fill_bitmap_rect.c - cleaned body of fn_0F7A8 (linear 0x0F7A8).
 *
 * Far, entry 0F0B:06F8. Seven word arguments: ss:[bp+6]:[bp+8] bitmap far
 * pointer, ss:[bp+0xA] x, ss:[bp+0xC] y, ss:[bp+0xE] width,
 * ss:[bp+0x10] height, ss:[bp+0x12] colour. SI and DI saved.
 *
 * Fills a rectangle in a linear bitmap: for each row SI from y while
 * y + height > SI (signed), draw_hline(bitmap, x, x + width - 1, SI,
 * colour) (fn_0A379). fill_rect_on_page (fn_0FA1E) calls it on its linear
 * path.
 *
 * The name fill_bitmap_rect is inferred from behavior. fn_0F7A8 is a
 * one-line shim.
 *
 * src/recomp/fn_0F7A8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_BMP_OFF 0x6   /* bitmap far pointer */
#define ARG_BMP_SEG 0x8
#define ARG_X       0xA
#define ARG_Y       0xC
#define ARG_WIDTH   0xE
#define ARG_HEIGHT  0x10
#define ARG_COLOUR  0x12


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0F7A8(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F7A8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F7A8_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F7A8_000013:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov si, word ss:[bp+0xC] */
//     goto L_fn_0F7A8_000033;                  /* jmp 0x0033 */
// L_fn_0F7A8_000018:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0A379(cpu);                           /* call 091D:11A9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F7A8_000033:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)))); /* add ax, word ss:[bp+0x10] */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_0F7A8_000018;   /* jg 0x0018 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void fill_bitmap_rect(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F7A8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_X);              /* mov di, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0F0B);

    /* One draw_hline per row, SI = y .. y + height - 1 (signed compare) */
    cpu->si = bp16(cpu, ARG_Y);              /* mov si, word ss:[bp+0xC] */
    for (;;) {
        cpu->ax = bp16(cpu, ARG_Y);          /* mov ax, word ss:[bp+0xC] */
        cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_HEIGHT)); /* add ax, word ss:[bp+0x10] */
        flags_cmp16(cpu, cpu->ax, cpu->si);  /* cmp ax, si */
        RECOMP_TICK(cpu);
        if (!cc_g(cpu)) break;               /* jg 0x0018 */

        push16(cpu, bp16(cpu, ARG_COLOUR));  /* push word ss:[bp+0x12] */
        push16(cpu, cpu->si);                /* push si */
        cpu->ax = (uint16_t)(cpu->di);       /* mov ax, di */
        cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_WIDTH)); /* add ax, word ss:[bp+0xE] */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, bp16(cpu, ARG_BMP_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_BMP_OFF)); /* push word ss:[bp+0x6] */
        far_call(cpu, SEG_0F0B, fn_0A379);    /* call 091D:11A9 */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0F7A8(CPU *cpu) { fill_bitmap_rect(cpu); }
