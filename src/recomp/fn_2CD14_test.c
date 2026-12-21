/*
 * Fidelity test for fn_2CD14 (redraw_current_park_view).
 * No arguments. fn_031FF (stack check), setup_park_screen (fn_17777),
 * draw_pens_screen (fn_17257) and draw_all_land_slots (fn_1D591) are
 * recording stubs.
 * Inputs: ds:[0x3C5A] exercises 0, 2, 7, small other values and random words.
 * Stack at 8000:F000. Full CPU (including flags), full memory image and
 * event log compared against a verbatim lifted copy.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

void redraw_current_park_view(CPU *cpu);
void setup_park_screen(CPU *cpu) { fn_17777(cpu); }
void draw_pens_screen(CPU *cpu) { fn_17257(cpu); }
void draw_all_land_slots(CPU *cpu) { fn_1D591(cpu); }

FID_FAR_STUB(fn_17777, 0x17777)
FID_FAR_STUB(fn_17257, 0x17257)
FID_FAR_STUB(fn_1D591, 0x1D591)

static void fn_2CD14_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CD14");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2CD14_00000B;   /* ja 0x000B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2CD14_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2CD14_00001D;  /* jne 0x001D */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17777(cpu);                           /* call 13C5:3B27 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17257(cpu);                           /* call 13C5:3607 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2CD14_00001D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x2); /* cmp word ds:[0x3C5A], 0x2 */
    if (cc_e(cpu)) goto L_fn_2CD14_00002B;   /* je 0x002B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x7); /* cmp word ds:[0x3C5A], 0x7 */
    if (cc_ne(cpu)) goto L_fn_2CD14_000030;  /* jne 0x0030 */
L_fn_2CD14_00002B:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
L_fn_2CD14_000030:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2CD140001ull);
    static const uint16_t modes[] = { 0, 1, 2, 3, 6, 7, 8, 0xFFFF };
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t mode = (i % 4 == 3) ? fid_rand16() : modes[i % 8];
        fid_poke16(c.ds, 0x3C5A, mode);

        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2CD14_lifted, redraw_current_park_view, &c);
    }
    fid_done("fn_2CD14");
    return 0;
}
