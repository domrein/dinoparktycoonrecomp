/*
 * wait_sound_effect_done.c - cleaned body of fn_09035 (linear 0x09035).
 *
 * Far, entry 0862:0A15; reached by near calls that push CS and 0xFFFF.
 * No arguments. Stack check.
 *
 * Waits until the current sound effect has finished:
 *   - if DG_SFX (byte ds:[0x3DEB], sound effects on/off) is 0, return;
 *   - otherwise call sound_effect_playing (fn_09054) until it returns 0.
 * Callers: fn_08DB7 and fn_08F75, which then release the loaded sound
 * handles.
 *
 * The name wait_sound_effect_done is inferred from behavior. fn_09035
 * is a one-line shim.
 *
 * src/recomp/fn_09035_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "dgroup.h"


// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09035(CPU *cpu)
// {
//     cpu->cs = SEG_0862;
//     RECOMP_ENTER("fn_09035");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_09035_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_09035_00000B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_09035_000015:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0862);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_09054(cpu);                           /* call 0x001F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void wait_sound_effect_done(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09035");
    stack_check(cpu, SEG_0862);

    /* Sound effects off: nothing to wait for */
    cpu->al = mem_read8(cpu, cpu->ds, DG_SFX); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) {                        /* jne 0x0015 */
        /* Poll until sound_effect_playing() returns 0 */
        do {
            /* nop */                        /* nop */
            push16(cpu, SEG_0862);           /* push cs */
            near_call(cpu, sound_effect_playing); /* call 0x001F */
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            RECOMP_TICK(cpu);
        } while (cc_ne(cpu));                /* jne 0x0015 */
    }
    far_return(cpu);                         /* retf */
}

void fn_09035(CPU *cpu) { wait_sound_effect_done(cpu); }
