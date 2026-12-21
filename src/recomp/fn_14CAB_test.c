/*
 * Fidelity test for commit_actor_location (fn_14CAB).
 * One far pointer argument (offset, segment): the record is at
 * 3000:0100..0x0400. Record words +0x26 (FFFF or other), +0xC (2 or
 * other), +0x4 and +0x6 (location indexes 0..0x40, sometimes equal) are
 * chosen to cover both branches. fn_031FF is the harness stub.
 * ds:[0x3DE4] is 0 on a quarter of the cases. The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void commit_actor_location(CPU *cpu);

static void fn_14CAB_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14CAB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_14CAB_00000E;   /* ja 0x000E */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_14CAB_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26)), 0xFFFF); /* cmp word es:[bx+0x26], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_14CAB_000020;  /* jne 0x0020 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
    goto L_fn_14CAB_000029;                  /* jmp 0x0029 */
L_fn_14CAB_000020:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x1)); /* mov word es:[bx+0x1A], 0x1 */
L_fn_14CAB_000029:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[bx+-0x5B68] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[bx+-0x5B68] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
    if (cc_ne(cpu)) goto L_fn_14CAB_00004F;  /* jne 0x004F */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
L_fn_14CAB_00004F:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x14CAB0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[2];
        args[0] = (uint16_t)(0x0100 + fid_rand() % 0x300);
        args[1] = 0x3000;
        uint16_t f26 = (i % 3) == 0 ? 0xFFFF : fid_rand16();
        uint16_t st = (i % 2) == 0 ? 2 : (uint16_t)(fid_rand() % 6);
        uint16_t from = (uint16_t)(fid_rand() % 0x41);
        uint16_t to = (i % 5) == 0 ? from : (uint16_t)(fid_rand() % 0x41);
        fid_poke16(args[1], (uint16_t)(args[0] + 0x26), f26);
        fid_poke16(args[1], (uint16_t)(args[0] + 0xC), st);
        fid_poke16(args[1], (uint16_t)(args[0] + 0x4), from);
        fid_poke16(args[1], (uint16_t)(args[0] + 0x6), to);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x1111, ret_ip);
        fid_run(fn_14CAB_lifted, commit_actor_location, &c);
    }
    fid_done("fn_14CAB");
    return 0;
}
