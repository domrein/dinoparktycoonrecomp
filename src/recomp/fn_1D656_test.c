/*
 * Fidelity test for show_land_screen_help (fn_1D656).
 * Far (SEG_1D0A:05B6), one word argument (id), SI and DI saved.
 * get_string (fn_195ED) and show_message_box (fn_13336) are recording
 * stubs. The jump table cs:0x69C (SEG_1D0A) is poked with the original
 * entries; on 1 case in 16 one entry is replaced by another value so the
 * default (recomp_dispatch) of the switch is exercised too.
 * The id cycles through 0..10, 0x63..0x67, 0x1386..0x1393, negative
 * words and random words. DG_SCROLL ds:[0x3DEE] and land selection
 * ds:[0xBA96] vary; the slot fields ds:[n+0x3286] and ds:[n-0x4312] are
 * random or equal. ds:[0x3DE4] is 0xFFFF or 0x0100 (stack check fires).
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void show_land_screen_help(CPU *cpu);

FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)

static void fn_1D656_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D656");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D656_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D656_000013:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    flags_cmp16(cpu, cpu->bx, 0x9);          /* cmp bx, 0x9 */
    if (cc_e(cpu)) goto L_fn_1D656_00005A;   /* je 0x005A */
    if (cc_g(cpu)) goto L_fn_1D656_000028;   /* jg 0x0028 */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
    if (cc_a(cpu)) goto L_fn_1D656_000081;   /* ja 0x0081 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x69C)); /* jmp word cs:[bx+0x69C] */
      switch (_t) {
        case 0x05EF: goto L_fn_1D656_000039;
        case 0x062D: goto L_fn_1D656_000077;
        case 0x0615: goto L_fn_1D656_00005F;
        case 0x0637: goto L_fn_1D656_000081;
        case 0x061A: goto L_fn_1D656_000064;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1D656_000028:;
    flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
    if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
    flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
    if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
    goto L_fn_1D656_000081;                  /* jmp 0x0081 */
L_fn_1D656_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1D656_000053;  /* jne 0x0053 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1D656_00004C;  /* jne 0x004C */
    cpu->si = (uint16_t)(0x23);              /* mov si, 0x23 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_00004C:;
    cpu->si = (uint16_t)(0x2D);              /* mov si, 0x2D */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_000053:;
    cpu->si = (uint16_t)(0x24);              /* mov si, 0x24 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_00005A:;
    cpu->si = (uint16_t)(0x25);              /* mov si, 0x25 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_00005F:;
    cpu->si = (uint16_t)(0x26);              /* mov si, 0x26 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_000064:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1D656_000070;  /* jne 0x0070 */
    cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_000070:;
    cpu->si = (uint16_t)(0x28);              /* mov si, 0x28 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_000077:;
    cpu->si = (uint16_t)(0x29);              /* mov si, 0x29 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_00007C:;
    cpu->si = (uint16_t)(0x2A);              /* mov si, 0x2A */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_000081:;
    flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
    if (cc_l(cpu)) goto L_fn_1D656_0000BE;   /* jl 0x00BE */
    flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
    if (cc_g(cpu)) goto L_fn_1D656_0000BE;   /* jg 0x00BE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_e(cpu)) goto L_fn_1D656_0000BE;   /* je 0x00BE */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3286))); /* mov ax, word ds:[bx+0x3286] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4312))); /* cmp ax, word ds:[bx+-0x4312] */
    if (cc_le(cpu)) goto L_fn_1D656_0000B7;  /* jle 0x00B7 */
    cpu->si = (uint16_t)(0x2B);              /* mov si, 0x2B */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_0000B7:;
    cpu->si = (uint16_t)(0x2E);              /* mov si, 0x2E */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_0000BE:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
L_fn_1D656_0000C3:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1D656_0000E2;   /* je 0x00E2 */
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
L_fn_1D656_0000E2:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x62D)); /* add ax, 0x62D */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x3706, 16)); /* adc ax, 0x3706 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0x8B55), 8)); /* sbb al, byte ds:[0x8B55] */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D656_000101;   /* ja 0x0101 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D656_000101:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA58)); /* mov word ss:[bp+-0x4], 0xBA58 */
    goto L_fn_1D656_000127;                  /* jmp 0x0127 */
L_fn_1D656_00010D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x0)); /* mov word es:[bx+0x4], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
L_fn_1D656_000127:;
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1D656_00010D;   /* jl 0x010D */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t table[5] = { 0x05EF, 0x062D, 0x0615, 0x0637, 0x061A };
    fid_init(0x1D656001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        for (int k = 0; k < 5; k++)
            fid_poke16(SEG_1D0A, (uint16_t)(0x69C + 2 * k), table[k]);
        switch (i % 6) {
        case 0: args[0] = (uint16_t)(fid_rand() % 11); break;
        case 1: args[0] = (uint16_t)(0x63 + fid_rand() % 5); break;
        case 2: case 3: args[0] = (uint16_t)(0x1386 + fid_rand() % 14); break;
        case 4: args[0] = (uint16_t)(0xFFF0 + fid_rand() % 0x10); break;
        default: args[0] = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x3DEE, (fid_rand() % 2) ? 0 : (uint16_t)(1 + fid_rand() % 0x140));
        fid_poke16(c.ds, 0xBA96, (fid_rand() % 3 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % 4));
        for (uint32_t id = 0x1388; id <= 0x1391; id++) {
            uint16_t n = (uint16_t)(id * 0x14);
            uint16_t v = fid_rand16();
            fid_poke16(c.ds, (uint16_t)(n + 0x3286), v);
            fid_poke16(c.ds, (uint16_t)(n - 0x4312), (fid_rand() % 3 == 0) ? v : fid_rand16());
        }
        if (fid_rand() % 16 == 0 && args[0] <= 4)
            fid_poke16(SEG_1D0A, (uint16_t)(0x69C + 2 * args[0]), (uint16_t)(0x0700 + fid_rand() % 16));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1D0A, ret_ip);
        fid_run(fn_1D656_lifted, show_land_screen_help, &c);
    }
    fid_done("fn_1D656");
    return 0;
}
