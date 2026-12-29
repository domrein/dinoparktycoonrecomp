/*
 * Fidelity test for start_food_shop_screen (fn_201E8).
 * Far (retf), entry 1D0A:3148. No arguments, no frame. Stack check.
 * save_period_snapshot (fn_1D0A0, near), load_view_level (fn_0D885),
 * fn_071EF, clear_dirty_map (fn_0C2C3), reset_object_tables (fn_0BB0B),
 * load_picture_slot (fn_0F033), run_view_event_loop (fn_0B73A), fn_08F75
 * and release_view_levels (fn_0E659) are recording stubs. ds:[0x4292] is
 * 0 or nonzero so both clear_dirty_map arguments vary. ds:[0x3F60] is
 * random. ds:[0x3DE4] is 0xFFFF or 0x0100. The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void start_food_shop_screen(CPU *cpu);

FID_NEAR_STUB(fn_1D0A0, 0x1D0A0)
FID_FAR_STUB(fn_0D885, 0x0D885)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_0C2C3, 0x0C2C3)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0F033, 0x0F033)
FID_FAR_STUB(fn_0B73A, 0x0B73A)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0E659, 0x0E659)

static void fn_201E8_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_201E8");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_201E8_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_201E8_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D0A0(cpu);                           /* call 0xCEB8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6161);            /* mov ax, 0x6161 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA8A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA8A], ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2605)); /* mov word ds:[0x97E3], 0x2605 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x26D3)); /* mov word ds:[0x97EB], 0x26D3 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x2C03)); /* mov word ds:[0x97EF], 0x2C03 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x255F)); /* mov word ds:[0x97F3], 0x255F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6149);            /* mov ax, 0x6149 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x201E8001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke8(c.ds, 0x4292, (i & 1) ? 0 : (uint8_t)(1 + fid_rand() % 255));
        fid_poke16(c.ds, 0x3F60, fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1D0A, ret_ip);
        fid_run(fn_201E8_lifted, start_food_shop_screen, &c);
    }
    fid_done("fn_201E8");
    return 0;
}
