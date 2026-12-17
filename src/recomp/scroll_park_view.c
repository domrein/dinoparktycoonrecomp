/*
 * scroll_park_view.c - cleaned body of fn_2745B (linear 0x2745B).
 *
 * Far, entry 2619:12CB. Arguments: [bp+6] control id (SI), [bp+8] event
 * (DI). Returns 1 in AX.
 *
 *   event 1: id 6 -> speed ds:[0x6BBA] = -4, id 7 -> +4
 *   event 3: speed = 0; id 2 -> ds:[0x3C5C] = ds:[0xBE44]
 *   DG_SCROLL ds:[0x3DEE] += speed, clamped to 0..0x140 (signed)
 *   ds:[0x3C58] = DG_SCROLL; fn_17C46(id, event)
 *
 * The cmp / je chains on AX are written as switch statements: their flags
 * are overwritten by the add to DG_SCROLL before anything reads them, and
 * AX is reloaded from the speed. The lifted function also holds the next
 * routine after its retf (calls to fn_0BB0B, fn_0D885, fn_0F033, ...).
 * That code cannot run from this entry, so the cleaned body ends at the
 * retf.
 *
 * The name scroll_park_view is inferred from behavior (no symbols or debug info).
 * fn_2745B is a one-line shim.
 *
 * src/recomp/fn_2745B_test.c runs a verbatim lifted copy beside this body.
 */
#include "screen.h"
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_2745B(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2745B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2745B_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2745B_000016:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_2745B_00003D;   /* je 0x003D */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_2745B_000024;   /* je 0x0024 */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_000024:;
//     mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0x0)); /* mov word ds:[0x6BBA], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_2745B_000033;   /* je 0x0033 */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_000033:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_00003D:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_2745B_00004B;   /* je 0x004B */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_2745B_000053;   /* je 0x0053 */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_00004B:;
//     mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0xFFFC)); /* mov word ds:[0x6BBA], 0xFFFC */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_000053:;
//     mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0x4)); /* mov word ds:[0x6BBA], 0x4 */
//     goto L_fn_2745B_00005B;                  /* jmp 0x005B */
// L_fn_2745B_00005B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBA)); /* mov ax, word ds:[0x6BBA] */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), cpu->ax))); /* add word ds:[0x3DEE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_2745B_000071;  /* jge 0x0071 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     goto L_fn_2745B_00007F;                  /* jmp 0x007F */
// L_fn_2745B_000071:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_le(cpu)) goto L_fn_2745B_00007F;  /* jle 0x007F */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x140)); /* mov word ds:[0x3DEE], 0x140 */
// L_fn_2745B_00007F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17C46(cpu);                           /* call 13C5:3FF6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2745B_0000A1;   /* ja 0x00A1 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2745B_0000A1:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BBF);            /* mov ax, 0x6BBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2B)); /* mov word ds:[0x97E3], 0x2B */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3B)); /* mov word ds:[0x97EB], 0x3B */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF)); /* mov word ds:[0x97EF], 0xF */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void scroll_park_view(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("scroll_park_view");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, 0x6);                       /* control id */
    cpu->di = bp16(cpu, 0x8);                       /* event */
    stack_check(cpu, SEG_2619);

    switch (cpu->di) {
    case 0x1:                                       /* button pressed */
        cpu->ax = cpu->si;
        if (cpu->si == 0x6)
            mem_write16(cpu, cpu->ds, 0x6BBA, 0xFFFC);  /* scroll left 4 */
        else if (cpu->si == 0x7)
            mem_write16(cpu, cpu->ds, 0x6BBA, 0x4);     /* scroll right 4 */
        break;
    case 0x3:                                       /* button released */
        mem_write16(cpu, cpu->ds, 0x6BBA, 0x0);
        cpu->ax = cpu->si;
        if (cpu->si == 0x2) {
            cpu->ax = mem_read16(cpu, cpu->ds, 0xBE44);
            mem_write16(cpu, cpu->ds, 0x3C5C, cpu->ax);
        }
        break;
    default:
        cpu->ax = cpu->di;
        break;
    }

    cpu->ax = mem_read16(cpu, cpu->ds, 0x6BBA);
    mem_write16(cpu, cpu->ds, 0x3DEE, flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), cpu->ax));
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0);
    if (!cc_ge(cpu)) {
        mem_write16(cpu, cpu->ds, 0x3DEE, 0x0);     /* screen: DG_SCROLL min 0 */
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), SCROLL_MAX);   /* screen: scroll max 0x140 (WORLD_W - SCREEN_W) */
        if (!cc_le(cpu))
            mem_write16(cpu, cpu->ds, 0x3DEE, SCROLL_MAX);                /* screen: scroll max 0x140 (WORLD_W - SCREEN_W) */
    }
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3DEE);
    mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    far_call(cpu, SEG_2619, fn_17C46);
    pop_args(cpu, 0x4);
    cpu->ax = 0x1;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_2745B(CPU *cpu) { scroll_park_view(cpu); }
