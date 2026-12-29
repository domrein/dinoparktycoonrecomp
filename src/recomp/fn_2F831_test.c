/*
 * Fidelity test for realloc_mem (fn_2F831).
 * Far function. Arguments: far pointer ss:[bp+6..bp+8] (0:0 on 1/4 of
 * cases, otherwise a random pointer) and size ss:[bp+0xA]. The handle
 * table segment ds:[0x7424] is 0x2800.
 * Stub quirks: resize_handle_block (fn_2F6A1) is recorded as a near
 * call (the caller pushes CS and 0xFFFF) and pops that 4-byte frame; it
 * sometimes rewrites the temporary handle at 2800:0000 (offset and
 * segment), as a move would, and changes ES. alloc_mem (fn_2EFE1) is
 * recorded the same way and returns a scripted DX:AX.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void realloc_mem(CPU *cpu);

void fn_2F6A1(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x2F6A1, cpu->sp);
    for (int k = 0; k < 8; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint32_t r = fid_input();
    if (r & 1)
        mem_write16(cpu, 0x2800, 0x2, (uint16_t)(r >> 8));
    if (r & 2)
        mem_write16(cpu, 0x2800, 0x0, (uint16_t)(r >> 4));
    cpu->es = (uint16_t)(r >> 16);
    cpu->ax = (uint16_t)r;
}

void fn_2EFE1(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x2EFE1, cpu->sp);
    (void)pop16(cpu);
    (void)pop16(cpu);
    uint32_t r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
}

static void fn_2F831_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F831");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    { uint16_t _r = cpu->dx | cpu->di; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, di */
    if (cc_e(cpu)) goto L_fn_2F831_000041;   /* je 0x0041 */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->di)); /* mov word es:[0x0], di */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_2EE1);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F6A1(cpu);                           /* call 0xFE70 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov ax, word es:[0x0] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
L_fn_2F831_00003B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2F831_000041:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_2EE1);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EFE1(cpu);                           /* call 0xF7B0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_2F831_00003B;                  /* jmp 0x003B */
}


int main(void)
{
    fid_init(0x2F831001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[3];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7424, 0x2800);
        args[0] = (i % 4 == 0) ? 0 : fid_rand16();
        args[1] = (i % 4 == 0) ? 0 : (uint16_t)(0x3000 + fid_rand() % 0x100);
        if (i % 8 == 1) args[0] = 0; /* zero offset, nonzero segment */
        args[2] = fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 3, 0x2EE1, ret_ip);
        fid_run(fn_2F831_lifted, realloc_mem, &c);
    }
    fid_done("fn_2F831");
    return 0;
}
