/*
 * Fidelity test for fn_127BB (dispatch_dialog_callback).
 * Verbatim lifted copy vs cleaned body on full CPU, memory, and event log.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED dispatch_dialog_callback

static void fn_127BB_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_127BB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_127BB_00000E;   /* ja 0x000E */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_127BB_00000E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x1C6); uint16_t _s=cpu->es; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x1C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x127BB001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        uint16_t dlg_seg = 0x3000;
        uint16_t dlg_off = (uint16_t)(0x0100 + (fid_rand() % 0x1000));
        fid_poke16(c.ds, 0xA2D6, dlg_off);
        fid_poke16(c.ds, 0xA2D8, dlg_seg);
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(dlg_seg, (uint16_t)(dlg_off + 0x1C6), fid_rand16());
        fid_poke16(dlg_seg, (uint16_t)(dlg_off + 0x1C8), fid_rand16());

        uint16_t args[4] = { fid_rand16(), fid_rand16(), fid_rand16(), fid_rand16() };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x10AE, ret_ip);
        fid_run(fn_127BB_lifted, CLEANED, &c);
    }
    printf("fn_127BB: 4000 cases ok\n");
    return 0;
}
