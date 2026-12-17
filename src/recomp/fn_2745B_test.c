/*
 * Fidelity test for fn_2745B. The lifted body is copied verbatim as fn_2745B_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * fn_17C46 is a recorded stub. In 4 of 5 cases the id is 0..8, the event
 * 0..4, DG_SCROLL -8..0x148 and the speed -8..8, so both clamps and every
 * branch run.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_17C46, 0x17C46)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0D885, 0x0D885)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0F033, 0x0F033)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_071EF, 0x071EF)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0BCB4, 0x0BCB4)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0B73A, 0x0B73A)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_08F75, 0x08F75)   /* only in the unreachable tail of the lifted copy */
FID_FAR_STUB(fn_0E659, 0x0E659)   /* only in the unreachable tail of the lifted copy */

#define CLEANED scroll_park_view

static void fn_2745B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2745B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2745B_000016;   /* ja 0x0016 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2745B_000016:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_2745B_00003D;   /* je 0x003D */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_2745B_000024;   /* je 0x0024 */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_000024:;
    mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0x0)); /* mov word ds:[0x6BBA], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_2745B_000033;   /* je 0x0033 */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_000033:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_00003D:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_2745B_00004B;   /* je 0x004B */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_2745B_000053;   /* je 0x0053 */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_00004B:;
    mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0xFFFC)); /* mov word ds:[0x6BBA], 0xFFFC */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_000053:;
    mem_write16(cpu, cpu->ds, 0x6BBA, (uint16_t)(0x4)); /* mov word ds:[0x6BBA], 0x4 */
    goto L_fn_2745B_00005B;                  /* jmp 0x005B */
L_fn_2745B_00005B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBA)); /* mov ax, word ds:[0x6BBA] */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), cpu->ax))); /* add word ds:[0x3DEE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ge(cpu)) goto L_fn_2745B_000071;  /* jge 0x0071 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    goto L_fn_2745B_00007F;                  /* jmp 0x007F */
L_fn_2745B_000071:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
    if (cc_le(cpu)) goto L_fn_2745B_00007F;  /* jle 0x007F */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x140)); /* mov word ds:[0x3DEE], 0x140 */
L_fn_2745B_00007F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17C46(cpu);                           /* call 13C5:3FF6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2745B_0000A1;   /* ja 0x00A1 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2745B_0000A1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BBF);            /* mov ax, 0x6BBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2B)); /* mov word ds:[0x97E3], 0x2B */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3B)); /* mov word ds:[0x97EB], 0x3B */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF)); /* mov word ds:[0x97EF], 0xF */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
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
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x2745B);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        if (i % 5) { args[0] = (uint16_t)(fid_rand() % 9); args[1] = (uint16_t)(fid_rand() % 5); }
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        if (i % 5) {
            fid_poke16(c.ds, 0x3DEE, (uint16_t)((int)(fid_rand() % 0x151) - 8));
            fid_poke16(c.ds, 0x6BBA, (uint16_t)((int)(fid_rand() % 17) - 8));
        }
        fid_run(fn_2745B_lifted, CLEANED, &c);
    }
    fid_done("fn_2745B");
    return 0;
}
