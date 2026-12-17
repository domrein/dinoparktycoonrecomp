/*
 * animate_image_drop.c - cleaned body of fn_18C96 (linear 0x18C96).
 *
 * Far. Entry 17E5:0E46 (linear 0x18C96). No arguments. Names are
 * inferred.
 *
 * floor = 200 - height, height = byte +2 of the image header at far
 * ds:[0x97F9] (kept in [bp-2]); y = ds:[0xBA4E], speed = ds:[0x5850].
 * - y < floor (signed): DI = 0; y += speed; speed + 1; when y is no
 *   longer below the floor, y = floor, speed = 0 and fn_08AB8(far
 *   ds:[0xBA98]) (a sound, inferred).
 * - otherwise: DI = 1; ds:[0xBB42] - 1, and at 0 ds:[0x3C5C] = 0xE.
 * Then fn_0C392(DI, 3, ds:[0xBA4C], y, 0) (byte 3 pushed as mov al, 3;
 * push ax after xor ax, ax).
 *
 * Exit: flags from add sp, 0xA; DI, SI, BP popped.
 *
 * The bytes after the retf are fn_18D26 and place_centered_text
 * (fn_18E2B), each with its own dispatch entry, so the cleaned body stops
 * at the retf (playbook section 4, case b). The survey's 0x140 hit is in
 * fn_18E2B.
 *
 * Widescreen: 0xC8 is the screen height (200), the floor, named
 * SCREEN_H_200.
 *
 * The name animate_image_drop is inferred from behavior (no symbols or debug info).
 * fn_18C96 is a one-line shim.
 *
 * src/recomp/fn_18C96_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18C96(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18C96");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18C96_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18C96_000013:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* sub ax, word ss:[bp+-0x2] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E), cpu->si); /* cmp word ds:[0xBA4E], si */
//     if (cc_ge(cpu)) goto L_fn_18C96_00005F;  /* jge 0x005F */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E), cpu->ax))); /* add word ds:[0xBA4E], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5850] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E), cpu->si); /* cmp word ds:[0xBA4E], si */
//     if (cc_l(cpu)) goto L_fn_18C96_000073;   /* jl 0x0073 */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(cpu->si)); /* mov word ds:[0xBA4E], si */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x0)); /* mov word ds:[0x5850], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_18C96_000073;                  /* jmp 0x0073 */
//     goto L_fn_18C96_000073;                  /* jmp 0x0073 */
// L_fn_18C96_00005F:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB42] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x0); /* cmp word ds:[0xBB42], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_18C96_000073;  /* jne 0x0073 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xE)); /* mov word ds:[0x3C5C], 0xE */
// L_fn_18C96_000073:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18C96_00009B;   /* ja 0x009B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18C96_00009B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5751);            /* mov ax, 0x5751 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xE46)); /* mov word ds:[0x97E3], 0xE46 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xE13)); /* mov word ds:[0x97EB], 0xE13 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xDDB)); /* mov word ds:[0x97EF], 0xDDB */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x575D);            /* mov ax, 0x575D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5769);            /* mov ax, 0x5769 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18C96_0001A0;   /* ja 0x01A0 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18C96_0001A0:;
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x168)); /* mov word ds:[0xBB42], 0x168 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE54], ax */
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x32)); /* mov word ds:[0xBE52], 0x32 */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0xFFFF)); /* mov word ds:[0xBE58], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0x0)); /* mov word ds:[0xBE4E], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

/* Screen constant (step 3 routes it through screen.h). */
#define SCREEN_H_200 SCREEN_H /* screen height 200: the image rests at 200 - height */

#define DROP_Y     0xBA4E   /* word: image y (inferred) */
#define DROP_X     0xBA4C   /* word: image x (inferred) */
#define DROP_SPEED 0x5850   /* word: fall speed (inferred) */
#define L_HEIGHT   0x2      /* [bp-2] image height */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_17E5);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

void animate_image_drop(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("animate_image_drop");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x2);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_17E5);

    cpu->bx = dsw(cpu, 0x97F9);
    cpu->es = dsw(cpu, 0x97FB);
    cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - L_HEIGHT), cpu->ax);
    cpu->ax = (uint16_t)(SCREEN_H_200 - mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - L_HEIGHT)));
    cpu->si = cpu->ax;                                   /* floor */

    if ((int16_t)dsw(cpu, DROP_Y) < (int16_t)cpu->si) {
        cpu->di = 0;
        cpu->ax = dsw(cpu, DROP_SPEED);
        set_ds(cpu, DROP_Y, (uint16_t)(dsw(cpu, DROP_Y) + cpu->ax));
        set_ds(cpu, DROP_SPEED, (uint16_t)(dsw(cpu, DROP_SPEED) + 1));
        if (!((int16_t)dsw(cpu, DROP_Y) < (int16_t)cpu->si)) {
            set_ds(cpu, DROP_Y, cpu->si);
            set_ds(cpu, DROP_SPEED, 0);
            push16(cpu, dsw(cpu, 0xBA9A));
            push16(cpu, dsw(cpu, 0xBA98));
            far_call(cpu, fn_08AB8);
            cpu->sp = flags_add16(cpu, cpu->sp, 4);
        }
    } else {
        cpu->di = 1;
        set_ds(cpu, 0xBB42, (uint16_t)(dsw(cpu, 0xBB42) - 1));
        if (dsw(cpu, 0xBB42) == 0)
            set_ds(cpu, 0x3C5C, 0xE);
    }

    /* fn_0C392(DI, 3, x, y, 0) */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, DROP_Y));
    push16(cpu, dsw(cpu, DROP_X));
    cpu->al = 3;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->di);
    far_call(cpu, fn_0C392);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_18C96(CPU *cpu) { animate_image_drop(cpu); }
