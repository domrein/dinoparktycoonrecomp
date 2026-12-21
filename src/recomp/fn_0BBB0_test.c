/*
 * Fidelity test for find_park_item_index (fn_0BBB0).
 * Far routine, argument item id ss:[bp+6]. fn_031FF (stack check) is the
 * harness stub. Word ds:[0x3C56] (record count) is -1..8, 0x7FFF or
 * random (negative counts skip the loop). The 10-byte records at ds:0x9139
 * get ids 0..5 at random, and the searched id is one of 0..5 or random, so
 * hits at every position and misses both occur. ds:[0x3DE4] is 0 on a
 * quarter of the cases else 0xFFFF. DS is 0x2000, the stack at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "runtime16.h"
#include "test/callee_stub.h"

void find_park_item_index(CPU *cpu);



static void fn_0BBB0_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BBB0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0BBB0_000014;   /* ja 0x0014 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0BBB0_000014:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x4], 0x9139 */
    goto L_fn_0BBB0_000033;                  /* jmp 0x0033 */
L_fn_0BBB0_000020:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx); /* cmp word es:[bx], cx */
    if (cc_ne(cpu)) goto L_fn_0BBB0_00002E;  /* jne 0x002E */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0BBB0_00002E:;
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
L_fn_0BBB0_000033:;
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp dx, word ds:[0x3C56] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0BBB0_000020;   /* jl 0x0020 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0BBB0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        int cnt = (i % 7) == 6 ? (int)(int16_t)fid_rand16() : (int)(i % 11) - 1;
        if ((i % 13) == 12) cnt = 0x7FFF;
        fid_poke16(c.ds, 0x3C56, (uint16_t)cnt);
        for (int k = 0; k < 10; k++)
            fid_poke16(c.ds, (uint16_t)(0x9139 + k * 10), (uint16_t)(fid_rand() % 6));
        uint16_t args[1] = { (i % 3) == 2 ? fid_rand16() : (uint16_t)(fid_rand() % 6) };
        fid_far_frame(&c, args, 1, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0BBB0_lifted, find_park_item_index, &c);
    }
    fid_done("fn_0BBB0");
    return 0;
}
