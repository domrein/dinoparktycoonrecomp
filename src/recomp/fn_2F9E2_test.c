/*
 * Fidelity test for copy_huge_words (fn_2F9E2).
 * Near routine with register arguments: DS:SI source, ES:DI destination,
 * DX:CX word count. No callees. Count is 0, small, around the 0x7FF8
 * chunk limit (0x7FF7..0x7FFA), one or two full chunks plus a rest
 * (DX = 1 or 2), or DX = 0 with BX > 0x7FF8 (two chunks). Source and
 * destination are in 0x3000.. and 0x6000.., offsets random, DF random.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif

void copy_huge_words(CPU *cpu);

static void fn_2F9E2_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F9E2");
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
L_fn_2F9E2_000005:;
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F9E2_000018;  /* jne 0x0018 */
    flags_cmp16(cpu, cpu->bx, 0x7FF8);       /* cmp bx, 0x7FF8 */
    if (cc_a(cpu)) goto L_fn_2F9E2_000018;   /* ja 0x0018 */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
L_fn_2F9E2_000018:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0x7FF8);            /* mov cx, 0x7FF8 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF)); /* add ax, 0xFFF */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF)); /* add ax, 0xFFF */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x7FF8)); /* sub bx, 0x7FF8 */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    RECOMP_TICK(cpu);
    goto L_fn_2F9E2_000005;                  /* jmp 0x0005 */
}

int main(void)
{
    fid_init(0x2F9E20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = (uint16_t)(0x3000 + fid_rand() % 0x100);
        c.es = (uint16_t)(0x6000 + fid_rand() % 0x100);
        if (i % 7 == 0)
            c.es = c.ds;   /* overlapping copy */
        c.si = (i & 1) ? fid_rand16() : (uint16_t)(fid_rand() % 0x40);
        c.di = (i & 2) ? fid_rand16() : (uint16_t)(fid_rand() % 0x40);
        uint32_t n;
        switch (i % 8) {
        case 0: n = 0; break;
        case 1: n = fid_rand() % 64; break;
        case 2: n = 0x7FF7 + fid_rand() % 4; break;
        case 3: n = 0x7FF8 + fid_rand() % 0x40; break;
        case 4: n = 0x7FF8 + fid_rand() % 0x2000; break;
        case 5: n = 0xFFF0 + fid_rand() % 0x100; break;
        case 6: n = 0x10000 + fid_rand() % 0x1000; break;
        default: n = fid_rand() % 0x18000; break;
        }
        c.cx = (uint16_t)n;
        c.dx = (uint16_t)(n >> 16);
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2F9E2_lifted, copy_huge_words, &c);
    }
    fid_done("fn_2F9E2");
    return 0;
}
