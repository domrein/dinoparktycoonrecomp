/*
 * Fidelity test for shutdown_memory_manager (fn_2EEFF).
 * Far function, no arguments. The active loader list ds:0x7442 holds
 * 0..4 descriptor offsets (ds:0x746E, 0x7486, 0x74B2) followed by 0.
 * Stub quirks: INT 21h AH=49h goes to the harness int_handler.
 * dispatch_near records (seg, target) and pops the near frame; it
 * sometimes overwrites the list entry ds:[bx] it was called for and
 * sometimes ds:[0x7424], to exercise the re-reads after the call; it
 * leaves BX alone apart from that.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void shutdown_memory_manager(CPU *cpu);

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void dispatch_near(CPU *cpu, unsigned seg, unsigned off)
{
    uint16_t bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2));
    fid_rec(cpu, 'N', seg, off);
    (void)pop16(cpu);
    uint32_t r = fid_input();
    if (r % 7 == 0)
        mem_write16(cpu, cpu->ds, bx, 0);
    if (r % 5 == 0)
        mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)r);
}

static void fn_2EEFF_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EEFF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x49);               /* mov ah, 0x49 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
L_fn_2EEFF_000010:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    if (cc_e(cpu)) goto L_fn_2EEFF_000021;   /* je 0x0021 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6))); /* call word ds:[si+0x6] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_2EEFF_000010;                  /* jmp 0x0010 */
L_fn_2EEFF_000021:;
    mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)(0x0)); /* mov word ds:[0x7424], 0x0 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    static const uint16_t desc[] = { 0x746E, 0x7486, 0x74B2 };
    fid_init(0x2EEFF001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = (int)(fid_rand() % 5);
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        for (int k = 0; k < n; k++)
            fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * k), desc[fid_rand() % 3]);
        fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * n), 0);
        fid_poke16(c.ds, 0x7424, (i % 6 == 0) ? 0 : 0x3000);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x2EE1, ret_ip);
        fid_run(fn_2EEFF_lifted, shutdown_memory_manager, &c);
    }
    fid_done("fn_2EEFF");
    return 0;
}
