/*
 * Fidelity test for fn_24D83 (tick_clear_message_panel).
 * No arguments. fn_031FF (stack check), fill_rect_on_page (fn_0FA1E) and
 * mark_dirty_tiles (fn_0C434) are recording stubs.
 * Inputs: ds:[0x3C69] (frame divisor) is non-zero (1..6, negative, or random
 * non-zero, avoiding -32768 / -1 overflow); ds:[0xBE58] (tick counter) hits
 * quotient < 3, quotient >= 3 with remainder != 0, quotient >= 3 with
 * remainder == 0, and negative values; ds:[0xBB0E] is random.
 * Stack at 8000:F000. Full CPU (including flags), full memory image and
 * event log compared against a verbatim lifted copy.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

void tick_clear_message_panel(CPU *cpu);
void fill_rect_on_page(CPU *cpu) { fn_0FA1E(cpu); }
void mark_dirty_tiles(CPU *cpu) { fn_0C434(cpu); }

FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_0C434, 0x0C434)
void recomp_div0(const char *op) { (void)op; fid_fail("unexpected div0"); }

static void fn_24D83_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24D83");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_24D83_000011;   /* ja 0x0011 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_24D83_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x3C69); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0015; recomp_div0("idiv16"); } } /* idiv word ds:[0x3C69] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x3); /* cmp word ss:[bp+-0x2], 0x3 */
    if (cc_l(cpu)) goto L_fn_24D83_00006E;   /* jl 0x006E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x3C69); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv word ds:[0x3C69] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_24D83_00006E;  /* jne 0x006E */
    cpu->al = (uint8_t)(0xFA);               /* mov al, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB0E)); /* push word ds:[0xBB0E] */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14E);             /* mov ax, 0x14E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB0E)); /* push word ds:[0xBB0E] */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14E);             /* mov ax, 0x14E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C434(cpu);                           /* call 0B29:11A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_24D83_00006E:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x24D830001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        static const int16_t divs[] = { 1, 2, 3, 4, 5, -1, -2, 7 };
        int16_t d = (i % 5 == 4) ? (int16_t)fid_rand16() : divs[i % 8];
        if (d == 0) d = 1;

        int16_t ticks;
        switch (i % 6) {
        case 0: ticks = (int16_t)(d * 3); break;
        case 1: ticks = (int16_t)(d * 3 + 1); break;
        case 2: ticks = (int16_t)(d * 4); break;
        case 3: ticks = (int16_t)(d * 2); break;
        case 4: ticks = 0; break;
        default: ticks = (int16_t)fid_rand16(); break;
        }
        if (ticks == (int16_t)0x8000 && d == -1) ticks = -32767;

        fid_poke16(c.ds, 0x3C69, (uint16_t)d);
        fid_poke16(c.ds, 0xBE58, (uint16_t)ticks);
        fid_poke16(c.ds, 0xBB0E, fid_rand16());

        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_24D83_lifted, tick_clear_message_panel, &c);
    }
    fid_done("fn_24D83");
    return 0;
}
