/*
 * Fidelity test for draw_month_widget (fn_0B37E).
 * Far function, no arguments. push_font fn_0DC3F, pop_font fn_0DC76,
 * draw_shape_and_mark_dirty fn_0C392 (near, CS pushed) and fn_031FF are
 * recording stubs. Byte ds:[0x3C68] is 0 on a quarter of the cases. The
 * month ds:[0xCCFE] is 0..11, sometimes 12..15 or negative, so the
 * sprite > 0x32 clamp occurs. The animation word ds:[0x3C6F] is -1, 0..6
 * or random, so the increment past 5 and the -1 paths occur. ds:[0x3DE4]
 * is 0 on a quarter of the cases. The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0DC3F, 0x0DC3F)
FID_FAR_STUB(fn_0DC76, 0x0DC76)
FID_NEAR_STUB(fn_0C392, 0x0C392)

void draw_month_widget(CPU *cpu);
static void fn_0B37E_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B37E");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B37E_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B37E_00000C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0B37E_00008A;   /* je 0x008A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
    if (cc_le(cpu)) goto L_fn_0B37E_000025;  /* jle 0x0025 */
    cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
L_fn_0B37E_000025:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C392(cpu);                           /* call 0x1014 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0xFFFF); /* cmp word ds:[0x3C6F], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_0B37E_000085;   /* je 0x0085 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C6F)); /* mov ax, word ds:[0x3C6F] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x21)); /* add ax, 0x21 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C392(cpu);                           /* call 0x1014 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C6F] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0x6); /* cmp word ds:[0x3C6F], 0x6 */
    if (cc_l(cpu)) goto L_fn_0B37E_000085;   /* jl 0x0085 */
    mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C6F], 0xFFFF */
L_fn_0B37E_000085:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
L_fn_0B37E_00008A:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B37E0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x3C68, (uint8_t)(i % 4 == 0 ? 0 : 1));
        fid_poke16(c.ds, 0xCCFE, (uint16_t)(i % 8 == 1 ? fid_rand16() : fid_rand() % 16));
        switch (i % 4) {
        case 0: fid_poke16(c.ds, 0x3C6F, 0xFFFF); break;
        case 1: fid_poke16(c.ds, 0x3C6F, (uint16_t)(fid_rand() % 8)); break;
        case 2: fid_poke16(c.ds, 0x3C6F, (uint16_t)(fid_rand() % 7)); break;
        default: fid_poke16(c.ds, 0x3C6F, fid_rand16()); break;
        }
        fid_poke16(c.ds, 0x3DEE, (uint16_t)(fid_rand() % 0x141));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_0B37E_lifted, draw_month_widget, &c);
    }
    fid_done("fn_0B37E");
    return 0;
}
