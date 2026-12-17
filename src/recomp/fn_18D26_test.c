/*
 * Fidelity test for fn_18D26. The lifted body is copied verbatim as
 * fn_18D26_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. Every callee records SP and its argument words, returns scripted
 * DX:AX (so the AH of the mov al / push ax words varies) and pops its
 * frame. The dirty-map byte and ds:[0x3F60] are randomised. Full CPU,
 * full memory and the event log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_18D26_lifted

static void stub(CPU *cpu, uint32_t tag, int n)
{
    fid_rec(cpu, 'S', tag, cpu->sp);
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    cpu->ax = (uint16_t)fid_input();
    cpu->dx = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_0D885(CPU *cpu) { stub(cpu, 0x0D885, 2); }
void fn_071EF(CPU *cpu) { stub(cpu, 0x071EF, 2); }
void fn_0C2C3(CPU *cpu) { stub(cpu, 0x0C2C3, 1); }
void fn_0BB0B(CPU *cpu) { stub(cpu, 0x0BB0B, 0); }
void fn_0F033(CPU *cpu) { stub(cpu, 0x0F033, 4); }
void fn_0C2EF(CPU *cpu) { stub(cpu, 0x0C2EF, 0); }
void fn_08DB7(CPU *cpu) { stub(cpu, 0x08DB7, 2); }
void fn_0B354(CPU *cpu) { stub(cpu, 0x0B354, 1); }
void fn_0B73A(CPU *cpu) { stub(cpu, 0x0B73A, 2); }
void fn_08F75(CPU *cpu) { stub(cpu, 0x08F75, 0); }
void fn_0E659(CPU *cpu) { stub(cpu, 0x0E659, 1); }

static void fn_18D26_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18D26");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_18D26_00000B;   /* ja 0x000B */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_18D26_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5751);            /* mov ax, 0x5751 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xE46)); /* mov word ds:[0x97E3], 0xE46 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xE13)); /* mov word ds:[0x97EB], 0xE13 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xDDB)); /* mov word ds:[0x97EF], 0xDDB */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x575D);            /* mov ax, 0x575D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5769);            /* mov ax, 0x5769 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x18D26);
    for (int i = 0; i < 2000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp + 1 + fid_rand() % 50) : (uint16_t)(c.sp - fid_rand() % 50));
        fid_poke8(c.ds, 0x4292, (i % 2) ? 0 : (uint8_t)fid_rand());
        fid_poke16(c.ds, 0x3F60, (i % 5 == 0) ? 0 : fid_rand16());
        fid_run(fn_18D26_lifted, CLEANED, &c);
    }
    fid_done("fn_18D26");
    return 0;
}
