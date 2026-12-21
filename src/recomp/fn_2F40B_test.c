/*
 * Fidelity test for free_heap_block (fn_2F40B).
 * Near call, block header segment in ES. fn_031FF is the harness stub.
 * The heap is three blocks in segments 0x4000, 0x4000+s0, 0x4000+s0+s1
 * (sizes 1..8 paragraphs), ending at the end marker. The block to free is
 * one of the three; each block's flags byte is random with bit 0x80 set
 * half the time. Previous-block links are set. On some cases the sizes
 * are random words so the neighbour checks see other layouts.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void free_heap_block(CPU *cpu);


static void fn_2F40B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F40B");
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F40B_000043;   /* je 0x0043 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F40B_000043;  /* jne 0x0043 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F40B_000043;   /* je 0x0043 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
L_fn_2F40B_000043:;
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742A)); /* cmp bx, word ds:[0x742A] */
    if (cc_e(cpu)) goto L_fn_2F40B_00007E;   /* je 0x007E */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov dx, word es:[0x0] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F40B_00007E;  /* jne 0x007E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp cx, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F40B_00007E;   /* je 0x007E */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_2F40B_00007E:;
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2F40B0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        (void)args;
        uint16_t s0 = (uint16_t)(1 + fid_rand() % 8), s1 = (uint16_t)(1 + fid_rand() % 8), s2 = (uint16_t)(1 + fid_rand() % 8);
        uint16_t b0 = 0x4000, b1 = (uint16_t)(b0 + s0), b2 = (uint16_t)(b1 + s1);
        uint16_t end = (uint16_t)(b2 + s2);
        if ((i % 6) == 5) { s0 = fid_rand16(); s1 = fid_rand16(); s2 = fid_rand16(); }
        fid_poke16(b0, 0x2, s0); fid_poke16(b1, 0x2, s1); fid_poke16(b2, 0x2, s2);
        fid_poke16(b0, 0x0, fid_rand16()); fid_poke16(b1, 0x0, b0); fid_poke16(b2, 0x0, b1);
        fid_poke8(b0, 0x8, (uint8_t)((fid_rand() & 0x7F) | ((fid_rand() & 1) ? 0x80 : 0)));
        fid_poke8(b1, 0x8, (uint8_t)((fid_rand() & 0x7F) | ((fid_rand() & 1) ? 0x80 : 0)));
        fid_poke8(b2, 0x8, (uint8_t)((fid_rand() & 0x7F) | ((fid_rand() & 1) ? 0x80 : 0)));
        fid_poke16(c.ds, 0x742A, b0);
        fid_poke16(c.ds, 0x742C, fid_rand16());
        fid_poke16(c.ds, 0x742E, end);
        c.es = (i % 3) == 0 ? b0 : (i % 3) == 1 ? b1 : b2;
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_near_frame(&c, args, 0, ret_ip);
        fid_run(fn_2F40B_lifted, free_heap_block, &c);
    }
    fid_done("fn_2F40B");
    return 0;
}
