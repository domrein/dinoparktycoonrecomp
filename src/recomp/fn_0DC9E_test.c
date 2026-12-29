/*
 * Fidelity test for reload_view_level (fn_0DC9E).
 * Far function, arguments far file name [bp+6]:[bp+8] and word [bp+0xA].
 * The word is -1 on a third of the cases, otherwise a small value.
 * Level count ds:[0x3F60] is 0..5; ds:0xA202[count] and ds:[0xA16C] are
 * small so the clearing loop runs 0..6 times (bounded). The
 * load_view_level stub (fn_0D885) records its arguments and sometimes
 * changes ds:[0x3F60], ds:[0x97F9] and ds:[0x97FB], which are re-read or
 * restored after it. ds:[0x3DE4] is 0xFFFF or a value above SP.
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

void reload_view_level(CPU *cpu);

void fn_0D885(CPU *cpu)
{
    fid_stub(cpu, 0x0D885, 0);
    uint32_t r = fid_input();
    if (r % 3 == 0)
        mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60) + 1));
    if (r % 2 == 0) {
        mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(r >> 4));
        mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(r >> 12));
    }
}

static void fn_0DC9E_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC9E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DC9E_000016;   /* ja 0x0016 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DC9E_000016:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov ax, word ds:[0x97FB] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_0DC9E_000039;   /* je 0x0039 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFE))); /* mov ax, word ds:[bx+-0x5DFE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
    goto L_fn_0DC9E_00003F;                  /* jmp 0x003F */
L_fn_0DC9E_000039:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
    mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
L_fn_0DC9E_00003F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov si, word ds:[0xA16C] */
    goto L_fn_0DC9E_00005B;                  /* jmp 0x005B */
L_fn_0DC9E_000045:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593), (uint16_t)(0x0)); /* mov word ds:[bx+0x593], 0x0 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591), (uint16_t)(0x0)); /* mov word ds:[bx+0x591], 0x0 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0DC9E_00005B:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA0E2)); /* cmp si, word ds:[0xA0E2] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0DC9E_000045;   /* jl 0x0045 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D885(cpu);                           /* call 0xFBE7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F60] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(cpu->ax)); /* mov word ds:[0x97FB], ax */
    mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(cpu->dx)); /* mov word ds:[0x97F9], dx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0DC9E001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[3] = { 0x0200, 0x2000, 0 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t count = (uint16_t)(fid_rand() % 6);
        fid_poke16(c.ds, 0x3F60, count);
        uint16_t next = (uint16_t)(fid_rand() % 4);
        fid_poke16(c.ds, 0xA16C, next);
        fid_poke16(c.ds, (uint16_t)(0xA202 + 2 * count), (uint16_t)(next + fid_rand() % 5));
        if (i % 3 == 0) args[2] = 0xFFFF;
        else args[2] = (uint16_t)(fid_rand() % 4);
        if (i % 11 == 0) args[2] = (uint16_t)(0xFFFE - fid_rand() % 3); /* negative, loop skipped */
        fid_poke16(c.ds, 0x97F9, 0x057C);
        fid_poke16(c.ds, 0x97FB, 0x2000);
        fid_poke16(c.ds, 0xA0E2, fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 3, 0x0D88, ret_ip);
        fid_run(fn_0DC9E_lifted, reload_view_level, &c);
    }
    fid_done("fn_0DC9E");
    return 0;
}
