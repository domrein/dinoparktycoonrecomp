/*
 * refresh_selection_panel.c - cleaned body of fn_1F47F (linear 0x1F47F).
 *
 * Far, entry 1D0A:2D3F, no frame, no arguments (SI, DI saved). Callers:
 * two push cs / call near sites in recomp_011.c (lines 9264 and 9907).
 *
 * sel = ds:[0x5EE1] (0xFFFF = none). fn_0BA53(id, a, b, c) is called with
 * the arguments pushed right to left (c first).
 *
 *   on = (sel != 0xFFFF); fn_0BA53(0x76 / 0x75 / 0x74, -1, -1, on)
 *   if sel == 0xFFFF: return
 *   set_plane_stride(0x280); fn_0EC68(ds:0x6149, sel + 1, 0x11, 0x31);
 *   set_plane_stride(0x140)
 *   ds:[0x5EDF] = 0xFFFF; fn_0BA53(0x68, -1, -1, 0); fn_0BA53(0x67, -1, -1, 0)
 *   for i in 0..2: i == sel ? fn_0BA53(0x71 + i, -1, -1, 0)
 *                           : fn_0BA53(0x71 + i, ds:[0x5E95 + sel*12 + i*4],
 *                                               ds:[0x5E97 + sel*12 + i*4], 1)
 *   ds:[0x5EE3] = sel
 *   for i below ds:[0x5EE5]: if ds:[0xBA14 + i*6] == sel:
 *       fn_10224(sel + 5, 2, ds:[0xBA10 + i*6], ds:[0xBA12 + i*6], 0)
 *   fn_1FB8B(); fn_0C2EF()
 *
 * The name refresh_selection_panel is inferred from behavior (no symbols or debug info).
 * fn_1F47F is a one-line shim.
 *
 * src/recomp/fn_1F47F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1F47F(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1F47F");
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F47F_00000D;   /* ja 0x000D */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F47F_00000D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F47F_000018;  /* jne 0x0018 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1F47F_00001B;                  /* jmp 0x001B */
// L_fn_1F47F_000018:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_1F47F_00001B:;
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x76);              /* mov ax, 0x76 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x75);              /* mov ax, 0x75 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F47F_00005B;  /* jne 0x005B */
//     goto L_fn_1F47F_00017D;                  /* jmp 0x017D */
// L_fn_1F47F_00005B:;
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x11);              /* mov ax, 0x11 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6149);            /* mov ax, 0x6149 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x5EDF, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EDF], 0xFFFF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1F47F_00011A;                  /* jmp 0x011A */
// L_fn_1F47F_0000BF:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE1)); /* cmp si, word ds:[0x5EE1] */
//     if (cc_ne(cpu)) goto L_fn_1F47F_0000DD;  /* jne 0x00DD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x71)); /* add ax, 0x71 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1F47F_000119;                  /* jmp 0x0119 */
// L_fn_1F47F_0000DD:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E97))); /* push word ds:[bx+0x5E97] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E95))); /* push word ds:[bx+0x5E95] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x71)); /* add ax, 0x71 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1F47F_000119:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1F47F_00011A:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1F47F_0000BF;   /* jl 0x00BF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     mem_write16(cpu, cpu->ds, 0x5EE3, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE3], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1F47F_00016D;                  /* jmp 0x016D */
// L_fn_1F47F_000129:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC))); /* mov ax, word ds:[bx+-0x45EC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE1)); /* cmp ax, word ds:[0x5EE1] */
//     if (cc_ne(cpu)) goto L_fn_1F47F_00016C;  /* jne 0x016C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE))); /* push word ds:[bx+-0x45EE] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0))); /* push word ds:[bx+-0x45F0] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1F47F_00016C:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1F47F_00016D:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE5)); /* cmp si, word ds:[0x5EE5] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1F47F_000129;   /* jl 0x0129 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FB8B(cpu);                           /* call 0x070C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
// L_fn_1F47F_00017D:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* fn_0BA53 with -1, -1 in the middle: the last argument is already pushed
 * and the button id is in AX. */
static void set_button_ffff(CPU *cpu, uint16_t id)
{
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = id;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_0BA53);
    pop_args(cpu, 0x8);
}

/* AX = sel * 12 + i * 4 (imul / shl as the lift; DX, CL and flags too). */
static void choice_offset(CPU *cpu)
{
    cpu->ax = mem_read16(cpu, cpu->ds, 0x5EE1);
    cpu->dx = 0xC;
    imul16(cpu, cpu->dx);
    cpu->dx = cpu->si;
    cpu->cl = 0x2;
    cpu->dx = shl16(cpu, cpu->dx, cpu->cl);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
}

