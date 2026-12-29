/*
 * Fidelity test for poll_skip_or_timeout (fn_0C662).
 * Far function, no arguments. The fn_07BA2 stub (next input event)
 * returns 0, 1, 0x39 or another value from a scripted sequence, and
 * returns 0 after a bounded number of calls so the drain loop ends. The
 * check_timer_expired stub (fn_0C5DF) returns 0 or nonzero and sometimes
 * changes SI-independent state only. intro_card_click returns 1 about 1
 * time in 6; intro_arm_title is recorded. ds:[0x3DE4] is 0xFFFF or a
 * value above SP (stack check fires).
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

void poll_skip_or_timeout(CPU *cpu);

static int arm_calls;

void fn_07BA2(CPU *cpu)
{
    fid_stub(cpu, 0x07BA2, 1);
    /* call counter in scratch memory, so both runs see the same sequence */
    uint16_t n = (uint16_t)(mem_read16(cpu, 0x2000, 0x0100) + 1);
    mem_write16(cpu, 0x2000, 0x0100, n);
    uint32_t r = fid_input();
    if (n > 6) { cpu->ax = 0; return; }
    switch (r % 6) {
    case 0: cpu->ax = 0; break;
    case 1: cpu->ax = 1; break;
    case 2: cpu->ax = 0x39; break;
    case 3: cpu->ax = (uint16_t)(2 + (r >> 8) % 0x30); break;
    default: cpu->ax = (uint16_t)(r >> 8); break;
    }
}

void fn_0C5DF(CPU *cpu)
{
    fid_stub(cpu, 0x0C5DF, 0);
    cpu->ax = (uint16_t)((fid_input() % 2) ? 1 : 0);
}

int intro_card_click(void) { return (fid_input() % 6) == 0; }
void intro_arm_title(void) { arm_calls++; }

static void fn_0C662_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C662");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C662_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C662_00000C:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_0C662_000031;   /* je 0x0031 */
    flags_cmp16(cpu, cpu->si, 0x39);         /* cmp si, 0x39 */
    if (cc_e(cpu)) goto L_fn_0C662_000021;   /* je 0x0021 */
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_ne(cpu)) goto L_fn_0C662_00002F;  /* jne 0x002F */
L_fn_0C662_000021:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0C662_000021;  /* jne 0x0021 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    goto L_fn_0C662_000031;                  /* jmp 0x0031 */
L_fn_0C662_00002F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_0C662_000031:;
    /* A click on the MECC card skips it the way Space does, and skips the
     * Manley card that follows, so the title is what comes up. */
    { extern int intro_card_click(void);
      extern void intro_arm_title(void);
      if (intro_card_click()) { cpu->si = (uint16_t)(0x2); intro_arm_title(); } }
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C5DF(cpu);                           /* call 0xFF7D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0C662_000040;   /* je 0x0040 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_0C662_000040;  /* jne 0x0040 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_0C662_000040:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C662001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x0B29, ret_ip);
        fid_poke16(0x2000, 0x0100, 0);
        fid_run(fn_0C662_lifted, poll_skip_or_timeout, &c);
    }
    fid_done("fn_0C662");
    return 0;
}
