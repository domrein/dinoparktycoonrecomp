#include "longmath.h"
#include "cpu.h"
#include <stdint.h>

uint32_t lmul_u32(uint32_t a, uint32_t b)
{
    return a * b;
}

/* DX:AX * CX:BX -> DX:AX. BX, CX, and SI stay. ret_bytes is 4 (retf) or 2 (ret). */
static void multiply(struct CPU *cpu, int ret_bytes)
{
    uint32_t a = ((uint32_t)cpu->dx << 16) | cpu->ax;
    uint32_t b = ((uint32_t)cpu->cx << 16) | cpu->bx;
    uint32_t r = lmul_u32(a, b);
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->sp = (uint16_t)(cpu->sp + ret_bytes);
}

void fn_0163F(struct CPU *cpu) { multiply(cpu, 4); }
void fn_01AE8(struct CPU *cpu) { multiply(cpu, 2); }

static uint32_t divide(uint32_t a, uint32_t b, int is_unsigned, int want_remainder)
{
    if (b == 0) return 0;
    if (is_unsigned)
        return want_remainder ? (a % b) : (a / b);

    int32_t sa = (int32_t)a, sb = (int32_t)b;
    /* INT32_MIN / -1 does not fit in a signed 32-bit result. The lifted
     * shift loop leaves the bit pattern 0x80000000 (negating it is a no-op
     * and both signs cancel). This returns 0. No caller builds that pair.
     * See docs/examples/longmath.md. */
    if (sa == INT32_MIN && sb == -1)
        return 0;
    int32_t r = want_remainder ? (sa % sb) : (sa / sb);
    return (uint32_t)r;
}

void ldiv_frame(struct CPU *cpu, int is_unsigned, int want_remainder)
{
    uint16_t sp = cpu->sp;
    uint32_t a = (uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4)) |
                 ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6)) << 16);
    uint32_t b = (uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8)) |
                 ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10)) << 16);
    uint32_t r = divide(a, b, is_unsigned, want_remainder);
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->sp = (uint16_t)(sp + 12); /* retf 8 */
}

void fn_0172F(struct CPU *cpu) { ldiv_frame(cpu, 0, 0); }
void fn_01736(struct CPU *cpu) { ldiv_frame(cpu, 1, 0); }
void fn_0173E(struct CPU *cpu) { ldiv_frame(cpu, 0, 1); }
