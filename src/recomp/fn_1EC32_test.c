/*
 * Fidelity test for fn_1EC32. The lifted body is copied verbatim as fn_1EC32_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF is the harness stub. fn_0BACC is stubbed here: it records its
 * id argument, pops its far frame, and returns a scripted far pointer in
 * DX:AX (segment 0x1000..0x8FFF) plus scripted BX and ES. Half the cases
 * pass flag 0. Half the lookups point into a block at 5000:0000 seeded
 * with x values at and around 0x140 (and 0x140 past DG_SCROLL).
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED shift_objects_d_e_by_viewport

static void fn_1EC32_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1EC32");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1EC32_000015;   /* ja 0x0015 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1EC32_000015:;
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_1EC32_000044;   /* je 0x0044 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
    if (cc_le(cpu)) goto L_fn_1EC32_00005E;  /* jle 0x005E */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
    goto L_fn_1EC32_00005E;                  /* jmp 0x005E */
    goto L_fn_1EC32_00005E;                  /* jmp 0x005E */
L_fn_1EC32_000044:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
    flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
    if (cc_ge(cpu)) goto L_fn_1EC32_00005E;  /* jge 0x005E */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
L_fn_1EC32_00005E:;
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_1EC32_000093;   /* je 0x0093 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140); /* cmp word es:[bx], 0x140 */
    if (cc_le(cpu)) goto L_fn_1EC32_0000AD;  /* jle 0x00AD */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* sub word es:[bx], 0x140 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* sub word es:[bx+0x4], 0x140 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1EC32_000093:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
    flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
    if (cc_ge(cpu)) goto L_fn_1EC32_0000AD;  /* jge 0x00AD */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x140))); /* add word es:[bx], 0x140 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x140))); /* add word es:[bx+0x4], 0x140 */
L_fn_1EC32_0000AD:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* fn_0BACC (object lookup by id): recorded, frame popped, scripted far
 * pointer returned in DX:AX; BX and ES scripted as clobbers. */
void fn_0BACC(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x0BACC, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    r = fid_input();
    if (r & 0x80000000u) {
        /* A record in the seeded block at 5000:0000 (see main). */
        cpu->ax = (uint16_t)((r & 0x7) * 8);
        cpu->dx = 0x5000;
    } else {
        cpu->ax = (uint16_t)r;
        cpu->dx = (uint16_t)(0x1000 + ((r >> 16) % 0x8000));
    }
    r = fid_input();
    cpu->bx = (uint16_t)r;
    cpu->es = (uint16_t)(r >> 16);
}

int main(void)
{
    fid_init(0x1EC32);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        if (i & 1) args[0] = 0;
        /* Edge values around the 0x140 thresholds in the block at 5000:0000. */
        {
            uint16_t scroll = (uint16_t)(fid_rand() % 0x141);
            fid_poke16(c.ds, DG_SCROLL, scroll);
            for (int k = 0; k < 8; k++) {
                static const int16_t d[] = { 0x13F, 0x140, 0x141, -1, 0, 0x7FFF, -0x8000, 0x200 };
                uint16_t v = (uint16_t)d[fid_rand() % 8];
                if (fid_rand() & 1) v = (uint16_t)(v + scroll);
                fid_poke16(0x5000, (uint16_t)(k * 8), v);
                fid_poke16(0x5000, (uint16_t)(k * 8 + 4), fid_rand16());
            }
        }
        fid_far_frame(&c, args, 1, fid_rand16(), ret);
        fid_run(fn_1EC32_lifted, CLEANED, &c);
    }
    fid_done("fn_1EC32");
    return 0;
}
