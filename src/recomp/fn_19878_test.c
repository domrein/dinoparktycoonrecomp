/*
 * Fidelity test for reset_object_record (fn_19878).
 * One word argument: record index (0..7, negative, or random). fn_031FF
 * is the harness stub; fn_05000 (memset) is a recording stub. ds:[0x3DE4]
 * is 0 on a quarter of the cases (stack check fires) else 0xFFFF. The
 * stack is at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_05000, 0x05000)

void reset_object_record(CPU *cpu);

static void fn_19878_lifted(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19878");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19878_000011;   /* ja 0x0011 */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19878_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(0x0)); /* mov word es:[bx+0x89], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(0x0)); /* mov word es:[bx+0x8B], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8D), (uint16_t)(0x0)); /* mov word es:[bx+0x8D], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8F), (uint16_t)(0x0)); /* mov word es:[bx+0x8F], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(0x0)); /* mov byte es:[bx+0x91], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92), (uint8_t)(0x0)); /* mov byte es:[bx+0x92], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x0)); /* mov byte es:[bx+0x94], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95), (uint16_t)(0x0)); /* mov word es:[bx+0x95], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97), (uint16_t)(0x0)); /* mov word es:[bx+0x97], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(0x0)); /* mov byte es:[bx+0x9A], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5), (uint16_t)(0x0)); /* mov word es:[bx+0xA5], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xAD)); /* add ax, 0xAD */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0x0)); /* mov byte es:[bx+0xCD], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCE), (uint8_t)(0x0)); /* mov byte es:[bx+0xCE], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3), (uint16_t)(0x0)); /* mov word es:[bx+0xA3], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD0), (uint8_t)(0x0)); /* mov byte es:[bx+0xD0], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3), (uint16_t)(0x0)); /* mov word es:[bx+0xD3], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1), (uint16_t)(0x0)); /* mov word es:[bx+0xD1], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD5), (uint8_t)(0x0)); /* mov byte es:[bx+0xD5], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6), (uint8_t)(0x0)); /* mov byte es:[bx+0xD6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA9], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA7], dx */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x198780001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[1];
        switch (i % 4) {
        case 0: args[0] = (uint16_t)(i % 8); break;
        case 1: args[0] = (uint16_t)(-(int)(fid_rand() % 4)); break;
        default: args[0] = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x258, fid_rand16());
        fid_poke16(c.ds, 0x25A, fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, (i & 1) ? 0x1984 : 0x1111, ret_ip);
        fid_run(fn_19878_lifted, reset_object_record, &c);
    }
    fid_done("fn_19878");
    return 0;
}
