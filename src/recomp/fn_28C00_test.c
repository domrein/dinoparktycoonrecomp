/*
 * Fidelity test for fn_28C00. The lifted body is copied verbatim as
 * fn_28C00_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. The real 8-word jump table (the bytes after the retf) is placed
 * at cs:0x125C for the lifted copy. Every callee records SP, its
 * argument words and the state word, and returns scripted DX:AX
 * (fn_24ECF returns -1 a third of the time) and flags. Ids are drawn
 * around every range edge (0..9, 0x62..0x6C, 0x1386..0x1393) and at
 * random; the event is 3 most of the time.
 * Full CPU, full memory and the event log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_28C00_lifted

static const uint16_t table[8] = { 0x1247, 0x11A9, 0x1257, 0x124F, 0x121E, 0x1257, 0x1257, 0x11E9 };

static void stub(CPU *cpu, uint32_t tag, int n)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', tag, cpu->sp);
    fid_rec(cpu, 'M', tag, mem_read16(cpu, cpu->ds, 0x3C5C));
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    cpu->ax = (v % 3 == 0) ? 0xFFFF : (uint16_t)fid_input();
    cpu->dx = (uint16_t)fid_input();
    if (v & 0x10) cpu->flags ^= (uint16_t)(v >> 16);
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_24ECF(CPU *cpu) { stub(cpu, 0x24ECF, 2); }
void fn_0BF31(CPU *cpu) { stub(cpu, 0x0BF31, 2); }
void fn_195ED(CPU *cpu) { stub(cpu, 0x195ED, 1); }
void fn_13336(CPU *cpu) { stub(cpu, 0x13336, 5); }
void fn_04FB8(CPU *cpu) { stub(cpu, 0x04FB8, 5); }
void fn_2873B(CPU *cpu) { stub(cpu, 0x2873B, 0); }
void fn_0C1E1(CPU *cpu) { stub(cpu, 0x0C1E1, 0); }
void fn_271F1(CPU *cpu) { stub(cpu, 0x271F1, 1); }

static void fn_28C00_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28C00");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28C00_000012;   /* ja 0x0012 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28C00_000012:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_28C00_00001B;   /* je 0x001B */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_00001B:;
    flags_cmp16(cpu, cpu->si, 0x1388);       /* cmp si, 0x1388 */
    if (cc_l(cpu)) goto L_fn_28C00_00006B;   /* jl 0x006B */
    flags_cmp16(cpu, cpu->si, 0x1391);       /* cmp si, 0x1391 */
    if (cc_g(cpu)) goto L_fn_28C00_00006B;   /* jg 0x006B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF2A)); /* push word ds:[0xBF2A] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xEC78)); /* add ax, 0xEC78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24ECF(cpu);                           /* call 234B:1A1F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF2A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF2A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2A), 0xFFFF); /* cmp word ds:[0xBF2A], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28C00_000056;  /* jne 0x0056 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_000056:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_00006B:;
    flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
    if (cc_l(cpu)) goto L_fn_28C00_000097;   /* jl 0x0097 */
    flags_cmp16(cpu, cpu->si, 0x6A);         /* cmp si, 0x6A */
    if (cc_g(cpu)) goto L_fn_28C00_000097;   /* jg 0x0097 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_000097:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
    if (cc_be(cpu)) goto L_fn_28C00_0000A2;  /* jbe 0x00A2 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_0000A2:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_27B0, (uint16_t)(cpu->bx + 0x125C)); /* jmp word cs:[bx+0x125C] */
      switch (_t) {
        case 0x1247: goto L_fn_28C00_000147;
        case 0x11A9: goto L_fn_28C00_0000A9;
        case 0x1257: goto L_fn_28C00_000157;
        case 0x124F: goto L_fn_28C00_00014F;
        case 0x121E: goto L_fn_28C00_00011E;
        case 0x11E9: goto L_fn_28C00_0000E9;
        default: recomp_dispatch(cpu, SEG_27B0, _t); return;
      } }
