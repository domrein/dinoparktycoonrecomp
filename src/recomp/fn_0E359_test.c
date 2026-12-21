/*
 * Fidelity test for load_sprite_control (fn_0E359).
 * Far routine, arguments file handle ss:[bp+6]:[bp+8] and destination
 * entry ss:[bp+0xA]:[bp+0xC] (entry at 3000:0100). All callees are
 * recording far stubs. Stub quirk: the read_file stub (fn_19767) returns
 * the requested byte count (stack word at SP+10) on most calls, the count
 * minus one sometimes, or a random value, and writes the two length
 * words ds:[0xA168] and ds:[0xA16A] with small values on header reads, so
 * the success, short-header and short-data paths are all exercised; the
 * fatal_exit stub returns so the test continues. Byte ds:[0x3C4A] is 2 on
 * a third of the cases. ds:[0x3DE4] is 0 on a quarter of the cases else
 * 0xFFFF. DS is 0x2000, the stack at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against the verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

static void fid_read_stub(CPU *cpu)
{
    uint16_t count = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t dest_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t dest_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint32_t r;
    fid_stub(cpu, 0x19767, 1);
    r = fid_input() % 4;
    if (dest_seg == cpu->ds && dest_off == 0xA15C) {
        mem_write16(cpu, cpu->ds, 0xA168, (uint16_t)(fid_input() % 0x200));
        mem_write16(cpu, cpu->ds, 0xA16A, (uint16_t)(fid_input() % 0x200));
    }
    if (r == 0)
        cpu->ax = (uint16_t)(count - 1);
    else if (r != 1)
        cpu->ax = count;
}

FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_0F4FE, 0x0F4FE)
void fn_19767(CPU *cpu) { fid_read_stub(cpu); }
FID_FAR_STUB(fn_2EF2B, 0x2EF2B)
FID_FAR_STUB(fn_2F498, 0x2F498)
FID_FAR_STUB(fn_2F5A7, 0x2F5A7)
static void fn_0E359_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E359");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0E359_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0E359_000013:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA15C);            /* mov ax, 0xA15C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x10);         /* cmp si, 0x10 */
    if (cc_e(cpu)) goto L_fn_0E359_000054;   /* je 0x0054 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x40D2);            /* mov ax, 0x40D2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0E359_000054:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA15C)); /* mov ax, word ds:[0xA15C] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA15E)); /* mov al, byte ds:[0xA15E] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x2], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA160)); /* mov ax, word ds:[0xA160] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA162)); /* mov ax, word ds:[0xA162] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x5], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA164)); /* mov al, byte ds:[0xA164] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x7], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA166)); /* mov al, byte ds:[0xA166] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x8], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x11], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov ax, word ds:[0xA16A] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x13], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x17], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x15], ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xF], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xB], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB))); /* push word es:[bx+0xB] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9))); /* push word es:[bx+0x9] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA168)); /* cmp si, word ds:[0xA168] */
    if (cc_e(cpu)) goto L_fn_0E359_000112;   /* je 0x0112 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x40EB);            /* mov ax, 0x40EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0E359_000112:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA16A)); /* push word ds:[0xA16A] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF))); /* push word es:[bx+0xF] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD))); /* push word es:[bx+0xD] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA16A)); /* cmp si, word ds:[0xA16A] */
    if (cc_e(cpu)) goto L_fn_0E359_000148;   /* je 0x0148 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x40EB);            /* mov ax, 0x40EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0E359_000148:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0E359_000156;  /* jne 0x0156 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), (uint16_t)(cpu->di)); /* mov word es:[bx+0x13], di */
L_fn_0E359_000156:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void load_sprite_control(CPU *cpu);

int main(void)
{
    fid_init(0x0E3590001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t a[4] = { 0x0040, 0x2800, 0x0100, 0x3000 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x3C4A, (i % 3) == 0 ? 2 : (uint8_t)(fid_rand() % 4));
        fid_far_frame(&c, a, 4, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0E359_lifted, load_sprite_control, &c);
    }
    fid_done("fn_0E359");
    return 0;
}
