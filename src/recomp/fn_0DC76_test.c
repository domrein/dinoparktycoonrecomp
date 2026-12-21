/*
 * Fidelity test for pop_font (fn_0DC76).
 * No arguments. fn_031FF and fn_0DBF1 are recording stubs. Depth word
 * ds:[0x3F68] is 0 on some cases, 1..10 on others, or random. The saved
 * font stack ds:0xA0CC is random.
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

FID_NEAR_STUB(fn_0DBF1, 0x0DBF1)

void pop_font(CPU *cpu);


static void fn_0DC76_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC76");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DC76_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DC76_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0x0); /* cmp word ds:[0x3F68], 0x0 */
    if (cc_e(cpu)) goto L_fn_0DC76_000027;   /* je 0x0027 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F68] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34))); /* push word ds:[bx+-0x5F34] */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DBF1(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_0DC76_000027:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0DC760001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        (void)args;
        uint16_t depth;
        switch (i % 4) {
        case 0: depth = 0; break;
        case 1: depth = (uint16_t)(1 + fid_rand() % 10); break;
        default: depth = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x3F68, depth);
        for (uint32_t k = 0; k < 0x40; k++)
            fid_poke8(c.ds, (uint16_t)(0xA0CC + k), (uint8_t)fid_rand());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 0, 0x1111, ret_ip);
        fid_run(fn_0DC76_lifted, pop_font, &c);
    }
    fid_done("fn_0DC76");
    return 0;
}
