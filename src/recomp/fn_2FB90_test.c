/*
 * Fidelity test for fn_2FB90. The lifted body is copied verbatim as
 * lifted_fn_2FB90. Harness compares the full CPU, the whole memory
 * image, and the interrupt log. dos_int21 is the harness int_handler.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED close_file_handle

#define HANDLE_OFF 0x7482

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_2FB90(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB90");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7482)); /* mov bx, word ds:[0x7482] */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

static uint16_t word_at(uint16_t ds, uint16_t off)
{
    uint32_t a = seg_off(ds, off);
    return (uint16_t)(fid_mem[0][a] | ((uint16_t)fid_mem[0][a + 1] << 8));
}

static void one_case(uint16_t handle, uint16_t bx, uint16_t al,
                     uint16_t ds, uint16_t ss, uint16_t sp_before,
                     uint16_t ret_ip, int cover)
{
    CPU c = fid_random_cpu();
    uint16_t entry_sp = (uint16_t)(sp_before - 2);
    uint16_t expect_bx = cover ? bx : handle;
    const FidEv *ev;
    int n;

    c.ds = ds;
    c.ss = ss;
    c.sp = sp_before;
    c.bx = bx;
    c.al = (uint8_t)al;
    c.ip = 0x0D80;
    fid_near_frame(&c, NULL, 0, ret_ip);
    fid_poke16(ds, HANDLE_OFF, handle);
    fid_run(lifted_fn_2FB90, CLEANED, &c);
    n = fid_events(0, &ev);
    if (n != 2 || ev[0].kind != 'I' || ev[0].a != 0x21)
        fid_fail("int");
    if ((ev[0].b & 0xFFFF) != (uint16_t)(0x3E00 | (al & 0xFF)))
        fid_fail("ax");
    if (ev[1].kind != 'i' || (uint16_t)ev[1].a != expect_bx)
        fid_fail("bx");
    if (ev[0].sp != (uint16_t)(entry_sp - 2))
        fid_fail("sp");
    if (word_at(ds, HANDLE_OFF) != (cover ? bx : handle))
        fid_fail("handle");
}

int main(void)
{
    int i;
    const uint16_t handles[4] = { 0, 1, 5, 0xFFFF };

    fid_init(0x2FB90);
    for (i = 0; i < 4; i++)
        one_case(handles[i], 0x2222, 0xAB, 0x1000, 0x2000, 0x2000, 0xFFFF, 0);
    /* A real return IP must not be dispatched. This is a near ret. */
    one_case(5, 0x2222, 0xAB, 0x1000, 0x2000, 0x2000, 0x1234, 0);
    one_case(5, 0x2222, 0x00, 0x1000, 0x2000, 0x0002, 0xFFFF, 0);
    one_case(5, 0x2222, 0x00, 0x1000, 0x2000, 0x0000, 0xFFFF, 0);
    one_case(7, 0x3333, 0x11, 0x0000, 0x2000, 0x2000, 0xFFFF, 0);
    one_case(7, 0x3333, 0x11, 0xFFFF, 0x2000, 0x2000, 0xFFFF, 0);
    /* Push covers the handle. The interrupt sees the entry BX. */
    one_case(0xBEEF, 0x1111, 0xAB, 0x2000, 0x2000, 0x7486, 0xFFFF, 1);
    for (i = 0; i < 128; i++) {
        CPU c = fid_random_cpu();
        uint16_t ds = c.ds;
        uint16_t ss = c.ss;
        if (ds == ss)
            ss = (uint16_t)(ss ^ 0x1000);
        one_case(fid_rand16(), c.bx, c.al, ds, ss, c.sp, fid_rand16(), 0);
    }
    fid_done("fn_2FB90");
    return 0;
}
