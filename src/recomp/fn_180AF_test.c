/*
 * Fidelity test for play_manley_card (fn_180AF).
 * No arguments. fn_031FF (stack check) and the callees are recording
 * stubs. intro_title_armed, intro_card_click and (under
 * DINO_DYNAMIC_VGA) the widescreen hook helpers are recording stand-ins.
 * intro_title_armed returns 1 on every 5th case (the card is skipped).
 * Stub quirk: fn_07BA2 returns a random AX, but returns 1 once it has
 * been called 12 times (counted in scratch byte ds:0x7FFE, separately for each side) in a case, so both wait loops always end.
 * Stub decisions made while the function runs use fid_input(), which
 * depends on the case and the event index, so both sides see the same
 * script. intro_card_click returns 1 about 1 time in 8. fn_19D34 returns 0 or
 * not. ds:[0xA8C8] and ds:[0xA8CA] are 0 or not; fn_19D34 sometimes
 * writes them so the loop sees a change. ds:[0x3DE4] is 0 on a quarter
 * of the cases.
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
#include "runtime16.h" /* recomp_div0 -> catz_div0 */
#include "test/callee_stub.h"

void play_manley_card(CPU *cpu);

static int armed;
int intro_title_armed(void) { return armed; }
int intro_card_click(void) { int v = (fid_input() % 8) == 0; return v; }
#ifdef DINO_DYNAMIC_VGA
void intro_card_wide_begin(CPU *cpu, uint8_t colour) { (void)cpu; fid_rec(cpu, 'W', 0x180AF, colour);}
void intro_card_fill_right(CPU *cpu, uint8_t colour) { (void)cpu; (void)colour; }
void intro_card_wide_end(CPU *cpu) { (void)cpu; }
#endif
FID_FAR_STUB(fn_0F033, 0x0F033)
FID_FAR_STUB(fn_0D885, 0x0D885)
FID_FAR_STUB(fn_08DB7, 0x08DB7)
FID_FAR_STUB(fn_0C1F6, 0x0C1F6)
FID_FAR_STUB(fn_1005A, 0x1005A)
FID_FAR_STUB(fn_1A39A, 0x1A39A)
FID_FAR_STUB(fn_19962, 0x19962)
FID_FAR_STUB(fn_0F6A4, 0x0F6A4)
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_0E659, 0x0E659)
FID_FAR_STUB(fn_08F75, 0x08F75)
void fn_07BA2(CPU *cpu)
{
    fid_stub(cpu, 0x07BA2, 1);
    uint8_t polls = (uint8_t)(mem_read8(cpu, 0x2000, 0x7FFE) + 1); /* per-side counter */
    mem_write8(cpu, 0x2000, 0x7FFE, polls);
    if (polls >= 12) cpu->ax = 1;
    else if (fid_input() % 2) cpu->ax = 0;
}
void fn_19D34(CPU *cpu)
{
    fid_stub(cpu, 0x19D34, 1);
    if (fid_input() % 2) cpu->ax = 0;
    if (fid_input() % 6 == 0) mem_write16(cpu, cpu->ds, 0xA8CA, 1);
    if (fid_input() % 3 == 0) mem_write16(cpu, cpu->ds, 0xA8C8, 1);
}

static void fn_180AF_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_180AF");
    /* A click on the MECC card armed this. Skip the Manley card and let the
     * caller bring up the title. */
    { extern int intro_title_armed(void);
      if (intro_title_armed()) {
#ifdef DINO_DYNAMIC_VGA
          intro_card_wide_end(cpu);
#endif
          { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; }
      }
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_180AF_00000B;   /* ja 0x000B */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_180AF_00000B:;
#ifdef DINO_DYNAMIC_VGA
    intro_card_wide_begin(cpu, 0x00);
#endif
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56AD);            /* mov ax, 0x56AD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56B8);            /* mov ax, 0x56B8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
#ifdef DINO_DYNAMIC_VGA
    intro_card_fill_right(cpu, 0x00);
#endif
    fn_1005A(cpu);                           /* call 0F0B:0FAA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A39A(cpu);                           /* call 1984:0B5A */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19962(cpu);                           /* call 1984:0122 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
L_fn_180AF_00006A:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { extern int intro_card_click(void);
      if (intro_card_click()) goto L_fn_180AF_0000C4; }
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_180AF_00006A;  /* jne 0x006A */
L_fn_180AF_000073:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19D34(cpu);                           /* call 1984:04F4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_180AF_00008C;   /* je 0x008C */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A39A(cpu);                           /* call 1984:0B5A */
L_fn_180AF_00008C:;
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
#ifdef DINO_DYNAMIC_VGA
    intro_card_fill_right(cpu, 0x00);
#endif
    fn_1005A(cpu);                           /* call 0F0B:0FAA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8C8), 0x0); /* cmp word ds:[0xA8C8], 0x0 */
    if (cc_e(cpu)) goto L_fn_180AF_0000B4;   /* je 0x00B4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xA8C8, (uint16_t)(0x0)); /* mov word ds:[0xA8C8], 0x0 */
L_fn_180AF_0000B4:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { extern int intro_card_click(void);
      if (intro_card_click()) cpu->ax = (uint16_t)(0x1); }
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_180AF_0000C4;  /* jne 0x00C4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8CA), 0x0); /* cmp word ds:[0xA8CA], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_180AF_000073;   /* je 0x0073 */
L_fn_180AF_0000C4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x180AF001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[1] = { 0 }; int nargs = 0;
        armed = (i % 5 == 0);
        fid_poke8(0x2000, 0x7FFE, 0);
        fid_poke16(c.ds, 0xA8C8, (fid_rand() % 3) ? 0 : fid_rand16());
        fid_poke16(c.ds, 0xA8CA, (fid_rand() % 3) ? 0 : fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, nargs, 0x1111, ret_ip);
        fid_run(fn_180AF_lifted, play_manley_card, &c);
    }
    fid_done("fn_180AF");
    return 0;
}
