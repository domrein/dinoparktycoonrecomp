/*
 * Fidelity test for fn_2FA52. The lifted body is copied verbatim as
 * lifted_fn_2FA52. Until the cleaned body lands, CLEANED is that same
 * copy. Harness: src/recomp/test/harness.h (full CPU, full memory, the
 * interrupt log).
 *
 * No direct caller. The interrupt log is the check that AH is 0x45, DX
 * is the word at ds:[0x7467], and DS and SP are the entry values.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_2FA52

#define HANDLE_OFF 0x7467
#define ENTRY_IP   0x0C42

static void lifted_fn_2FA52(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FA52");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7467)); /* mov dx, word ds:[0x7467] */
    cpu->ah = (uint8_t)(0x45);               /* mov ah, 0x45 */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    cpu->sp += 2; return;                    /* ret */
}

static void check_int(const CPU *entry, uint16_t ax, uint16_t bx, uint16_t cx,
                      uint16_t ds, uint16_t handle, uint16_t sp_entry)
{
    const FidEv *ev;
    int n = fid_events(0, &ev);
    if (n != 2)
        fid_fail("interrupt event count");
    if (ev[0].kind != 'I' || ev[0].a != 0x67)
        fid_fail("int 0x67");
    if (ev[0].b != (uint32_t)((ax & 0x00FFu) | 0x4500u))
        fid_fail("AH=0x45 with entry AL");
    if (ev[0].sp != sp_entry)
        fid_fail("SP at the interrupt");
    if (ev[1].kind != 'i')
        fid_fail("interrupt register record");
    if ((uint16_t)ev[1].a != bx || (uint16_t)(ev[1].a >> 16) != cx)
        fid_fail("BX/CX at the interrupt");
    if ((uint16_t)ev[1].b != handle || (uint16_t)(ev[1].b >> 16) != ds)
        fid_fail("DX handle and DS");

    uint8_t *scratch = malloc(MEM_SIZE);
    if (!scratch)
        fid_fail("malloc");
    memcpy(scratch, fid_mem[0], MEM_SIZE);
    CPU s = *entry;
    s.mem = scratch;
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_2FA52(&s);
    fid_nlog[0] = n;
    if (s.cs != SEG_2EE1)
        fid_fail("CS");
    if (s.sp != (uint16_t)(sp_entry + 2))
        fid_fail("exit SP");
    if (s.ip != ENTRY_IP)
        fid_fail("IP");
    if (s.ds != ds || s.si != entry->si || s.di != entry->di || s.bp != entry->bp
        || s.es != entry->es || s.ss != entry->ss)
        fid_fail("registers the body leaves alone");
    if (memcmp(scratch, fid_mem[0], MEM_SIZE) != 0)
        fid_fail("memory written");
    free(scratch);
}

/* Poke the handle after the near frame so a stack word that lands on
 * 0x7467 does not hide the handle the body reads. */
static void one(CPU c, uint16_t handle, uint16_t ret_ip)
{
    uint16_t ax = c.ax, bx = c.bx, cx = c.cx, ds = c.ds;
    c.ip = ENTRY_IP;
    fid_near_frame(&c, NULL, 0, ret_ip);
    fid_poke16(c.ds, HANDLE_OFF, handle);
    uint16_t sp_entry = c.sp;
    fid_run(lifted_fn_2FA52, CLEANED, &c);
    check_int(&c, ax, bx, cx, ds, handle, sp_entry);
}

static CPU directed(uint16_t ax, uint16_t ds, uint16_t sp, uint16_t flags)
{
    CPU c = fid_random_cpu();
    c.ax = ax;
    c.ds = ds;
    c.ss = 0x5000;
    c.sp = sp;
    c.flags = flags;
    c.dir = (flags & FLAG_DF) ? 1 : 0;
    return c;
}

int main(void)
{
    fid_init(0x2FA52);

    one(directed(0x1234, 0x2000, 0x8000, (uint16_t)(0x0002 | FLAG_CF)), 1, 0x1234);
    one(directed(0x00FF, 0x2000, 0x8000, 0x0002), 0, 0x0100);
    one(directed(0xAB00, 0x2000, 0x8000, (uint16_t)(0x0002 | FLAG_CF | FLAG_ZF)), 0xFFFF, 0x2000);
    one(directed(0x0001, 0x2000, 0x0100, 0x0002), 0x8000, 0x0C42);
    one(directed(0x00FF, 0x3000, 0x4000, 0x0002), 0x0045, 0x00FF);
    one(directed(0x4500, 0x3000, 0x4000, 0x0002), 0x0007, 0x4500);
    one(directed(0xBEEF, 0x0000, 0x8000, 0x0002), 0x1111, 0x0001);
    one(directed(0x0000, 0xFFFF, 0x8000, 0x0002), 0x2222, 0x7FFF);
    one(directed(0x1111, 0x2000, 0x0000, 0x0002), 0x3333, 0x0000);
    one(directed(0x2222, 0x2000, 0x0002, 0x0002), 0x4444, 0xFFFF);
    one(directed(0x3333, 0x1000, 0x2000, (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF | FLAG_DF)),
        0x5555, 0x0);
    one(directed(0x0100, 0x1800, 0x0100, 0x0002), 0x0001, 0xFFFF);

    for (int i = 0; i < 128; i++) {
        CPU c = fid_random_cpu();
        one(c, fid_rand16(), fid_rand16());
    }

    fid_done("fn_2FA52");
    return 0;
}
