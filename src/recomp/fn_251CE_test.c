/*
 * Fidelity test for fn_251CE (refund_vegasaurus_selection).
 * Stubs fn_031FF (stack check), fn_08C17, fn_24781 (near) and fn_0C2EF
 * with recording stubs.
 * ds:0x68A5 (selected species) is 0x13 in about half the cases, a
 * neighbour (0x12, 0x14) sometimes, and random otherwise. The scroll
 * ds:0x3DEE covers 0, SCROLL_MAX and random values. Species prices and
 * working cash are random, with carry from the low word exercised.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void refund_vegasaurus_selection(CPU *cpu);

FID_FAR_STUB(fn_08C17, 0x08C17)
FID_NEAR_STUB(fn_24781, 0x24781)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)


static void fn_251CE_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_251CE");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_251CE_00000B;   /* ja 0x000B */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_251CE_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, (uint16_t)(SCREEN_W + 1))); /* add ax, 0x141 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_ne(cpu)) goto L_fn_251CE_000047;  /* jne 0x0047 */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24781(cpu);                           /* call 0xF5B3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
L_fn_251CE_000047:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x251CE001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t sel;
        switch (i % 6) {
        case 0: case 1: case 2: sel = 0x13; break;
        case 3: sel = (i & 8) ? 0x12 : 0x14; break;
        case 4: sel = 0x13; break;
        default: sel = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x68A5, sel);
        uint16_t scroll = (i % 5 == 0) ? 0 : (i % 5 == 1) ? 0x140 : fid_rand16();
        fid_poke16(c.ds, 0x3DEE, scroll);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x234B, ret_ip);
        fid_run(fn_251CE_lifted, refund_vegasaurus_selection, &c);
    }
    printf("fn_251CE: 4000 cases ok\n");
    return 0;
}
