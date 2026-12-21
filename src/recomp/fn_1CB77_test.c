/*
 * Fidelity test for advance_day_night_palette (fn_1CB77).
 * Far (SEG_1B5D:15A7), advances the day/night palette fade toward the current hour.
 * fn_031FF, fn_01D09, fn_037A4, fn_09054, fn_08AB8 and fn_101F0 are recording stubs.
 * The fn_037A4 stub returns a struct tm * forced into DGROUP (0x2000:0x1000..0x2FFF)
 * and writes the case's hour to its word +4.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

/* Recorded if a division traps (divisors are constants, so it should not). */
void catz_div0(const char *kind) { static CPU z; (void)kind; fid_rec(&z, 'Z', 0xD1F0, 0); }

static uint16_t tm_hour;
/* fn_037A4 returns a struct tm * in DX:AX; keep it inside DGROUP and set the hour. */
static void stub_037A4(CPU *cpu) { fid_stub(cpu, 0x037A4, 1); cpu->ax = (uint16_t)(0x1000 + (cpu->ax % 0x2000)); cpu->dx = 0x2000; fid_poke16(0x2000, (uint16_t)(cpu->ax + 4), tm_hour); }
FID_FAR_STUB(fn_01D09, 0x01D09)
void fn_037A4(CPU *cpu) { stub_037A4(cpu); }
FID_FAR_STUB(fn_09054, 0x09054)
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_101F0, 0x101F0)

void advance_day_night_palette(CPU *cpu);
static void fn_1CB77_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1CB77");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1CB77_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1CB77_000013:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_037A4(cpu);                           /* call 0000:37A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    goto L_fn_1CB77_00016C;                  /* jmp 0x016C */
L_fn_1CB77_00003D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1CB77_000047;  /* jne 0x0047 */
    goto L_fn_1CB77_0000E7;                  /* jmp 0x00E7 */
L_fn_1CB77_000047:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x6); /* cmp word es:[bx+0x4], 0x6 */
    if (cc_ge(cpu)) goto L_fn_1CB77_000054;  /* jge 0x0054 */
    goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
L_fn_1CB77_000054:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x9); /* cmp word es:[bx+0x4], 0x9 */
    if (cc_le(cpu)) goto L_fn_1CB77_00005E;  /* jle 0x005E */
    goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
L_fn_1CB77_00005E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_1CB77_0000B5;                  /* jmp 0x00B5 */
L_fn_1CB77_000066:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
    if (cc_ae(cpu)) goto L_fn_1CB77_000085;  /* jae 0x0085 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_1CB77_000079;   /* je 0x0079 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    goto L_fn_1CB77_00007B;                  /* jmp 0x007B */
L_fn_1CB77_000079:;
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
L_fn_1CB77_00007B:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, cpu->al)); /* add dl, al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(cpu->dl)); /* mov byte ds:[si+-0x64AE], dl */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    goto L_fn_1CB77_000094;                  /* jmp 0x0094 */
L_fn_1CB77_000085:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
    if (cc_be(cpu)) goto L_fn_1CB77_000094;  /* jbe 0x0094 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64AE] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1CB77_000094:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
    if (cc_ae(cpu)) goto L_fn_1CB77_0000A5;  /* jae 0x00A5 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64B1] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    goto L_fn_1CB77_0000B4;                  /* jmp 0x00B4 */
L_fn_1CB77_0000A5:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
    if (cc_be(cpu)) goto L_fn_1CB77_0000B4;  /* jbe 0x00B4 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64B1] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1CB77_0000B4:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1CB77_0000B5:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1CB77_000066;   /* jl 0x0066 */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_1CB77_0000C1;   /* je 0x00C1 */
    goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
L_fn_1CB77_0000C1:;
    mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x0)); /* mov word ds:[0x5848], 0x0 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_09054(cpu);                           /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1CB77_0000D3;   /* je 0x00D3 */
    goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
L_fn_1CB77_0000D3:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
    goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
L_fn_1CB77_0000E7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x12); /* cmp word es:[bx+0x4], 0x12 */
    if (cc_ge(cpu)) goto L_fn_1CB77_0000F4;  /* jge 0x00F4 */
    goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
L_fn_1CB77_0000F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x14); /* cmp word es:[bx+0x4], 0x14 */
    if (cc_le(cpu)) goto L_fn_1CB77_0000FE;  /* jle 0x00FE */
    goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