L_fn_28C00_0000A9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_28C00_0000DF;   /* je 0x00DF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0xFB3B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1E1(cpu);                           /* call 0B29:0F51 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_0000DF:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_0000E9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28C00_000157;  /* jne 0x0157 */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0x7)); /* mov word ds:[0x6BFA], 0x7 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF30], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBEF6], ax */
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBEF8], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_00011E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28C00_000157;   /* je 0x0157 */
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE)); /* push word ds:[0x6BFE] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_271F1(cpu);                           /* call 2619:1061 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xBE5C, (uint16_t)(0x1)); /* mov word ds:[0xBE5C], 0x1 */
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_000147:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_00014F:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_28C00_000157;                  /* jmp 0x0157 */
L_fn_28C00_000157:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->ch = (uint8_t)(flags_adc(cpu, cpu->ch, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x5711)), 8)); /* adc ch, byte ds:[bx+di+0x5711] */
    cpu->cl = (uint8_t)(flags_adc(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x12)), 8)); /* adc cl, byte ds:[bx+0x12] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->dl = (uint8_t)(flags_adc(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x12)), 8)); /* adc dl, byte ds:[bx+0x12] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ch = (uint8_t)(flags_adc(cpu, cpu->ch, cpu->cl, 8)); /* adc ch, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dx, 16))); /* adc word ds:[di+-0x75], dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28C00_00017D;   /* ja 0x017D */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28C00_00017D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_28C00_000195;   /* je 0x0195 */
    flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
    if (cc_e(cpu)) goto L_fn_28C00_00018B;   /* je 0x018B */
    goto L_fn_28C00_0001C6;                  /* jmp 0x01C6 */
L_fn_28C00_00018B:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x6F0F)); /* mov word ss:[bp+-0x4], 0x6F0F */
    goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
L_fn_28C00_000195:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28C00_0001B0;  /* jne 0x01B0 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
L_fn_28C00_0001B0:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
    goto L_fn_28C00_0001D0;                  /* jmp 0x01D0 */
L_fn_28C00_0001C6:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
L_fn_28C00_0001D0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_28C00_0001ED;   /* je 0x01ED */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28C00_0001ED:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x28C00);
    for (int i = 0; i < 6000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        uint16_t id;
        switch (i % 5) {
        case 0: id = (uint16_t)(fid_rand() % 10); break;
        case 1: id = (uint16_t)(0x62 + fid_rand() % 11); break;
        case 2: id = (uint16_t)(0x1386 + fid_rand() % 14); break;
        case 3: id = (uint16_t)(1 + fid_rand() % 8); break;
        default: id = fid_rand16(); break;
        }
        uint16_t args[2] = { id, (i % 6 == 5) ? (uint16_t)(fid_rand() % 6) : 0x3 };
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x7000);
        fid_far_frame(&c, args, 2, fid_rand16(), ret);
        fid_poke16(c.ds, 0x3DE4, (i % 3) ? (uint16_t)(c.sp - 8 - fid_rand() % 50) : (uint16_t)(c.sp + fid_rand() % 50));
        fid_poke16(c.ds, 0x685E, (i % 2) ? 0 : fid_rand16());
        fid_poke16(c.ds, 0x6BFE, (i % 3 == 0) ? 0xFFFF : fid_rand16());
        fid_poke16(c.ds, 0x6BFA, (i % 3 == 1) ? fid_rand16() : 0xFFFF);
        /* The table goes in last; a stack frame that would overlap it
         * (linear 0x28D6C..0x28D7B) is moved, since the code segment is
         * never written in the game. */
        {
            uint32_t lin = ((uint32_t)c.ss << 4) + c.sp;
            if (lin + 0x40 > 0x28D6C && lin < 0x28D7C + 0x40) {
                i--;
                continue;
            }
        }
        for (int k = 0; k < 8; k++)
            fid_poke16(SEG_27B0, (uint16_t)(0x125C + 2 * k), table[k]);
        fid_run(fn_28C00_lifted, CLEANED, &c);
    }
    fid_done("fn_28C00");
    return 0;
}
