/*
 * Fidelity test for handle_ctrl_hotkeys (fn_0B4E7).
 * Far routine, no arguments. fn_0B4CC (ctrl_key_down) is a recording near
 * stub whose AX is 0 on a quarter of the cases and nonzero otherwise; the
 * other callees are recording far stubs. Word ds:[0x9AB3] (scan code) is
 * one of 0x1F, 0x2D, 0x2F, 0x32, a neighbour, or random; bytes ds:[0x3DED],
 * ds:[0x3DEA], ds:[0x3DEC], ds:[0x3DEB] are 0, 1 or random. Every stub
 * returns, so a callee that would exit (fn_0CC2C) does not end the test.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * the stack at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

static int ctrl_down;
static void fid_stub_ctrl(CPU *cpu, uint32_t addr)
{
    fid_stub(cpu, addr, 0);
    if (!ctrl_down)
        cpu->ax = 0;
    else if (cpu->ax == 0)
        cpu->ax = 1;
}
#define FID_NEAR_STUB_CTRL(name) void name(CPU *cpu) { fid_stub_ctrl(cpu, 0x0B4CC); }
FID_NEAR_STUB_CTRL(fn_0B4CC)
FID_FAR_STUB(fn_07488, 0x07488)
FID_FAR_STUB(fn_087F5, 0x087F5)
FID_FAR_STUB(fn_089F8, 0x089F8)
FID_FAR_STUB(fn_08A72, 0x08A72)
FID_FAR_STUB(fn_08C17, 0x08C17)
FID_FAR_STUB(fn_0CC2C, 0x0CC2C)
FID_FAR_STUB(fn_13336, 0x13336)
static void fn_0B4E7_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B4E7");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B4E7_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B4E7_00000B:;
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0B4CC(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0B4E7_000016;  /* jne 0x0016 */
    goto L_fn_0B4E7_0000B8;                  /* jmp 0x00B8 */
L_fn_0B4E7_000016:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
    if (cc_ne(cpu)) goto L_fn_0B4E7_000021;  /* jne 0x0021 */
    goto L_fn_0B4E7_0000A3;                  /* jmp 0x00A3 */
L_fn_0B4E7_000021:;
    if (cc_g(cpu)) goto L_fn_0B4E7_00002E;   /* jg 0x002E */
    flags_cmp16(cpu, cpu->ax, 0x1F);         /* cmp ax, 0x1F */
    if (cc_e(cpu)) goto L_fn_0B4E7_00003A;   /* je 0x003A */
    flags_cmp16(cpu, cpu->ax, 0x2D);         /* cmp ax, 0x2D */
    if (cc_e(cpu)) goto L_fn_0B4E7_000034;   /* je 0x0034 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_00002E:;
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_0B4E7_00009D;   /* je 0x009D */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_000034:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CC2C(cpu);                           /* call 0C6A:058C */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_00003A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B4E7_00007B;   /* je 0x007B */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B4E7_000054;   /* je 0x0054 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08A72(cpu);                           /* call 0862:0452 */
    mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x0)); /* mov byte ds:[0x3DEA], 0x0 */
    goto L_fn_0B4E7_00007B;                  /* jmp 0x007B */
L_fn_0B4E7_000054:;
    mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x1)); /* mov byte ds:[0x3DEA], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_089F8(cpu);                           /* call 0862:03D8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_087F5(cpu);                           /* call 0862:01D5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0B4E7_00007B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B4E7_0000B8;   /* je 0x00B8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEB), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B4E7_00008E;   /* je 0x008E */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
L_fn_0B4E7_00008E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_00009D:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07488(cpu);                           /* call 0693:0B58 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_0000A3:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3D1B);            /* mov ax, 0x3D1B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B4E7_0000B8:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void handle_ctrl_hotkeys(CPU *cpu);

static uint8_t flag_byte(int i)
{
    switch (i % 3) {
    case 0: return 0;
    case 1: return 1;
    default: return (uint8_t)fid_rand();
    }
}

int main(void)
{
    static const uint16_t scans[] = { 0x1F, 0x2D, 0x2F, 0x32, 0x1E, 0x20, 0x2E, 0x30, 0x31, 0x33 };
    fid_init(0x0B4E70001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        ctrl_down = (i % 4) != 0;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x9AB3, (i % 5) == 4 ? fid_rand16() : scans[(i / 5) % 10]);
        fid_poke8(c.ds, 0x3DED, flag_byte(i));
        fid_poke8(c.ds, 0x3DEA, flag_byte(i / 3));
        fid_poke8(c.ds, 0x3DEC, flag_byte(i / 2));
        fid_poke8(c.ds, 0x3DEB, flag_byte(i / 5));
        fid_poke8(c.ds, 0x3DFF, (uint8_t)fid_rand());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0B4E7_lifted, handle_ctrl_hotkeys, &c);
    }
    fid_done("fn_0B4E7");
    return 0;
}
