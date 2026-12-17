/*
 * Fidelity test for fn_06A8D. The lifted body is copied verbatim as fn_06A8D_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF is the harness stub. dispatch_far (slots 0xA2C6 and 0xA24C) is
 * a local recorder that logs seg:off and 8 argument words. fn_079CB and
 * fn_072B0 record their address and argument, pop the two-word frame and
 * script AX, BX, CX, DX and ES. The host hook settings_paint_under_cursor
 * is stubbed to record SP. Cases cover the cursor flag, both video modes,
 * both 0x4292 states, a negative left edge and the bottom and right cuts,
 * including top + height exactly 200.
 */
#define FID_STUB_031FF
#define dispatch_far fid_harness_dispatch_far
#include "gen/recomp_all.h"
#include "test/harness.h"

/* The harness dispatch_far (renamed above) records only seg:off; this
 * recorder also logs the 8 words above the far frame, because later
 * pushes overwrite the driver arguments on the stack. */
#undef dispatch_far
void dispatch_far(CPU *cpu, unsigned seg, unsigned off);
void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'F', seg, off);
    for (int k = 0; k < 8; k++)
        fid_rec(cpu, 'A', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
}

#define CLEANED draw_mouse_cursor

static void fn_06A8D_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06A8D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A8D_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A8D_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A8D_000039;  /* jle 0x0039 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06A8D_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_000043;  /* jne 0x0043 */
    goto L_fn_06A8D_0000D4;                  /* jmp 0x00D4 */
L_fn_06A8D_000043:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_079CB(cpu);                           /* call 0x0F3E */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_06A8D_000057;  /* jge 0x0057 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_06A8D_000057:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_le(cpu)) goto L_fn_06A8D_00006F;  /* jle 0x006F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06A8D_00006F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_00009B;   /* je 0x009B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B86)); /* push word ds:[0x7B86] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06A8D_0000BA;                  /* jmp 0x00BA */
L_fn_06A8D_00009B:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o=0xA24C; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA24C] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
L_fn_06A8D_0000BA:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x0823 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->si)); /* mov word ds:[0xB1], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->di)); /* mov word ds:[0xB5], di */
L_fn_06A8D_0000D4:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A8D_0000E7;   /* ja 0x00E7 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A8D_0000E7:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A8D_000101;  /* jle 0x0101 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06A8D_000101:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_00010B;  /* jne 0x010B */
    goto L_fn_06A8D_0001B3;                  /* jmp 0x01B3 */
L_fn_06A8D_00010B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_000148;   /* je 0x0148 */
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
    goto L_fn_06A8D_000173;                  /* jmp 0x0173 */
L_fn_06A8D_000148:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_000173;  /* jne 0x0173 */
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
L_fn_06A8D_000173:;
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
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07A43(cpu);                           /* call 0x0FB6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06A8D_0001AD:;
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
L_fn_06A8D_0001B3:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void stub(CPU *cpu, uint32_t addr, int nargs)
{
    uint32_t r;
    fid_rec(cpu, 'C', addr, (uint32_t)nargs);
    for (int k = 0; k < nargs; k++)
        fid_rec(cpu, 'A', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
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
void fn_079CB(CPU *cpu) { stub(cpu, 0x079CB, 0); }
void fn_072B0(CPU *cpu) { stub(cpu, 0x072B0, 1); }
void settings_paint_under_cursor(CPU *cpu) { fid_rec(cpu, 'H', 0, cpu->sp); }

int main(void)
{
    fid_init(0x06A8D);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        {
            uint8_t h = (uint8_t)(fid_rand() % 32), w = (uint8_t)(fid_rand() % 32);
            int16_t top = (int16_t)((int)(fid_rand() % 230) - 10);
            int16_t left = (int16_t)((int)(fid_rand() % 350) - 15);
            uint16_t hy = (uint16_t)(fid_rand() % 16), hx = (uint16_t)(fid_rand() % 16);
            if (i % 8 == 3) top = (int16_t)(200 - h);
            fid_poke16(c.ds, 0x7BC0, hy);
            fid_poke16(c.ds, 0x7BBC, (uint16_t)(top + hy));
            fid_poke16(c.ds, 0x7BBE, hx);
            fid_poke16(c.ds, 0x7BBA, (uint16_t)(left + hx));
            fid_poke8(c.ds, 0x7BC3, h);
            fid_poke8(c.ds, 0x7BC2, w);
            fid_poke16(c.ds, 0x7BCC, (i % 8 == 5) ? (uint16_t)(left + w) : (uint16_t)(300 + fid_rand() % 30));
            fid_poke16(c.ds, 0xAF, (i % 5 == 0) ? 0 : (uint16_t)(1 + fid_rand() % 0xFFFF));
            fid_poke16(c.ds, 0xA27E, (i & 2) ? (uint16_t)(1 + fid_rand() % 0xFFFF) : 0);
            fid_poke8(c.ds, 0x4292, (i & 4) ? (uint8_t)(1 + fid_rand() % 255) : 0);
        }
        fid_far_frame(&c, args, 0, fid_rand16(), ret);
        fid_run(fn_06A8D_lifted, CLEANED, &c);
    }
    fid_done("fn_06A8D");
    return 0;
}
