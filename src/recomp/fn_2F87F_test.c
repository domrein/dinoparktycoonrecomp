/*
 * Fidelity test for swap_out_heap_blocks (fn_2F87F).
 * Near routine. Register argument AX = paragraphs needed (0..0x40).
 * The active loader list ds:0x7442 is empty (0) on 1/6 of cases, else
 * 1..3 descriptors (ds:0x746E, 0x7486, 0x74B2) followed by 0, with
 * capacities (+0xC) 0..3.
 * Heap setup: DS 0x2000; 2..7 blocks from segment 0x3100 chained by
 * segment, 1..0x30 paragraphs each (never 0), flags in use / free /
 * locked / purgeable. prev links are the previous block, or 0 for the
 * first. Each block's handle offset +4 is k * 5 + 5 (never 0). The
 * handle table is segment 0x2800; rover ds:[0x742C] is a random block.
 * Stub quirks:
 *  - dispatch_near (the loader store routine) records (seg, target),
 *    pops the near frame and keeps ES, AX, BX, CX, DX, SI, DI, BP.
 *  - free_heap_block (fn_2F40B) is a near recording stub that marks the
 *    block at ES free (clears flags bit 0x80), as a real free does, so
 *    a retry does not pick the same block forever; it keeps ES and the
 *    other registers except AX.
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

void swap_out_heap_blocks(CPU *cpu);

void dispatch_near(CPU *cpu, unsigned seg, unsigned off)
{
    uint16_t ax = cpu->ax, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, es = cpu->es, bp = cpu->bp;
    fid_rec(cpu, 'N', seg, off);
    (void)pop16(cpu);
    (void)fid_input();
    cpu->ax = ax; cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->es = es; cpu->bp = bp;
}

void fn_2F40B(CPU *cpu)
{
    uint16_t es = cpu->es, bx = cpu->bx, cx = cpu->cx, dx = cpu->dx;
    uint16_t si = cpu->si, di = cpu->di, bp = cpu->bp;
    fid_stub(cpu, 0x2F40B, 0);
    cpu->bx = bx; cpu->cx = cx; cpu->dx = dx;
    cpu->si = si; cpu->di = di; cpu->es = es; cpu->bp = bp;
    mem_write8(cpu, es, 0x8, (uint8_t)(mem_read8(cpu, es, 0x8) & ~0x80));
}

static void fn_2F87F_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F87F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7442), 0x0); /* cmp word ds:[0x7442], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F87F_000009;  /* jne 0x0009 */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
L_fn_2F87F_000009:;
    push16(cpu, cpu->bp);                    /* push bp */
L_fn_2F87F_00000A:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742C)); /* mov dx, word ds:[0x742C] */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
L_fn_2F87F_000017:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F87F_00006C;   /* je 0x006C */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
    if (cc_ne(cpu)) goto L_fn_2F87F_00006C;  /* jne 0x006C */
    push16(cpu, cpu->es);                    /* push es */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov bx, word es:[0x2] */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F87F_000046;   /* je 0x0046 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F87F_000046;  /* jne 0x0046 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
L_fn_2F87F_000046:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov dx, word es:[0x0] */
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_e(cpu)) goto L_fn_2F87F_00005F;   /* je 0x005F */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F87F_00005F;  /* jne 0x005F */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
L_fn_2F87F_00005F:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_be(cpu)) goto L_fn_2F87F_000097;  /* jbe 0x0097 */
    flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
    if (cc_be(cpu)) goto L_fn_2F87F_00006C;  /* jbe 0x006C */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->es);           /* mov di, es */
L_fn_2F87F_00006C:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F87F_00007D;  /* jne 0x007D */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov dx, word ds:[0x742A] */
L_fn_2F87F_00007D:;
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_e(cpu)) goto L_fn_2F87F_000085;   /* je 0x0085 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    RECOMP_TICK(cpu);
    goto L_fn_2F87F_000017;                  /* jmp 0x0017 */
L_fn_2F87F_000085:;
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F87F_00008E;  /* jne 0x008E */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
L_fn_2F87F_00008E:;
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->es = (uint16_t)(cpu->di);           /* mov es, di */
    goto L_fn_2F87F_00009A;                  /* jmp 0x009A */
    /* nop */                                /* nop */
L_fn_2F87F_000097:;
    cpu->si = (uint16_t)(0x0);               /* mov si, 0x0 */
L_fn_2F87F_00009A:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint8_t _r = cpu->cl & 0x1F; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, 0x1F */
    if (cc_e(cpu)) goto L_fn_2F87F_0000AB;   /* je 0x00AB */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
L_fn_2F87F_0000AB:;
    cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
    cpu->dl = (uint8_t)(0x0);                /* mov dl, 0x0 */
L_fn_2F87F_0000B0:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    if (cc_e(cpu)) goto L_fn_2F87F_0000FD;   /* je 0x00FD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC)), cpu->ax); /* cmp word ds:[si+0xC], ax */
    if (cc_ge(cpu)) goto L_fn_2F87F_0000C3;  /* jge 0x00C3 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dl */
    RECOMP_TICK(cpu);
    goto L_fn_2F87F_0000B0;                  /* jmp 0x00B0 */
L_fn_2F87F_0000C3:;
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2))); /* call word ds:[si+0x2] */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x8; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x8 */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xF8; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xF8 */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], dl */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->bp)); /* mov word es:[di], bp */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->cx)); /* mov word es:[di+0x2], cx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0xFB8C */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    if (cc_e(cpu)) goto L_fn_2F87F_000102;   /* je 0x0102 */
    RECOMP_TICK(cpu);
    goto L_fn_2F87F_00000A;                  /* jmp 0x000A */
L_fn_2F87F_0000FD:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
L_fn_2F87F_000102:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
}


int main(void)
{
    static const uint8_t fl[] = { 0x80, 0x00, 0xA0, 0x20, 0xC0, 0x81 };
    static const uint16_t desc[] = { 0x746E, 0x7486, 0x74B2 };
    fid_init(0x2F87F001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = 2 + (int)(fid_rand() % 6);
        int nl = (i % 6 == 0) ? 0 : 1 + (int)(fid_rand() % 3);
        uint16_t seg = 0x3100, prev = 0;
        uint16_t blocks[8];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7424, 0x2800);
        fid_poke16(c.ds, 0x742A, seg);
        for (int k = 0; k < n; k++) {
            uint16_t bs = (uint16_t)(1 + fid_rand() % 0x30);
            blocks[k] = seg;
            fid_poke16(seg, 0x0, prev);
            fid_poke16(seg, 0x2, bs);
            fid_poke16(seg, 0x4, (uint16_t)(k * 5 + 5));
            fid_poke8(seg, 0x8, fl[fid_rand() % 6]);
            prev = seg;
            seg = (uint16_t)(seg + bs);
        }
        fid_poke16(c.ds, 0x742E, seg);
        fid_poke16(c.ds, 0x742C, blocks[fid_rand() % (uint32_t)n]);
        for (int k = 0; k < nl; k++)
            fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * k), desc[k]);
        fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * nl), 0);
        for (int k = 0; k < 3; k++)
            fid_poke16(c.ds, (uint16_t)(desc[k] + 0xC), (uint16_t)(fid_rand() % 4));
        c.ax = (uint16_t)(fid_rand() % 0x41);
        fid_near_frame(&c, NULL, 0, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2F87F_lifted, swap_out_heap_blocks, &c);
    }
    fid_done("fn_2F87F");
    return 0;
}
