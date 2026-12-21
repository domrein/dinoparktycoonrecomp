/*
 * Fidelity test for push_font (fn_0DC3F).
 * One word argument: font id (small or random). fn_031FF and fn_0DBF1 are
 * recording stubs. Depth word ds:[0x3F68] is 0..9, 10, above 10, or a
 * negative value (signed compare); current font id ds:[0x3F62] random.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_NEAR_STUB(fn_0DBF1, 0x0DBF1)

void push_font(CPU *cpu);


static void fn_0DC3F_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC3F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DC3F_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DC3F_00000F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov si, word ds:[0x3F62] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0xA); /* cmp word ds:[0x3F68], 0xA */
    if (cc_ge(cpu)) goto L_fn_0DC3F_000028;  /* jge 0x0028 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x5F34], si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3F68] */
L_fn_0DC3F_000028:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DBF1(cpu);                           /* call 0xFFB2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DC3F_000042;   /* ja 0x0042 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DC3F_000042:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0x0); /* cmp word ds:[0x3F68], 0x0 */
    if (cc_e(cpu)) goto L_fn_0DC3F_00005E;   /* je 0x005E */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F68] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34))); /* push word ds:[bx+-0x5F34] */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DBF1(cpu);                           /* call 0xFFB2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_0DC3F_00005E:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0DC3F0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        args[0] = (i & 1) ? (uint16_t)(fid_rand() % 8) : fid_rand16();
        uint16_t depth;
        switch (i % 5) {
        case 0: depth = (uint16_t)(fid_rand() % 10); break;
        case 1: depth = 10; break;
        case 2: depth = (uint16_t)(11 + fid_rand() % 20); break;
        case 3: depth = (uint16_t)(0xFFFF - fid_rand() % 4); break;
        default: depth = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x3F68, depth);
        fid_poke16(c.ds, 0x3F62, fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1111, ret_ip);
        fid_run(fn_0DC3F_lifted, push_font, &c);
    }
    fid_done("fn_0DC3F");
    return 0;
}
