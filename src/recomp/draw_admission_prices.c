/*
 * draw_admission_prices.c - cleaned body of fn_2197A (linear 0x2197A).
 *
 * Far, entry 202C:176E. No arguments. Frame of 0x1A bytes:
 *   ss:[bp-0xA]  far pointer a = fn_0BACC(0x145 + q)  (top-left record)
 *   ss:[bp-0xE]  far pointer b = fn_0BACC(0x149 + q)  (bottom-right record)
 *   ss:[bp-0x4]  w = b[+0x4] - a[+0x0] + 1
 *   ss:[bp-0x6]  h = b[+0x6] - a[+0x2] + 1
 *   ss:[bp-0x2]  y = a[+0x2] - 11
 *   ss:[bp-0x10] price = low word of ds:0xBFCB[q]
 *   ss:[bp-0x1A] char text[10]
 * SI (quarter q) and DI (x = a[+0x0] - 2) are saved.
 *
 * for q = 0 .. 3:
 *   fn_0FA1E(2, x, y, w, h, 0x9F)            (fill the box)
 *   sprintf(text, "$%d.%02d", price / 100, price % 100)
 *   fn_1101A(text, x + w / 2 - fn_10FD9(text, 2, y, 0xF9) / 2, ...)
 *   fn_0C33E(x, y, w, h)
 * ds:0xBFCB is the int32 admission price per quarter in cents (balance
 * survey 2c, traced); ds:0x654F is the format "$%d.%02d".
 * Callers: fn_2220C and fn_22A6D (recomp_012.c), plus dispatch 0x2197A.
 *
 * The name draw_admission_prices is inferred from behavior. fn_2197A is
 * a one-line shim.
 *
 * src/recomp/fn_2197A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
// Old lifted code, kept for review:
//
// void fn_2197A(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_2197A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2197A_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2197A_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2197A_000107;                  /* jmp 0x0107 */
// L_fn_2197A_000018:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF5)); /* add ax, 0xFFF5 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov ax, word ds:[bx+-0x4035] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x009E; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x00A5; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x654F);            /* mov ax, 0x654F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2197A_000107:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_ge(cpu)) goto L_fn_2197A_00010F;  /* jge 0x010F */
//     RECOMP_TICK(cpu);
//     goto L_fn_2197A_000018;                  /* jmp 0x0018 */
// L_fn_2197A_00010F:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x2197A. */
void draw_admission_prices(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_2197A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_202C);

    /* for q = 0 .. 3 (SI): one price box per quarter */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
        if (cc_ge(cpu))              /* jge 0x010F */
            break;
        RECOMP_TICK(cpu);

        /* box = records fn_0BACC(0x145 + q) .. fn_0BACC(0x149 + q) */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x145)); /* add ax, 0x145 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0BACC(cpu);                           /* call 0B29:083C */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x149)); /* add ax, 0x149 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0BACC(cpu);                           /* call 0B29:083C */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
        /* x = box.x0 - 2 (DI), y = box.y0 - 11 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF5)); /* add ax, 0xFFF5 */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
        /* fill the box: fn_0FA1E(2, x, y, w, h, 0x9F) */
        cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->di);                    /* push di */
        cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0FA1E(cpu);                           /* call 0F0B:096E */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
        /* text = sprintf("$%d.%02d", price / 100, price % 100),
        * price = low word of ds:0xBFCB[q] (cents) */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov ax, word ds:[bx+-0x4035] */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
        cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x009E; recomp_div0("idiv16"); } } /* idiv bx */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x00A5; recomp_div0("idiv16"); } } /* idiv bx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x654F);            /* mov ax, 0x654F */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_05BE8(cpu);                           /* call 0000:5BE8 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
        /* draw centred: x + w / 2 - text_width / 2 */
        cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10FD9(cpu);                           /* call 10AE:04F9 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1101A(cpu);                           /* call 10AE:053A */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
        /* fn_0C33E(x, y, w, h) */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0C33E(cpu);                           /* call 0B29:10AE */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                 /* retf */
}

/* 0x2197A: address shim for existing call sites. */
void fn_2197A(CPU *cpu) { draw_admission_prices(cpu); }
