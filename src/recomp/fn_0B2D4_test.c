/*
 * Fidelity test for fn_0B2D4 (init_view_entry).
 * DS = 0x2000. fn_01B4D, clear_dirty_map (fn_0C2C3), fn_05000 and the stack
 * check fn_031FF are recording stubs; the indirect call through ds:[0x97EF] is
 * recorded by the harness dispatch_far. The fn_01B4D stub returns a random AX.
 * The clear_dirty_map stub writes a random byte to ds:[0x4292] on some calls,
 * so the byte re-read after the first call is exercised both unchanged (0) and
 * changed (nonzero, and other values). Stack limit random / low so both stack
 * check outcomes run. Near call from run_view_event_loop, but the frame is a
 * far one (CS pushed).
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_05000, 0x05000)
/* clear_dirty_map: records like the other stubs, then on some calls changes
 * the page-select byte ds:[0x4292] that the caller re-reads afterwards. */
void fn_0C2C3(CPU *cpu);
void clear_dirty_map(CPU *cpu)
{
    fid_stub(cpu, 0x0C2C3, 1);
    if (cpu->ax & 1)
        mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->bx & 3));
}

void init_view_entry(CPU *cpu);

/* The lifted copy calls clear_dirty_map by its address name. */
void fn_0C2C3(CPU *cpu) { clear_dirty_map(cpu); }

/* idiv failure path (not reachable with divisor 500). */
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

static void fn_0B2D4_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B2D4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B2D4_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B2D4_00000E:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0017; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(cpu->dx)); /* mov word ds:[0x91CF], dx */
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(0x0)); /* mov byte ds:[0x4292], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C2C3(cpu);                           /* call 0x0FEF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C2C3(cpu);                           /* call 0x0FEF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA8B8);            /* mov ax, 0xA8B8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o=0x97EF; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97EF] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B2D40001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;

        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x4292, (uint8_t)fid_rand16());
        fid_poke16(c.ds, 0x91CF, fid_rand16());
        fid_poke16(c.ds, 0x97EF, fid_rand16());
        fid_poke16(c.ds, 0x97F1, fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0B2D4_lifted, init_view_entry, &c);
    }
    fid_done("fn_0B2D4");
    return 0;
}
