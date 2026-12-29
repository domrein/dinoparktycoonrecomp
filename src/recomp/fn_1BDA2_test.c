/*
 * Fidelity test for update_mall_scene (fn_1BDA2).
 * Far (retf), entry 1B5D:07D2. No arguments. Frame of 0x18 bytes. SI and
 * DI saved. Stack check.
 * draw_bottom_cash_caption, tick_script_flag_timer (near),
 * animate_mall_object (near), update_mall_sound (near), fn_08B4A,
 * fn_08C17, play_sound_effect, update_hotspot, get_state_changed, time
 * (fn_01D09), sprintf, select_font, fill_rect_on_page, string_pixel_width,
 * draw_string, mark_dirty_rect_both and rand are recording stubs.
 * localtime (fn_037A4) returns 2000:3000 (2000:3100 in 1 of 4 cases) and writes a struct tm there with hour +4 in 0..23
 * and minute +2 in 0..59, so the palette catch-up loop ends (the palette
 * hour advances through all 24 values). advance_day_night_palette (near)
 * is a recording stub. get_state_changed returns 0 in half the cases.
 * ds:[0x5848], ds:[0xA8BC], ds:[0xA8B8], ds:[0x6FB6] are 0 or nonzero;
 * byte ds:[0x584C] is 0 in half the cases; ds:[0x590F] cycles 0..3 on cases that
 * do not return early;
 * ds:[0x5910] is 0..23; ds:[0x584A] is 0, small or random. The object
 * table pointer ds:[0x91D1] is 2000:4000; word +0x25D and bytes +0x561
 * and +0x4C1 vary. ds:[0x3DE4] is 0xFFFF or 0x0100. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void update_mall_scene(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

FID_FAR_STUB(fn_1D14B, 0x1D14B)
FID_NEAR_STUB(fn_1C161, 0x1C161)
FID_NEAR_STUB(fn_1CE0B, 0x1CE0B)
FID_NEAR_STUB(fn_1CD27, 0x1CD27)
FID_FAR_STUB(fn_08B4A, 0x08B4A)
FID_FAR_STUB(fn_08C17, 0x08C17)
FID_FAR_STUB(fn_08FB5, 0x08FB5)
static int g_case;
FID_FAR_STUB(fn_0BA53, 0x0BA53)
void fn_0C5D0(CPU *cpu)
{
    fid_stub(cpu, 0x0C5D0, 1);
    /* The scripted AX is never 0 at this call site; force 0 in half the cases. */
    if (g_case & 2)
        cpu->ax = 0;
}
FID_FAR_STUB(fn_01D09, 0x01D09)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_NEAR_STUB(fn_1CB77, 0x1CB77)
FID_FAR_STUB(fn_10F17, 0x10F17)
FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_10FD9, 0x10FD9)
FID_FAR_STUB(fn_1101A, 0x1101A)
FID_FAR_STUB(fn_0C33E, 0x0C33E)

void fn_037A4(CPU *cpu)
{
    fid_stub(cpu, 0x037A4, 1);
    {
        /* 1 of 4 cases returns a different (still safe) tm pointer. */
        cpu->ax = (g_case % 4 == 3) ? 0x3100 : 0x3000;
        cpu->dx = 0x2000;
        mem_write16(cpu, 0x2000, (uint16_t)(cpu->ax + 2), (uint16_t)(fid_input() % 60));
        mem_write16(cpu, 0x2000, (uint16_t)(cpu->ax + 4), (uint16_t)(fid_input() % 24));
        mem_write16(cpu, 0x2000, (uint16_t)(cpu->ax + 8), (uint16_t)(fid_input() % 12));
    }
}

static void fn_1BDA2_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1BDA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1BDA2_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1BDA2_000013:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D14B(cpu);                           /* call 1D0A:00AB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000038;   /* je 0x0038 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1BDA2_000044;                  /* jmp 0x0044 */
L_fn_1BDA2_000038:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1BDA2_000044:;
    cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
    goto L_fn_1BDA2_000053;                  /* jmp 0x0053 */
