/*
 * Fidelity test for update_buy_icon_state (fn_234B8).
 * One dword argument: the price. fn_031FF and set_icon_state fn_0BF31 are
 * recording stubs. Working cash ds:[0xBAD4]/[0xBAD6] is random (high word
 * 0..3, sometimes 0xFFFE/0xFFFF for negative cash); the price is cash,
 * cash +- 1, cash +- 0x10000 or fully random, covering the signed 32-bit
 * compare edges. Byte ds:[0x6866] is 0, 1 or random. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0BF31, 0x0BF31)

void update_buy_icon_state(CPU *cpu);

static void fn_234B8_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_234B8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_234B8_000012;   /* ja 0x0012 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_234B8_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_l(cpu)) goto L_fn_234B8_00002F;   /* jl 0x002F */
    if (cc_g(cpu)) goto L_fn_234B8_000026;   /* jg 0x0026 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_234B8_00002F;  /* jbe 0x002F */
L_fn_234B8_000026:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_234B8_000037;                  /* jmp 0x0037 */
L_fn_234B8_00002F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_234B8_000037:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x6866)); /* mov al, byte ds:[0x6866] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_234B8_000055;   /* je 0x0055 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    mem_write8(cpu, cpu->ds, 0x6866, (uint8_t)(cpu->al)); /* mov byte ds:[0x6866], al */
L_fn_234B8_000055:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x234B80001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        /* price near working cash often, so both results and equality edges occur */
        uint16_t cash_lo = fid_rand16(), cash_hi = (uint16_t)(fid_rand() % 4);
        if (i % 7 == 0) cash_hi = (uint16_t)(0xFFFE + fid_rand() % 2);
        fid_poke16(c.ds, 0xBAD4, cash_lo);
        fid_poke16(c.ds, 0xBAD6, cash_hi);
        uint32_t cash = ((uint32_t)cash_hi << 16) | cash_lo;
        uint32_t price;
        switch (i % 6) {
        case 0: price = cash; break;
        case 1: price = cash + 1; break;
        case 2: price = cash - 1; break;
        case 3: price = cash + 0x10000; break;
        case 4: price = cash - 0x10000; break;
        default: price = ((uint32_t)fid_rand16() << 16) | fid_rand16(); break;
        }
        uint16_t args[2] = { (uint16_t)price, (uint16_t)(price >> 16) };
        int nargs = 2;
        fid_poke8(c.ds, 0x6866, (i % 3 == 0) ? 0 : (i % 3 == 1) ? 1 : (uint8_t)fid_rand());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, nargs, 0x1111, ret_ip);
        fid_run(fn_234B8_lifted, update_buy_icon_state, &c);
    }
    fid_done("fn_234B8");
    return 0;
}
