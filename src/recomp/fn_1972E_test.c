/*
 * Fidelity test for close_file (fn_1972E).
 * Far pointer argument (FILE). fn_031FF (stack check), fn_03F37
 * (fclose) and fn_0F4FE (error report) are recording stubs; fclose
 * returns 0 half the time, otherwise a small or random value.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void close_file(CPU *cpu);

void fn_03F37(CPU *cpu)
{
    fid_stub(cpu, 0x03F37, 1);
    uint32_t x = fid_input() % 4;
    cpu->ax = x < 2 ? 0 : x == 2 ? 0xFFFF : (uint16_t)fid_input();
}
FID_FAR_STUB(fn_0F4FE, 0x0F4FE)

static void fn_1972E_lifted(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_1972E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1972E_000011;   /* ja 0x0011 */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1972E_000011:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_03F37(cpu);                           /* call 0000:3F37 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_1972E_000035;   /* je 0x0035 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x57EC);            /* mov ax, 0x57EC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1972E_000035:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i) { (void)c; (void)args; (void)i; }
int main(void)
{
    fid_init(0x1972E001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[2] = { 0, 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x195E, ret_ip);
        fid_run(fn_1972E_lifted, close_file, &c);
    }
    fid_done("fn_1972E");
    return 0;
}
