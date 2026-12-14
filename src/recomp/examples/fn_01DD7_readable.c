/*
 * fn_01DD7_readable.c - READABILITY EXPERIMENT, not behavior-preserving.
 *
 * Plain-C reading of fn_01DD7 (linear 0x01DD7), whose verified form is
 * near_strlen (the verified form, in src/recomp/near_strlen.c): count the bytes
 * before the first 0 in the string at seg:off.
 *
 * It keeps what a caller of the plain value needs: the offset wraps inside
 * the segment, at most 65535 bytes are looked at, and with no 0 among them
 * the result is 0xFFFE, as in the original. It drops the recomp fidelity
 * guarantees: no registers (the original returns in CX and leaves
 * other registers changed), no flags, no stack effects, no direction flag
 * (it always walks forward, as the original does with DF clear), and it reads the flat
 * memory array directly rather than through the VGA memory hook. It cannot
 * stand in for fn_01DD7 in the dispatch table. Not linked into the game.
 *
 * The name near_strlen_plain is inferred from the function's observed behavior,
 * not from any symbol or debug info.
 */
#include <stdint.h>

uint16_t near_strlen_plain(const uint8_t *mem, uint16_t seg, uint16_t off)
{
    for (uint16_t n = 0; n < 0xFFFF; n++)
        if (mem[((uint32_t)seg << 4) + (uint16_t)(off + n)] == 0)
            return n;
    return 0xFFFE;                      /* no 0 in the 65535 bytes looked at */
}
