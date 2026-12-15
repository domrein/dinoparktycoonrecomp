/*
 * Fidelity test for fn_06B67. The lifted body is copied verbatim as fn_06B67_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF and fn_07A43 are recording stubs (fn_07A43 returns a scripted
 * AX); the slot calls go through the harness dispatch_far recorder. The
 * saved flag, driver flag, ds:[0x4295], ds:[0x4292], the 0x5913 pointer,
 * ds:[0x5911] and the cursor y are zeroed or bounded in rotation.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED restore_cursor_flip

static void fn_06B67_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06B67");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06B67_00000D;   /* ja 0x000D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06B67_00000D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06B67_000027;  /* jle 0x0027 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06B67_000027:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06B67_000031;  /* jne 0x0031 */
    goto L_fn_06B67_0000D9;                  /* jmp 0x00D9 */
L_fn_06B67_000031:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06B67_00006E;   /* je 0x006E */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B88)); /* mov si, word ds:[0x7B88] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B86)); /* mov ax, word ds:[0x7B86] */
    mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B88], ax */
    mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(cpu->si)); /* mov word ds:[0x7B86], si */
    goto L_fn_06B67_000099;                  /* jmp 0x0099 */
L_fn_06B67_00006E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06B67_000099;  /* jne 0x0099 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA244; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA244] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
L_fn_06B67_000099:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4295)); /* mov ax, word ds:[0x4295] */
    mem_write16(cpu, cpu->ds, 0xB7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07A43(cpu);                           /* call 0x0EDC */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06B67_0000D3:;
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
L_fn_06B67_0000D9:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

FID_FAR_STUB(fn_07A43, 0x07A43)

int main(void)
{
    fid_init(0x06B67);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        if (i % 4 == 0) fid_poke16(c.ds, 0xAF, 0);
        if (i % 2) fid_poke16(c.ds, 0xA27E, 0);
        if (i % 3 == 0) fid_poke16(c.ds, 0x4295, 0);
        if (i % 3 == 1) fid_poke8(c.ds, 0x4292, 0);
        if (i % 5 == 0) { fid_poke16(c.ds, 0x5913, 0); fid_poke16(c.ds, 0x5915, 0); }
        if (i % 7 == 0) fid_poke16(c.ds, 0x5911, 0);
        if (i % 2) fid_poke16(c.ds, 0xAB, (uint16_t)(fid_rand() % 230));
        if (i % 11 == 0) fid_poke8(c.ds, 0x7BC3, 0);
        fid_far_frame(&c, args, 0, fid_rand16(), ret);
        fid_run(fn_06B67_lifted, CLEANED, &c);
    }
    fid_done("fn_06B67");
    return 0;
}