L_fn_1BDA2_000049:;
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BDA2_000053:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_1BDA2_000049;  /* jle 0x0049 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E7)); /* push word ds:[0xB8E7] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CE0B(cpu);                           /* call 0x1069 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CD27(cpu);                           /* call 0x0F85 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08B4A(cpu);                           /* call 0862:052A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1BDA2_00008A;   /* je 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
L_fn_1BDA2_00008A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000094;  /* jne 0x0094 */
    goto L_fn_1BDA2_000113;                  /* jmp 0x0113 */
L_fn_1BDA2_000094:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1D4)); /* add dx, 0x1D4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    if (cc_ge(cpu)) goto L_fn_1BDA2_0000BD;  /* jge 0x00BD */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_1BDA2_0000D1;                  /* jmp 0x00D1 */
L_fn_1BDA2_0000BD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
L_fn_1BDA2_0000D1:;
    flags_cmp16(cpu, cpu->ax, 0x7F);         /* cmp ax, 0x7F */
    if (cc_ge(cpu)) goto L_fn_1BDA2_000104;  /* jge 0x0104 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    if (cc_ge(cpu)) goto L_fn_1BDA2_0000EE;  /* jge 0x00EE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_1BDA2_000102;                  /* jmp 0x0102 */
L_fn_1BDA2_0000EE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
L_fn_1BDA2_000102:;
    goto L_fn_1BDA2_000107;                  /* jmp 0x0107 */
L_fn_1BDA2_000104:;
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
L_fn_1BDA2_000107:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08FB5(cpu);                           /* call 0862:0995 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1BDA2_000113:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x492)); /* add dx, 0x492 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000155;  /* jne 0x0155 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF)), 0x0); /* cmp byte es:[bx+0xCF], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000155;   /* je 0x0155 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
    goto L_fn_1BDA2_000190;                  /* jmp 0x0190 */
L_fn_1BDA2_000155:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000190;   /* je 0x0190 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5D0(cpu);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x1)); /* mov byte es:[bx+0xCF], 0x1 */
L_fn_1BDA2_000190:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 0x0); /* cmp byte ds:[0x584C], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_0001A1;   /* je 0x01A1 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x584C] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1BDA2_0001A1:;
    mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x48)); /* mov byte ds:[0x584C], 0x48 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x590F] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x3); /* cmp byte ds:[0x590F], 0x3 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0001B6;  /* jne 0x01B6 */
    mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(0x0)); /* mov byte ds:[0x590F], 0x0 */
L_fn_1BDA2_0001B6:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_037A4(cpu);                           /* call 0000:37A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x590F)); /* mov al, byte ds:[0x590F] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000212;  /* jne 0x0212 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01EA; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0001F5;  /* jne 0x01F5 */
    cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
L_fn_1BDA2_0001F5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A08);            /* mov ax, 0x5A08 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_1BDA2_00033C;                  /* jmp 0x033C */
L_fn_1BDA2_000212:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00022A;  /* jne 0x022A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00022A;   /* je 0x022A */
    goto L_fn_1BDA2_0002FC;                  /* jmp 0x02FC */
L_fn_1BDA2_00022A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
L_fn_1BDA2_00023E:;
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(0x50)); /* mov byte ds:[0xB8D2], 0x50 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFA)); /* add ax, 0xFFFA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov dl, byte ds:[0xB8D2] */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->dl)); /* mov byte ds:[0xB8D2], dl */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0269; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->dl)); /* add al, dl */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->al)); /* mov byte ds:[0xB8D2], al */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0002EE;  /* jne 0x02EE */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(cpu->ax)); /* mov word ds:[0x584A], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CB77(cpu);                           /* call 0x0DD5 */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
L_fn_1BDA2_000288:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x11); /* cmp byte ds:[0x5910], 0x11 */
    if (cc_ae(cpu)) goto L_fn_1BDA2_000296;  /* jae 0x0296 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x3); /* cmp byte ds:[0x5910], 0x3 */
    if (cc_a(cpu)) goto L_fn_1BDA2_0002B8;   /* ja 0x02B8 */
