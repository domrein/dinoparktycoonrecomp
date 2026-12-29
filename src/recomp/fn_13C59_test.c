/*
 * Fidelity test for advance_pen_field_a (fn_13C59).
 * Far function, one word argument [bp+6]: pen index, 0..9 mostly, sometimes
 * negative or large (bounded so pen * 0x14 stays inside the segment).
 * Word +0x0A of the pen record is 2 on a third of the cases, and word +0x0C
 * is 0 on half. The mark_table_records_for_id stub (fn_176EC) records its
 * argument and sometimes changes the pen's +0x0A and +0x0C words.
 * ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void advance_pen_field_a(CPU *cpu);

void fn_176EC(CPU *cpu)
{
    fid_stub(cpu, 0x176EC, 1);
    uint16_t pen = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t bx = (uint16_t)(pen * 0x14);
    uint32_t r = fid_input();
    if (r % 3 == 0)
        mem_write16(cpu, cpu->ds, (uint16_t)(bx + 0x438E), (uint16_t)(r >> 4));
    if (r % 5 == 0)
        mem_write16(cpu, cpu->ds, (uint16_t)(bx + 0x4390), (uint16_t)(r >> 9));
}

static void fn_13C59_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_13C59");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13C59_000012;   /* ja 0x0012 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13C59_000012:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0x2); /* cmp word ds:[bx+0x438E], 0x2 */
    if (cc_e(cpu)) goto L_fn_13C59_000032;   /* je 0x0032 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x438E] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_13C59_000032:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
    if (cc_ne(cpu)) goto L_fn_13C59_00004B;  /* jne 0x004B */
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_176EC(cpu);                           /* call 0x3A93 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_13C59_00004B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x13C59001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        int pen = (int)(fid_rand() % 10);
        if (i % 13 == 0) pen = -(int)(fid_rand() % 4) - 1;
        if (i % 17 == 0) pen = 10 + (int)(fid_rand() % 20);
        args[0] = (uint16_t)pen;
        uint16_t bx = (uint16_t)(args[0] * 0x14);
        fid_poke16(c.ds, (uint16_t)(bx + 0x438E), (i % 3 == 0) ? 2 : (uint16_t)(fid_rand() % 5));
        fid_poke16(c.ds, (uint16_t)(bx + 0x4390), (i % 2 == 0) ? 0 : (uint16_t)(fid_rand() % 4));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x13C5, ret_ip);
        fid_run(fn_13C59_lifted, advance_pen_field_a, &c);
    }
    fid_done("fn_13C59");
    return 0;
}
