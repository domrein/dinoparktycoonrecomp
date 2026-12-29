/*
 * Fidelity test for set_picture_header_size (fn_0E7C8).
 * Far function, arguments far header pointer [bp+6]:[bp+8], width
 * [bp+0xA], height [bp+0xC]. The header is at 3000:0100. Width and height
 * are 0xFFFF on a quarter of the cases each, otherwise random. The stack
 * check fn_031FF is a recording stub. ds:[0x3DE4] is 0xFFFF or 0 (stack
 * check fires). Return IP 0xFFFF, 0 or a real IP.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void set_picture_header_size(CPU *cpu);

static void fn_0E7C8_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E7C8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0E7C8_000014;   /* ja 0x0014 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0E7C8_000014:;
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_0E7C8_00001F;   /* je 0x001F */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
L_fn_0E7C8_00001F:;
    flags_cmp16(cpu, cpu->cx, 0xFFFF);       /* cmp cx, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_0E7C8_00002B;   /* je 0x002B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->cx)); /* mov word es:[bx+0x2], cx */
L_fn_0E7C8_00002B:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0E7C8001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t args[4] = { 0x0100, 0x3000, fid_rand16(), fid_rand16() };
        if (i % 4 == 0) args[2] = 0xFFFF;
        if (i % 4 == 1) args[3] = 0xFFFF;
        if (i % 8 == 3) { args[2] = 0xFFFF; args[3] = 0xFFFF; }
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : (i & 7) == 1 ? 0 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x0D88, ret_ip);
        fid_run(fn_0E7C8_lifted, set_picture_header_size, &c);
    }
    fid_done("fn_0E7C8");
    return 0;
}
