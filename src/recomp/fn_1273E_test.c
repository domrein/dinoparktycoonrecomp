/*
 * Fidelity test for fn_1273E (find_dialog_control_index).
 * Verbatim lifted copy vs cleaned body on full CPU, memory, and event log.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED find_dialog_control_index

static void fn_1273E_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_1273E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1273E_000012;   /* ja 0x0012 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1273E_000012:;
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    goto L_fn_1273E_00002F;                  /* jmp 0x002F */
L_fn_1273E_000016:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), cpu->si); /* cmp word es:[bx+0x10], si */
    if (cc_ne(cpu)) goto L_fn_1273E_00002E;  /* jne 0x002E */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1273E_00002E:;
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_1273E_00002F:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx); /* cmp word es:[bx], cx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_1273E_000016;   /* jg 0x0016 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1273E001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        uint16_t dlg_seg = 0x3000;
        uint16_t dlg_off = (uint16_t)(0x0100 + (fid_rand() % 0x1000));
        fid_poke16(c.ds, 0xA2D6, dlg_off);
        fid_poke16(c.ds, 0xA2D8, dlg_seg);
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        int16_t count;
        if ((i % 7) == 0) count = 0;
        else if ((i % 7) == 1) count = -3;
        else count = (int16_t)(1 + (fid_rand() % 20));
        fid_poke16(dlg_seg, dlg_off, (uint16_t)count);

        uint16_t target_id = fid_rand16();
        for (int k = 0; k < (count > 0 ? count : 0); k++) {
            fid_poke16(dlg_seg, (uint16_t)(dlg_off + k * 0x16 + 0x10), fid_rand16());
        }
        if (count > 0 && (i & 1)) {
            int hit = (int)(fid_rand() % (uint32_t)count);
            fid_poke16(dlg_seg, (uint16_t)(dlg_off + hit * 0x16 + 0x10), target_id);
        }

        uint16_t args[1] = { target_id };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x10AE, ret_ip);
        fid_run(fn_1273E_lifted, CLEANED, &c);
    }
    printf("fn_1273E: 4000 cases ok\n");
    return 0;
}
