/*
 * init_mouse.c - cleaned body of fn_07488 (linear 0x07488).
 *
 * Far, entry SEG_0693 (0693:0B58), no arguments. Four far call sites:
 * fn_0B354, fn_0B4E7 (recomp_006.c), fn_0F033 and fn_0F0C5 (recomp_007.c);
 * also a dispatch table entry, so the test compares everything.
 *
 * Mouse setup through the C library's int86 (fn_02A04) and int86x
 * (fn_02A35), with a REGS block at [bp-0x18] (ax, bx, cx, dx, ...) and an
 * SREGS block at [bp-8] (es first):
 *
 *   int 21h AX=0x3533  get the int 33h vector. If ES and BX are both 0
 *                      there is no driver: ds:[0x7BAC] = 0.
 *   int 33h AX=0       reset. AX out 0 means no mouse: ds:[0x7BAC] = 0.
 *   int 33h AX=2       hide the cursor
 *   int 33h AX=7       horizontal range CX=0 .. DX=0x27F (639)
 *   int 33h AX=8       vertical range   CX=0 .. DX=0xC7  (199)
 *   int 33h AX=4       set position     CX=0x140 (320), DX=0x64 (100)
 *   int 33h AX=0x1A    sensitivity      BX=0x19, CX=0x19, DX=0x32
 *   ds:[0x7BAC] = 1 (mouse present)
 *
 * Returns AX = ds:[0x7BAC]. Each call rewrites only the REGS words listed
 * above; the other words keep what the previous int86 call wrote back,
 * exactly as in the lift.
 *
 * Widescreen: this is where the mouse coordinate space is fixed to the
 * 320x200 screen. The horizontal range 0..0x27F (639) is the mouse
 * driver's doubled x for 320 pixels (fn_075AA halves CX with sar), the
 * vertical range 0..0xC7 (199) is the screen height minus 1, and the
 * start position (0x140, 0x64) is the screen centre (160, 100) in those
 * units. All four values are left unchanged.
 *
 * Body past retf: the lifted function continued past its retf into the
 * code of fn_075AA (0693:0C7A, read the mouse) and fn_075D2 (0693:0CA2,
 * mouse buttons). Both are separate dispatch entries and separate lifted
 * functions, and nothing in this body jumps there, so that tail (dead C
 * after the return) is not part of this body (playbook section 4, case b).
 *
 * src/recomp/fn_07488_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_02A04 and fn_02A35 stubbed and recorded.
 *
 * The name init_mouse is inferred from behavior. fn_07488 is a one-line
 * shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_07488(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_07488");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_07488_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_07488_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x3533)); /* mov word ss:[bp+-0x18], 0x3533 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A35(cpu);                           /* call 0000:2A35 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
//     goto L_fn_07488_000115;                  /* jmp 0x0115 */
// L_fn_07488_00003D:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x0); /* cmp word ss:[bp+-0x18], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_07488_00005E;  /* jne 0x005E */
//     goto L_fn_07488_00010B;                  /* jmp 0x010B */
// L_fn_07488_00005E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x2)); /* mov word ss:[bp+-0x18], 0x2 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x7)); /* mov word ss:[bp+-0x18], 0x7 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x27F)); /* mov word ss:[bp+-0x12], 0x27F */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x8)); /* mov word ss:[bp+-0x18], 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0xC7)); /* mov word ss:[bp+-0x12], 0xC7 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4)); /* mov word ss:[bp+-0x18], 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x140)); /* mov word ss:[bp+-0x14], 0x140 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x64)); /* mov word ss:[bp+-0x12], 0x64 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x1A)); /* mov word ss:[bp+-0x18], 0x1A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x19)); /* mov word ss:[bp+-0x16], 0x19 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x19)); /* mov word ss:[bp+-0x14], 0x19 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x32)); /* mov word ss:[bp+-0x12], 0x32 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x1)); /* mov word ds:[0x7BAC], 0x1 */
//     goto L_fn_07488_00011B;                  /* jmp 0x011B */
// L_fn_07488_00010B:;
//     mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
//     goto L_fn_07488_00011B;                  /* jmp 0x011B */
//     goto L_fn_07488_00011B;                  /* jmp 0x011B */
// L_fn_07488_000115:;
//     mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
// L_fn_07488_00011B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAC)); /* mov ax, word ds:[0x7BAC] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_07488_00012D;   /* ja 0x012D */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_07488_00012D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_07488_000149;   /* je 0x0149 */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     mouse_int33(cpu);                        /* int 0x33 */
//     mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(cpu->bx)); /* mov word ds:[0x9A], bx */
//     mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BB0], cx */
//     { int16_t _v = (int16_t)mem_read16(cpu, cpu->ds, 0x7BB0); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)((uint16_t)_r)); } } /* sar word ds:[0x7BB0], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x7BAE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BAE], dx */
// L_fn_07488_000149:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_07488_000155;   /* ja 0x0155 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_07488_000155:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_07488_00015F;  /* jne 0x015F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_07488_00015F:;
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_075AA(cpu);                           /* call 0x0122 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x1); /* test word ds:[0x9A], 0x1 */
//     if (cc_e(cpu)) goto L_fn_07488_000175;   /* je 0x0175 */
//     mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
//     cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_07488_000175:;
//     mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x0)); /* mov word ds:[0x9AAF], 0x0 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x2); /* test word ds:[0x9A], 0x2 */
//     if (cc_e(cpu)) goto L_fn_07488_00018D;   /* je 0x018D */
//     mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
//     cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_07488_00018D:;
//     mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    REGS_AX = -0x18, REGS_BX = -0x16, REGS_CX = -0x14, REGS_DX = -0x12,
    SREGS_ES = -0x8,
    MOUSE_PRESENT = 0x7BAC
};