L_fn_1BDA2_000296:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x2); /* cmp word ds:[0x584A], 0x2 */
    if (cc_le(cpu)) goto L_fn_1BDA2_0002AE;  /* jle 0x02AE */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02A6; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* sub word ds:[0x584A], dx */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
L_fn_1BDA2_0002AE:;
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(0x1)); /* mov word ds:[0x584A], 0x1 */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
L_fn_1BDA2_0002B8:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0xD); /* cmp byte ds:[0x5910], 0xD */
    if (cc_a(cpu)) goto L_fn_1BDA2_0002D9;   /* ja 0x02D9 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x584A)); /* cmp ax, word ds:[0x584A] */
    if (cc_le(cpu)) goto L_fn_1BDA2_0002D9;  /* jle 0x02D9 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02D3; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* add word ds:[0x584A], dx */
L_fn_1BDA2_0002D9:;
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x5910] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x18); /* cmp byte ds:[0x5910], 0x18 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0002E9;  /* jne 0x02E9 */
    mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(0x0)); /* mov byte ds:[0x5910], 0x0 */
L_fn_1BDA2_0002E9:;
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CB77(cpu);                           /* call 0x0DD5 */
L_fn_1BDA2_0002EE:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1BDA2_000288;  /* jne 0x0288 */
L_fn_1BDA2_0002FC:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x1); /* cmp byte ds:[0x590F], 0x1 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000308;  /* jne 0x0308 */
    cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
    goto L_fn_1BDA2_00030B;                  /* jmp 0x030B */
L_fn_1BDA2_000308:;
    cpu->ax = (uint16_t)(0x43);              /* mov ax, 0x43 */
L_fn_1BDA2_00030B:;
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x2); /* cmp byte ds:[0x590F], 0x2 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000326;  /* jne 0x0326 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
    cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF60)); /* add ax, 0xFF60 */
    cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0322; recomp_div0("idiv16"); } } /* idiv bx */
    goto L_fn_1BDA2_000329;                  /* jmp 0x0329 */
L_fn_1BDA2_000326:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
L_fn_1BDA2_000329:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A10);            /* mov ax, 0x5A10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_1BDA2_00033C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xFB);               /* mov al, 0xFB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0xB0);              /* mov dx, 0xB0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1BDA2001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        g_case = i;
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x5848, (uint16_t)(fid_rand() & 1) ? 0 : 1);
        fid_poke16(c.ds, 0xA8BC, (uint16_t)(fid_rand() % 3 == 0 ? 0 : fid_rand() & 1));
        fid_poke16(c.ds, 0xA8B8, (uint16_t)(fid_rand() & 1));
        fid_poke16(c.ds, 0x6FB6, (uint16_t)(fid_rand() & 1));
        fid_poke8(c.ds, 0x584C, (i & 1) ? 0 : (uint8_t)(1 + fid_rand() % 0x48));
        fid_poke8(c.ds, 0x590F, (uint8_t)((i >> 1) % 4));
        fid_poke8(c.ds, 0x5910, (uint8_t)(fid_rand() % 24));
        fid_poke16(c.ds, 0x584A, (i % 3 == 0) ? 0 : (i % 3 == 1) ? (uint16_t)(fid_rand() % 6) : fid_rand16());
        fid_poke8(c.ds, 0xB8D2, (uint8_t)fid_rand());
        fid_poke16(c.ds, 0xB8E7, (uint16_t)(fid_rand() % 10));
        fid_poke16(c.ds, 0x91D1, 0x4000);
        fid_poke16(c.ds, 0x91D3, 0x2000);
        fid_poke16(0x2000, (uint16_t)(0x4000 + 0x1D4 + 0x89), (i % 5 == 0) ? (uint16_t)(-(int)(fid_rand() % 300)) : (uint16_t)(fid_rand() % 400));
        fid_poke8(0x2000, (uint16_t)(0x4000 + 0x492 + 0xCF), (uint8_t)(fid_rand() % 3 == 0 ? 0 : fid_rand() & 0xFF));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1B5D, ret_ip);
        fid_run(fn_1BDA2_lifted, update_mall_scene, &c);
    }
    fid_done("fn_1BDA2");
    return 0;
}
