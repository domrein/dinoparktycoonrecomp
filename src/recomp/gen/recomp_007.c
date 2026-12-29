#include "recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif


/* clear_dirty_map, linear 0x0C2C3, is cleaned in clear_dirty_map.c. */

/* mark_all_dirty_tiles, linear 0x0C2EF, is cleaned in mark_all_dirty_tiles.c. */

/* mark_dirty_rect_both, linear 0x0C33E, is cleaned in mark_dirty_rect_both.c. */

/* draw_shape_and_mark_dirty, linear 0x0C392, is cleaned in draw_shape_and_mark_dirty.c. */

/* mark_dirty_rect_other_map (fn_0C3F6), linear 0x0C3F6, is cleaned in mark_dirty_rect_other_map.c. */

/* mark_state_changed, linear 0x0C596, is cleaned in mark_state_changed.c. */

/* unmark_state_changed, linear 0x0C5AC, is cleaned in unmark_state_changed.c. */

/* get_state_changed, linear 0x0C5D0, is cleaned in get_state_changed.c. */

/* check_timer_expired, linear 0x0C5DF, is cleaned in check_timer_expired.c. */

/* set_timer_deadline (fn_0C607), linear 0x0C607, is cleaned in set_timer_deadline.c. */

/* get_timer_deadline (fn_0C631), linear 0x0C631, is cleaned in get_timer_deadline.c. */

/* poll_skip_or_timeout (fn_0C662), linear 0x0C662, is cleaned in poll_skip_or_timeout.c. */

/* game_startup, linear 0x0C6A6, is cleaned in game_startup.c. */

/* exit_with_farewell, linear 0x0CC2C, is cleaned in exit_with_farewell.c. */

/* get_path_buffer, linear 0x0CC83, is cleaned in get_path_buffer.c. */

/* check_save_path (fn_0CCD7), linear 0x0CCD7, is in check_save_path.c. */

/* read_be16, linear 0x0CF75, is cleaned in read_be16.c. */

/* write_be16 (fn_0CF9D), linear 0x0CF9D, is cleaned in write_be16.c. */

/* Linear 0x0CFCC. Far callback the Escape dialog stores for the toolkit.
 * Body still lifted. */
void escape_menu_callback(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("escape_menu_callback");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0CFCC_000019;   /* ja 0x0019 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0CFCC_000019:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000063;   /* je 0x0063 */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    flags_cmp16(cpu, cpu->ax, 0x1F);         /* cmp ax, 0x1F */
    if (cc_e(cpu)) goto L_fn_0CFCC_000055;   /* je 0x0055 */
    if (cc_g(cpu)) goto L_fn_0CFCC_00003E;   /* jg 0x003E */
    flags_cmp16(cpu, cpu->ax, 0x10);         /* cmp ax, 0x10 */
    if (cc_e(cpu)) goto L_fn_0CFCC_00005D;   /* je 0x005D */
    flags_cmp16(cpu, cpu->ax, 0x1C);         /* cmp ax, 0x1C */
    if (cc_e(cpu)) goto L_fn_0CFCC_000045;   /* je 0x0045 */
    goto L_fn_0CFCC_000063;                  /* jmp 0x0063 */
L_fn_0CFCC_00003E:;
    flags_cmp16(cpu, cpu->ax, 0x26);         /* cmp ax, 0x26 */
    if (cc_e(cpu)) goto L_fn_0CFCC_00004D;   /* je 0x004D */
    goto L_fn_0CFCC_000063;                  /* jmp 0x0063 */
L_fn_0CFCC_000045:;
    cpu->di = (uint16_t)(0x3);               /* mov di, 0x3 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    goto L_fn_0CFCC_000063;                  /* jmp 0x0063 */
L_fn_0CFCC_00004D:;
    cpu->di = (uint16_t)(0x3);               /* mov di, 0x3 */
    cpu->si = (uint16_t)(0x64);              /* mov si, 0x64 */
    goto L_fn_0CFCC_000063;                  /* jmp 0x0063 */
L_fn_0CFCC_000055:;
    cpu->di = (uint16_t)(0x3);               /* mov di, 0x3 */
    cpu->si = (uint16_t)(0x65);              /* mov si, 0x65 */
    goto L_fn_0CFCC_000063;                  /* jmp 0x0063 */
L_fn_0CFCC_00005D:;
    cpu->di = (uint16_t)(0x3);               /* mov di, 0x3 */
    cpu->si = (uint16_t)(0x66);              /* mov si, 0x66 */
L_fn_0CFCC_000063:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, cpu->ax, 0x38);         /* cmp ax, 0x38 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_00006D;  /* jne 0x006D */
    goto L_fn_0CFCC_0001C6;                  /* jmp 0x01C6 */
