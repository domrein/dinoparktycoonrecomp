/*
 * play_sound_effect.c - cleaned body of fn_08FB5 (linear 0x08FB5).
 *
 * Far. Entry 0862:0995 (linear 0x08FB5). One argument [bp+6], a sound
 * number.
 *
 * When DG_SFX_HW (byte ds:[0x3DEC]) is non-zero and the word ds:[0x46E]
 * is non-zero, numbers 0x3C..0x44 (signed) become 0x3B, and fn_0037E is
 * called with the number (far, one word, caller pops). Otherwise nothing
 * happens.
 *
 * Exit: AX is the DG_SFX_HW byte (zero-extended) when nothing was called,
 * else whatever fn_0037E returned. Flags: from or ax, ax (hardware byte
 * 0), cmp word ds:[0x46E], 0 (driver word 0) or add sp, 2 (after the
 * call). SI and BP popped.
 *
 * The lifted body continued past its retf into the bytes of the next
 * entry points (0x08FF0, 0x09035, 0x09054). Those are reached only
 * through their own dispatch entries and have their own lifted bodies,
 * and nothing in this body jumps there, so the cleaned body stops at the
 * retf (playbook section 4, case b).
 *
 * Widescreen: no screen constant. The mode 13h set that the survey put
 * in this body (old line 3300) belongs to fn_09078 since the gen split;
 * it is not in the current body.
 *
 * The name play_sound_effect is inferred from behavior (no symbols or debug info).
 * fn_08FB5 is a one-line shim.
 *
 * src/recomp/fn_08FB5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_08FB5(CPU *cpu)
// {
//     cpu->cs = SEG_0862;
//     RECOMP_ENTER("fn_08FB5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_08FB5_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_08FB5_000012:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEC)); /* mov al, byte ds:[0x3DEC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
//     flags_cmp16(cpu, cpu->si, 0x3C);         /* cmp si, 0x3C */
//     if (cc_l(cpu)) goto L_fn_08FB5_00002F;   /* jl 0x002F */
//     flags_cmp16(cpu, cpu->si, 0x44);         /* cmp si, 0x44 */
//     if (cc_g(cpu)) goto L_fn_08FB5_00002F;   /* jg 0x002F */
//     cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
// L_fn_08FB5_00002F:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0037E(cpu);                           /* call 0000:037E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_08FB5_000038:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_08FB5_000046;   /* ja 0x0046 */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_08FB5_000046:;
//     push16(cpu, SEG_0862);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_08F75(cpu);                           /* call 0xFFC0 */
//     push16(cpu, SEG_0862);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_086CC(cpu);                           /* call 0xF717 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
//     if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_00690(cpu);                           /* call 0000:0690 */
// L_fn_08FB5_000061:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
//     cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0862);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_08FB5(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_004C9(cpu);                           /* call 0000:04C9 */
// L_fn_08FB5_00007F:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_08FB5_00008B;   /* ja 0x008B */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_08FB5_00008B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_08FB5_000095:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0862);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_09054(cpu);                           /* call 0x009F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_08FB5_0000AA;   /* ja 0x00AA */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_08FB5_0000AA:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_08FB5_0000BA;   /* je 0x00BA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_08FB5_0000BD;  /* jne 0x00BD */
// L_fn_08FB5_0000BA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_08FB5_0000BD:;
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_002B5(cpu);                           /* call 0000:02B5 */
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

void play_sound_effect(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("play_sound_effect");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));       /* sound number */
    stack_check(cpu, SEG_0862);

    cpu->ax = mem_read8(cpu, cpu->ds, DG_SFX_HW);
    flags_logic16(cpu, cpu->ax);
    if (cpu->ax != 0) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0);
        if (mem_read16(cpu, cpu->ds, 0x46E) != 0) {
            if ((int16_t)cpu->si >= 0x3C && (int16_t)cpu->si <= 0x44)
                cpu->si = 0x3B;
            push16(cpu, cpu->si);
            push16(cpu, SEG_0862);
            push16(cpu, 0xFFFF);
            fn_0037E(cpu);
            cpu->sp = flags_add16(cpu, cpu->sp, 2);
        }
    }

    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_08FB5(CPU *cpu) { play_sound_effect(cpu); }
