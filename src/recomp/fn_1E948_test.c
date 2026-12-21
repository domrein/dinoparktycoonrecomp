/*
 * Fidelity test for fn_1E948 (show_control_help).
 * Argument: control id ss:[bp+6]. Stubs fn_031FF, get_string fn_195ED and
 * the message box fn_13336 with recording stubs. Most cases install the
 * real jump tables from the exe (cs:0x195E, 7 words; cs:0x196C, 15 words)
 * so every table entry is reached; some cases leave random table words so
 * the default dispatch path runs. The id covers 0..0xE, 0x69..0x70,
 * values in between, and random words. Scroll ds:0x3DEE is 0 or nonzero.
 * The stack is at 8000:F000. Full CPU, full memory image, and event log
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void show_control_help(CPU *cpu);

static const uint16_t table_lo[15] = {
    0x18DC, 0x1934, 0x191C, 0x1939, 0x192F, 0x1939, 0x1939, 0x1939,
    0x1939, 0x1939, 0x1939, 0x1939, 0x1939, 0x1912, 0x1917
};
static const uint16_t table_hi[7] = {
    0x18F9, 0x18FE, 0x1903, 0x1908, 0x190D, 0x1939, 0x18EF
};
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_195ED, 0x195ED)

static void fn_1E948_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E948");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1E948_00000F;   /* ja 0x000F */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1E948_00000F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x69);         /* cmp bx, 0x69 */
    if (cc_e(cpu)) goto L_fn_1E948_00004C;   /* je 0x004C */
    if (cc_g(cpu)) goto L_fn_1E948_000025;   /* jg 0x0025 */
    flags_cmp16(cpu, cpu->bx, 0xE);          /* cmp bx, 0xE */
    if (cc_a(cpu)) goto L_fn_1E948_000091;   /* ja 0x0091 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x196C)); /* jmp word cs:[bx+0x196C] */
      switch (_t) {
        case 0x18DC: goto L_fn_1E948_000034;
        case 0x1934: goto L_fn_1E948_00008C;
        case 0x191C: goto L_fn_1E948_000074;
        case 0x1939: goto L_fn_1E948_000091;
        case 0x192F: goto L_fn_1E948_000087;
        case 0x1912: goto L_fn_1E948_00006A;
        case 0x1917: goto L_fn_1E948_00006F;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1E948_000025:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x6A)); /* sub bx, 0x6A */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
    if (cc_a(cpu)) goto L_fn_1E948_000091;   /* ja 0x0091 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x195E)); /* jmp word cs:[bx+0x195E] */
      switch (_t) {
        case 0x18F9: goto L_fn_1E948_000051;
        case 0x18FE: goto L_fn_1E948_000056;
        case 0x1903: goto L_fn_1E948_00005B;
        case 0x1908: goto L_fn_1E948_000060;
        case 0x190D: goto L_fn_1E948_000065;
        case 0x1939: goto L_fn_1E948_000091;
        case 0x18EF: goto L_fn_1E948_000047;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1E948_000034:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1E948_000040;  /* jne 0x0040 */
    cpu->si = (uint16_t)(0x30);              /* mov si, 0x30 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000040:;
    cpu->si = (uint16_t)(0x31);              /* mov si, 0x31 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000047:;
    cpu->si = (uint16_t)(0x3E);              /* mov si, 0x3E */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_00004C:;
    cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000051:;
    cpu->si = (uint16_t)(0x33);              /* mov si, 0x33 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000056:;
    cpu->si = (uint16_t)(0x34);              /* mov si, 0x34 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_00005B:;
    cpu->si = (uint16_t)(0x35);              /* mov si, 0x35 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000060:;
    cpu->si = (uint16_t)(0x36);              /* mov si, 0x36 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000065:;
    cpu->si = (uint16_t)(0x37);              /* mov si, 0x37 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_00006A:;
    cpu->si = (uint16_t)(0x38);              /* mov si, 0x38 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_00006F:;
    cpu->si = (uint16_t)(0x39);              /* mov si, 0x39 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000074:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1E948_000080;  /* jne 0x0080 */
    cpu->si = (uint16_t)(0x3A);              /* mov si, 0x3A */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000080:;
    cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000087:;
    cpu->si = (uint16_t)(0x3C);              /* mov si, 0x3C */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_00008C:;
    cpu->si = (uint16_t)(0x3D);              /* mov si, 0x3D */
    goto L_fn_1E948_000094;                  /* jmp 0x0094 */
L_fn_1E948_000091:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_1E948_000094:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1E948_0000B3;   /* je 0x00B3 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1E948_0000B3:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->dh = (uint8_t)(flags_sbb(cpu, cpu->dh, cpu->bh, 8)); /* sbb dh, bh */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->al, 8))); /* sbb byte ss:[bp+di], al */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cx, 16))); /* sbb word ds:[bx+si], cx */
    mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->di), cpu->cx, 16))); /* sbb word ds:[di], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    cpu->di = (uint16_t)(flags_sbb(cpu, cpu->di, cpu->bp, 16)); /* sbb di, bp */
    cpu->ah = (uint8_t)(flags_sbb(cpu, cpu->ah, cpu->bl, 8)); /* sbb ah, bl */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->dh, 8))); /* sbb byte ds:[si], dh */
    mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->si), cpu->bx, 16))); /* sbb word ds:[si], bx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->bp, 16))); /* sbb word ds:[bx], bp */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->dx, 16))); /* sbb word ss:[bp+si], dx */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->dx, 16))); /* sbb word ds:[bx], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dx, 16))); /* sbb word ds:[di+-0x75], dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1E948_0000F0;   /* ja 0x00F0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1E948_0000F0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1E948001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if ((i % 10) != 9) {
            for (int k = 0; k < 15; k++)
                fid_poke16(0x1D0A, (uint16_t)(0x196C + 2 * k), table_lo[k]);
            for (int k = 0; k < 7; k++)
                fid_poke16(0x1D0A, (uint16_t)(0x195E + 2 * k), table_hi[k]);
        }
        fid_poke16(c.ds, 0x3DEE, (i & 1) ? 0 : (uint16_t)(fid_rand() % 0x140));
        uint16_t id;
        switch (i % 5) {
        case 0: id = (uint16_t)(fid_rand() % 15); break;
        case 1: id = (uint16_t)(0x69 + fid_rand() % 8); break;
        case 2: id = (uint16_t)(0x0F + fid_rand() % 0x5A); break;
        case 3: id = (uint16_t)(0x71 + fid_rand() % 0x40); break;
        default: id = fid_rand16(); break;
        }
        uint16_t args[1] = { id };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1D0A, ret_ip);
        fid_run(fn_1E948_lifted, show_control_help, &c);
    }
    fid_done("fn_1E948");
    return 0;
}