/* BX = SI * 6 (imul; AX, DX and flags as the lift). */
static void row_offset(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = 0x6;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
}

void refresh_selection_panel(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("refresh_selection_panel");
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1D0A);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF);
    if (cc_ne(cpu))
        cpu->di = 0x1;
    else
        cpu->di = logic16(cpu, 0);                  /* xor di, di */
    push16(cpu, cpu->di);
    set_button_ffff(cpu, 0x76);
    push16(cpu, cpu->di);
    set_button_ffff(cpu, 0x75);
    push16(cpu, cpu->di);
    set_button_ffff(cpu, 0x74);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF);
    if (cc_ne(cpu)) {
        cpu->ax = WORLD_W;                             /* screen: WORLD_W 640 stride */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1D0A, fn_0B099);          /* set_plane_stride(640) */
        pop_args(cpu, 0x2);
        cpu->ax = 0x31;
        push16(cpu, cpu->ax);
        cpu->ax = 0x11;
        push16(cpu, cpu->ax);
        cpu->ax = mem_read16(cpu, cpu->ds, 0x5EE1);
        cpu->ax = inc16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = 0x6149;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1D0A, fn_0EC68);
        pop_args(cpu, 0xA);
        cpu->ax = SCREEN_W;                             /* screen: SCREEN_W 320 stride reset */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1D0A, fn_0B099);          /* set_plane_stride(320) */
        pop_args(cpu, 0x2);

        mem_write16(cpu, cpu->ds, 0x5EDF, 0xFFFF);
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        set_button_ffff(cpu, 0x68);
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        set_button_ffff(cpu, 0x67);

        cpu->si = logic16(cpu, 0);                  /* buttons 0x71..0x73 */
        for (;;) {
            flags_cmp16(cpu, cpu->si, 0x3);
            if (!cc_l(cpu))
                break;
            flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE1));
            if (cc_e(cpu)) {
                cpu->ax = logic16(cpu, 0);
                push16(cpu, cpu->ax);
                cpu->ax = 0xFFFF;
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ax);
                cpu->ax = cpu->si;
                cpu->ax = flags_add16(cpu, cpu->ax, 0x71);
                push16(cpu, cpu->ax);
            } else {
                cpu->ax = 0x1;
                push16(cpu, cpu->ax);
                choice_offset(cpu);
                cpu->bx = cpu->ax;
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E97)));
                cpu->ax = mem_read16(cpu, cpu->ds, 0x5EE1);
                cpu->dx = 0xC;
                imul16(cpu, cpu->dx);
                cpu->dx = cpu->si;
                cpu->dx = shl16(cpu, cpu->dx, cpu->cl);
                cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
                cpu->bx = cpu->ax;
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E95)));
                cpu->ax = cpu->si;
                cpu->ax = flags_add16(cpu, cpu->ax, 0x71);
                push16(cpu, cpu->ax);
            }
            far_call(cpu, SEG_1D0A, fn_0BA53);
            pop_args(cpu, 0x8);
            cpu->si = inc16(cpu, cpu->si);
        }

        cpu->ax = mem_read16(cpu, cpu->ds, 0x5EE1);
        mem_write16(cpu, cpu->ds, 0x5EE3, cpu->ax);
        cpu->si = logic16(cpu, 0);                  /* pictures of the rows that match */
        for (;;) {
            flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5EE5));
            if (!cc_l(cpu))
                break;
            row_offset(cpu);
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA14));
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE1));
            if (cc_e(cpu)) {
                cpu->ax = logic16(cpu, 0);
                push16(cpu, cpu->ax);
                row_offset(cpu);
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA12)));
                row_offset(cpu);
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA10)));
                cpu->ax = 0x2;
                push16(cpu, cpu->ax);
                cpu->ax = mem_read16(cpu, cpu->ds, 0x5EE1);
                cpu->ax = flags_add16(cpu, cpu->ax, 0x5);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1D0A, fn_10224);
                pop_args(cpu, 0xA);
            }
            cpu->si = inc16(cpu, cpu->si);
        }
        far_call(cpu, SEG_1D0A, fn_1FB8B);          /* push cs / call near */
        far_call(cpu, SEG_1D0A, fn_0C2EF);
    }
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_1F47F(CPU *cpu) { refresh_selection_panel(cpu); }
