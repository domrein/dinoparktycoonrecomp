/*
 * Fidelity test for read_file (fn_19767).
 * Six word arguments: far buffer, size, count, far FILE. fn_04591 (fread)
 * is a recording stub; fn_031FF is the harness stub. The size argument is
 * 1 on every third case, and small (0..3) otherwise, so the size * count
 * path and the size == 1 path are both exercised.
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

void read_file(CPU *cpu);

FID_FAR_STUB(fn_04591, 0x04591)
static void fn_19767_lifted(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_19767");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19767_000019;   /* ja 0x0019 */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19767_000019:;
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_e(cpu)) goto L_fn_19767_000027;   /* je 0x0027 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->si; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_19767_000027:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04591(cpu);                           /* call 0000:4591 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_case(CPU *c, uint16_t *args, int i)
{
    (void)c;
    if (i % 3 == 0) args[2] = 1;
    else if (i % 3 == 1) args[2] = (uint16_t)(fid_rand() % 4);
}

int main(void)
{
    fid_init(0x197670001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[6] = { 0 };
        for (int k = 0; k < 6; k++) args[k] = fid_rand16();
        setup_case(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 6, SEG_195E, ret_ip);
        fid_run(fn_19767_lifted, read_file, &c);
    }
    fid_done("fn_19767");
    return 0;
}
