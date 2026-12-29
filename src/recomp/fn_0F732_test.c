/*
 * Fidelity test for draw_rect_outline (fn_0F732).
 * Far function, arguments page byte [bp+6], x1 [bp+8], y1 [bp+0xA], x2
 * [bp+0xC], y2 [bp+0xE], colour [bp+0x10], all random. fn_031FF and
 * draw_line (fn_10942) are recording stubs; draw_line sometimes changes SI
 * and DI, which the body passes on to later calls, and sometimes rewrites
 * argument slots, which are re-read. ds:[0x3DE4] is 0xFFFF or 0. Return IP
 * 0xFFFF, 0 or a real IP.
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

void draw_rect_outline(CPU *cpu);

void fn_10942(CPU *cpu)
{
    uint16_t bp_guess_unused = 0;
    (void)bp_guess_unused;
    fid_stub(cpu, 0x10942, 0);
    uint32_t r = fid_input();
    if (r % 3 == 0)
        cpu->si = (uint16_t)(r >> 8);
    if (r % 5 == 0)
        cpu->di = (uint16_t)(r >> 16);
}

static void fn_0F732_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F732");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F732_000016;   /* ja 0x0016 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F732_000016:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10942(cpu);                           /* call 0x1210 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10942(cpu);                           /* call 0x1210 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10942(cpu);                           /* call 0x1210 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10942(cpu);                           /* call 0x1210 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0F732001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t args[6];
        for (int k = 0; k < 6; k++) args[k] = fid_rand16();
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : (i & 7) == 1 ? 0 : 0xFFFF;
        fid_far_frame(&c, args, 6, 0x0F0B, ret_ip);
        fid_run(fn_0F732_lifted, draw_rect_outline, &c);
    }
    fid_done("fn_0F732");
    return 0;
}
