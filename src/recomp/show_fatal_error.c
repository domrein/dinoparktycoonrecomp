/*
 * show_fatal_error.c - cleaned body of fn_0EB32 (linear 0x0EB32).
 *
 * Far, entry 0D88:12B2 (cs 0D88 as in the lift). No direct call in the
 * lift: it is reached through the dispatch table.
 *
 * Argument [bp+6] error number (DI), masked to a byte and capped at 12.
 * Local [bp-0x3E] a 60-byte text buffer, [bp-2] the last key.
 *
 *   buf = fn_05E79(buf, ds:0x424E)              (copy the prefix)
 *   fn_05DCD(buf, far ds:[0x3F6B + n * 4])      (append message n)
 *   ds:[0x3F9F] = ss:buf (far pointer, used as line 0 below)
 *   if byte ds:[0x3DE6]: fn_0F57D(); fn_0FC7D(3, 0, 0xC7); fn_0F659()
 *   else: for i in 0..2: fn_0527D(ds:0x413E, far ds:[0x3F9F + i * 4])
 *   repeat key = fn_07BA2() until key != 0
 *   if key == 1: fn_0F4FE(ds:0x3FBC)
 *   fn_0FC7D(0, 0, 0xC7); fn_0FC7D(3, 0, 0xC7); fn_028C2(1); return 0.
 *
 * The name show_fatal_error is inferred from behavior (no symbols or debug info).
 * fn_0EB32 is a one-line shim.
 *
 * src/recomp/fn_0EB32_test.c runs a verbatim lifted copy beside this body.
 */
#include "screen.h"
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0EB32(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EB32");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x3E)); /* sub sp, 0x3E */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EB32_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EB32_000016:;
//     { uint16_t _r = cpu->di & 0xFF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xFF */
//     flags_cmp16(cpu, cpu->di, 0xC);          /* cmp di, 0xC */
//     if (cc_le(cpu)) goto L_fn_0EB32_000022;  /* jle 0x0022 */
//     cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
// L_fn_0EB32_000022:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x424E);            /* mov ax, 0x424E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3E)); /* lea ax, word ss:[bp+-0x3E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3F6D))); /* push word ds:[bx+0x3F6D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3F6B))); /* push word ds:[bx+0x3F6B] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3E)); /* lea ax, word ss:[bp+-0x3E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3E)); /* lea ax, word ss:[bp+-0x3E] */
//     mem_write16(cpu, cpu->ds, 0x3FA1, (uint16_t)(cpu->ss)); /* mov word ds:[0x3FA1], ss */
//     mem_write16(cpu, cpu->ds, 0x3F9F, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F9F], ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DE6), 0x0); /* cmp byte ds:[0x3DE6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0EB32_00007E;   /* je 0x007E */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F57D(cpu);                           /* call 0F0B:04CD */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FC7D(cpu);                           /* call 0F0B:0BCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F659(cpu);                           /* call 0F0B:05A9 */
//     goto L_fn_0EB32_0000A3;                  /* jmp 0x00A3 */
// L_fn_0EB32_00007E:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0EB32_00009E;                  /* jmp 0x009E */
// L_fn_0EB32_000082:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3FA1))); /* push word ds:[bx+0x3FA1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3F9F))); /* push word ds:[bx+0x3F9F] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x413E);            /* mov ax, 0x413E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0EB32_00009E:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0EB32_000082;   /* jl 0x0082 */
// L_fn_0EB32_0000A3:;
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_0EB32_0000A3;   /* je 0x00A3 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0EB32_0000B6;   /* je 0x00B6 */
//     goto L_fn_0EB32_0000C3;                  /* jmp 0x00C3 */
// L_fn_0EB32_0000B6:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FBC);            /* mov ax, 0x3FBC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0EB32_0000C3:;
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FC7D(cpu);                           /* call 0F0B:0BCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FC7D(cpu);                           /* call 0F0B:0BCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_028C2(cpu);                           /* call 0000:28C2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* fn_0FC7D(sel, 0, 0xC7) as the lift pushes it: AX = 0xC7, 0, then AL = sel. */
static void call_0FC7D(CPU *cpu, uint8_t sel)
{
    cpu->ax = SCREEN_BOTTOM;                                  /* screen: SCREEN_H - 1 (0xC7), last row */
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);                 /* xor ax, ax */
    push16(cpu, cpu->ax);
    cpu->al = sel;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_0FC7D);
    pop_args(cpu, 0x6);
}

/* push the far pointer at ds:[base + BX] (segment word first). */
static void push_far_ptr(CPU *cpu, uint16_t base)
{
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + base + 2)));
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + base)));
}

void show_fatal_error(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("show_fatal_error");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x3E);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, 0x6);                       /* error number */
    stack_check(cpu, SEG_0D88);

    cpu->di = and16(cpu, cpu->di, 0xFF);
    flags_cmp16(cpu, cpu->di, 0xC);
    if (!cc_le(cpu))
        cpu->di = 0xC;

    push16(cpu, cpu->ds);                           /* buf = prefix ds:0x424E */
    cpu->ax = 0x424E;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x3E);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_05E79);
    pop_args(cpu, 0x8);

    cpu->bx = cpu->di;                              /* append message n */
    cpu->cl = 0x2;
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
    push_far_ptr(cpu, 0x3F6B);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x3E);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_05DCD);
    pop_args(cpu, 0x8);

    cpu->ax = (uint16_t)(cpu->bp - 0x3E);           /* line 0 = buf */
    mem_write16(cpu, cpu->ds, 0x3FA1, cpu->ss);
    mem_write16(cpu, cpu->ds, 0x3F9F, cpu->ax);

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DE6), 0x0);
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_0D88, fn_0F57D);
        call_0FC7D(cpu, 0x3);
        far_call(cpu, SEG_0D88, fn_0F659);
    } else {
        cpu->si = logic16(cpu, 0);                  /* xor si, si */
        for (;;) {
            flags_cmp16(cpu, cpu->si, 0x3);
            if (!cc_l(cpu))
                break;
            cpu->bx = cpu->si;                      /* print line si */
            cpu->cl = 0x2;
            cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
            push_far_ptr(cpu, 0x3F9F);
            push16(cpu, cpu->ds);
            cpu->ax = 0x413E;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_0D88, fn_0527D);
            pop_args(cpu, 0x8);
            cpu->si = inc16(cpu, cpu->si);
        }
    }

    do {                                            /* wait for a key */
        far_call(cpu, SEG_0D88, fn_07BA2);
        set_bp16(cpu, -0x2, cpu->ax);
        cpu->ax = logic16(cpu, cpu->ax);            /* or ax, ax */
    } while (cc_e(cpu));
    flags_cmp16(cpu, cpu->ax, 0x1);
    if (cc_e(cpu)) {
        push16(cpu, cpu->ds);
        cpu->ax = 0x3FBC;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0D88, fn_0F4FE);
        pop_args(cpu, 0x4);
    }

    call_0FC7D(cpu, 0x0);
    call_0FC7D(cpu, 0x3);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_028C2);
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, 0);                      /* return 0 */
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0EB32(CPU *cpu) { show_fatal_error(cpu); }
