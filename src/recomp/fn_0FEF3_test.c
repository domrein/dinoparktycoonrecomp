/*
 * Fidelity test for fn_0FEF3 (replace_sprite_colour).
 * DS = 0x2000. The sprite record is at 3000:0100 (far argument). Its handle
 * +0x15/+0x17 is random. lock_handle fn_2F498, unlock_handle fn_2F5A7 and
 * the stack check fn_031FF are recording stubs (callee_stub.h), which
 * record the arguments and scramble AX, BX, CX, DX and flags.
 * The lock stub returns DX:AX = 4000:0200 and, on some cases, rewrites the
 * record's +0x11 offset and +0x13 length, which the function reads after
 * the call. The length is bounded to 0..48; the data at 4000:0200 + offset
 * is filled with a few distinct bytes so both the match and mismatch paths
 * run, including length 0 (loop not entered) and SI wrapping.
 * Old/new colour bytes random, sometimes equal.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"
static uint16_t g_skip, g_len;
static int g_mutate;

void fn_2F498(CPU *cpu)
{
    fid_stub(cpu, 0x2F498, 1);
    cpu->dx = 0x4000;
    cpu->ax = 0x0200;
    if (g_mutate) {
        mem_write16(cpu, 0x3000, 0x0100 + 0x11, g_skip);
        mem_write16(cpu, 0x3000, 0x0100 + 0x13, g_len);
    }
}

void fn_2F5A7(CPU *cpu)
{
    fid_stub(cpu, 0x2F5A7, 1);
}

void replace_sprite_colour(CPU *cpu);

static void fn_0FEF3_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FEF3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0FEF3_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0FEF3_00000F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xF], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11))); /* mov ax, word es:[bx+0x11] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0FEF3_00005A;                  /* jmp 0x005A */
L_fn_0FEF3_000039:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xD] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp al, byte ss:[bp+0xA] */
    if (cc_ne(cpu)) goto L_fn_0FEF3_000059;  /* jne 0x0059 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xD] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
L_fn_0FEF3_000059:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0FEF3_00005A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13)), cpu->si); /* cmp word es:[bx+0x13], si */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_0FEF3_000039;   /* ja 0x0039 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x0FEF30001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[4];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        args[0] = 0x0100; args[1] = 0x3000;
        args[2] = (uint16_t)((i & 1) ? fid_rand16() : (0xAB00 | (i % 5)));
        args[3] = (uint16_t)(0xCD00 | ((i + 2) % 5));
        fid_poke16(0x3000, 0x0100 + 0x15, fid_rand16());
        fid_poke16(0x3000, 0x0100 + 0x17, fid_rand16());
        g_skip = (i % 7 == 0) ? 0xFFF0 : (uint16_t)(i % 6);
        g_len = (i % 11 == 0) ? 0 : (uint16_t)(i % 49);
        g_mutate = (i & 2) != 0;
        fid_poke16(0x3000, 0x0100 + 0x11, g_mutate ? fid_rand16() : g_skip);
        fid_poke16(0x3000, 0x0100 + 0x13, g_mutate ? (uint16_t)(fid_rand16() % 49) : g_len);
        fid_poke16(0x3000, 0x0100 + 0xD, 0x7777);
        fid_poke16(0x3000, 0x0100 + 0xF, 0x7777);
        for (int k = 0; k < 80; k++)
            fid_poke8(0x4000, (uint16_t)(0x0200 - 16 + k), (uint8_t)((fid_rand() % 3 == 0) ? (args[2] & 0xFF) : (fid_rand() % 5)));

        fid_far_frame(&c, args, 4, 0x1111, ret_ip_for(i));
        fid_run(fn_0FEF3_lifted, replace_sprite_colour, &c);
    }
    fid_done("fn_0FEF3");
    return 0;
}
