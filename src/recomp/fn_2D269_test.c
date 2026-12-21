/*
 * Fidelity test for fn_2D269 (remove_escaped_pen_dinos).
 * Stubs fn_031FF (stack check) with a recording stub. fn_2C75E (near,
 * removes one dino from the pen) is a recording stub that also decrements
 * the pen's dino count +0x10, as the real fn_2C75E does, so the removal
 * loop ends. A negative
 * count is set to 0 (the real callee decrements it, which would not end).
 * The pen index is 0..9, 10, negative or random. The pen count is 0, a
 * small positive number (up to 11), or negative. The saved copy's +0xA / +0xC
 * equal the pen's fields, differ, or are random, so both clear branches
 * are taken. The VARS/DS segment is 0x2000.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void remove_escaped_pen_dinos(CPU *cpu);


/* fn_2C75E: near; argument at ss:[sp+4] (after cs and the return word). */
void fn_2C75E(CPU *cpu)
{
    uint16_t pen = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    fid_stub(cpu, 0x2C75E, 0);
    uint16_t at = (uint16_t)(0x4384 + (uint16_t)(pen * 0x14) + 0x10);
    uint16_t count = mem_read16(cpu, cpu->ds, at);
    if ((int16_t)count > 0)
        count = (uint16_t)(count - 1);
    else
        count = 0;                           /* negative count: end the loop */
    mem_write16(cpu, cpu->ds, at, count);
}

static void fn_2D269_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D269");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D269_000015;   /* ja 0x0015 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2D269_000015:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    goto L_fn_2D269_000043;                  /* jmp 0x0043 */
L_fn_2D269_000037:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FB0] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C75E(cpu);                           /* call 0xF4F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2D269_000043:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2D269_000037;  /* jne 0x0037 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* cmp ax, word es:[bx+0xA] */
    if (cc_ne(cpu)) goto L_fn_2D269_000066;  /* jne 0x0066 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
L_fn_2D269_000066:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* cmp ax, word es:[bx+0xC] */
    if (cc_ne(cpu)) goto L_fn_2D269_00007F;  /* jne 0x007F */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
L_fn_2D269_00007F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xA], 0xFFFF */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x2D269001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t pen;
        switch (i % 6) {
        case 0: case 1: case 2: pen = (uint16_t)(fid_rand() % 10); break;
        case 3: pen = 10; break;
        case 4: pen = (uint16_t)(0xFFFF - (fid_rand() % 3)); break;
        default: pen = fid_rand16(); break;
        }
        uint16_t rec = (uint16_t)(0x4384 + (uint16_t)(pen * 0x14));
        uint16_t sav = (uint16_t)(0xB91C + (uint16_t)(pen * 0x14));
        uint16_t count;
        switch (i % 4) {
        case 0: count = 0; break;
        case 1: count = (uint16_t)(1 + fid_rand() % 6); break;
        case 2: count = (uint16_t)(0xFFFF - fid_rand() % 3); break;
        default: count = (uint16_t)(fid_rand() % 12); break;
        }
        fid_poke16(c.ds, (uint16_t)(rec + 0x10), count);
        uint16_t a = fid_rand16(), cc = fid_rand16();
        fid_poke16(c.ds, (uint16_t)(rec + 0xA), a);
        fid_poke16(c.ds, (uint16_t)(rec + 0xC), cc);
        fid_poke16(c.ds, (uint16_t)(sav + 0xA), (i % 3) == 0 ? a : (i % 3) == 1 ? fid_rand16() : a);
        fid_poke16(c.ds, (uint16_t)(sav + 0xC), (i % 3) == 1 ? cc : (i % 3) == 0 ? fid_rand16() : cc);
        fid_poke16(c.ds, 0x6FB0, fid_rand16());
        uint16_t args[1] = { pen };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x28FF, ret_ip);
        fid_run(fn_2D269_lifted, remove_escaped_pen_dinos, &c);
    }
    printf("fn_2D269: 4000 cases ok\n");
    return 0;
}
