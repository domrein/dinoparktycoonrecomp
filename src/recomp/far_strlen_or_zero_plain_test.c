/*
 * far_strlen_or_zero_plain_test.c - test for the readability experiment far_strlen_or_zero_plain in
 * src/recomp/examples/fn_05EE3_readable.c. Written before the experiment
 * (test first). It states the intended plain behavior only; fidelity to the
 * lifted code is fn_05EE3_test.c's job.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEM_BYTES (1024u * 1024u + 65536u)

uint16_t far_strlen_or_zero_plain(const uint8_t *mem, uint16_t seg, uint16_t off);

static uint8_t *mem;
static int failures, checks;

static uint32_t lin(uint16_t seg, uint16_t off) { return ((uint32_t)seg << 4) + off; }

static void put(uint16_t seg, uint16_t off, const char *s)
{
    size_t n = strlen(s);
    for (size_t i = 0; i <= n; i++)
        mem[lin(seg, (uint16_t)(off + i))] = (uint8_t)s[i];
}

static void expect(const char *what, uint16_t seg, uint16_t off, uint16_t want)
{
    uint16_t got = far_strlen_or_zero_plain(mem, seg, off);
    checks++;
    if (got != want) {
        printf("far_strlen_or_zero_plain(%04X:%04X) %s = %u, want %u\n", seg, off, what, got, want);
        failures++;
    }
}

int main(void)
{
    mem = malloc(MEM_BYTES);
    if (!mem) { perror("malloc"); return 1; }
    memset(mem, 'x', MEM_BYTES);        /* no 0 anywhere unless a test puts one */

    put(0x1234, 0x0010, "");          expect("empty string", 0x1234, 0x0010, 0);
    put(0x1234, 0x0020, "A");         expect("one letter", 0x1234, 0x0020, 1);
    put(0x1234, 0x0040, "DINOPARK");  expect("DINOPARK", 0x1234, 0x0040, 8);

    /* wraps from offset FFFF to 0000 inside the segment, not into the next
     * 64K of linear memory (which holds no 0) */
    put(0x2000, 0xFFFC, "WRAP");
    put(0x2000, 0x0000, "!!");
    expect("wraps in segment", 0x2000, 0xFFFC, 6);

    /* the longest length the scan can report */
    mem[lin(0x5000, 0xFFFE)] = 0;     expect("0 at index 65534", 0x5000, 0x0000, 65534);
    /* a 0 at index 65535 is past the 65535 bytes looked at */
    mem[lin(0x6000, 0xFFFF)] = 0;     expect("no 0 in 65535 bytes", 0x6000, 0x0000, 0xFFFE);

    /* null far pointer: 0, even though 0000:0000 holds no 0 */
    expect("null pointer", 0x0000, 0x0000, 0);
    /* segment 0 with a nonzero offset is not null */
    put(0x0000, 0x0010, "ABC");       expect("segment 0, offset 10", 0x0000, 0x0010, 3);
    /* offset 0 with a nonzero segment is not null */
    put(0x1000, 0x0000, "AB");        expect("offset 0, segment 1000", 0x1000, 0x0000, 2);

    /* every length 0..3000 starting near the end of a segment, so the longer
     * ones wrap */
    for (uint16_t len = 0; len <= 3000; len++) {
        for (uint16_t i = 0; i < len; i++)
            mem[lin(0x3000, (uint16_t)(0xF800 + i))] = 'a';
        mem[lin(0x3000, (uint16_t)(0xF800 + len))] = 0;
        expect("sweep", 0x3000, 0xF800, len);
    }

    free(mem);
    if (failures) {
        printf("far_strlen_or_zero_plain: %d failure(s)\n", failures);
        return 1;
    }
    printf("far_strlen_or_zero_plain: ok, %d checks\n", checks);
    return 0;
}
