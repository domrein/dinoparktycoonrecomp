/*
 * Fidelity test for update_staff_hire_icons (fn_1E6DB).
 * Far (SEG_1D0A:163B), no arguments, SI saved. set_icon_state (fn_0BF31)
 * is a recording stub that also changes ds:[0x5C2C] (selected staff) and
 * ds:[0x3C5C] from the scripted input, so the re-read of ds:[0x5C2C]
 * between the two calls and the restore of ds:[0x3C5C] are exercised.
 * DG_SCROLL ds:[0x3DEE] is 0 on half the cases. The selected staff is
 * 0..5, and its saved count ds:0xB9F6[..] is 0, 98, 99, 100 or random.
 * ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires).
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void update_staff_hire_icons(CPU *cpu);

void fn_0BF31(CPU *cpu)
{
    fid_stub(cpu, 0x0BF31, 1);
    mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(fid_input() % 6));
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)fid_rand16());
}

static void fn_1E6DB_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E6DB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1E6DB_000012;   /* ja 0x0012 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1E6DB_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1E6DB_000025;  /* jne 0x0025 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
L_fn_1E6DB_000025:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x63); /* cmp word ds:[bx+-0x460A], 0x63 */
    if (cc_ge(cpu)) goto L_fn_1E6DB_000037;  /* jge 0x0037 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_1E6DB_000039;                  /* jmp 0x0039 */
L_fn_1E6DB_000037:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_1E6DB_000039:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1E6DB_000058;   /* je 0x0058 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_1E6DB_00005A;                  /* jmp 0x005A */
L_fn_1E6DB_000058:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_1E6DB_00005A:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1E6DB001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t sel = (uint16_t)(i % 6);
        static const uint16_t counts[] = { 0, 98, 99, 100, 1 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x5C2C, sel);
        for (int k = 0; k < 6; k++)
            fid_poke16(c.ds, (uint16_t)(0xB9F6 + 2 * k), (i % 3 == 0) ? fid_rand16() : counts[(i + k) % 5]);
        fid_poke16(c.ds, 0x3DEE, (i % 2) ? 0 : (uint16_t)(fid_rand() % 0x141));
        fid_poke16(c.ds, 0x3C5C, fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1D0A, ret_ip);
        fid_run(fn_1E6DB_lifted, update_staff_hire_icons, &c);
    }
    fid_done("fn_1E6DB");
    return 0;
}
