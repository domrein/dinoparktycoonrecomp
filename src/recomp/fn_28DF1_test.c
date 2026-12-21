/*
 * Fidelity test for fn_28DF1 (run_auction_scene).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void run_auction_scene(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_0C4EE, 0x0C4EE)
FID_FAR_STUB(fn_0D885, 0x0D885)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_0F033, 0x0F033)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_08DB7, 0x08DB7)
FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_0B73A, 0x0B73A)
FID_FAR_STUB(fn_0172F, 0x0172F)
FID_FAR_STUB(fn_0C5AC, 0x0C5AC)
FID_NEAR_STUB(fn_27B6F, 0x27B6F)
FID_NEAR_STUB(fn_27B0F, 0x27B0F)
FID_FAR_STUB(fn_0E659, 0x0E659)

static void fn_28DF1_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28DF1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28DF1_000011;   /* ja 0x0011 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28DF1_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ds, 0xBE5C, (uint16_t)(0x0)); /* mov word ds:[0xBE5C], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C00), 0xFFFF); /* cmp word ds:[0x6C00], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28DF1_00002A;  /* jne 0x002A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C00], ax */
L_fn_28DF1_00002A:;
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C4EE(cpu);                           /* call 0B29:125E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F26);            /* mov ax, 0x6F26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x27B0)); /* mov word ds:[0x97E5], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x563)); /* mov word ds:[0x97E3], 0x563 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x27B0)); /* mov word ds:[0x97ED], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1100)); /* mov word ds:[0x97EB], 0x1100 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x27B0)); /* mov word ds:[0x97F1], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF6E)); /* mov word ds:[0x97EF], 0xF6E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x27B0)); /* mov word ds:[0x97F5], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x126C)); /* mov word ds:[0x97F3], 0x126C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F32);            /* mov ax, 0x6F32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F3F);            /* mov ax, 0x6F3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F4B);            /* mov ax, 0x6F4B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F58);            /* mov ax, 0x6F58 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F65);            /* mov ax, 0x6F65 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F72);            /* mov ax, 0x6F72 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
    mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F7E);            /* mov ax, 0x6F7E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAAA, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAAA], dx */
    mem_write16(cpu, cpu->ds, 0xBAA8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA8], ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0x6)); /* mov word ds:[0x5858], 0x6 */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) goto L_fn_28DF1_000181;   /* jg 0x0181 */
    if (cc_l(cpu)) goto L_fn_28DF1_000178;   /* jl 0x0178 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x1); /* cmp word ds:[0xBAD4], 0x1 */
    if (cc_ae(cpu)) goto L_fn_28DF1_000181;  /* jae 0x0181 */
L_fn_28DF1_000178:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov dx, word ds:[0xBAD6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov ax, word ds:[0xBAD4] */
    goto L_fn_28DF1_000186;                  /* jmp 0x0186 */
L_fn_28DF1_000181:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_28DF1_000186:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x585C)); /* push word ds:[0x585C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x585A)); /* push word ds:[0x585A] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_l(cpu)) goto L_fn_28DF1_0001B3;   /* jl 0x01B3 */
    if (cc_g(cpu)) goto L_fn_28DF1_00019F;   /* jg 0x019F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_28DF1_0001B3;  /* jbe 0x01B3 */
L_fn_28DF1_00019F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5858)); /* mov ax, word ds:[0x5858] */
    mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
    mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
    mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
L_fn_28DF1_0001B3:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE5C), 0x0); /* cmp word ds:[0xBE5C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28DF1_0001E7;  /* jne 0x01E7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x5); /* cmp word ds:[0x3C5C], 0x5 */
    if (cc_e(cpu)) goto L_fn_28DF1_0001E7;   /* je 0x01E7 */
    mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B6F(cpu);                           /* call 0xED7E */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x1); /* cmp byte ds:[0x3E02], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28DF1_0001DD;  /* jne 0x01DD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6C00)); /* mov ax, word ds:[0x6C00] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
L_fn_28DF1_0001DD:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B0F(cpu);                           /* call 0xED1E */
    mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C00], 0xFFFF */
L_fn_28DF1_0001E7:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x28DF10001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 3 != 2) {
            fid_poke16(c.ds, 0x6C00, (i % 2) ? 0xFFFF : (uint16_t)(i % 9));
            fid_poke16(c.ds, 0xBAD6, (uint16_t)((i % 3) - 1));
            fid_poke16(c.ds, 0xBAD4, (i % 4) < 2 ? (uint16_t)(i % 2) : (uint16_t)fid_rand16());
            fid_poke16(c.ds, 0xBE5C, (i % 5) == 0 ? 1 : 0);
            fid_poke16(c.ds, 0x3C5C, (i % 5) == 1 ? 5 : (uint16_t)(i % 4));
            fid_poke8(c.ds, 0x3E02, (uint8_t)(i % 2));
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x27B0, ret_ip);
        fid_run(fn_28DF1_lifted, run_auction_scene, &c);
    }
    fid_done("fn_28DF1");
    return 0;
}
