#include "vline.h"
#include <stdio.h>

static int g_fail;

static void expect(const char *what, int16_t y0, int16_t y1, int16_t top, int count)
{
    int16_t got_top = -999;
    int got = vline_span(y0, y1, &got_top);
    if (got == count && got_top == top)
        return;
    fprintf(stderr, "%s: y %d..%d -> top %d count %d, wanted top %d count %d\n",
            what, y0, y1, got_top, got, top, count);
    g_fail++;
}

int main(void)
{
    /* A dialog that sits fully on screen. Original height 0x82, top 55:
     * the frame runs from y-11 = 44 to y+height-2 = 183, and the last
     * row belongs to the horizontal rule. */
    expect("on-screen frame", 44, 183, 44, 139);
    expect("reversed", 183, 44, 44, 139);

    /* Escape menu: height 0xB4, center 0x5F, so the client top is y = 5
     * and the frame starts at 5-11 = -6. Unsigned, 0xFFFA - 0xB7 is
     * 65347 rows. Signed, the six rows above the screen are dropped. */
    expect("escape menu", -6, 183, 0, 183);
    expect("escape menu reversed", 183, -6, 0, 183);

    expect("one pixel", 10, 11, 10, 1);
    expect("empty", 10, 10, 10, 0);
    expect("entirely above", -20, -5, 0, 0);
    expect("touches row 0", -4, 1, 0, 1);

    if (g_fail) {
        fprintf(stderr, "%d vline span checks failed\n", g_fail);
        return 1;
    }
    printf("vline span ok\n");
    return 0;
}
