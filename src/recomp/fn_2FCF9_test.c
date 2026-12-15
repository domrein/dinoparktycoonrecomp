/*
 * Fidelity test for fn_2FCF9. The lifted body is copied verbatim as
 * lifted_fn_2FCF9 and compared with the cleaned body. Harness:
 * src/recomp/test/harness.h (full CPU, full memory, the far-call log).
 *
 * No direct caller. The far-call log is the check that the slot is the
 * far pointer at ds:[0x749C] (offset) / ds:[0x749E] (segment), read after
 * the two pushes, and that SP at the call is entry SP minus 4. The
 * harness stub records the call and does not pop the frame, so exit SP
 * is entry SP minus 2. DX is the handle loaded before those pushes.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_2FCF9

#define HANDLE_OFF 0x7498
#define ENTRY_OFF  0x749C
#define ENTRY_IP   0x0EE9

static void lifted_fn_2FCF9(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FCF9");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov dx, word ds:[0x7498] */
    cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->sp += 2; return;                    /* ret */
}

/* The two pushes can land on the far pointer when DS == SS. Later push wins. */
static uint16_t word_after_pushes(uint16_t ds, uint16_t ss, uint16_t sp_entry,
                                  uint16_t off, uint16_t original)
{
    uint8_t b0 = (uint8_t)original;
    uint8_t b1 = (uint8_t)(original >> 8);
    uint16_t addr[2] = { (uint16_t)(sp_entry - 2), (uint16_t)(sp_entry - 4) };
    uint16_t val[2] = { SEG_2EE1, 0xFFFF };
    if (ds == ss) {
        for (int p = 0; p < 2; p++) {
            uint8_t lo = (uint8_t)val[p];
            uint8_t hi = (uint8_t)(val[p] >> 8);
            if (addr[p] == off)
                b0 = lo;
            if (addr[p] == (uint16_t)(off + 1))
                b1 = lo;
            if ((uint16_t)(addr[p] + 1) == off)
                b0 = hi;
            if ((uint16_t)(addr[p] + 1) == (uint16_t)(off + 1))
                b1 = hi;
        }
    }
    return (uint16_t)(b0 | ((uint16_t)b1 << 8));
}

static void check_call(const CPU *entry, uint16_t ax, uint16_t handle,
                       uint16_t entry_off, uint16_t entry_seg, uint16_t sp_entry)
{
    uint16_t exp_off = word_after_pushes(entry->ds, entry->ss, sp_entry, ENTRY_OFF, entry_off);
    uint16_t exp_seg = word_after_pushes(entry->ds, entry->ss, sp_entry,
                                         (uint16_t)(ENTRY_OFF + 2), entry_seg);
    const FidEv *ev;
    int n = fid_events(0, &ev);
    if (n != 1)
        fid_fail("far-call event count");
    if (ev[0].kind != 'F')
        fid_fail("far call");
    if (ev[0].a != exp_seg || ev[0].b != exp_off)
        fid_fail("XMS entry seg:off");
    if (ev[0].sp != (uint16_t)(sp_entry - 4))
        fid_fail("SP at the far call");

    uint8_t *scratch = malloc(MEM_SIZE);
    if (!scratch)
        fid_fail("malloc");
    memcpy(scratch, fid_mem[0], MEM_SIZE);
    CPU s = *entry;
    s.mem = scratch;
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_2FCF9(&s);
    fid_nlog[0] = n;
    if (s.cs != SEG_2EE1)
        fid_fail("CS");
    if (s.ah != 0x0A || s.al != (uint8_t)ax)
        fid_fail("AH=0x0A with entry AL");
    if (s.dx != handle)
        fid_fail("DX handle");
    if (s.sp != (uint16_t)(sp_entry - 2))
        fid_fail("exit SP");
    if (s.ip != ENTRY_IP)
        fid_fail("IP");
    if (s.flags != entry->flags)
        fid_fail("flags");
    if (s.bx != entry->bx || s.cx != entry->cx || s.si != entry->si || s.di != entry->di
        || s.bp != entry->bp || s.es != entry->es || s.ds != entry->ds || s.ss != entry->ss)
        fid_fail("registers the body leaves alone");
    if (mem_read16(&s, s.ss, (uint16_t)(sp_entry - 4)) != 0xFFFF)
        fid_fail("pushed return IP");
    if (mem_read16(&s, s.ss, (uint16_t)(sp_entry - 2)) != SEG_2EE1)
        fid_fail("pushed return CS");
    if (memcmp(scratch, fid_mem[0], MEM_SIZE) != 0)
        fid_fail("second run diverged");
    free(scratch);
}

/* Poke the handle and the far pointer after the near frame so a stack
 * word that lands on them does not hide the values the body reads. */
static void one(CPU c, uint16_t handle, uint16_t entry_off, uint16_t entry_seg, uint16_t ret_ip)
{
    uint16_t ax = c.ax;
    c.ip = ENTRY_IP;
    fid_near_frame(&c, NULL, 0, ret_ip);
    fid_poke16(c.ds, HANDLE_OFF, handle);
    fid_poke16(c.ds, ENTRY_OFF, entry_off);
    fid_poke16(c.ds, (uint16_t)(ENTRY_OFF + 2), entry_seg);
    uint16_t sp_entry = c.sp;
    fid_run(lifted_fn_2FCF9, CLEANED, &c);
    check_call(&c, ax, handle, entry_off, entry_seg, sp_entry);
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
    fid_init(0x2FCF9);

    one(directed(0x1234, 0x2000, 0x8000, (uint16_t)(0x0002 | FLAG_CF)), 1, 0x0100, 0xF000, 0x1234);
    one(directed(0x00FF, 0x2000, 0x8000, 0x0002), 0, 0x0000, 0x0000, 0x0100);
    one(directed(0xAB00, 0x2000, 0x8000, (uint16_t)(0x0002 | FLAG_CF | FLAG_ZF)), 0xFFFF, 0xFFFF, 0xFFFF, 0x2000);
    one(directed(0x0001, 0x2000, 0x0100, 0x0002), 0x8000, 0x0EE9, SEG_2EE1, 0x0EE9);
    one(directed(0x0A00, 0x3000, 0x4000, 0x0002), 0x000A, 0x1234, 0x5678, 0x00FF);
    one(directed(0xBEEF, 0x0000, 0x8000, 0x0002), 0x1111, 0x0001, 0x0002, 0x0001);
    one(directed(0x0000, 0xFFFF, 0x8000, 0x0002), 0x2222, 0x7FFF, 0x8000, 0x7FFF);
    one(directed(0x1111, 0x2000, 0x0000, 0x0002), 0x3333, 0x0100, 0x0200, 0x0000);
    one(directed(0x2222, 0x2000, 0x0002, 0x0002), 0x4444, 0xABCD, 0xEF01, 0xFFFF);
    one(directed(0x3333, 0x1000, 0x2000, (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF | FLAG_DF)),
        0x5555, 0x0000, 0x0001, 0x0);
    one(directed(0x0100, 0x1800, 0x0100, 0x0002), 0x0001, 0x0002, 0x0003, 0xFFFF);
    /* DS == SS, so a push can cover the pointer. The check accounts for that. */
    {
        CPU c = directed(0x4321, 0x4000, 0x74A0, 0x0002);
        c.ss = c.ds;
        one(c, 0x0009, 0x1111, 0x2222, 0x3333);
    }

    for (int i = 0; i < 128; i++) {
        CPU c = fid_random_cpu();
        one(c, fid_rand16(), fid_rand16(), fid_rand16(), fid_rand16());
    }

    fid_done("fn_2FCF9");
    return 0;
}
