/*
 * Fidelity test for fn_19224 (start_title_screen).
 * DS = 0x2000. No arguments, no frame. Every callee and the stack check
 * fn_031FF are recording stubs. fn_0C2C3 rewrites byte ds:[0x4292] on some
 * cases (read again for the second call); fn_0B73A rewrites ds:[0x3F60] on
 * some cases (read again for release_view_levels). The tail copy of
 * fn_193A8 is unreachable. Byte ds:[0x4292] 0, 1 or random; ds:[0x3F60]
 * random. Built with and without -DDINO_DYNAMIC_VGA (the widescreen hook
 * intro_card_wide_end is a recording stub). Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

/* Rewrites the dirty-map byte ds:[0x4292], which the preamble reads again
 * for its second fn_0C2C3 call. */
void fn_0C2C3(CPU *cpu)
{
    fid_stub(cpu, 0x0C2C3, 1);
    if (g_mutate)
        mem_write8(cpu, 0x2000, 0x4292, (uint8_t)(fid_input() & 1));
}

/* Rewrites ds:[0x3F60], read again for the later ds:[0x3F60] - 1. */
static void mutate_3f60(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0x3F60, (uint16_t)fid_input());
}

#ifdef DINO_DYNAMIC_VGA
void intro_card_wide_end(CPU *cpu) { fid_rec(cpu, 'C', 0xFFFF0, cpu->sp); }
#endif

FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_08DB7, 0x08DB7)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0B354, 0x0B354)
FID_FAR_STUB(fn_0B977, 0x0B977)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)
FID_FAR_STUB(fn_0D885, 0x0D885)
FID_FAR_STUB(fn_0E659, 0x0E659)
FID_FAR_STUB(fn_0F033, 0x0F033)

void fn_0B73A(CPU *cpu)
{
    fid_stub(cpu, 0x0B73A, 1);
    mutate_3f60(cpu);
}

void start_title_screen(CPU *cpu);

static void fn_19224_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_19224");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19224_00000B;   /* ja 0x000B */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19224_00000B:;
#ifdef DINO_DYNAMIC_VGA
    /* The title picture (credits.pic index 2) is 320x200 painted art: stay centred 4:3. */
    { extern void intro_card_wide_end(CPU *cpu); intro_card_wide_end(cpu); }
#endif
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5776);            /* mov ax, 0x5776 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5782);            /* mov ax, 0x5782 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5791);            /* mov ax, 0x5791 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x57A7);            /* mov ax, 0x57A7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10E);             /* mov ax, 0x10E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x1308)); /* mov word ds:[0x97E3], 0x1308 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1019)); /* mov word ds:[0x97EB], 0x1019 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xFDB)); /* mov word ds:[0x97EF], 0xFDB */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x57B3);            /* mov ax, 0x57B3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x57C0);            /* mov ax, 0x57C0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19224_00018F;   /* ja 0x018F */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19224_00018F:;
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x5)); /* mov word ds:[0xBB42], 0x5 */
    mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x192240001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke8(c.ds, 0x4292, (i % 3) == 2 ? (uint8_t)fid_rand16() : (uint8_t)(i % 3));
        fid_poke16(c.ds, 0x3F60, fid_rand16());
        g_mutate = (i & 3) != 0;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_19224_lifted, start_title_screen, &c);
    }
    fid_done("fn_19224");
    return 0;
}
