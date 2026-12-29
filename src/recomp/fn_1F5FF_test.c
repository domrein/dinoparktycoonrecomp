/*
 * Fidelity test for food_shop_help_key_handler (fn_1F5FF).
 * Far (retf), entry 1D0A:255F. Argument [bp+6]: hovered object id. SI
 * saved. Stack check. get_string (fn_195ED) is a stub returning a
 * scripted DX:AX; show_message_box (fn_13336) is a recording stub. The id
 * cycles through 0, 0x67, 0x68, 0x69..0x70, 0x71, 0x72, 0x73, 0x74, 0x75,
 * 0x76, 0x77, negative values and random words, so every case of the
 * compare tree and all four jump table entries run. For id 0, ds:[0x5EE1]
 * and ds:[0x5EDF] are 0xFFFF or small values. ds:[0x3DE4] is 0xFFFF or
 * 0x0100. The stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy
 * across 4000 cases. The jump table cs:0x25FD is set to its
 * bytes from DINOPARK.EXE (25C9 25CE 25CE 25CE).
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void food_shop_help_key_handler(CPU *cpu);

FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)

static void fn_1F5FF_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F5FF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1F5FF_00000F;   /* ja 0x000F */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1F5FF_00000F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x72);         /* cmp bx, 0x72 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000065;   /* je 0x0065 */
    if (cc_g(cpu)) goto L_fn_1F5FF_000032;   /* jg 0x0032 */
    flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
    if (cc_g(cpu)) goto L_fn_1F5FF_00002B;   /* jg 0x002B */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_1F5FF_000041;   /* je 0x0041 */
    flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
    goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
L_fn_1F5FF_00002B:;
    flags_cmp16(cpu, cpu->bx, 0x71);         /* cmp bx, 0x71 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000060;   /* je 0x0060 */
    goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
L_fn_1F5FF_000032:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x73)); /* sub bx, 0x73 */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_a(cpu)) goto L_fn_1F5FF_000079;   /* ja 0x0079 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x25FD)); /* jmp word cs:[bx+0x25FD] */
      switch (_t) {
        case 0x25C9: goto L_fn_1F5FF_00006A;
        case 0x25CE: goto L_fn_1F5FF_00006F;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1F5FF_000041:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F5FF_00004D;  /* jne 0x004D */
    cpu->si = (uint16_t)(0x3F);              /* mov si, 0x3F */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00004D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDF), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F5FF_000059;  /* jne 0x0059 */
    cpu->si = (uint16_t)(0x45);              /* mov si, 0x45 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000059:;
    cpu->si = (uint16_t)(0x46);              /* mov si, 0x46 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000060:;
    cpu->si = (uint16_t)(0x40);              /* mov si, 0x40 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000065:;
    cpu->si = (uint16_t)(0x41);              /* mov si, 0x41 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00006A:;
    cpu->si = (uint16_t)(0x42);              /* mov si, 0x42 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00006F:;
    cpu->si = (uint16_t)(0x43);              /* mov si, 0x43 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000074:;
    cpu->si = (uint16_t)(0x44);              /* mov si, 0x44 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000079:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_1F5FF_00007C:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1F5FF_00009B;   /* je 0x009B */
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
L_fn_1F5FF_00009B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
    { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
    /* UNHANDLED: into */                    /* into */
    { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
    fn_1F6A5(cpu); return;                   /* fallthrough 0x01F6A5 */
}

int main(void)
{
    static const uint16_t ids[] = { 0, 0x67, 0x68, 0x69, 0x70, 0x71, 0x72, 0x73,
                                    0x74, 0x75, 0x76, 0x77, 0xFFFF, 0x8000, 1, 0x66 };
    fid_init(0x1F5FF001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (i % 5 == 4) ? fid_rand16() : ids[i % 16];
        fid_poke16(c.ds, 0x5EE1, (i % 3 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % 3));
        fid_poke16(c.ds, 0x5EDF, (i % 3 == 1) ? 0xFFFF : (uint16_t)(fid_rand() % 3));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        /* jump table cs:0x25FD (linear 0x1F69D): 25C9 25CE 25CE 25CE */
        fid_poke16(SEG_1D0A, 0x25FD, 0x25C9);
        fid_poke16(SEG_1D0A, 0x25FF, 0x25CE);
        fid_poke16(SEG_1D0A, 0x2601, 0x25CE);
        fid_poke16(SEG_1D0A, 0x2603, 0x25CE);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1D0A, ret_ip);
        fid_run(fn_1F5FF_lifted, food_shop_help_key_handler, &c);
    }
    fid_done("fn_1F5FF");
    return 0;
}
