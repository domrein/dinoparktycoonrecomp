/*
 * fn_017DD_readable.c - READABILITY EXPERIMENT, not behavior-preserving.
 *
 * Plain-C reading of fn_017DD (linear 0x017DD), whose verified form is
 * long_shr in src/recomp/long_shr.c: shift a 32-bit value right (logically,
 * zeros in from the top) by count.
 *
 * It keeps the value the original leaves in DX:AX for every count 0..255,
 * including the quirk for counts of 48 and up (the high word's shift count is
 * masked to 5 bits, so count 48 gives value >> 16 again). It drops the recomp
 * fidelity guarantees: no BX or CL side effects, no flags, no far return. It
 * cannot stand in for fn_017DD in the dispatch table. Not linked into the game.
 *
 * The name long_shr_plain is inferred from the function's observed behavior,
 * not from any symbol or debug info.
 */
#include <stdint.h>

uint32_t long_shr_plain(uint32_t value, uint8_t count)
{
    if (count < 16)
        return value >> count;
    uint8_t high_shift = (uint8_t)((count - 16) & 0x1F);   /* the CPU masks shift counts to 5 bits */
    return high_shift >= 16 ? 0 : (value >> 16) >> high_shift;
}
