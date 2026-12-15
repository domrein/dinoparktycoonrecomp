/*
 * Fidelity test for fn_08FB5. The lifted body is copied verbatim as fn_08FB5_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF is the harness stub. fn_0037E is stubbed: it records its
 * argument, pops its far frame and scripts AX, BX, CX, DX and ES. Cases
 * cover the hardware byte and driver word zero and non-zero and sound
 * numbers around 0x3C..0x44.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED play_sound_effect

static void fn_08FB5_lifted(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08FB5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_000012:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEC)); /* mov al, byte ds:[0x3DEC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
    flags_cmp16(cpu, cpu->si, 0x3C);         /* cmp si, 0x3C */
    if (cc_l(cpu)) goto L_fn_08FB5_00002F;   /* jl 0x002F */
    flags_cmp16(cpu, cpu->si, 0x44);         /* cmp si, 0x44 */
    if (cc_g(cpu)) goto L_fn_08FB5_00002F;   /* jg 0x002F */
    cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
L_fn_08FB5_00002F:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0037E(cpu);                           /* call 0000:037E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_08FB5_000038:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_000046;   /* ja 0x0046 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_000046:;
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08F75(cpu);                           /* call 0xFFC0 */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086CC(cpu);                           /* call 0xF717 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00690(cpu);                           /* call 0000:0690 */
L_fn_08FB5_000061:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08FB5(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_004C9(cpu);                           /* call 0000:04C9 */
L_fn_08FB5_00007F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_00008B;   /* ja 0x008B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_00008B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08FB5_000095:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09054(cpu);                           /* call 0x009F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_0000AA;   /* ja 0x00AA */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_0000AA:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08FB5_0000BA;   /* je 0x00BA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_08FB5_0000BD;  /* jne 0x00BD */
L_fn_08FB5_0000BA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08FB5_0000BD:;
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002B5(cpu);                           /* call 0000:02B5 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0037E(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x0037E, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->cx = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->es = (uint16_t)fid_input();
}

int main(void)
{
    fid_init(0x08FB5);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        if (i % 4 != 3) args[0] = (uint16_t)(0x38 + fid_rand() % 16);
        fid_poke8(c.ds, DG_SFX_HW, (i & 1) ? (uint8_t)(1 + fid_rand() % 255) : 0);
        fid_poke16(c.ds, 0x46E, (i & 2) ? (uint16_t)(1 + fid_rand() % 0xFFFF) : 0);
        fid_far_frame(&c, args, 1, fid_rand16(), ret);
        fid_run(fn_08FB5_lifted, CLEANED, &c);
    }
    fid_done("fn_08FB5");
    return 0;
}
