/*
 * Fidelity test for mark_dirty_rect_other_map (fn_0C3F6).
 * Far function (also reached by near calls), arguments x, y, width,
 * height. The mark_dirty_tiles stub (fn_0C434) records its arguments and
 * sometimes flips the select byte ds:[0x4292] or writes it with a random
 * value, so the flip after the call is exercised on the value the callee
 * left. Byte ds:[0x4292] is 0, 1 or a random byte. ds:[0x3DE4] is 0xFFFF
 * or a value above SP (stack check fires).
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

void mark_dirty_rect_other_map(CPU *cpu);

void fn_0C434(CPU *cpu)
{
    fid_stub(cpu, 0x0C434, 0);
    uint32_t r = fid_input();
    if (r % 3 == 0)
        mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292) ^ 1));
    else if (r % 3 == 1)
        mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(r >> 8));
}

static void fn_0C3F6_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C3F6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C3F6_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C3F6_00000E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C434(cpu);                           /* call 0x003E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C3F6001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[4] = { fid_rand16(), fid_rand16(), (uint16_t)(fid_rand() % 400), (uint16_t)(fid_rand() % 300) };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint8_t sel = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 1 : (uint8_t)fid_rand();
        fid_poke8(c.ds, 0x4292, sel);
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x0B29, ret_ip);
        fid_run(fn_0C3F6_lifted, mark_dirty_rect_other_map, &c);
    }
    fid_done("fn_0C3F6");
    return 0;
}