L_fn_0CFCC_00006D:;
    if (cc_g(cpu)) goto L_fn_0CFCC_00007C;   /* jg 0x007C */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_0CFCC_0000EF;   /* je 0x00EF */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000087;   /* je 0x0087 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00007C:;
    flags_cmp16(cpu, cpu->ax, 0x39);         /* cmp ax, 0x39 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_000084;  /* jne 0x0084 */
    goto L_fn_0CFCC_0001C6;                  /* jmp 0x01C6 */
L_fn_0CFCC_000084:;
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_000087:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEA)); /* mov al, byte ds:[0x3DEA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3F18);            /* mov ax, 0x3F18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_0000EF:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000128;   /* je 0x0128 */
    if (cc_g(cpu)) goto L_fn_0CFCC_00010A;   /* jg 0x010A */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_0CFCC_00011C;   /* je 0x011C */
    flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000128;   /* je 0x0128 */
    flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000128;   /* je 0x0128 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00010A:;
    flags_cmp16(cpu, cpu->ax, 0x67);         /* cmp ax, 0x67 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000134;   /* je 0x0134 */
    flags_cmp16(cpu, cpu->ax, 0x68);         /* cmp ax, 0x68 */
    if (cc_e(cpu)) goto L_fn_0CFCC_000150;   /* je 0x0150 */
    flags_cmp16(cpu, cpu->ax, 0x69);         /* cmp ax, 0x69 */
    if (cc_e(cpu)) goto L_fn_0CFCC_00018A;   /* je 0x018A */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00011C:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13622(cpu);                           /* call 10AE:2B42 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_000128:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13622(cpu);                           /* call 10AE:2B42 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_000134:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x3DFE) ^ 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x3DFE, (uint8_t)(_r)); } /* xor byte ds:[0x3DFE], 0x1 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_000150:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_00015A;  /* jne 0x015A */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00015A:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x3DEB) ^ 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(_r)); } /* xor byte ds:[0x3DEB], 0x1 */
    { extern void settings_note_sfx(int); settings_note_sfx(mem_read8(cpu, cpu->ds, DG_SFX)); }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0CFCC_00017F;   /* je 0x017F */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00017F:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_00018A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_000194;  /* jne 0x0194 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_000194:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x3DEA) ^ 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(_r)); } /* xor byte ds:[0x3DEA], 0x1 */
    { extern void settings_note_music(int); settings_note_music(mem_read8(cpu, cpu->ds, DG_MUSIC)); }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEA)); /* mov al, byte ds:[0x3DEA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
    if (cc_e(cpu)) goto L_fn_0CFCC_0001BB;   /* je 0x01BB */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B666(cpu);                           /* call 0B29:03D6 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_0001BB:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08A72(cpu);                           /* call 0862:0452 */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
    goto L_fn_0CFCC_00022A;                  /* jmp 0x022A */
L_fn_0CFCC_0001C6:;
    flags_cmp16(cpu, cpu->di, 0x38);         /* cmp di, 0x38 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_0001DA;  /* jne 0x01DA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFF), 0xB); /* cmp byte ds:[0x3DFF], 0xB */
    if (cc_ae(cpu)) goto L_fn_0CFCC_0001EA;  /* jae 0x01EA */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x3DFF, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x3DFF), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x3DFF] */
    goto L_fn_0CFCC_0001EA;                  /* jmp 0x01EA */
    goto L_fn_0CFCC_0001EA;                  /* jmp 0x01EA */
