/*
 * draw_dialog_frame (inferred) - linear 0x12F32 (10AE:2452).
 *
 * Far call. Arguments: x ss:[bp+0x6] (SI), y ss:[bp+0x8] (DI), width
 * ss:[bp+0xA], height ss:[bp+0xC]. BP, SI, DI saved. Stack check.
 * run_dialog calls it with the dialog's x, y, width and height before
 * drawing the title and controls.
 *
 * Draws the dialog background and its border on page 0:
 *   fill_rect_on_page fn_0FA1E(0, x, y - 12, w, h + 12, 0xF5): whole
 *     dialog including the title strip 12 rows above y
 *   fill_rect_on_page fn_0FA1E(0, x + 2, y - 10, w - 4, 11, 0xF7): title
 *     strip interior
 *   fill_rect_rows fn_0F905(0, x + 1, x + w - 2, y + 1, 0xF9)
 *   fill_rect_rows fn_0F905(0, x + 1, x + w - 2, y + h - 2, 0xF9)
 *   fill_rect_cols fn_0F7E9(0, x + 1, y - 11, y + h - 2, 0xF9)
 *   fill_rect_cols fn_0F7E9(0, x + w - 2, y - 11, y + h - 2, 0xF9)
 *   fill_rect_rows fn_0F905(0, x + 1, x + w - 2, y - 11, 0xF9)
 * Byte arguments are pushed with `mov al`, so AH is kept.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_12F32(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_12F32");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_12F32_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_12F32_000016:;
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC)); /* add ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF4)); /* add ax, 0xFFF4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF7);               /* mov al, 0xF7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFC)); /* add ax, 0xFFFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF5)); /* add ax, 0xFFF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF5)); /* add ax, 0xFFF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF5)); /* add ax, 0xFFF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x12F32. */
void draw_dialog_frame(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_12F32");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, 0x6); /* mov si, word ss:[bp+0x6] */
    cpu->di = bp16(cpu, 0x8); /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_10AE);
    cpu->al = 0xF5;               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = bp16(cpu, 0xC); /* mov ax, word ss:[bp+0xC] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xC); /* add ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0xA)); /* push word ss:[bp+0xA] */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF4); /* add ax, 0xFFF4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0FA1E);                           /* call 0F0B:096E */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xC); /* add sp, 0xC */
    cpu->al = 0xF7;               /* mov al, 0xF7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0xB;               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = bp16(cpu, 0xA); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFC); /* add ax, 0xFFFC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF6); /* add ax, 0xFFF6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = flags_add16(cpu, cpu->ax, 0x2); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0FA1E);                           /* call 0F0B:096E */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xC); /* add sp, 0xC */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xA)); /* add ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0F905);                           /* call 0F0B:0855 */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA); /* add sp, 0xA */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xC)); /* add ax, word ss:[bp+0xC] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xA)); /* add ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0F905);                           /* call 0F0B:0855 */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA); /* add sp, 0xA */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xC)); /* add ax, word ss:[bp+0xC] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF5); /* add ax, 0xFFF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0F7E9);                           /* call 0F0B:0739 */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA); /* add sp, 0xA */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xC)); /* add ax, word ss:[bp+0xC] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF5); /* add ax, 0xFFF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xA)); /* add ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0F7E9);                           /* call 0F0B:0739 */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA); /* add sp, 0xA */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF5); /* add ax, 0xFFF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, 0xA)); /* add ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE); /* add ax, 0xFFFE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0F905);                           /* call 0F0B:0855 */
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA); /* add sp, 0xA */
    cpu->di = pop16(cpu);        /* pop di */
    cpu->si = pop16(cpu);        /* pop si */
    cpu->bp = pop16(cpu);        /* pop bp */
    far_return(cpu);
}

/* 0x12F32: address shim for existing call sites. */
void fn_12F32(CPU *cpu) { draw_dialog_frame(cpu); }