L_fn_1CB77_0000FE:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_1CB77_000147;                  /* jmp 0x0147 */
L_fn_1CB77_000106:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46EF))); /* cmp al, byte ds:[si+-0x46EF] */
    if (cc_be(cpu)) goto L_fn_1CB77_000117;  /* jbe 0x0117 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64AE] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    goto L_fn_1CB77_000126;                  /* jmp 0x0126 */
L_fn_1CB77_000117:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46EF))); /* cmp al, byte ds:[si+-0x46EF] */
    if (cc_ae(cpu)) goto L_fn_1CB77_000126;  /* jae 0x0126 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64AE] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1CB77_000126:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F2))); /* cmp al, byte ds:[si+-0x46F2] */
    if (cc_ae(cpu)) goto L_fn_1CB77_000137;  /* jae 0x0137 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64B1] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    goto L_fn_1CB77_000146;                  /* jmp 0x0146 */
L_fn_1CB77_000137:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F2))); /* cmp al, byte ds:[si+-0x46F2] */
    if (cc_be(cpu)) goto L_fn_1CB77_000146;  /* jbe 0x0146 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64B1] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1CB77_000146:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1CB77_000147:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1CB77_000106;   /* jl 0x0106 */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_1CB77_00015C;  /* jne 0x015C */
    mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x1)); /* mov word ds:[0x5848], 0x1 */
    mem_write16(cpu, cpu->ds, 0xA8BA, (uint16_t)(0x1)); /* mov word ds:[0xA8BA], 0x1 */
L_fn_1CB77_00015C:;
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x584D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x584D] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584D), 0x18); /* cmp byte ds:[0x584D], 0x18 */
    if (cc_ne(cpu)) goto L_fn_1CB77_00016C;  /* jne 0x016C */
    mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(0x0)); /* mov byte ds:[0x584D], 0x0 */
L_fn_1CB77_00016C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x584D)); /* mov al, byte ds:[0x584D] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    if (cc_e(cpu)) goto L_fn_1CB77_00017D;   /* je 0x017D */
    RECOMP_TICK(cpu);
    goto L_fn_1CB77_00003D;                  /* jmp 0x003D */
L_fn_1CB77_00017D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1CB77_0001AA;  /* jne 0x01AA */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_101F0(cpu);                           /* call 0F0B:1140 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_101F0(cpu);                           /* call 0F0B:1140 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_1CB77_0001AA:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1CB770001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x5848, (i % 2) ? 0 : (i % 7 == 0 ? fid_rand16() : 1));
        fid_poke8(c.ds, 0x584D, (i % 3) ? (uint8_t)(fid_rand() % 24) : (uint8_t)fid_rand());
        fid_poke8(c.ds, 0x3DF2, (i % 4 == 0) ? 1 : (i % 4 == 1 ? 0 : (uint8_t)fid_rand()));
        static const uint16_t hours[] = { 0, 5, 6, 7, 9, 10, 17, 18, 19, 20, 21, 23 };
        tm_hour = (i % 5 == 4) ? fid_rand16() : hours[i % 12];
        for (int k = 0; k < 3; k++) {
            fid_poke8(c.ds, (uint16_t)(0x9B52 + k), (i % 6 == 0) ? (uint8_t)fid_rand() : (uint8_t)(fid_rand() % 8));
            fid_poke8(c.ds, (uint16_t)(0x9B4F + k), (i % 6 == 0) ? (uint8_t)fid_rand() : (uint8_t)(fid_rand() % 8));
            fid_poke8(c.ds, (uint16_t)(0xB90B + k), (i % 6 == 0) ? (uint8_t)fid_rand() : (uint8_t)(fid_rand() % 8));
            fid_poke8(c.ds, (uint16_t)(0xB911 + k), (i % 6 == 0) ? (uint8_t)fid_rand() : (uint8_t)(fid_rand() % 8));
            fid_poke8(c.ds, (uint16_t)(0xB90E + k), (i % 6 == 0) ? (uint8_t)fid_rand() : (uint8_t)(fid_rand() % 8));
        }
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1CB77_lifted, advance_day_night_palette, &c);
    }
    fid_done("fn_1CB77");
    return 0;
}
