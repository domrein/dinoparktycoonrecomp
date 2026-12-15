/*
 * fn_09626 (linear 0x09626). Mode X vertical line.
 *
 * Far call. The frame is the one dispatch_far pushed:
 *   sp+0  return IP, sp+2 return CS,
 *   sp+4  window, sp+6 x, sp+8 y0, sp+10 y1, sp+12 color.
 * DS, ES, SI, DI, and BP stay. The caller drops the ten argument bytes.
 * cs:[0x2C] is the plane stride. cs:[0x2E] is the window-segment table,
 * indexed by the window word. cs:[0xA] receives the low half of
 * top * stride. A product whose high half is exactly 1 uses the next
 * 64K of that window, which is what the lift did.
 *
 * Deviations from the lifted body are in docs/examples/fn_09626.md.
 * A negative top is clipped, and a zero-length span draws nothing.
 */
#include "vline.h"
#include "gen/recomp_all.h"

void fn_09626(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09626");

    uint16_t sp = cpu->sp;
    uint16_t ip = mem_read16(cpu, cpu->ss, sp);
    uint16_t ret_cs = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 2));
    uint16_t window_id = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t x = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6));
    int16_t y0 = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8));
    int16_t y1 = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10));
    uint8_t color = mem_read8(cpu, cpu->ss, (uint16_t)(sp + 12));

    int16_t top = 0;
    int count = vline_span(y0, y1, &top);

    /* All planes, then graphics mode with the write-mode bits cleared. */
    port_out16(cpu, 0x3C4, 0x0F02);
    port_out8(cpu, 0x3CE, 0x05);
    port_out8(cpu, 0x3CF, (uint8_t)(port_in8(cpu, 0x3CF) & 0xFC));

    uint16_t pitch = mem_read16(cpu, SEG_091D, 0x2C);
    uint32_t row = (uint32_t)(uint16_t)top * (uint32_t)pitch;
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)row);

    uint16_t slot = (uint16_t)(window_id << 1);
    uint16_t seg = mem_read16(cpu, SEG_091D, (uint16_t)(slot + 0x2E));
    if ((row >> 16) == 1)
        seg = (uint16_t)(seg + 0x1000);

    uint16_t di = (uint16_t)((x >> 2) + (uint16_t)row);
    /* Map mask: plane (x & 3), index 2. 0x0102, 0x0202, 0x0402, 0x0802. */
    port_out16(cpu, 0x3C4, (uint16_t)((0x0100u << (x & 3)) | 0x0002u));

    for (int n = 0; n < count; n++) {
        mem_write8(cpu, seg, di, color);
        di = (uint16_t)(di + pitch);
        RECOMP_TICK(cpu);
        /* The original `add di, bx` set ZF, and loopnz stopped when the
         * offset wrapped to 0. */
        if (di == 0)
            break;
    }

    port_out16(cpu, 0x3C4, 0x0F02);

    cpu->sp = (uint16_t)(sp + 4);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, ret_cs, ip);
}
