/*
 * Fidelity test for fill_bitmap_rect (fn_0F7A8).
 * Seven word arguments: bitmap far pointer, x, y, width, height, colour.
 * Height is 0, 1, 2..20, negative (no rows) or random up to 39; y small or
 * random. fn_031FF and draw_hline fn_0A379 are recording stubs. The
 * stack is at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0A379, 0x0A379)
void draw_hline(CPU *cpu) { fn_0A379(cpu); }

void fill_bitmap_rect(CPU *cpu);

static void fn_0F7A8_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F7A8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F7A8_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F7A8_000013:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov si, word ss:[bp+0xC] */
    goto L_fn_0F7A8_000033;                  /* jmp 0x0033 */
L_fn_0F7A8_000018:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0A379(cpu);                           /* call 091D:11A9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0F7A8_000033:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)))); /* add ax, word ss:[bp+0x10] */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_0F7A8_000018;   /* jg 0x0018 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0F7A80001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[7];
        args[0] = fid_rand16();
        args[1] = fid_rand16();
        args[2] = (i & 1) ? (uint16_t)(fid_rand() % 320) : fid_rand16();
        args[3] = (i & 2) ? (uint16_t)(fid_rand() % 200) : fid_rand16();
        args[4] = (uint16_t)(fid_rand() % 320);
        switch (i % 6) {
        case 0: args[5] = 0; break;
        case 1: args[5] = 1; break;
        case 2: args[5] = (uint16_t)(2 + fid_rand() % 19); break;
        case 3: args[5] = (uint16_t)-(int)(1 + fid_rand() % 5); break;
        case 4: args[5] = (uint16_t)(fid_rand() % 200); break;
        default: args[5] = (uint16_t)(fid_rand() % 40); break;
        }
        args[6] = fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 7, 0x1111, ret_ip);
        fid_run(fn_0F7A8_lifted, fill_bitmap_rect, &c);
    }
    fid_done("fn_0F7A8");
    return 0;
}