static void set_local(CPU *cpu, int off, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v);
}

static uint16_t local(CPU *cpu, int off)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off));
}

/* int86x(0x21, &regs, &regs, &sregs): push the four far/near words, call
 * fn_02A35, drop 0xE bytes. */
static void int86x_21(CPU *cpu)
{
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + SREGS_ES);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + REGS_AX);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    push16(cpu, cpu->ax);
    cpu->ax = 0x21;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    fn_02A35(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xE);
}

/* int86(0x33, &regs, &regs): call fn_02A04, drop 0xA bytes. */
static void int86_33(CPU *cpu)
{
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + REGS_AX);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    push16(cpu, cpu->ax);
    cpu->ax = 0x33;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    fn_02A04(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
}

static int is_zero(CPU *cpu, int off)
{
    flags_cmp16(cpu, local(cpu, off), 0);
    return zf(cpu);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void init_mouse(CPU *cpu)
{
    uint16_t present = 0;

    cpu->cs = SEG_0693;
    RECOMP_ENTER("init_mouse");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x18);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0693);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    /* Is there an int 33h handler at all? */
    set_local(cpu, REGS_AX, 0x3533);
    int86x_21(cpu);
    if (is_zero(cpu, SREGS_ES) && is_zero(cpu, REGS_BX))
        goto done;

    /* Reset; AX out 0 means no mouse. */
    set_local(cpu, REGS_AX, 0);
    int86_33(cpu);
    if (is_zero(cpu, REGS_AX))
        goto done;

    set_local(cpu, REGS_AX, 2);               /* hide cursor */
    int86_33(cpu);

    set_local(cpu, REGS_AX, 7);               /* x range 0..639 (320 px doubled) */
    set_local(cpu, REGS_CX, 0);
    set_local(cpu, REGS_DX, MOUSE_X_MAX);
    int86_33(cpu);

    set_local(cpu, REGS_AX, 8);               /* y range 0..199 */
    set_local(cpu, REGS_CX, 0);
    set_local(cpu, REGS_DX, SCREEN_BOTTOM);
    int86_33(cpu);

    set_local(cpu, REGS_AX, 4);               /* position: screen centre */
    set_local(cpu, REGS_CX, MOUSE_CX);
    set_local(cpu, REGS_DX, SCREEN_CY);
    int86_33(cpu);

    set_local(cpu, REGS_AX, 0x1A);            /* sensitivity */
    set_local(cpu, REGS_BX, 0x19);
    set_local(cpu, REGS_CX, 0x19);
    set_local(cpu, REGS_DX, 0x32);
    int86_33(cpu);

    present = 1;

done:
    mem_write16(cpu, cpu->ds, MOUSE_PRESENT, present);
    cpu->ax = mem_read16(cpu, cpu->ds, MOUSE_PRESENT);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_07488(CPU *cpu) { init_mouse(cpu); }
