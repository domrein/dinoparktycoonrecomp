/*
 * draw_centred_image3.c - cleaned body of fn_0C4EE (linear 0x0C4EE).
 *
 * Far, entry 0B29:125E, no arguments. Callers: recomp_007.c:3184 and
 * :4881, recomp_009.c:6849, recomp_013.c:5650 and :7001 (far calls) and
 * the dispatch table; the test compares everything.
 *
 * Image 3 of the table at ds:0x57C (0x19-byte entries: width word at +0,
 * height byte at +2) is centred on the screen:
 *
 *   x = 0xA0 - width / 2,  y = 0x64 - height / 2   (signed halving:
 *                                                    cwd / sub / sar 1)
 *
 * If ds:[0x3C5E] == 0xFFFF nothing is drawn. Otherwise:
 *
 *   fn_0DC3F(ds:[0x9AAB])            (DG_FONT_ID; same opener as checkbox)
 *   set_plane_stride(0x140)          (fn_0B099)
 *   fn_10224(3, 0, x, y, 0)          (draws image 3 at x, y)
 *   fn_0C33E(DG_SCROLL + x, y, width, height)   (marks the rect dirty)
 *   fn_0DC76()
 *
 * SI is 3 and DI is x during the calls; both are restored on exit.
 *
 * Widescreen: centring on the literal 0xA0 / 0x64 (320x200 centre) and
 * the literal stride 0x140. Left unchanged.
 *
 * The lifted body runs on past its retf into fn_0C596, fn_0C5AC,
 * fn_0C5D0 and fn_0C5DF, which are separate entries in the dispatch table
 * and stay separate functions (playbook section 4, case b).
 *
 * src/recomp/fn_0C4EE_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_0DC3F, fn_0B099, fn_10224, fn_0C33E and fn_0DC76
 * stubbed.
 *
 * The name draw_centred_image3 is inferred from behavior. fn_0C4EE is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C4EE(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C4EE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C4EE_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C4EE_000013:;
//     cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57C))); /* mov ax, word ds:[bx+0x57C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57E))); /* mov al, byte ds:[bx+0x57E] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0xFFFF); /* cmp word ds:[0x3C5E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0C4EE_0000A2;   /* je 0x00A2 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C33E(cpu);                           /* call 0xFE50 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
// L_fn_0C4EE_0000A2:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C4EE_0000B3;   /* ja 0x00B3 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C4EE_0000B3:;
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3D17] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C4EE_0000C9;   /* ja 0x00C9 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C4EE_0000C9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C4EE_0000D4;   /* je 0x00D4 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3D17] */
// L_fn_0C4EE_0000D4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0C4EE_0000E1;  /* jne 0x00E1 */
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x0)); /* mov word ds:[0x3C60], 0x0 */
// L_fn_0C4EE_0000E1:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C4EE_0000ED;   /* ja 0x00ED */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C4EE_0000ED:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C60)); /* mov ax, word ds:[0x3C60] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C4EE_0000FC;   /* ja 0x00FC */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C4EE_0000FC:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C631(cpu);                           /* call 0x0143 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp dx, word ds:[0x25A] */
//     if (cc_g(cpu)) goto L_fn_0C4EE_000115;   /* jg 0x0115 */
//     if (cc_l(cpu)) goto L_fn_0C4EE_00010F;   /* jl 0x010F */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258)); /* cmp ax, word ds:[0x258] */
//     if (cc_ae(cpu)) goto L_fn_0C4EE_000115;  /* jae 0x0115 */
// L_fn_0C4EE_00010F:;
//     mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x1)); /* mov word ds:[0x3D19], 0x1 */
// L_fn_0C4EE_000115:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D19)); /* mov ax, word ds:[0x3D19] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    IMAGE = 3, IMAGE_SIZE = 0x19,
    IMAGE_W = 0x57C, IMAGE_H = 0x57E,
    GAME_STATE = 0x3C5E,  /* DG_FONT_ID, DG_SCROLL come from dgroup.h */
    STACK_LIMIT = 0x3DE4,
    Y_LOCAL = -0x2, W_LOCAL = -0x4, H_LOCAL = -0x6
};

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* mov ax, si / mov dx, 0x19 / imul dx: AX:DX = si * 0x19 with CF/OF. */
static void imul_entry(CPU *cpu)
{
    int32_t r = (int32_t)(int16_t)cpu->si * 0x19;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0);
    cpu->bx = cpu->ax;
}

/* mov ax, [local] / cwd / sub ax, dx / sar ax, 1 / mov dx, centre / sub dx, ax */
static uint16_t centre_on(CPU *cpu, int off, uint16_t centre)
{
    int16_t v;
    cpu->ax = local(cpu, off);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    v = (int16_t)cpu->ax;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0);
    flags_shift16(cpu, (uint16_t)(v >> 1));
    cpu->ax = (uint16_t)(v >> 1);
    cpu->dx = flags_sub16(cpu, centre, cpu->ax);
    return cpu->dx;
}

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void draw_centred_image3(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("draw_centred_image3");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    cpu->si = IMAGE;
    imul_entry(cpu);
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + IMAGE_W));
    set_local(cpu, W_LOCAL, cpu->ax);
    imul_entry(cpu);
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + IMAGE_H));
    cpu->ah = 0;
    set_local(cpu, H_LOCAL, cpu->ax);

    cpu->di = centre_on(cpu, W_LOCAL, SCREEN_CX);              /* x */
    set_local(cpu, Y_LOCAL, centre_on(cpu, H_LOCAL, SCREEN_CY)); /* y */

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, GAME_STATE), 0xFFFF);
    if (!zf(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_ID));
        far_call(cpu, fn_0DC3F, 2);

        cpu->ax = SCREEN_STRIDE;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_0B099, 2);                         /* set_plane_stride */

        flags_logic16(cpu, 0);                              /* xor ax, ax */
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        push16(cpu, local(cpu, Y_LOCAL));
        push16(cpu, cpu->di);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->si);
        far_call(cpu, fn_10224, 0xA);

        push16(cpu, local(cpu, H_LOCAL));
        push16(cpu, local(cpu, W_LOCAL));
        push16(cpu, local(cpu, Y_LOCAL));
        cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL), cpu->di);
        push16(cpu, cpu->ax);
        far_call(cpu, fn_0C33E, 8);                         /* push cs + near call */

        far_call(cpu, fn_0DC76, 0);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0C4EE(CPU *cpu) { draw_centred_image3(cpu); }
