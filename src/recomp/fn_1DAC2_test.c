/*
 * Fidelity test for step_land_sprite_2 (fn_1DAC2).
 * Near (SEG_1D0A), steps land sprite record 2 (ds:0xBA6C) through its state machine.
 * fn_031FF and fn_08AB8 are recording stubs. The jump table at SEG_1D0A:0xB3B is
 * poked with its image values for states 0..4 (random otherwise), so every case
 * and the default dispatch are exercised.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

/* Only referenced by the unreachable tail after the retf. */
FID_FAR_STUB(fn_1DBE5, 0x1DBE5)

FID_FAR_STUB(fn_08AB8, 0x08AB8)

void step_land_sprite_2(CPU *cpu);
static void fn_1DAC2_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1DAC2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1DAC2_000011;   /* ja 0x0011 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1DAC2_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA6C)); /* mov word ss:[bp+-0x4], 0xBA6C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
    flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
    if (cc_be(cpu)) goto L_fn_1DAC2_000028;  /* jbe 0x0028 */
    goto L_fn_1DAC2_000115;                  /* jmp 0x0115 */
L_fn_1DAC2_000028:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0xB3B)); /* jmp word cs:[bx+0xB3B] */
      switch (_t) {
        case 0x0A51: goto L_fn_1DAC2_00002F;
        case 0x0A71: goto L_fn_1DAC2_00004F;
        case 0x0ACD: goto L_fn_1DAC2_0000AB;
        case 0x0B22: goto L_fn_1DAC2_000100;
        case 0x0AB4: goto L_fn_1DAC2_000092;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1DAC2_00002F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C4E)); /* mov ax, word ds:[0x5C4E] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C50)); /* mov ax, word ds:[0x5C50] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_00004F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x11); /* cmp word es:[bx+0x6], 0x11 */
    if (cc_ne(cpu)) goto L_fn_1DAC2_000061;  /* jne 0x0061 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
    goto L_fn_1DAC2_000068;                  /* jmp 0x0068 */
L_fn_1DAC2_000061:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
L_fn_1DAC2_000068:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xF2); /* cmp word es:[bx], 0xF2 */
    if (cc_e(cpu)) goto L_fn_1DAC2_000078;   /* je 0x0078 */
    goto L_fn_1DAC2_000115;                  /* jmp 0x0115 */
L_fn_1DAC2_000078:;
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x3)); /* mov word es:[bx+0x4], 0x3 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x64)); /* mov word es:[bx+0x8], 0x64 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_000092:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x12)); /* mov word es:[bx+0x6], 0x12 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x2)); /* mov word es:[bx+0x4], 0x2 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xA)); /* mov word es:[bx+0x8], 0xA */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_0000AB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x13); /* cmp word es:[bx+0x6], 0x13 */
    if (cc_ne(cpu)) goto L_fn_1DAC2_0000C5;  /* jne 0x00C5 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1DAC2_0000C5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x16); /* cmp word es:[bx+0x6], 0x16 */
    if (cc_ne(cpu)) goto L_fn_1DAC2_0000DF;  /* jne 0x00DF */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x6], 0xFFFF */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x7)); /* mov word es:[bx+0x4], 0x7 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_0000DF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_1DAC2_0000F1;   /* je 0x00F1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_0000F1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_000100:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_1DAC2_000115;   /* je 0x0115 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1DAC2_000115:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint8_t _r = cpu->dh | mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA)); flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* or dh, byte ds:[bx+di+0xA] */
    int_handler(cpu, 0x0A);                  /* int 0xA */
    { uint8_t _r = cpu->cl & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)); flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, byte ss:[bp+di] */
    cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
    fn_1DBE5(cpu); return;                   /* fallthrough 0x01DBE5 */
}

int main(void)
{
    fid_init(0x1DAC20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        static const uint16_t jt[] = { 0x0A51, 0x0A71, 0x0ACD, 0x0B22, 0x0AB4 };
        if (i % 11 != 0)
            for (int k = 0; k < 5; k++) fid_poke16(SEG_1D0A, (uint16_t)(0xB3B + 2 * k), jt[k]);
        uint16_t states[] = { 0, 1, 2, 3, 4, 5, 7, 0x7FFF, 0xFFFF };
        fid_poke16(c.ds, 0xBA70, (i % 10 == 9) ? fid_rand16() : states[i % 9]);
        uint16_t frames[] = { 0xE, 0x11, 0x12, 0x13, 0x16, 0xFFFF };
        fid_poke16(c.ds, 0xBA72, (i % 4) ? frames[(i / 3) % 6] : fid_rand16());
        fid_poke16(c.ds, 0xBA6C, (i % 3 == 0) ? 0xF3 : (i % 3 == 1 ? (uint16_t)(fid_rand() % 0x200) : fid_rand16()));
        fid_poke16(c.ds, 0xBA74, (i % 3 == 0) ? 0 : (i % 3 == 1 ? (uint16_t)(fid_rand() % 3) : fid_rand16()));
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1DAC2_lifted, step_land_sprite_2, &c);
    }
    fid_done("fn_1DAC2");
    return 0;
}
