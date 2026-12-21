/*
 * Fidelity test for get_win30_mode (fn_0D794).
 * Far routine, no arguments. Stub quirks: fn_0D75A (get_windows_mode) and
 * fn_0D6FD (is_dos_task_switcher) return AX=0 on 2/3 of calls, and fn_0D689
 * (is_win30_real_or_std_mode) returns nonzero on 2/3 of calls, so all early
 * exits and the INT 2Fh AX=1605h probe are heavily exercised; fn_02A04
 * (int86) writes outregs->cx (offset +4) to 0xFFFF half the time so both
 * AX=2 (standard) and AX=1 (real) return paths run. fn_0D6C3 is stubbed
 * only because the verbatim lifted body contains unreachable trailing code.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * stack at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_0D75A(CPU *cpu)
{
    fid_stub(cpu, 0x0D75A, 1);
    if ((fid_input() % 3) != 0)
        cpu->ax = 0;
}

void fn_0D689(CPU *cpu)
{
    fid_stub(cpu, 0x0D689, 1);
    if ((fid_input() % 3) == 0)
        cpu->ax = 0;
    else if (cpu->ax == 0)
        cpu->ax = 1;
}

void fn_0D6FD(CPU *cpu)
{
    fid_stub(cpu, 0x0D6FD, 1);
    if ((fid_input() % 3) != 0)
        cpu->ax = 0;
}

void fn_02A04(CPU *cpu)
{
    uint16_t out_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t out_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    fid_stub(cpu, 0x02A04, 1);
    uint32_t r = fid_input();
    mem_write16(cpu, out_seg, (uint16_t)(out_off + 4), (r & 1) ? 0xFFFF : (uint16_t)(r >> 16));
}

FID_FAR_STUB(fn_0D6C3, 0x0D6C3)

static void fn_0D794_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D794");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D794_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D794_000011:;
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D75A(cpu);                           /* call 0xFFC6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D794_00001F;   /* je 0x001F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D794_00001F:;
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D689(cpu);                           /* call 0xFEF5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D794_00002F;   /* je 0x002F */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D6FD(cpu);                           /* call 0xFF69 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D794_000035;   /* je 0x0035 */
L_fn_0D794_00002F:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D794_000035:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1605)); /* mov word ss:[bp+-0x10], 0x1605 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0xFFFF); /* cmp word ss:[bp+-0xC], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0D794_000058;  /* jne 0x0058 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_0D794_00005B;                  /* jmp 0x005B */
L_fn_0D794_000058:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_0D794_00005B:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D794_00006A;   /* ja 0x006A */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D794_00006A:;
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D75A(cpu);                           /* call 0xFFC6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D6C3(cpu);                           /* call 0xFF2F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D689(cpu);                           /* call 0xFEF5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D6FD(cpu);                           /* call 0xFF69 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D794_00008D;   /* je 0x008D */
L_fn_0D794_00008A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D794_00008D:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D794_00009C;   /* ja 0x009C */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D794_00009C:;
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D75A(cpu);                           /* call 0xFFC6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D794_0000AC;  /* jne 0x00AC */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D794(cpu);                           /* call 0x0000 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D794_0000B0;   /* je 0x00B0 */
L_fn_0D794_0000AC:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D794_0000B0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void get_win30_mode(CPU *cpu);

int main(void)
{
    fid_init(0x0D7940001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0D794_lifted, get_win30_mode, &c);
    }
    fid_done("fn_0D794");
    return 0;
}
