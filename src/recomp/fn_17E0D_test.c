/*
 * Fidelity test for article_for_noun (fn_17E0D).
 * Argument: far pointer to a string at 0x3000:0x0100. The first
 * character cycles through letters, vowels in both cases, other bytes
 * and high bytes. fn_031FF (stack check) is a recording stub; fn_01D61
 * (toupper) returns the upper-case form of its argument most of the
 * time and a scripted value otherwise.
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

void article_for_noun(CPU *cpu);

void fn_01D61(CPU *cpu)
{
    uint16_t arg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    fid_stub(cpu, 0x01D61, 1);
    if (fid_input() % 4) {
        uint16_t v = arg;
        if (v >= 'a' && v <= 'z') v = (uint16_t)(v - 0x20);
        cpu->ax = v;
    }
}

static void fn_17E0D_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17E0D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_17E0D_00000E;   /* ja 0x000E */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_17E0D_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D61(cpu);                           /* call 0000:1D61 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0x49);         /* cmp ax, 0x49 */
    if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
    if (cc_g(cpu)) goto L_fn_17E0D_000031;   /* jg 0x0031 */
    flags_cmp16(cpu, cpu->ax, 0x41);         /* cmp ax, 0x41 */
    if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
    flags_cmp16(cpu, cpu->ax, 0x45);         /* cmp ax, 0x45 */
    if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
    goto L_fn_17E0D_000044;                  /* jmp 0x0044 */
L_fn_17E0D_000031:;
    flags_cmp16(cpu, cpu->ax, 0x4F);         /* cmp ax, 0x4F */
    if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
    flags_cmp16(cpu, cpu->ax, 0x55);         /* cmp ax, 0x55 */
    if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
    goto L_fn_17E0D_000044;                  /* jmp 0x0044 */
L_fn_17E0D_00003D:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x567B);            /* mov ax, 0x567B */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_17E0D_000044:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x567E);            /* mov ax, 0x567E */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint8_t chars[] = {
        'A', 'E', 'I', 'O', 'U', 'a', 'e', 'i', 'o', 'u', 'B', 'y', 'H',
        'J', 'P', 'T', 'Z', ' ', '0', 0, 0x80, 0xC9, 0xFF, 'V'
    };
    fid_init(0x17E0D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint8_t ch = (i % 3) == 2 ? (uint8_t)fid_rand16() : chars[i % (int)sizeof chars];
        fid_poke8(0x3000, 0x0100, ch);
        uint16_t args[2] = { 0x0100, 0x3000 };
        if ((i % 13) == 0) args[0] = fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x13C5, ret_ip);
        fid_run(fn_17E0D_lifted, article_for_noun, &c);
    }
    fid_done("fn_17E0D");
    return 0;
}
