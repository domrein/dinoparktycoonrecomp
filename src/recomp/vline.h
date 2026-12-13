/*
 * Mode X vertical line, the routine installed at ds:0xA254 (linear 0x09626).
 *
 * The lifted body compared the two Y values unsigned. A dialog whose frame
 * starts above the screen passes Y = -6 (0xFFFA). Unsigned, that is the
 * bottom of the span, and the line runs for about 65,000 rows. With a plane
 * stride of 80 the walk wraps, and the column comes back every 64 screen
 * pixels — the full-height rules through the Escape menu.
 *
 * Rows are signed. A negative top is dropped. The count is still the
 * original one: y_hi - y_lo, exclusive of the lower end, which is what
 * `loopnz` drew. A zero-length span draws nothing; the lift treated CX = 0
 * as 65,536 because `loopnz` decrements before it tests.
 */
#ifndef DINO_VLINE_H
#define DINO_VLINE_H

#include <stdint.h>

static inline int vline_span(int16_t y0, int16_t y1, int16_t *top)
{
    if (y0 > y1) {
        int16_t t = y0;
        y0 = y1;
        y1 = t;
    }
    int count = (int)y1 - (int)y0;
    if (y0 < 0) {
        count += y0;
        y0 = 0;
    }
    if (count < 0)
        count = 0;
    *top = y0;
    return count;
}

#endif
