/*
 * Fidelity test for redraw_picture_block (fn_262B0).
 * No arguments. fill_rect_on_page (fn_0FA1E), draw_library_picture
 * (fn_0EC68) and mark_dirty_rect_both (fn_0C33E) and fn_031FF are
 * recording stubs. The request block ds:0xBE46..0xBE58 is random.
 * ds:[0x3DE4] is 0 on a quarter of the cases. The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_0EC68, 0x0EC68)
FID_FAR_STUB(fn_0C33E, 0x0C33E)

void redraw_picture_block(CPU *cpu);

static void fn_262B0_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_262B0");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_262B0_00000B;   /* ja 0x000B */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_262B0_00000B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBE4A)); /* mov al, byte ds:[0xBE4A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE4C)); /* mov ax, word ds:[0xBE4C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58))); /* add ax, word ds:[0xBE58] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE48)); /* push word ds:[0xBE48] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE46)); /* push word ds:[0xBE46] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EC68(cpu);                           /* call 0D88:13E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x262B00001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        for (uint16_t o = 0xBE46; o <= 0xBE58; o += 2)
            fid_poke16(c.ds, o, fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_262B0_lifted, redraw_picture_block, &c);
    }
    fid_done("fn_262B0");
    return 0;
}
