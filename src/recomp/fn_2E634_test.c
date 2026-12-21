/*
 * Fidelity test for init_swap_file (fn_2E634).
 * Far function, no arguments. fn_031FF (stack check), fn_05E79 (strcpy),
 * fn_0CCD7 (check_save_path), fn_0527D (print), fn_01604 (exit), fn_01A09
 * (lseek), fn_05EE3 (far_strlen_or_zero), fn_034A5 (close), fn_01D8D
 * (unlink) and fn_2EE1A (swap heap init) are recording stubs. fn_033BB
 * (access) returns 0 half the time and nonzero otherwise; fn_050BF (open)
 * returns -1 (0xFFFF) about 1/3 of the time; fn_068C1 (write) returns 0
 * about 1/3 of the time.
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

void init_swap_file(CPU *cpu);

FID_FAR_STUB(fn_05E79, 0x05E79)
FID_FAR_STUB(fn_0CCD7, 0x0CCD7)
FID_FAR_STUB(fn_0527D, 0x0527D)
FID_FAR_STUB(fn_01604, 0x01604)
FID_FAR_STUB(fn_01A09, 0x01A09)
FID_FAR_STUB(fn_05EE3, 0x05EE3)
FID_FAR_STUB(fn_034A5, 0x034A5)
FID_FAR_STUB(fn_01D8D, 0x01D8D)
FID_FAR_STUB(fn_2EE1A, 0x2EE1A)

void fn_033BB(CPU *cpu)
{
    fid_stub(cpu, 0x033BB, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

void fn_050BF(CPU *cpu)
{
    fid_stub(cpu, 0x050BF, 1);
    uint16_t r = fid_input();
    if ((r % 3) == 0)
        cpu->ax = 0xFFFF;
    else
        cpu->ax = (uint16_t)(r & 0x7FFF);
}

void fn_068C1(CPU *cpu)
{
    fid_stub(cpu, 0x068C1, 1);
    if ((fid_input() % 3) == 0)
        cpu->ax = 0;
}

static void fn_2E634_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E5C;
    RECOMP_ENTER("fn_2E634");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E634_000012;   /* ja 0x0012 */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E634_000012:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x70DF);            /* mov ax, 0x70DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033BB(cpu);                           /* call 0000:33BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2E634_000047;  /* jne 0x0047 */
    goto L_fn_2E634_000120;                  /* jmp 0x0120 */
L_fn_2E634_000047:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x70EC);            /* mov ax, 0x70EC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x180);             /* mov ax, 0x180 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x104);             /* mov ax, 0x104 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_050BF(cpu);                           /* call 0000:50BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_2E634_000093;  /* jge 0x0093 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7110);            /* mov ax, 0x7110 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01604(cpu);                           /* call 0000:1604 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2E634_000093:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01A09(cpu);                           /* call 0000:1A09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_068C1(cpu);                           /* call 0000:68C1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x712B);            /* mov ax, 0x712B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2E634_000120;  /* jne 0x0120 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7132);            /* mov ax, 0x7132 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D8D(cpu);                           /* call 0000:1D8D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01604(cpu);                           /* call 0000:1604 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2E634_000120:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x7480, (uint16_t)(cpu->ds)); /* mov word ds:[0x7480], ds */
    mem_write16(cpu, cpu->ds, 0x747E, (uint16_t)(0xCD00)); /* mov word ds:[0x747E], 0xCD00 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x24E);             /* mov ax, 0x24E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EE1A(cpu);                           /* call 2EE1:000A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x7436, (uint16_t)(0x2E5C)); /* mov word ds:[0x7436], 0x2E5C */
    mem_write16(cpu, cpu->ds, 0x7434, (uint16_t)(0x1)); /* mov word ds:[0x7434], 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2E634001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x2E5C, ret_ip);
        fid_run(fn_2E634_lifted, init_swap_file, &c);
    }
    fid_done("fn_2E634");
    return 0;
}
