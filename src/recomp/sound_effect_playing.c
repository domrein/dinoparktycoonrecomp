/*
 * sound_effect_playing.c - cleaned body of fn_09054 (linear 0x09054).
 *
 * Far (retf), entry 0862:0A34; also reached by near calls that push CS
 * and 0xFFFF. No arguments. Stack check.
 *
 * Returns in AX whether a sound effect is still playing:
 *   - if DG_SFX (byte ds:[0x3DEB], sound effects on/off) is 0, or the
 *     AIL driver word ds:[0x46E] is 0, AX = 0;
 *   - otherwise the AIL thunk ail_call_0689 (fn_002B5, "is anything
 *     playing?") is called and its result returned.
 * The callers fn_08FB5 and fn_09035 loop while this returns non-zero,
 * i.e. wait for the sound effect to finish.
 *
 * The name sound_effect_playing is inferred from behavior. fn_09054 is
 * a one-line shim.
 *
 * src/recomp/fn_09054_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "dgroup.h"

#define AIL_DRIVER_WORD 0x46E   /* non-zero when the sound driver is present */

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09054(CPU *cpu)
// {
//     cpu->cs = SEG_0862;
//     RECOMP_ENTER("fn_09054");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_09054_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_09054_00000B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_09054_00001B;   /* je 0x001B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_09054_00001E;  /* jne 0x001E */
// L_fn_09054_00001B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_09054_00001E:;
//     push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_002B5(cpu);                           /* call 0000:02B5 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void sound_effect_playing(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09054");
    stack_check(cpu, SEG_0862);

    /* AX = DG_SFX; with sound effects off, or no driver, nothing plays */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_SFX)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    int playing = 0;
    if (cc_ne(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AIL_DRIVER_WORD), 0x0); /* cmp word ds:[0x46E], 0x0 */
        playing = cc_ne(cpu);
    }
    if (playing) {
        /* Ask the AIL driver whether anything is playing */
        far_call(cpu, SEG_0862, fn_002B5); /* call 0000:02B5 */
    } else {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    }
    far_return(cpu);                         /* retf */
}

void fn_09054(CPU *cpu) { sound_effect_playing(cpu); }
