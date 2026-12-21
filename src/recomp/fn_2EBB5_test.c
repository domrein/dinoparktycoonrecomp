/*
 * Fidelity test for write_product_pf (fn_2EBB5).
 * Far function, 1 far pointer argument: pf_info (3000:1000). fn_031FF,
 * fn_034A5 and dead-tail symbols (fn_02378, fn_0527D, fn_2EDA3) are
 * recording stubs. pf_info->writable (3000:1008) is 0 about 1/4 of the
 * time; fn_050BF returns 0xFFFF about 1/4 of the time; fn_068C1 returns
 * 0x015E about 2/3 of the time.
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

void write_product_pf(CPU *cpu);

FID_FAR_STUB(fn_034A5, 0x034A5)
/* Dead-tail symbols referenced only after retf in fn_2EBB5_lifted: */
FID_FAR_STUB(fn_02378, 0x02378)
FID_FAR_STUB(fn_0527D, 0x0527D)
FID_FAR_STUB(fn_2EDA3, 0x2EDA3)

void fn_050BF(CPU *cpu)
{
    fid_stub(cpu, 0x050BF, 1);
    if ((fid_input() & 3) == 0)
        cpu->ax = 0xFFFF;
}

void fn_068C1(CPU *cpu)
{
    fid_stub(cpu, 0x068C1, 1);
    if ((fid_input() % 3) != 0)
        cpu->ax = 0x015E;
}

static void fn_2EBB5_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EBB5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EBB5_00000F;   /* ja 0x000F */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EBB5_00000F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2EBB5_00001E;  /* jne 0x001E */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EBB5_00001E:;
    cpu->ax = (uint16_t)(0x8004);            /* mov ax, 0x8004 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_050BF(cpu);                           /* call 0000:50BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2EBB5_00003B;  /* jne 0x003B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EBB5_00003B:;
    cpu->ax = (uint16_t)(0x15E);             /* mov ax, 0x15E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_068C1(cpu);                           /* call 0000:68C1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, 0x15E);        /* cmp ax, 0x15E */
    if (cc_e(cpu)) goto L_fn_2EBB5_000061;   /* je 0x0061 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EBB5_000061:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EBB5_00007B;   /* ja 0x007B */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EBB5_00007B:;
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02378(cpu);                           /* call 0000:2378 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7164);            /* mov ax, 0x7164 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x715E);            /* mov ax, 0x715E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x718C);            /* mov ax, 0x718C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7160);            /* mov ax, 0x7160 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x719F);            /* mov ax, 0x719F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x715F);            /* mov ax, 0x715F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x71CD);            /* mov ax, 0x71CD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x71C7);            /* mov ax, 0x71C7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EDA3(cpu);                           /* call 0x01EE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EBB5_0000D9;   /* ja 0x00D9 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EBB5_0000D9:;
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02378(cpu);                           /* call 0000:2378 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x71DE);            /* mov ax, 0x71DE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x720E);            /* mov ax, 0x720E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7241);            /* mov ax, 0x7241 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x726A);            /* mov ax, 0x726A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EDA3(cpu);                           /* call 0x01EE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EBB5_000123;   /* ja 0x0123 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EBB5_000123:;
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02378(cpu);                           /* call 0000:2378 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7284);            /* mov ax, 0x7284 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x72AE);            /* mov ax, 0x72AE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x72BC);            /* mov ax, 0x72BC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x72D9);            /* mov ax, 0x72D9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    /* nop */                                /* nop */
    push16(cpu, SEG_2E79);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EDA3(cpu);                           /* call 0x01EE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2EBB5001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[2] = { 0x1000, 0x3000 };
        fid_poke16(0x3000, 0x1008, (i & 3) == 0 ? 0 : (uint16_t)(1 + (fid_rand() & 7)));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x2E79, ret_ip);
        fid_run(fn_2EBB5_lifted, write_product_pf, &c);
    }
    fid_done("fn_2EBB5");
    return 0;
}
