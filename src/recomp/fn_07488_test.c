/*
 * Fidelity test for fn_07488. The lifted body is copied verbatim as
 * fn_07488_lifted (including its dead tail past the retf, which needs
 * fn_075AA declared; it is never reached). Harness:
 * src/recomp/test/harness.h with the fn_031FF stub.
 *
 * fn_02A35 (int86x) and fn_02A04 (int86) are stubbed: each records the
 * interrupt number, the eight REGS words it is given and SP, then writes
 * scripted words into the out REGS block (and ES into SREGS for int86x),
 * sets AX to the out AX and pops its far frame. The scripted AX/BX/ES are
 * forced to 0 on some cases so every early exit runs: no int 33h vector,
 * reset fails, full setup. Full CPU, full memory and the event log are
 * compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_07488_lifted

static int g_mode;

void fn_075AA(CPU *cpu) { fid_rec(cpu, 'C', 0x075AA, 0); }

static void fake_int86(CPU *cpu, int with_segs, uint32_t tag)
{
    uint16_t sp = cpu->sp;
    uint16_t intno = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t inoff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6)), inseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8));
    uint16_t outoff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10)), outseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 12));
    fid_rec(cpu, 'C', tag, intno);
    for (int k = 0; k < 8; k++)
        fid_rec(cpu, 'r', (uint32_t)k, mem_read16(cpu, inseg, (uint16_t)(inoff + 2 * k)));
    for (int k = 0; k < 8; k++) {
        uint16_t v = (uint16_t)fid_input();
        if (k == 0 && intno == 0x33 && mem_read16(cpu, inseg, inoff) == 0 && g_mode == 1) v = 0;
        if (k == 1 && with_segs && g_mode == 0) v = 0;
        mem_write16(cpu, outseg, (uint16_t)(outoff + 2 * k), v);
    }
    if (with_segs) {
        uint16_t soff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 14)), sseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 16));
        mem_write16(cpu, sseg, soff, g_mode == 0 ? 0 : (uint16_t)fid_input());
    }
    cpu->ax = mem_read16(cpu, outseg, outoff);
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_02A35(CPU *cpu) { fake_int86(cpu, 1, 0x02A35); }
void fn_02A04(CPU *cpu) { fake_int86(cpu, 0, 0x02A04); }

static void fn_07488_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07488");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x3533)); /* mov word ss:[bp+-0x18], 0x3533 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A35(cpu);                           /* call 0000:2A35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
    goto L_fn_07488_000115;                  /* jmp 0x0115 */
L_fn_07488_00003D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x0); /* cmp word ss:[bp+-0x18], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00005E;  /* jne 0x005E */
    goto L_fn_07488_00010B;                  /* jmp 0x010B */
L_fn_07488_00005E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x2)); /* mov word ss:[bp+-0x18], 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x7)); /* mov word ss:[bp+-0x18], 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x27F)); /* mov word ss:[bp+-0x12], 0x27F */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x8)); /* mov word ss:[bp+-0x18], 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0xC7)); /* mov word ss:[bp+-0x12], 0xC7 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4)); /* mov word ss:[bp+-0x18], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x140)); /* mov word ss:[bp+-0x14], 0x140 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x64)); /* mov word ss:[bp+-0x12], 0x64 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x1A)); /* mov word ss:[bp+-0x18], 0x1A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x19)); /* mov word ss:[bp+-0x16], 0x19 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x19)); /* mov word ss:[bp+-0x14], 0x19 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x32)); /* mov word ss:[bp+-0x12], 0x32 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x1)); /* mov word ds:[0x7BAC], 0x1 */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
L_fn_07488_00010B:;
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
L_fn_07488_000115:;
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
L_fn_07488_00011B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAC)); /* mov ax, word ds:[0x7BAC] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_00012D;   /* ja 0x012D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_00012D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_07488_000149;   /* je 0x0149 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    mouse_int33(cpu);                        /* int 0x33 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(cpu->bx)); /* mov word ds:[0x9A], bx */
    mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BB0], cx */
    { int16_t _v = (int16_t)mem_read16(cpu, cpu->ds, 0x7BB0); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)((uint16_t)_r)); } } /* sar word ds:[0x7BB0], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BAE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BAE], dx */
L_fn_07488_000149:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_000155;   /* ja 0x0155 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_000155:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00015F;  /* jne 0x015F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_00015F:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075AA(cpu);                           /* call 0x0122 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x1); /* test word ds:[0x9A], 0x1 */
    if (cc_e(cpu)) goto L_fn_07488_000175;   /* je 0x0175 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_000175:;
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x0)); /* mov word ds:[0x9AAF], 0x0 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x2); /* test word ds:[0x9A], 0x2 */
    if (cc_e(cpu)) goto L_fn_07488_00018D;   /* je 0x018D */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_00018D:;
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x07488);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        g_mode = i % 4;                  /* 0: no vector, 1: reset fails, 2-3: random */
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp - 0x18 + 1 + fid_rand() % 50) : (uint16_t)(c.sp - 0x18 - fid_rand() % 50));
        fid_run(fn_07488_lifted, CLEANED, &c);
    }
    fid_done("fn_07488");
    return 0;
}
