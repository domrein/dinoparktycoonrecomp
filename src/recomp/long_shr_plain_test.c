/*
 * long_shr_plain_test.c - test for the readability experiment long_shr_plain
 * in src/recomp/examples/fn_017DD_readable.c. Written before the experiment
 * (test first). It states the intended plain behavior only; fidelity to the
 * lifted code is fn_017DD_test.c's job.
 */
#include <stdint.h>
#include <stdio.h>

uint32_t long_shr_plain(uint32_t value, uint8_t count);

static int failures, checks;

static void expect(uint32_t value, uint8_t count, uint32_t want)
{
    uint32_t got = long_shr_plain(value, count);
    checks++;
    if (got != want) {
        printf("long_shr_plain(0x%08X, %u) = 0x%08X, want 0x%08X\n", value, count, got, want);
        failures++;
    }
}

/* The original's value, stated another way: the effective count is the
 * count below 16, and 16 + ((count - 16) mod 32) from 16 up; 32 or more
 * shifts everything out. */
static uint32_t reference(uint32_t value, unsigned count)
{
    unsigned eff = count < 16 ? count : 16 + ((count - 16) % 32);
    return eff >= 32 ? 0 : (uint32_t)((uint64_t)value >> eff);
}

int main(void)
{
    expect(0x12345678u, 0, 0x12345678u);
    expect(0x12345678u, 4, 0x01234567u);
    expect(0x12345678u, 16, 0x00001234u);
    expect(0x12345678u, 20, 0x00000123u);
    expect(0x80000000u, 31, 1);
    expect(0xFFFFFFFFu, 1, 0x7FFFFFFFu);     /* logical: zeros come in */
    expect(0x12345678u, 32, 0);
    expect(0x12345678u, 47, 0);
    expect(0x12345678u, 48, 0x00001234u);    /* the 5-bit mask quirk */
    expect(0x12345678u, 255, 0);             /* 255 - 16 = 239, & 31 = 15 */
    expect(0xFFFF0000u, 255, 1);

    uint32_t rng = 0xC0FFEEu;
    for (unsigned count = 0; count < 256; count++)
        for (int i = 0; i < 4096; i++) {
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
            expect(rng, (uint8_t)count, reference(rng, count));
        }

    if (failures) {
        printf("long_shr_plain: %d failure(s)\n", failures);
        return 1;
    }
    printf("long_shr_plain: ok, %d checks\n", checks);
    return 0;
}
