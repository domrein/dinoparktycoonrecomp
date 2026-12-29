/*
 * Fidelity test for fn_10DBC (render_text_buffer).
 * DS = 0x2000. fill_bitmap_rect fn_0F7A8, draw_string fn_1101A (near call
 * with CS pushed, so a far frame) and the stack check fn_031FF are
 * recording stubs (callee_stub.h) that record their argument words.
 * ds:[0xA2EC] cycles through 0, 1, small values and random words (the
 * signed imul by 0x92 wraps the same way on both sides). Buffer globals
 * random. The draw_string stub returns a random AX that is stored at
 * ds:[0xA2E0]. Stack limit low or high; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"
FID_FAR_STUB(fn_0F7A8, 0x0F7A8)
FID_FAR_STUB(fn_1101A, 0x1101A)

void render_text_buffer(CPU *cpu);

static void fn_10DBC_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10DBC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10DBC_000011;   /* ja 0x0011 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10DBC_000011:;
    cpu->ax = (uint16_t)(0xF5);              /* mov ax, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2DE)); /* push word ds:[0xA2DE] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F7A8(cpu);                           /* call 0F0B:06F8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2EC)); /* mov ax, word ds:[0xA2EC] */
    cpu->dx = (uint16_t)(0x92);              /* mov dx, 0x92 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5D06))); /* mov ax, word ds:[bx+-0x5D06] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0x025E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0xA2E0, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E0], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x10DBC0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        args[0] = fid_rand16(); args[1] = fid_rand16();
        fid_poke16(c.ds, 0xA2EC, (i & 1) ? (uint16_t)(i % 3) : fid_rand16());
        fid_poke16(c.ds, 0xA2DE, fid_rand16());
        fid_poke16(c.ds, 0xA2E2, fid_rand16());
        fid_poke16(c.ds, 0xA2E8, fid_rand16());
        fid_poke16(c.ds, 0xA2EA, fid_rand16());

        fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_10DBC_lifted, render_text_buffer, &c);
    }
    fid_done("fn_10DBC");
    return 0;
}
