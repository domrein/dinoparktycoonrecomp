/*
 * Fidelity test for fn_0016B. The lifted body is copied verbatim as
 * lifted_fn_0016B. Harness compares the full CPU, the whole memory
 * image, and the event log. dos_int21 is the harness int_handler, so
 * the terminate returns and the fallback tail runs on both sides.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_0016B

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_0016B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0016B");
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
    recomp_dispatch(cpu, 0x28, 0x0); return; /* tail-jmp 0x000280 */ /* jmp 0x0115 */
}

static void one_case(uint16_t code, uint16_t ss, uint16_t sp)
{
    CPU c = fid_random_cpu();
    uint16_t at = (uint16_t)(sp + 4);
    const FidEv *ev;
    int n;

    c.ss = ss;
    c.sp = sp;
    c.ip = 0x016B;
    fid_poke8(ss, at, (uint8_t)code);
    fid_run(lifted_fn_0016B, CLEANED, &c);
    n = fid_events(0, &ev);
    if (n != 3 || ev[0].kind != 'I' || ev[0].a != 0x21)
        fid_fail("int");
    if ((ev[0].b & 0xFFFF) != (uint16_t)(0x4C00 | (code & 0xFF)))
        fid_fail("ax");
    if (ev[2].kind != 'D' || ev[2].a != 0x28 || ev[2].b != 0)
        fid_fail("jmp");
}

int main(void)
{
    int i;
    const uint16_t codes[5] = { 0, 1, 4, 0xFF, 0x4C };

    fid_init(0x0016B);
    for (i = 0; i < 5; i++)
        one_case(codes[i], 0x2000, 0x1000);
    /* High byte of the word at bp+4 is not the exit code. */
    {
        CPU c = fid_random_cpu();
        c.ss = 0x2000;
        c.sp = 0x1000;
        c.ip = 0x016B;
        fid_poke16(c.ss, 0x1004, 0xAB05);
        fid_run(lifted_fn_0016B, CLEANED, &c);
        {
            const FidEv *ev;
            int n = fid_events(0, &ev);
            if (n != 3 || (ev[0].b & 0xFFFF) != 0x4C05)
                fid_fail("high");
        }
    }
    one_case(0x22, 0x2000, 0x0000);
    one_case(0x22, 0x2000, 0xFFFC);
    one_case(0x22, 0x2000, 0xFFFE);
    one_case(0x33, 0x0000, 0x0100);
    one_case(0x33, 0xFFFF, 0x0100);
    for (i = 0; i < 128; i++) {
        CPU c = fid_random_cpu();
        one_case(fid_rand16(), c.ss, c.sp);
    }
    fid_done("fn_0016B");
    return 0;
}
