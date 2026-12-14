/*
 * is_path_separator_test.c - checks the readability experiment in
 * src/recomp/examples/fn_04801_readable.c. That experiment drops the recomp
 * fidelity guarantees, so this only checks its plain return value, and it
 * also sweeps every word against the rule the verified fn_04801 implements.
 */
#include <stdint.h>
#include <stdio.h>

uint16_t is_path_separator_plain(uint16_t word);   /* the experiment's symbol, renamed from is_path_separator on 2026-12-14 */

static int failures;

static void expect(uint16_t word, uint16_t want)
{
    uint16_t got = is_path_separator_plain(word);
    if (got != want) {
        printf("is_path_separator_plain(0x%04X) = %u, want %u\n", word, got, want);
        failures++;
    }
}

int main(void)
{
    expect(0x5C, 1);    /* backslash */
    expect(0x2F, 1);    /* forward slash */
    expect('A', 0);     /* a normal letter */
    expect(0x0000, 0);
    expect(0xFFFF, 0);

    for (uint32_t w = 0; w <= 0xFFFF; w++)
        expect((uint16_t)w, (w == 0x5C || w == 0x2F) ? 1 : 0);

    if (failures) {
        printf("is_path_separator_plain: %d failure(s)\n", failures);
        return 1;
    }
    printf("is_path_separator_plain: ok, 5 named cases + 65536 words\n");
    return 0;
}
