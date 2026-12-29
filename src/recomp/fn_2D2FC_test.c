/*
 * Fidelity test for format_count_or_article (fn_2D2FC).
 * Far (retf; callers use push cs / near call). Arguments: dest far
 * pointer, species name far pointer, count. SI saved. Stack check.
 * article_for_noun (fn_17E0D), sprintf (fn_05BE8) and itoa (fn_04E4F)
 * are recording stubs. Count is 1 on a third of cases (article path),
 * otherwise 0..20 or random. ds:[0x3DE4] is 0xFFFF or 0x0100 (stack
 * check fires). The stack is at 8000:F000. Full CPU (including flags),
 * full memory image and event logs compared against a verbatim lifted
 * copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void format_count_or_article(CPU *cpu);

FID_FAR_STUB(fn_17E0D, 0x17E0D)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_04E4F, 0x04E4F)

static void fn_2D2FC_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D2FC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov si, word ss:[bp+0xE] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D2FC_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2D2FC_000012:;
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_ne(cpu)) goto L_fn_2D2FC_000038;  /* jne 0x0038 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17E0D(cpu);                           /* call 13C5:41BD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2D2FC_000038:;
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04E4F(cpu);                           /* call 0000:4E4F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2D2FC001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[5];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (uint16_t)(0x1000 + fid_rand() % 0x100);
        args[1] = 0x8000;
        args[2] = (uint16_t)(0x2000 + fid_rand() % 0x100);
        args[3] = 0x2000;
        args[4] = (i % 3 == 0) ? 1 : (i % 3 == 1) ? (uint16_t)(fid_rand() % 21) : fid_rand16();
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x28FF, ret_ip);
        fid_run(fn_2D2FC_lifted, format_count_or_article, &c);
    }
    fid_done("fn_2D2FC");
    return 0;
}
