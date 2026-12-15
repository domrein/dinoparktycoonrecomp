/*
 * Fidelity test for fn_01DB5. The lifted body is copied verbatim as
 * lifted_fn_01DB5. Harness compares the full CPU and the whole memory
 * image. The routine makes no calls.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED store_hex_digit

static void lifted_fn_01DB5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DB5");
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x90)); /* add al, 0x90 */
    bcd_daa(cpu);                            /* daa */
    cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x40, 8)); /* adc al, 0x40 */
    bcd_daa(cpu);                            /* daa */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->sp += 2; return;                    /* ret */
}

static void one_case(uint8_t al, uint8_t ah, uint16_t es, uint16_t ss, uint16_t di,
                     uint16_t sp, uint16_t flags, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    const char *hex = "0123456789ABCDEF";
    uint16_t entry_di;
    uint16_t entry_sp;
    CPU after;

    c.ax = (uint16_t)(al | ((uint16_t)ah << 8));
    c.es = es;
    c.ss = ss;
    c.di = di;
    c.sp = sp;
    c.flags = (uint16_t)((flags | 0x0002) & ~(FLAG_TF | FLAG_IF));
    c.dir = (c.flags & FLAG_DF) ? 1 : 0;
    fid_near_frame(&c, NULL, 0, ret_ip);
    entry_di = c.di;
    entry_sp = c.sp;
    fid_run(lifted_fn_01DB5, CLEANED, &c);

    after = c;
    after.mem = fid_mem[0];
    lifted_fn_01DB5(&after);
    if (after.ah != ah)
        fid_fail("ah");
    if (after.sp != (uint16_t)(entry_sp + 2))
        fid_fail("sp");
    if (after.di != (uint16_t)(entry_di + (df(&after) ? -1 : 1)))
        fid_fail("di");
    if (fid_mem[0][seg_off(es, entry_di)] != after.al)
        fid_fail("store");
    if (al < 16 && after.al != (uint8_t)hex[al])
        fid_fail("digit");
}

int main(void)
{
    int al;
    int df_bit;

    fid_init(0x01DB5);
    for (al = 0; al < 256; al++) {
        for (df_bit = 0; df_bit < 2; df_bit++) {
            one_case((uint8_t)al, 0xA5, 0x1000, 0x3000, 0x20, 0x8000,
                     df_bit ? FLAG_DF : 0, 0xFFFF);
        }
    }
    for (al = 0; al < 16; al += 5) {
        one_case((uint8_t)al, 0xA5, 0x1000, 0x3000, 0x0000, 0x8000, 0, 0xFFFF);
        one_case((uint8_t)al, 0xA5, 0x1000, 0x3000, 0x0000, 0x8000, FLAG_DF, 0xFFFF);
        one_case((uint8_t)al, 0xA5, 0x1000, 0x3000, 0xFFFF, 0x8000, 0, 0xFFFF);
        one_case((uint8_t)al, 0xA5, 0x1000, 0x3000, 0xFFFF, 0x8000, FLAG_DF, 0xFFFF);
    }
    one_case(0x0A, 0xA5, 0x1000, 0x3000, 0x20, 0x0000, 0, 0xFFFF);
    one_case(0x0A, 0xA5, 0x1000, 0x3000, 0x20, 0xFFFE, 0, 0x1234);
    /* ES==SS and DI on the return slot the near frame just pushed. */
    one_case(0x0A, 0xA5, 0x2000, 0x2000, 0x0FFE, 0x1000, 0, 0xBEEF);
    for (al = 0; al < 80; al++) {
        CPU c = fid_random_cpu();
        uint16_t es = c.es;
        if (es == c.ss)
            es = (uint16_t)(es ^ 0x1000);
        one_case((uint8_t)c.al, (uint8_t)c.ah, es, c.ss, c.di, c.sp, c.flags, fid_rand16());
    }
    fid_done("fn_01DB5");
    return 0;
}
