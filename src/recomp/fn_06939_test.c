/*
 * Fidelity test for fn_06939. The lifted body is copied verbatim as
 * fn_06939_lifted (with the dead restore_cursor copy past its retf).
 * Harness: src/recomp/test/harness.h with the fn_031FF stub; dispatch_far
 * (the driver slots ds:[0xA2C6] / ds:[0xA250]) is recorded by the
 * harness. fn_072B0 and the host hook settings_paint_under_cursor are
 * stubbed: they record SP and their argument word and scramble AX. Mouse,
 * hotspot, cursor size, pointer-rect right edge, mode and saved flag are
 * randomised around the clip edges. Full CPU, full memory and the event
 * log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_06939_lifted

void settings_paint_under_cursor(CPU *cpu)
{
    fid_rec(cpu, 'H', 0x5E77, cpu->sp);
    cpu->ax = (uint16_t)fid_input();
}

void fn_072B0(CPU *cpu)
{
    fid_rec(cpu, 'S', 0x072B0, cpu->sp);
    fid_rec(cpu, 'C', 0x072B0, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4)));
    cpu->ax = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void fn_06939_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06939");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06939_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06939_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06939_000039;  /* jle 0x0039 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06939_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000043;   /* je 0x0043 */
    goto L_fn_06939_0000D3;                  /* jmp 0x00D3 */
L_fn_06939_000043:;
    /* Capture the hamburger with the background, so a later restore
     * puts the plaque back instead of the park that was under it. */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(0xFC80)); /* mov word ds:[0x7B88], 0xFC80 */
    mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(0xFDE8)); /* mov word ds:[0x7B86], 0xFDE8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_l(cpu)) goto L_fn_06939_000070;   /* jl 0x0070 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06939_000070:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_06939_000076;  /* jge 0x0076 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_06939_000076:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_00009D;   /* je 0x009D */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06939_0000B4;                  /* jmp 0x00B4 */
L_fn_06939_00009D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06939_0000B4:;
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->si)); /* mov word ds:[0xA9], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->di)); /* mov word ds:[0xAD], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x0977 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
L_fn_06939_0000D3:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06939_0000E5;   /* ja 0x00E5 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06939_0000E5:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06939_0000FF;  /* jle 0x00FF */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_06939_0000FF:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000152;   /* je 0x0152 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000136;   /* je 0x0136 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06939_000136:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06939_000152:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x06939);
    for (int i = 0; i < 6000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        uint16_t big = (i % 10 == 0);
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp - 8 + 1 + fid_rand() % 50) : (uint16_t)(c.sp - 8 - fid_rand() % 50));
        fid_poke16(c.ds, 0x7BBA, big ? fid_rand16() : (uint16_t)(fid_rand() % 340));
        fid_poke16(c.ds, 0x7BBC, big ? fid_rand16() : (uint16_t)(fid_rand() % 220));
        fid_poke16(c.ds, 0x7BBE, big ? fid_rand16() : (uint16_t)(fid_rand() % 20));
        fid_poke16(c.ds, 0x7BC0, big ? fid_rand16() : (uint16_t)(fid_rand() % 20));
        fid_poke8(c.ds, 0x7BC2, (uint8_t)fid_rand());
        fid_poke8(c.ds, 0x7BC3, (uint8_t)fid_rand());
        fid_poke16(c.ds, 0x7BCC, (i % 3 == 0) ? 0x140 : (i % 3 == 1) ? 0x145 : fid_rand16());
        fid_poke16(c.ds, 0xAF, (i % 4 == 0) ? fid_rand16() : 0);
        fid_poke16(c.ds, 0xA27E, (i % 2) ? 0 : fid_rand16());
        fid_run(fn_06939_lifted, CLEANED, &c);
    }
    fid_done("fn_06939");
    return 0;
}
