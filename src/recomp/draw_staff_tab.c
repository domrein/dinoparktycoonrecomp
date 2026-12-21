/*
 * draw_staff_tab.c - cleaned body of fn_1E5D8 (linear 0x1E5D8).
 *
 * Far, entry 1D0A:1538. Argument: staff type at ss:[bp+6]. Frame 0x22:
 *   ss:[bp-0x2]   tab width 0xA5
 *   ss:[bp-0x4]   tab height 0xE
 *   ss:[bp-0x22]  name buffer
 * SI (tab left x, 0x151) and DI (tab top y) are saved.
 *
 *   y = 0x4D - font_height + type * 0xE             (fn_10F4A)
 *   if type == ds:0x5C2C (selected staff type, inferred):
 *       fill the tab (2, 0x151, y, 0xA5, 0xE, colour 0xF5)  (fn_0FA1E)
 *   else:
 *       draw_bevel_panel(2, 0x151, y, 0xA5, 0xE)             (fn_12D5F)
 *   buffer = staff name ds:0x5D4B[type]  (far pointer, stride 0x36)
 *   if strlen(buffer) > 10 (unsigned): cut buffer at ds:0x5FF8 " " (fn_0604E)
 *   x = 0x151 + 0xA5 / 2 - text_width(buffer) / 2
 *   draw buffer at (y + 3, x), colour 0xF9                  (fn_1101A)
 *   fn_0C33E(0x151, y, 0xA5, 0xE)
 *
 * The name draw_staff_tab is inferred from behavior. fn_1E5D8 is a
 * one-line shim.
 *
 * src/recomp/fn_1E5D8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SELECTED_STAFF  0x5C2C   /* selected staff type (inferred) */
#define STAFF_NAME_OFF  0x5D4B   /* far pointer to the staff name, +2 of record */
#define STAFF_NAME_SEG  0x5D4D
#define STR_SPACE       0x5FF8   /* " " */
#define LOCAL_WIDTH     (-0x2)
#define LOCAL_HEIGHT    (-0x4)
#define LOCAL_BUFFER    (-0x22)

// Old lifted code, kept for review:
//
// void fn_1E5D8(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E5D8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x22)); /* sub sp, 0x22 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E5D8_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E5D8_000013:;
//     cpu->si = (uint16_t)(0x151);             /* mov si, 0x151 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(0xE);               /* mov bx, 0xE */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xA5)); /* mov word ss:[bp+-0x2], 0xA5 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xE)); /* mov word ss:[bp+-0x4], 0xE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C2C)); /* cmp ax, word ds:[0x5C2C] */
//     if (cc_e(cpu)) goto L_fn_1E5D8_000057;   /* je 0x0057 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_12D5F(cpu);                           /* call 10AE:227F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_1E5D8_00006D;                  /* jmp 0x006D */
// L_fn_1E5D8_000057:;
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_1E5D8_00006D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
//     if (cc_be(cpu)) goto L_fn_1E5D8_0000B0;  /* jbe 0x00B0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5FF8);            /* mov ax, 0x5FF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0604E(cpu);                           /* call 0000:604E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1E5D8_0000B0:;
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1E5D8. */
void draw_staff_tab(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E5D8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x22); /* sub sp, 0x22 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);

    /* y = 0x4D - font_height + type * 0xE */
    cpu->si = 0x151;                         /* mov si, 0x151 */
    far_call(cpu, SEG_1D0A, fn_10F4A);        /* call 10AE:046A */
    cpu->dx = 0x4D;                          /* mov dx, 0x4D */
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
    cpu->ax = bp16(cpu, 0x6);                /* mov ax, word ss:[bp+0x6] */
    cpu->bx = 0xE;                           /* mov bx, 0xE */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx);                    /* imul bx */
    cpu->dx = pop16(cpu);                    /* pop dx */
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax); /* add dx, ax */
    cpu->di = cpu->dx;                       /* mov di, dx */
    set_bp16(cpu, LOCAL_WIDTH, 0xA5);        /* mov word ss:[bp+-0x2], 0xA5 */
    set_bp16(cpu, LOCAL_HEIGHT, 0xE);        /* mov word ss:[bp+-0x4], 0xE */

    cpu->ax = bp16(cpu, 0x6);                /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SELECTED_STAFF)); /* cmp ax, word ds:[0x5C2C] */
    if (!cc_e(cpu)) {
        push16(cpu, bp16(cpu, LOCAL_HEIGHT)); /* push word ss:[bp+-0x4] */
        push16(cpu, bp16(cpu, LOCAL_WIDTH)); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->si);                /* push si */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_12D5F);    /* call 10AE:227F (draw_bevel_panel) */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    } else {
        cpu->al = 0xF5;                      /* mov al, 0xF5 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_HEIGHT)); /* push word ss:[bp+-0x4] */
        push16(cpu, bp16(cpu, LOCAL_WIDTH)); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, cpu->si);                /* push si */
        cpu->al = 0x2;                       /* mov al, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_0FA1E);    /* call 0F0B:096E */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */
    }

    /* buffer = staff name */
    cpu->ax = bp16(cpu, 0x6);                /* mov ax, word ss:[bp+0x6] */
    cpu->dx = 0x36;                          /* mov dx, 0x36 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->bx = cpu->ax;                       /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME_SEG))); /* push word ds:[bx+0x5D4D] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME_OFF))); /* push word ds:[bx+0x5D4B] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_05E79);        /* call 0000:5E79 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_05EE3);        /* call 0000:5EE3 (far_strlen_or_zero) */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
    if (!cc_be(cpu)) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = STR_SPACE;                 /* mov ax, 0x5FF8 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x22] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_0604E);    /* call 0000:604E */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
    }

    /* centred text: x = 0x151 + width / 2 - text_width / 2, at y + 3 */
    cpu->al = 0xF9;                          /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x2;                           /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;                       /* mov ax, di */
    cpu->ax = flags_add16(cpu, cpu->ax, 0x3); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10FD9);        /* call 10AE:04F9 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx); /* sub ax, dx */
    cpu->ax = sar16(cpu, cpu->ax, 0x1);      /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = bp16(cpu, LOCAL_WIDTH);        /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx); /* sub ax, dx */
    cpu->ax = sar16(cpu, cpu->ax, 0x1);      /* sar ax, 0x1 */
    cpu->dx = cpu->si;                       /* mov dx, si */
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax); /* add dx, ax */
    cpu->ax = pop16(cpu);                    /* pop ax */
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_1101A);        /* call 10AE:053A */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    push16(cpu, bp16(cpu, LOCAL_HEIGHT));    /* push word ss:[bp+-0x4] */
    push16(cpu, bp16(cpu, LOCAL_WIDTH));     /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_1D0A, fn_0C33E);        /* call 0B29:10AE */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1E5D8: address shim for existing call sites. */
void fn_1E5D8(CPU *cpu) { draw_staff_tab(cpu); }
