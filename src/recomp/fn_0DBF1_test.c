/*
 * Fidelity test for select_view_level (fn_0DBF1).
 * Argument: view level, 0..7, the current level ds:[0x3F62] (same or
 * different), negative or random. The per-level index tables
 * ds:0xA204 and ds:0xA1AA hold small or random words.
 * fn_031FF (stack check) is a recording stub.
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

void select_view_level(CPU *cpu);

static void fn_0DBF1_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DBF1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DBF1_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DBF1_000011:;
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x3F62)); /* cmp cx, word ds:[0x3F62] */
    if (cc_e(cpu)) goto L_fn_0DBF1_00004C;   /* je 0x004C */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    mem_write16(cpu, cpu->ds, 0x3F62, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x57C)); /* add ax, 0x57C */
    mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(cpu->ds)); /* mov word ds:[0x97FB], ds */
    mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F9], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
    mem_write16(cpu, cpu->ds, 0x91D3, (uint16_t)(cpu->ds)); /* mov word ds:[0x91D3], ds */
    mem_write16(cpu, cpu->ds, 0x91D1, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D1], ax */
L_fn_0DBF1_00004C:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0DBF1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t cur = (uint16_t)(fid_input() % 8);
        fid_poke16(c.ds, 0x3F62, cur);
        uint16_t args[1];
        switch (i % 4) {
        case 0: args[0] = cur; break;
        case 1: args[0] = (uint16_t)(fid_input() % 8); break;
        case 2: args[0] = (uint16_t)(0xFFF8 + fid_input() % 8); break;
        default: args[0] = fid_rand16(); break;
        }
        for (int k = 0; k < 8; k++) {
            fid_poke16(c.ds, (uint16_t)(0xA204 + 2 * k), (uint16_t)(fid_input() % 6));
            fid_poke16(c.ds, (uint16_t)(0xA1AA + 2 * k), (uint16_t)(fid_input() % 6));
        }
        if ((i % 5) == 0 && args[0] < 0x100) {
            fid_poke16(c.ds, (uint16_t)(0xA204 + 2 * args[0]), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(0xA1AA + 2 * args[0]), fid_rand16());
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x0D88, ret_ip);
        fid_run(fn_0DBF1_lifted, select_view_level, &c);
    }
    fid_done("fn_0DBF1");
    return 0;
}
