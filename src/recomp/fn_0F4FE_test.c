/*
 * Fidelity test for fatal_exit (fn_0F4FE).
 * Two word arguments: far message (0:0 on every fourth case). fn_031FF
 * (stack check), fn_0772B, fn_13E1C, fn_07B7F, fn_08FF0, fn_07CDA,
 * fn_2EEFF, fn_05660, fn_027A6 and fn_01604 are recording stubs. fn_02B85
 * (key pending) is a recording stub that returns 0 after 0..3 nonzero
 * results, so the drain loop ends. INT 33h and INT 10h go to the
 * harness int_handler. Word ds:[0x96] and byte ds:[0x429B] are 0 or
 * nonzero.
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

void fatal_exit(CPU *cpu);

FID_FAR_STUB(fn_0772B, 0x0772B)
FID_FAR_STUB(fn_13E1C, 0x13E1C)
FID_FAR_STUB(fn_07B7F, 0x07B7F)
FID_FAR_STUB(fn_08FF0, 0x08FF0)
FID_FAR_STUB(fn_07CDA, 0x07CDA)
FID_FAR_STUB(fn_2EEFF, 0x2EEFF)
FID_FAR_STUB(fn_05660, 0x05660)
FID_FAR_STUB(fn_027A6, 0x027A6)
FID_FAR_STUB(fn_01604, 0x01604)
static int fid_pending[2];
void fn_02B85(CPU *cpu)
{
    fid_stub(cpu, 0x02B85, 1);
    cpu->ax = (uint16_t)(fid_pending[fid_side] > 0 ? 1 + (fid_input() & 7) : 0);
    fid_pending[fid_side]--;
}
void mouse_int33(CPU *cpu) { int_handler(cpu, 0x33); }
void bios_int10(CPU *cpu) { int_handler(cpu, 0x10); }
static void fn_0F4FE_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F4FE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F4FE_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F4FE_00000E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_0F4FE_00001A;   /* je 0x001A */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0772B(cpu);                           /* call 0693:0DFB */
L_fn_0F4FE_00001A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x429B), 0x0); /* cmp byte ds:[0x429B], 0x0 */
    if (cc_e(cpu)) goto L_fn_0F4FE_00002B;   /* je 0x002B */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13E1C(cpu);                           /* call 13C5:01CC */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07B7F(cpu);                           /* call 07AC:00BF */
L_fn_0F4FE_00002B:;
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08FF0(cpu);                           /* call 0862:09D0 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x429B), 0x0); /* cmp byte ds:[0x429B], 0x0 */
    if (cc_e(cpu)) goto L_fn_0F4FE_00003C;   /* je 0x003C */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07CDA(cpu);                           /* call 07CA:003A */
L_fn_0F4FE_00003C:;
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EEFF(cpu);                           /* call 2EE1:00EF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mouse_int33(cpu);                        /* int 0x33 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_0F4FE_000069;   /* je 0x0069 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05660(cpu);                           /* call 0000:5660 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_0F4FE_000069;                  /* jmp 0x0069 */
    goto L_fn_0F4FE_000069;                  /* jmp 0x0069 */
L_fn_0F4FE_000064:;
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_027A6(cpu);                           /* call 0000:27A6 */
L_fn_0F4FE_000069:;
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02B85(cpu);                           /* call 0000:2B85 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0F4FE_000064;  /* jne 0x0064 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01604(cpu);                           /* call 0000:1604 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_case(CPU *c, uint16_t *args, int i)
{
    fid_pending[0] = fid_pending[1] = (int)(fid_rand() % 4);
    fid_poke16(c->ds, 0x96, (i & 1) ? 0 : (uint16_t)(1 + fid_rand16()));
    fid_poke8(c->ds, 0x429B, (i & 2) ? 0 : (uint8_t)(1 + (fid_rand() & 0x7F)));
    if (i % 4 == 0) { args[0] = 0; args[1] = 0; }
    else if (i % 4 == 1) { if (fid_rand() & 1) args[0] = 0; else args[1] = 0; }
}

int main(void)
{
    fid_init(0x0F4FE0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[2] = { 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        setup_case(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, SEG_0F0B, ret_ip);
        fid_run(fn_0F4FE_lifted, fatal_exit, &c);
    }
    fid_done("fn_0F4FE");
    return 0;
}
