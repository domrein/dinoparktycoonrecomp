/*
 * handle_scroll_view_event.c - cleaned body of fn_17AA6 (linear 0x17AA6).
 *
 * Far. Entry 13C5:3DF6 (linear 0x17AA6). Arguments [bp+6] id (SI) and
 * [bp+8] event type (DI). Names are inferred.
 *
 * 1. fn_0B099(320) (row stride = screen width).
 * 2. type 3 (the lift tests type != 1 first, which type 3 implies):
 *    - id >= 1000 (signed): ds:[0x4530] = ds:[0x3DEE];
 *      fn_271F1(ds:[(id << 6) - 0x5406]) (CL = 6 as the shift count).
 *    - id 2: ds:[0x4530] = ds:[0x3DEE], mode ds:[0x3C5C] = 1.
 *    - id 100: mode = 0xA.
 * 3. fn_17C46(id, type) (push cs; near call).
 * 4. mode != 0xFFFF: fn_2F28C(far ds:[0xA494]), fn_2F28C(far ds:[0xA5F2])
 *    (buffer frees, inferred).
 *
 * Exit: AX = 1; flags from add sp, 4 or the mode compare (kept as
 * helpers). DI, SI, BP popped.
 *
 * The bytes after the retf are fn_17B50, with its own dispatch entry, so
 * the cleaned body stops at the retf (playbook section 4, case b). The
 * survey's second 0x140 hit (argument to fn_09429) is in fn_17B50.
 *
 * Widescreen: 0x140 is the screen width (320) passed as the row stride,
 * named SCREEN_W_320.
 *
 * The name handle_scroll_view_event is inferred from behavior (no symbols or debug info).
 * fn_17AA6 is a one-line shim.
 *
 * src/recomp/fn_17AA6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17AA6(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17AA6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17AA6_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17AA6_000016:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
//     if (cc_e(cpu)) goto L_fn_17AA6_000070;   /* je 0x0070 */
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_17AA6_000070;  /* jne 0x0070 */
//     flags_cmp16(cpu, cpu->si, 0x3E8);        /* cmp si, 0x3E8 */
//     if (cc_l(cpu)) goto L_fn_17AA6_00004C;   /* jl 0x004C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5406))); /* push word ds:[bx+-0x5406] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_271F1(cpu);                           /* call 2619:1061 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_17AA6_000070;                  /* jmp 0x0070 */
// L_fn_17AA6_00004C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_17AA6_00005A;   /* je 0x005A */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_17AA6_000068;   /* je 0x0068 */
//     goto L_fn_17AA6_000070;                  /* jmp 0x0070 */
// L_fn_17AA6_00005A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_17AA6_000070;                  /* jmp 0x0070 */
// L_fn_17AA6_000068:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xA)); /* mov word ds:[0x3C5C], 0xA */
//     goto L_fn_17AA6_000070;                  /* jmp 0x0070 */
// L_fn_17AA6_000070:;
//     goto L_fn_17AA6_000072;                  /* jmp 0x0072 */
// L_fn_17AA6_000072:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17C46(cpu);                           /* call 0x01A0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_17AA6_0000A3;   /* je 0x00A3 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA496)); /* push word ds:[0xA496] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA494)); /* push word ds:[0xA494] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA5F4)); /* push word ds:[0xA5F4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA5F2)); /* push word ds:[0xA5F2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_17AA6_0000A3:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17AA6_0000B6;   /* ja 0x00B6 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17AA6_0000B6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     mem_write16(cpu, cpu->ds, 0xA4D2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4D2], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5653);            /* mov ax, 0x5653 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09429(cpu);                           /* call 091D:0259 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x13C5)); /* mov word ds:[0x97E5], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x81A)); /* mov word ds:[0x97E3], 0x81A */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x13C5)); /* mov word ds:[0x97ED], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3E56)); /* mov word ds:[0x97EB], 0x3E56 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x13C5)); /* mov word ds:[0x97F1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x3D01)); /* mov word ds:[0x97EF], 0x3D01 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x13C5)); /* mov word ds:[0x97F5], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x3DC7)); /* mov word ds:[0x97F3], 0x3DC7 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x565C);            /* mov ax, 0x565C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5666);            /* mov ax, 0x5666 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5671);            /* mov ax, 0x5671 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_17AA6_000188;                  /* jmp 0x0188 */
// L_fn_17AA6_00017F:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17198(cpu);                           /* call 0xF6F2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_17AA6_000188:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17AA6_00017F;   /* jl 0x017F */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA4D2)); /* push word ds:[0xA4D2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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
#define SCREEN_W_320 SCREEN_W /* screen width 320, passed to fn_0B099 as the row stride */

#define MODE      0x3C5C     /* word: screen mode request, 0xFFFF = none (inferred) */
#define EV_CLICK  3          /* event type handled here (inferred) */
#define ID_ITEMS  0x3E8      /* ids from 1000 index the 64-byte table at ds:0xABFA */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

void handle_scroll_view_event(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("handle_scroll_view_event");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));   /* id */
    cpu->di = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));   /* event type */
    stack_check(cpu, SEG_13C5);

    cpu->ax = SCREEN_W_320;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B099);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);

    if (cpu->di == EV_CLICK) {                 /* lift: di != 1 && di == 3 */
        if ((int16_t)cpu->si >= ID_ITEMS) {
            cpu->ax = dsw(cpu, 0x3DEE);
            set_ds(cpu, 0x4530, cpu->ax);
            cpu->cl = 6;
            cpu->bx = (uint16_t)(cpu->si << 6);
            push16(cpu, dsw(cpu, (uint16_t)(cpu->bx - 0x5406)));
            far_call(cpu, fn_271F1);
            cpu->sp = flags_add16(cpu, cpu->sp, 2);
        } else {
            cpu->ax = cpu->si;
            if (cpu->ax == 2) {
                cpu->ax = dsw(cpu, 0x3DEE);
                set_ds(cpu, 0x4530, cpu->ax);
                set_ds(cpu, MODE, 1);
            } else if (cpu->ax == 0x64) {
                set_ds(cpu, MODE, 0xA);
            }
        }
    }

    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    push16(cpu, SEG_13C5);                     /* push cs; near call */
    push16(cpu, 0xFFFF);
    fn_17C46(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);

    flags_cmp16(cpu, dsw(cpu, MODE), 0xFFFF);  /* flags reach the exit */
    if (dsw(cpu, MODE) != 0xFFFF) {
        push16(cpu, dsw(cpu, 0xA496));
        push16(cpu, dsw(cpu, 0xA494));
        far_call(cpu, fn_2F28C);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
        push16(cpu, dsw(cpu, 0xA5F4));
        push16(cpu, dsw(cpu, 0xA5F2));
        far_call(cpu, fn_2F28C);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
    }

    cpu->ax = 1;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_17AA6(CPU *cpu) { handle_scroll_view_event(cpu); }
