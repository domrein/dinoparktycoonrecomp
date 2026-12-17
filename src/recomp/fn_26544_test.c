/*
 * Fidelity test for fn_26544. The lifted body is copied verbatim as fn_26544_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Callees are recorded stubs. Byte ds:[0x4292] is zeroed in half the cases
 * so both values of the neg / sbb / inc inverse run.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0E7F5, 0x0E7F5)
FID_FAR_STUB(fn_0FB30, 0x0FB30)
FID_FAR_STUB(fn_0D885, 0x0D885)
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_0C2C3, 0x0C2C3)
FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_26C68, 0x26C68)
FID_FAR_STUB(fn_262B0, 0x262B0)
FID_FAR_STUB(fn_0BCB4, 0x0BCB4)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)
FID_FAR_STUB(fn_0B73A, 0x0B73A)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0E659, 0x0E659)

#define CLEANED enter_text_screen

static void fn_26544_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26544");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26544_000012;   /* ja 0x0012 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26544_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(0x9B)); /* mov word ds:[0xBE54], 0x9B */
    mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x0)); /* mov word ds:[0xBE52], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBE50, (uint16_t)(0xA5)); /* mov word ds:[0xBE50], 0xA5 */
    mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0x78)); /* mov word ds:[0xBE4E], 0x78 */
    mem_write16(cpu, cpu->ds, 0xBE4C, (uint16_t)(0x1)); /* mov word ds:[0xBE4C], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x9)); /* mov word ds:[0xBE56], 0x9 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6AB3)); /* mov word ds:[0xBE46], 0x6AB3 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6AB3);            /* mov ax, 0x6AB3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E7F5(cpu);                           /* call 0D88:0F75 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ds, 0xBE4A, (uint16_t)(0x27)); /* mov word ds:[0xBE4A], 0x27 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FB30(cpu);                           /* call 0F0B:0A80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6ABE);            /* mov ax, 0x6ABE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(0x8);               /* mov si, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3))); /* mov al, byte es:[bx+0xE3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x69A6);            /* mov ax, 0x69A6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26C68(cpu);                           /* call 0x0724 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_262B0(cpu);                           /* call 0xFD6C */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2619)); /* mov word ds:[0x97E5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x100)); /* mov word ds:[0x97E3], 0x100 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2619)); /* mov word ds:[0x97ED], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x30)); /* mov word ds:[0x97EB], 0x30 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2619)); /* mov word ds:[0x97F1], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x7)); /* mov word ds:[0x97EF], 0x7 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26544_0001BA:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x26544);
    for (int i = 0; i < 2000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        if (i & 1) fid_poke16(c.ds, 0x4292, (uint16_t)(fid_rand16() & 0xFF00));
        fid_run(fn_26544_lifted, CLEANED, &c);
    }
    fid_done("fn_26544");
    return 0;
}
