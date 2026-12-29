/*
 * Fidelity test for clear_pen_record_marks (fn_17751).
 * See docs/examples/fn_17751.md. 4000 cases, stack 8000:F000.
 * Full CPU, full memory image and event logs compared against the lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void catz_div0(const char *kind) { (void)kind; }



void clear_pen_record_marks(CPU *cpu);

static void fn_17751_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17751");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_17751_00000B;   /* ja 0x000B */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_17751_00000B:;
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    goto L_fn_17751_00001F;                  /* jmp 0x001F */
L_fn_17751_00000F:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4460), (uint16_t)(0x0)); /* mov word ds:[bx+0x4460], 0x0 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_17751_00001F:;
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp cx, word ds:[0x4524] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_17751_00000F;   /* jl 0x000F */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x17751001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        for (int k = 0; k < 0x200; k += 2)
            fid_poke16(c.ds, (uint16_t)(0x4300 + k), fid_rand16());
        fid_poke16(c.ds, 0x6FAE, (uint16_t)(fid_rand() % 4));
        {
            uint16_t n;
            switch (i % 6) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = 0xFFFF; break;
            case 3: n = 0x8000; break;
            default: n = (uint16_t)(fid_rand() % 13); break;
            }
            fid_poke16(c.ds, 0x4524, n);
        }
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_near_frame(&c, 0, 0, ret_ip);
        fid_run(fn_17751_lifted, clear_pen_record_marks, &c);
    }
    fid_done("fn_17751");
    return 0;
}