L_fn_0CFCC_0001DA:;
    flags_cmp16(cpu, cpu->di, 0x39);         /* cmp di, 0x39 */
    if (cc_ne(cpu)) goto L_fn_0CFCC_0001EA;  /* jne 0x01EA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFF), 0x0); /* cmp byte ds:[0x3DFF], 0x0 */
    if (cc_e(cpu)) goto L_fn_0CFCC_0001EA;   /* je 0x01EA */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x3DFF, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x3DFF), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x3DFF] */
L_fn_0CFCC_0001EA:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3F18);            /* mov ax, 0x3F18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_087F5(cpu);                           /* call 0862:01D5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0CFCC_00022A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Linear 0x0D1FE. Escape dialog: Music, Sound FX, Animation, Music Vol,
 * Load Game, Save Game, Quit Game. Body still lifted. */
/* escape_menu, linear 0x0D1FE, is cleaned in escape_menu.c. */

/* is_win30_real_or_std_mode, linear 0x0D689, is cleaned in is_win30_real_or_std_mode.c. */

/* is_windows_enhanced_mode, linear 0x0D6C3, is cleaned in is_windows_enhanced_mode.c. */

/* is_dos_task_switcher, linear 0x0D6FD, is cleaned in is_dos_task_switcher.c. */

/* get_windows_mode, linear 0x0D75A, is cleaned in get_windows_mode.c. */

/* get_win30_mode, linear 0x0D794, is cleaned in get_win30_mode.c. */

/* is_running_under_windows, linear 0x0D825, is cleaned in is_running_under_windows.c. */

/* get_dos_version (fn_0D847), linear 0x0D847, is cleaned in get_dos_version.c. */

/* load_view_level, linear 0x0D885, is cleaned in load_view_level.c. */

/* select_view_level, linear 0x0DBF1, is cleaned in select_view_level.c. */

/* push_font, linear 0x0DC3F, is cleaned in push_font.c. */

/* pop_font, linear 0x0DC76, is cleaned in pop_font.c. */

/* reload_view_level (fn_0DC9E), linear 0x0DC9E, is cleaned in reload_view_level.c. */

/* load_level_entries (fn_0DD23), linear 0x0DD23, is cleaned in load_level_entries.c. */

/* create_object_from_entry (fn_0E1D5), linear 0x0E1D5, is cleaned in create_object_from_entry.c. */

/* load_sprite_from_file, linear 0x0E281, is cleaned in load_sprite_from_file.c. */

/* load_sprite_control, linear 0x0E359, is cleaned in load_sprite_control.c. */

/* load_unc_level_entries (fn_0E4CB), linear 0x0E4CB, is cleaned in load_unc_level_entries.c. */

/* release_view_levels, linear 0x0E659, is cleaned in release_view_levels.c. */

/* set_picture_header_size (fn_0E7C8), linear 0x0E7C8, is cleaned in set_picture_header_size.c. */


/* unpack_rle_bytes, linear 0x0EA3E, is cleaned in unpack_rle_bytes.c. */

/* copy_bytes_return_zero (fn_0EB09), linear 0x0EB09, is cleaned in copy_bytes_return_zero.c. */


/* load_source_palette, linear 0x0EC2D, is cleaned in load_source_palette.c. */


/* rotate_palette_ranges, linear 0x0EEDB, is cleaned in rotate_palette_ranges.c. */

/* set_palette_slot (fn_0F01D), linear 0x0F01D, is cleaned in set_palette_slot.c. */

/* load_picture_slot (fn_0F033), linear 0x0F033, is in load_picture_slot.c. */

/* init_graphics_driver (fn_0F0C5), linear 0x0F0C5, is in init_graphics_driver.c. */

/* set_palette_color_count (fn_0F4E8), linear 0x0F4E8, is cleaned in set_palette_color_count.c. */

/* fatal_exit, linear 0x0F4FE, is cleaned in fatal_exit.c. */

/* blackout_palette (fn_0F57D), linear 0x0F57D, is cleaned in blackout_palette.c. */

/* fade_out_palette, linear 0x0F5C8, is cleaned in fade_out_palette.c. */

/* restore_saved_palette (fn_0F659), linear 0x0F659, is cleaned in restore_saved_palette.c. */

/* fade_in_palette, linear 0x0F6A4, is cleaned in fade_in_palette.c. */

/* draw_rect_outline (fn_0F732), linear 0x0F732, is cleaned in draw_rect_outline.c. */
