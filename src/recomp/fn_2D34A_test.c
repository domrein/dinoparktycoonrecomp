/*
 * Fidelity test for plural_suffix_for_name (fn_2D34A).
 * Far (retf; callers use push cs / near call). Argument: species name
 * far pointer. Stack check. far_strlen_or_zero (fn_05EE3) is a stub that
 * returns a scripted length: mostly the real length of the string placed
 * at the name pointer, sometimes 0 (empty name: the byte before the
 * string is read, original quirk) and sometimes a small random value.
 * The string's last character is 's' half the time. ds:[0x3DE4] is
 * 0xFFFF or 0x0100. The stack is at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void plural_suffix_for_name(CPU *cpu);

static uint16_t g_len;
void fn_05EE3(CPU *cpu)
{
    fid_stub(cpu, 0x05EE3, 1);
    cpu->ax = g_len;
}

static void fn_2D34A_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D34A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D34A_00000E;   /* ja 0x000E */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2D34A_00000E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x73); /* cmp byte es:[bx], 0x73 */
    if (cc_ne(cpu)) goto L_fn_2D34A_00002F;  /* jne 0x002F */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x709B);            /* mov ax, 0x709B */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2D34A_00002F:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x708F);            /* mov ax, 0x708F */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2D34A001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (uint16_t)(0x3001 + fid_rand() % 0x100);
        args[1] = 0x2800;
        uint16_t len = (uint16_t)(1 + fid_rand() % 12);
        for (uint16_t k = 0; k < len; k++)
            fid_poke8(args[1], (uint16_t)(args[0] + k), (uint8_t)('a' + fid_rand() % 26));
        fid_poke8(args[1], (uint16_t)(args[0] + len), 0);
        if (i & 1)
            fid_poke8(args[1], (uint16_t)(args[0] + len - 1), 's');
        g_len = (i % 5 == 0) ? 0 : (i % 7 == 0) ? (uint16_t)(fid_rand() % 12) : len;
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x28FF, ret_ip);
        fid_run(fn_2D34A_lifted, plural_suffix_for_name, &c);
    }
    fid_done("fn_2D34A");
    return 0;
}
