/*
 * Fidelity test for fn_23514 (store_help_key_handler).
 * DS = 0x2000. One word argument ss:[bp+6]: the hovered id, chosen from
 * 0, 0x65, 0x66, 0x67, 0xC9..0xD4, neighbours, 0x8000 and random so every
 * branch of the compare tree and every jump-table row is hit. ds:[0x685C]
 * is 0, 1 or random. Callees fn_195ED, fn_13336 and the stack check
 * fn_031FF are recording stubs (the tail's callees are stubbed too but
 * never run). Stack limit low or high; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 * The tail after the retf (jump table data and fn_235BF) is unreachable.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_0BACC, 0x0BACC)
FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)

void store_help_key_handler(CPU *cpu);

static void fn_23514_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_23514");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23514_00000F;   /* ja 0x000F */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23514_00000F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0xCB);         /* cmp bx, 0xCB */
    if (cc_e(cpu)) goto L_fn_23514_00006A;   /* je 0x006A */
    if (cc_g(cpu)) goto L_fn_23514_00003F;   /* jg 0x003F */
    flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
    if (cc_e(cpu)) goto L_fn_23514_000060;   /* je 0x0060 */
    if (cc_g(cpu)) goto L_fn_23514_000031;   /* jg 0x0031 */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_23514_00004F;   /* je 0x004F */
    flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
    if (cc_e(cpu)) goto L_fn_23514_000054;   /* je 0x0054 */
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_e(cpu)) goto L_fn_23514_000060;   /* je 0x0060 */
    goto L_fn_23514_000074;                  /* jmp 0x0074 */
L_fn_23514_000031:;
    flags_cmp16(cpu, cpu->bx, 0xC9);         /* cmp bx, 0xC9 */
    if (cc_e(cpu)) goto L_fn_23514_00006A;   /* je 0x006A */
    flags_cmp16(cpu, cpu->bx, 0xCA);         /* cmp bx, 0xCA */
    if (cc_e(cpu)) goto L_fn_23514_00006A;   /* je 0x006A */
    goto L_fn_23514_000074;                  /* jmp 0x0074 */
L_fn_23514_00003F:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xCC)); /* sub bx, 0xCC */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
    if (cc_a(cpu)) goto L_fn_23514_000074;   /* ja 0x0074 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    /* jmp word cs:[bx+0xFD]. The table is in segment 234B at offset 0xFD,
       right after this function's retf, and every target is a mov si
       still in fn_23514. The lift read segment 202C and returned, so the
       push bp / push si frame stayed live and these nine rows never ran. */
    switch (cpu->bx) {
    case 0:  goto L_fn_23514_00006F;
    case 2:
    case 4:
    case 6:
    case 8:  goto L_fn_23514_000074;
    case 10:
    case 12:
    case 14:
    case 16: goto L_fn_23514_000065;
    default: goto L_fn_23514_000074;
    }
L_fn_23514_00004F:;
    cpu->si = (uint16_t)(0x63);              /* mov si, 0x63 */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_000054:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685C), 0x0); /* cmp word ds:[0x685C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_23514_000060;  /* jne 0x0060 */
    cpu->si = (uint16_t)(0x5E);              /* mov si, 0x5E */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_000060:;
    cpu->si = (uint16_t)(0x5F);              /* mov si, 0x5F */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_000065:;
    cpu->si = (uint16_t)(0x60);              /* mov si, 0x60 */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_00006A:;
    cpu->si = (uint16_t)(0x61);              /* mov si, 0x61 */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_00006F:;
    cpu->si = (uint16_t)(0x62);              /* mov si, 0x62 */
    goto L_fn_23514_000077;                  /* jmp 0x0077 */
L_fn_23514_000074:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_23514_000077:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_23514_000096;   /* je 0x0096 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_23514_000096:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _v = (uint16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(_r)); } } /* rol word ds:[bx+si], cl */
    /* FPU: esc_0 byte ds:[bx+si] */         /* esc_0 byte ds:[bx+si] */
    /* FPU: esc_0 byte ds:[bx+si] */         /* esc_0 byte ds:[bx+si] */
    /* FPU: esc_0 byte ds:[bx+si] */         /* esc_0 byte ds:[bx+si] */
    /* FPU: esc_0 byte ds:[bx+si] */         /* esc_0 byte ds:[bx+si] */
    cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, cpu->cl)); /* add cl, cl */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, cpu->cl)); /* add cl, cl */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, cpu->cl)); /* add cl, cl */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_23514_0000BD;   /* ja 0x00BD */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_23514_0000BD:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_23514_00014C;                  /* jmp 0x014C */
L_fn_23514_0000C2:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x0); /* cmp word ds:[bx+-0x46EC], 0x0 */
    if (cc_e(cpu)) goto L_fn_23514_00014B;   /* je 0x014B */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
    if (cc_ge(cpu)) goto L_fn_23514_00010F;  /* jge 0x010F */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC))); /* mov ax, word ds:[bx+-0x46EC] */
    goto L_fn_23514_000112;                  /* jmp 0x0112 */
L_fn_23514_00010F:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
L_fn_23514_000112:;
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
    if (cc_ne(cpu)) goto L_fn_23514_00014B;  /* jne 0x014B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0x0)); /* mov word es:[bx+0xE], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), cpu->si); /* cmp word ds:[0x6860], si */
    if (cc_ne(cpu)) goto L_fn_23514_00014B;  /* jne 0x014B */
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
L_fn_23514_00014B:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_23514_00014C:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_ge(cpu)) goto L_fn_23514_000154;  /* jge 0x0154 */
    RECOMP_TICK(cpu);
    goto L_fn_23514_0000C2;                  /* jmp 0x00C2 */
L_fn_23514_000154:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    CPU c;
    fid_init(0x23514001ull);
    for (int i = 0; i < 4000; i++) {
        c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        static const uint16_t ids[] = { 0, 1, 0x64, 0x65, 0x66, 0x67, 0x68, 0xC8,
            0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3,
            0xD4, 0xD5, 0x8000, 0xFFFF };
        uint16_t args[1];
        args[0] = (i % 5 == 4) ? fid_rand16() : ids[(i / 5) % 23];
        switch (i % 3) {
        case 0: fid_poke16(c.ds, 0x685C, 0); break;
        case 1: fid_poke16(c.ds, 0x685C, 1); break;
        default: fid_poke16(c.ds, 0x685C, fid_rand16()); break;
        }
        fid_far_frame(&c, args, 1, 0x1111, ret_ip_for(i));
        fid_run(fn_23514_lifted, store_help_key_handler, &c);
    }
    fid_done("fn_23514");
    return 0;
}
