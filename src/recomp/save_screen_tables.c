/*
 * save_screen_tables (inferred) - linear 0x0C0D9 (0B29:0E49).
 *
 * Far call. No arguments, no frame. Stack check. Called from run_dialog
 * (dialog.c) after the dialog is set up, to keep the screen state underneath.
 *
 * Saves the hotspot and icon tables and related words into the
 * backup area ds:0x8E98..0x8F57:
 *   0x1E0 bytes ds:0x95FD -> ds:0x8F59   (hotspot records)      fn_04FB8
 *   word ds:[0x3C54] -> ds:[0x8F57]          (hotspot count)
 *   0x96 bytes ds:0x9139 -> ds:0x8EA3    (icon records)         fn_04FB8
 *   word ds:[0x3C56] -> ds:[0x8F55]          (icon count)
 *   word ds:[0x95F3] -> ds:[0x8F53]          (first bottom-bar icon)
 *   word ds:[0x95ED] -> ds:[0x8EA1]
 *   word ds:[0x95EB] -> ds:[0x8E9F]
 *   0x1A bytes ds:0x97DF -> ds:0x8F39    (screen hook pointers) fn_04FB8
 *   byte ds:[0x3C68] -> ds:[0x8E9E]          (month widget shown)
 *   word ds:[0x3D11] -> ds:[0x8E9C]
 *   word ds:[0x5919] -> ds:[0x8E9A]
 *   word ds:[0x5917] -> ds:[0x8E98]
 * Each word copied after an fn_04FB8 call is read after that call, so a
 * callee that changes it changes the copy.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0C0D9(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C0D9");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C0D9_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C0D9_00000B:;
//     cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
//     mem_write16(cpu, cpu->ds, 0x8F57, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F57], ax */
//     cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
//     mem_write16(cpu, cpu->ds, 0x8F55, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F55], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
//     mem_write16(cpu, cpu->ds, 0x8F53, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F53], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95ED)); /* mov ax, word ds:[0x95ED] */
//     mem_write16(cpu, cpu->ds, 0x8EA1, (uint16_t)(cpu->ax)); /* mov word ds:[0x8EA1], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95EB)); /* mov ax, word ds:[0x95EB] */
//     mem_write16(cpu, cpu->ds, 0x8E9F, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9F], ax */
//     cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
//     mem_write8(cpu, cpu->ds, 0x8E9E, (uint8_t)(cpu->al)); /* mov byte ds:[0x8E9E], al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D11)); /* mov ax, word ds:[0x3D11] */
//     mem_write16(cpu, cpu->ds, 0x8E9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
//     mem_write16(cpu, cpu->ds, 0x8E9A, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9A], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5917)); /* mov ax, word ds:[0x5917] */
//     mem_write16(cpu, cpu->ds, 0x8E98, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E98], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define HOTSPOTS        0x95FD
#define HOTSPOTS_BAK    0x8F59
#define HOTSPOTS_LEN    0x1E0
#define HOTSPOT_COUNT   0x3C54
#define HOTSPOT_COUNT_BAK 0x8F57
#define ICONS           0x9139
#define ICONS_BAK       0x8EA3
#define ICONS_LEN       0x96
#define ICON_COUNT      0x3C56
#define ICON_COUNT_BAK  0x8F55
#define ICON_BAR_FIRST  0x95F3
#define ICON_BAR_FIRST_BAK 0x8F53
#define BAR_WIDGET_X    0x95ED
#define BAR_WIDGET_X_BAK 0x8EA1
#define BAR_WIDGET_Y    0x95EB
#define BAR_WIDGET_Y_BAK 0x8E9F
#define HOOKS           0x97DF
#define HOOKS_BAK       0x8F39
#define HOOKS_LEN       0x1A
#define MONTH_WIDGET    0x3C68  /* byte */
#define MONTH_WIDGET_BAK 0x8E9E
#define BAR_SCROLL      0x3D11
#define BAR_SCROLL_BAK  0x8E9C
#define HOVER_ID        0x5919
#define HOVER_ID_BAK    0x8E9A
#define DRAG_FLAG       0x5917
#define DRAG_FLAG_BAK   0x8E98

/* fn_04FB8(dst, ds, src, ds, len): arguments pushed len, src seg, src, dst seg, dst. */
#define COPY_BLOCK(dst, src, len) do { \
    cpu->ax = len; \
    push16(cpu, cpu->ax); \
    push16(cpu, cpu->ds); \
    cpu->ax = src; \
    push16(cpu, cpu->ax); \
    push16(cpu, cpu->ds); \
    cpu->ax = dst; \
    push16(cpu, cpu->ax); \
    far_call(cpu, SEG_0B29, fn_04FB8); \
    pop_args(cpu, 0xA); \
} while (0)

#define COPY_WORD(dst, src) do { \
    cpu->ax = mem_read16(cpu, cpu->ds, src); \
    mem_write16(cpu, cpu->ds, dst, cpu->ax); \
} while (0)

/* Linear 0x0C0D9. */
void save_screen_tables(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C0D9");
    stack_check(cpu, SEG_0B29);

    COPY_BLOCK(HOTSPOTS_BAK, HOTSPOTS, HOTSPOTS_LEN);
    COPY_WORD(HOTSPOT_COUNT_BAK, HOTSPOT_COUNT);
    COPY_BLOCK(ICONS_BAK, ICONS, ICONS_LEN);
    COPY_WORD(ICON_COUNT_BAK, ICON_COUNT);
    COPY_WORD(ICON_BAR_FIRST_BAK, ICON_BAR_FIRST);
    COPY_WORD(BAR_WIDGET_X_BAK, BAR_WIDGET_X);
    COPY_WORD(BAR_WIDGET_Y_BAK, BAR_WIDGET_Y);
    COPY_BLOCK(HOOKS_BAK, HOOKS, HOOKS_LEN);
    cpu->al = mem_read8(cpu, cpu->ds, MONTH_WIDGET);
    mem_write8(cpu, cpu->ds, MONTH_WIDGET_BAK, cpu->al);
    COPY_WORD(BAR_SCROLL_BAK, BAR_SCROLL);
    COPY_WORD(HOVER_ID_BAK, HOVER_ID);
    COPY_WORD(DRAG_FLAG_BAK, DRAG_FLAG);

    far_return(cpu);
}

/* 0x0C0D9: address shim for existing call sites. */
void fn_0C0D9(CPU *cpu) { save_screen_tables(cpu); }
