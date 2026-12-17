/*
 * Fidelity test for fn_10E25. The lifted body is copied verbatim as fn_10E25_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF is the harness stub. fn_10DBC, fn_0FB30, fn_0C3F6 and fn_0C434
 * record their address and every argument word (later pushes overwrite
 * them on the stack), pop the two-word frame and script AX, BX, CX, DX
 * and ES. Cases cover the cache hit and miss, x and y on both sides of the
 * 320/200 clamp, and mode zero and non-zero.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED blit_buffer_clamped_to_screen

static void fn_10E25_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10E25");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10E25_000016;   /* ja 0x0016 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10E25_000016:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A2)); /* mov ax, word ds:[0x42A2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A0)); /* mov dx, word ds:[0x42A0] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x91D7)); /* cmp ax, word ds:[0x91D7] */
    if (cc_ne(cpu)) goto L_fn_10E25_000029;  /* jne 0x0029 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x91D5)); /* cmp dx, word ds:[0x91D5] */
    if (cc_e(cpu)) goto L_fn_10E25_000046;   /* je 0x0046 */
L_fn_10E25_000029:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x91D7)); /* push word ds:[0x91D7] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x91D5)); /* push word ds:[0x91D5] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10DBC(cpu);                           /* call 0xFF97 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D7)); /* mov ax, word ds:[0x91D7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D5)); /* mov dx, word ds:[0x91D5] */
    mem_write16(cpu, cpu->ds, 0x42A2, (uint16_t)(cpu->ax)); /* mov word ds:[0x42A2], ax */
    mem_write16(cpu, cpu->ds, 0x42A0, (uint16_t)(cpu->dx)); /* mov word ds:[0x42A0], dx */
L_fn_10E25_000046:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E0))); /* add ax, word ds:[0xA2E0] */
    flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
    if (cc_l(cpu)) goto L_fn_10E25_00005A;   /* jl 0x005A */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E0))); /* sub ax, word ds:[0xA2E0] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_10E25_00005A:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E2))); /* add ax, word ds:[0xA2E2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_l(cpu)) goto L_fn_10E25_00006E;   /* jl 0x006E */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E2))); /* sub ax, word ds:[0xA2E2] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_10E25_00006E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FB30(cpu);                           /* call 0F0B:0A80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add si, word ds:[0x3DEE] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_10E25_0000B0;  /* jne 0x00B0 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C3F6(cpu);                           /* call 0B29:1166 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_10E25_0000B0:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C434(cpu);                           /* call 0B29:11A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10E25_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10E25_0000D1:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2F0)); /* push word ds:[0xA2F0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EE)); /* push word ds:[0xA2EE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA382)); /* push word ds:[0xA382] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA380)); /* push word ds:[0xA380] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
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
void fn_10DBC(CPU *cpu) { stub(cpu, 0x10DBC, 2); }
void fn_0FB30(CPU *cpu) { stub(cpu, 0x0FB30, 9); }
void fn_0C3F6(CPU *cpu) { stub(cpu, 0x0C3F6, 4); }
void fn_0C434(CPU *cpu) { stub(cpu, 0x0C434, 4); }

int main(void)
{
    fid_init(0x10E25);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        {
            uint16_t w = (uint16_t)(1 + fid_rand() % 120), h = (uint16_t)(1 + fid_rand() % 80);
            if (i & 1) args[0] = (uint16_t)(fid_rand() & 0xFF00);   /* low byte 0, word maybe not */
            if (i % 4 == 0) args[0] = 0;
            args[1] = (uint16_t)((int)(fid_rand() % 360) - 20);
            args[2] = (uint16_t)((int)(fid_rand() % 240) - 20);
            if (i % 8 == 3) args[1] = (uint16_t)(0x140 - w);
            if (i % 8 == 5) args[2] = (uint16_t)(0xC8 - h);
            fid_poke16(c.ds, 0xA2E0, w);
            fid_poke16(c.ds, 0xA2E2, h);
            fid_poke16(c.ds, DG_SCROLL, (uint16_t)(fid_rand() % 0x141));
            if (i % 3 != 0) {
                fid_poke16(c.ds, 0x42A0, fid_rand16());
                fid_poke16(c.ds, 0x42A2, fid_rand16());
                fid_poke16(c.ds, 0x91D5, (i % 3 == 1) ? fid_rand16() : 0);
            }
            if (i % 3 == 1) {
                uint16_t a = fid_rand16(), d = fid_rand16();
                fid_poke16(c.ds, 0x42A2, a); fid_poke16(c.ds, 0x91D7, a);
                fid_poke16(c.ds, 0x42A0, d); fid_poke16(c.ds, 0x91D5, (i & 4) ? d : (uint16_t)(d + 1));
            }
        }
        fid_far_frame(&c, args, 3, fid_rand16(), ret);
        fid_run(fn_10E25_lifted, CLEANED, &c);
    }
    fid_done("fn_10E25");
    return 0;
}
