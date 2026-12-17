/*
 * Fidelity test for fn_17C46. The lifted body is copied verbatim as fn_17C46_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF is the harness stub. fn_071EF records its two argument words,
 * pops its far frame and scripts AX, BX, CX, DX and ES. Cases cover the
 * argument zero and non-zero, ds:[0x9AAF] and ds:[0x9AB9] zero and
 * non-zero, mouse x around 160 (159, 160 and random), DG_SCROLL at 0, at
 * 320 and in between, so every step, clamp and arrow state is reached.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED update_scroll_arrows_and_target

static void fn_17C46_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17C46");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_17C46_000015;   /* ja 0x0015 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_17C46_000015:;
    mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x0)); /* mov word ds:[0x97DD], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_00002E;   /* je 0x002E */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_17C46_00002E;  /* jne 0x002E */
    mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x1)); /* mov word ds:[0x452A], 0x1 */
    goto L_fn_17C46_000034;                  /* jmp 0x0034 */
L_fn_17C46_00002E:;
    mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
L_fn_17C46_000034:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452A), 0x0); /* cmp word ds:[0x452A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_17C46_000042;  /* jne 0x0042 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB9), 0x0); /* cmp word ds:[0x9AB9], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
L_fn_17C46_000042:;
    mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x8)); /* mov word ds:[0x97DD], 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x452A), 0x0); /* cmp word ds:[0x452A], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB9), 0x0); /* cmp word ds:[0x9AB9], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_00005C;   /* je 0x005C */
    mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x10)); /* mov word ds:[0x97DD], 0x10 */
L_fn_17C46_00005C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), 0xA0); /* cmp word ds:[0x7BBA], 0xA0 */
    if (cc_ge(cpu)) goto L_fn_17C46_000069;  /* jge 0x0069 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_17C46_00006B;                  /* jmp 0x006B */
L_fn_17C46_000069:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_17C46_00006B:;
    mem_write16(cpu, cpu->ds, 0x9AAD, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAD], ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_17C46_00007E;   /* je 0x007E */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_17C46_0000B2;                  /* jmp 0x00B2 */
L_fn_17C46_00007E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_17C46_00008C;  /* jne 0x008C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_17C46_00009B;  /* jne 0x009B */
L_fn_17C46_00008C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
    if (cc_ne(cpu)) goto L_fn_17C46_0000A7;  /* jne 0x00A7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_17C46_0000A7;  /* jne 0x00A7 */
L_fn_17C46_00009B:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_17C46_0000B2;                  /* jmp 0x00B2 */
L_fn_17C46_0000A7:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AAD)); /* mov ax, word ds:[0x9AAD] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
L_fn_17C46_0000B2:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x97DD), 0x0); /* cmp word ds:[0x97DD], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_000115;   /* je 0x0115 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x97DD), 0x10); /* cmp word ds:[0x97DD], 0x10 */
    if (cc_ge(cpu)) goto L_fn_17C46_0000D5;  /* jge 0x00D5 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
    goto L_fn_17C46_0000D8;                  /* jmp 0x00D8 */
L_fn_17C46_0000D5:;
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
L_fn_17C46_0000D8:;
    mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(cpu->ax)); /* mov word ds:[0x97DD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAD), 0x0); /* cmp word ds:[0x9AAD], 0x0 */
    if (cc_e(cpu)) goto L_fn_17C46_000100;   /* je 0x0100 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), cpu->ax))); /* sub word ds:[0x3C58], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), 0x0); /* cmp word ds:[0x3C58], 0x0 */
    if (cc_ge(cpu)) goto L_fn_17C46_000115;  /* jge 0x0115 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x0)); /* mov word ds:[0x3C58], 0x0 */
    goto L_fn_17C46_000115;                  /* jmp 0x0115 */
    goto L_fn_17C46_000115;                  /* jmp 0x0115 */
L_fn_17C46_000100:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97DD)); /* mov ax, word ds:[0x97DD] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), cpu->ax))); /* add word ds:[0x3C58], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C58), 0x140); /* cmp word ds:[0x3C58], 0x140 */
    if (cc_le(cpu)) goto L_fn_17C46_000115;  /* jle 0x0115 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x140)); /* mov word ds:[0x3C58], 0x140 */
L_fn_17C46_000115:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_071EF(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x071EF, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4)) |
            ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6)) << 16));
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
    fid_init(0x17C46);
    for (int i = 0; i < 6000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        {
            static const uint16_t mx[4] = { 159, 160, 0, 319 };
            uint16_t s;
            if (i % 3 != 0) args[0] = 0;
            fid_poke16(c.ds, 0x9AAF, (i & 1) ? (uint16_t)(1 + fid_rand() % 0xFFFF) : 0);
            fid_poke16(c.ds, 0x9AB9, (i & 2) ? (uint16_t)(1 + fid_rand() % 0xFFFF) : 0);
            fid_poke16(c.ds, 0x7BBA, (i % 5 < 4) ? mx[i % 4] : (uint16_t)((int)(fid_rand() % 400) - 40));
            s = (i % 7 == 0) ? 0 : (i % 7 == 1) ? 0x140 : (i % 7 == 2) ? (uint16_t)(fid_rand() % 20) :
                (i % 7 == 3) ? (uint16_t)(0x140 - fid_rand() % 20) : (uint16_t)(fid_rand() % 0x141);
            fid_poke16(c.ds, DG_SCROLL, s);
        }
        fid_far_frame(&c, args, 1, fid_rand16(), ret);
        fid_run(fn_17C46_lifted, CLEANED, &c);
    }
    fid_done("fn_17C46");
    return 0;
}
