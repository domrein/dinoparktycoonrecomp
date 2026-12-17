/*
 * Fidelity test for fn_0CDDB. The lifted body is copied verbatim as
 * fn_0CDDB_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. The real 21-word jump table (the bytes after the retf, decoded
 * from the lift's listing) is placed at cs:0x8AB for the lifted copy.
 * Every callee records SP and its argument words, returns scripted DX:AX,
 * and sometimes moves the state word ds:[0x3C5C] (any state 0..0x16, a
 * random word, or 0x63 to end the loop); fn_08F75 ends it with
 * probability 1/4 so every run terminates. fn_0C5D0 returns zero or not.
 * Full CPU, full memory and the event log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_0CDDB_lifted

static const uint16_t table[21] = {
    0x07F9, 0x0806, 0x080E, 0x0816, 0x081D, 0x0824, 0x082B, 0x0832, 0x0839, 0x089B, 0x0840,
    0x0847, 0x089B, 0x089B, 0x084F, 0x0856, 0x085D, 0x0864, 0x0872, 0x0887, 0x088E
};

static void move_state(CPU *cpu, uint32_t v, int quit_odds)
{
    if (v % (uint32_t)quit_odds == 0)
        mem_write16(cpu, cpu->ds, 0x3C5C, 0x63);
    else if (v % 3 == 0)
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)((v >> 4) % 0x17));
    else if (v % 17 == 1)
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(v >> 8));
}

static void stub(CPU *cpu, uint32_t tag, int n)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', tag, cpu->sp);
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    move_state(cpu, v, 9);
    cpu->ax = (uint16_t)fid_input();
    cpu->dx = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_10032(CPU *cpu) { stub(cpu, 0x10032, 4); }
void fn_0FD31(CPU *cpu) { stub(cpu, 0x0FD31, 0); }
void fn_0B299(CPU *cpu) { stub(cpu, 0x0B299, 0); }
void fn_290BC(CPU *cpu) { stub(cpu, 0x290BC, 0); }
void fn_0D885(CPU *cpu) { stub(cpu, 0x0D885, 2); }
void fn_1D0A0(CPU *cpu) { stub(cpu, 0x1D0A0, 0); }
void fn_18186(CPU *cpu) { stub(cpu, 0x18186, 0); }
void fn_18228(CPU *cpu) { stub(cpu, 0x18228, 2); }
void fn_01D09(CPU *cpu) { stub(cpu, 0x01D09, 2); }
void fn_01B3C(CPU *cpu) { stub(cpu, 0x01B3C, 1); }
void fn_17B50(CPU *cpu) { stub(cpu, 0x17B50, 0); }
void fn_1B793(CPU *cpu) { stub(cpu, 0x1B793, 0); }
void fn_1E2C1(CPU *cpu) { stub(cpu, 0x1E2C1, 0); }
void fn_1F360(CPU *cpu) { stub(cpu, 0x1F360, 0); }
void fn_201E8(CPU *cpu) { stub(cpu, 0x201E8, 0); }
void fn_208E6(CPU *cpu) { stub(cpu, 0x208E6, 0); }
void fn_23373(CPU *cpu) { stub(cpu, 0x23373, 0); }
void fn_24532(CPU *cpu) { stub(cpu, 0x24532, 0); }
void fn_256B5(CPU *cpu) { stub(cpu, 0x256B5, 0); }
void fn_28DF1(CPU *cpu) { stub(cpu, 0x28DF1, 0); }
void fn_18824(CPU *cpu) { stub(cpu, 0x18824, 0); }
void fn_25FE2(CPU *cpu) { stub(cpu, 0x25FE2, 0); }
void fn_18B26(CPU *cpu) { stub(cpu, 0x18B26, 0); }
void fn_18D26(CPU *cpu) { stub(cpu, 0x18D26, 0); }
void fn_0C5AC(CPU *cpu) { stub(cpu, 0x0C5AC, 0); }
void fn_0C596(CPU *cpu) { stub(cpu, 0x0C596, 0); }
void fn_19224(CPU *cpu) { stub(cpu, 0x19224, 0); }
void fn_19509(CPU *cpu) { stub(cpu, 0x19509, 0); }
void fn_07683(CPU *cpu) { stub(cpu, 0x07683, 2); }
void fn_10EEB(CPU *cpu) { stub(cpu, 0x10EEB, 0); }
void fn_08F75(CPU *cpu)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', 0x08F75, cpu->sp);
    move_state(cpu, v, 4);
    cpu->ax = (uint16_t)fid_input();
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_0C5D0(CPU *cpu)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', 0x0C5D0, cpu->sp);
    cpu->ax = (v % 3 == 0) ? (uint16_t)(v >> 4 | 1) : 0;
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void fn_0CDDB_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CDDB");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0CDDB_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0CDDB_00000B:;
    cpu->ax = (uint16_t)(0x13F);             /* mov ax, 0x13F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10032(cpu);                           /* call 0F0B:0F82 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FD31(cpu);                           /* call 0F0B:0C81 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B299(cpu);                           /* call 0B29:0009 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_290BC(cpu);                           /* call 28FF:00CC */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EF8);            /* mov ax, 0x3EF8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x9AAB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAB], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x190))); /* mov ax, word es:[bx+0x190] */
    mem_write16(cpu, cpu->ds, 0x95F7, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F7], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192))); /* mov al, byte es:[bx+0x192] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x95F5, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F5], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3F01);            /* mov ax, 0x3F01 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x9964, (uint16_t)(cpu->ax)); /* mov word ds:[0x9964], ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D0A0(cpu);                           /* call 1D0A:0000 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DFC), 0x0); /* cmp word ds:[0x3DFC], 0x0 */
    if (cc_e(cpu)) goto L_fn_0CDDB_000075;   /* je 0x0075 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_18186(cpu);                           /* call 17E5:0336 */
L_fn_0CDDB_000075:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_18228(cpu);                           /* call 17E5:03D8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x91D9, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D9], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B3C(cpu);                           /* call 0000:1B3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000A6:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov bx, word ds:[0x3C5C] */
    flags_cmp16(cpu, cpu->bx, 0x14);         /* cmp bx, 0x14 */
    if (cc_be(cpu)) goto L_fn_0CDDB_0000B7;  /* jbe 0x00B7 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000B7:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_0C6A, (uint16_t)(cpu->bx + 0x8AB)); /* jmp word cs:[bx+0x8AB] */
      switch (_t) {
        case 0x07F9: goto L_fn_0CDDB_0000BE;
        case 0x0806: goto L_fn_0CDDB_0000CB;
        case 0x080E: goto L_fn_0CDDB_0000D3;
        case 0x0816: goto L_fn_0CDDB_0000DB;
        case 0x081D: goto L_fn_0CDDB_0000E2;
        case 0x0824: goto L_fn_0CDDB_0000E9;
        case 0x082B: goto L_fn_0CDDB_0000F0;
        case 0x0832: goto L_fn_0CDDB_0000F7;
        case 0x0839: goto L_fn_0CDDB_0000FE;
        case 0x089B: goto L_fn_0CDDB_000160;
        case 0x0840: goto L_fn_0CDDB_000105;
        case 0x0847: goto L_fn_0CDDB_00010C;
        case 0x084F: goto L_fn_0CDDB_000114;
        case 0x0856: goto L_fn_0CDDB_00011B;
        case 0x085D: goto L_fn_0CDDB_000122;
        case 0x0864: goto L_fn_0CDDB_000129;
        case 0x0872: goto L_fn_0CDDB_000137;
        case 0x0887: goto L_fn_0CDDB_00014C;
        case 0x088E: goto L_fn_0CDDB_000153;
        default: recomp_dispatch(cpu, SEG_0C6A, _t); return;
      } }
L_fn_0CDDB_0000BE:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17B50(cpu);                           /* call 13C5:3F00 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D0A0(cpu);                           /* call 1D0A:0000 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000CB:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1B793(cpu);                           /* call 1B5D:01C3 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000D3:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E2C1(cpu);                           /* call 1D0A:1221 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000DB:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1F360(cpu);                           /* call 1D0A:22C0 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000E2:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_201E8(cpu);                           /* call 1D0A:3148 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000E9:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_208E6(cpu);                           /* call 202C:0626 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000F0:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_23373(cpu);                           /* call 202C:30B3 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000F7:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24532(cpu);                           /* call 234B:1082 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_0000FE:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_256B5(cpu);                           /* call 234B:2205 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_000105:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_28DF1(cpu);                           /* call 27B0:12F1 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_00010C:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_000114:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_18824(cpu);                           /* call 17E5:09D4 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_00011B:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_25FE2(cpu);                           /* call 234B:2B32 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_000122:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_18B26(cpu);                           /* call 17E5:0CD6 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_000129:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_18D26(cpu);                           /* call 17E5:0ED6 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
    goto L_fn_0CDDB_000137;                  /* jmp 0x0137 */
L_fn_0CDDB_000132:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
L_fn_0CDDB_000137:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5D0(cpu);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0CDDB_000132;  /* jne 0x0132 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19224(cpu);                           /* call 17E5:13D4 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_00014C:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19509(cpu);                           /* call 17E5:16B9 */
    goto L_fn_0CDDB_000160;                  /* jmp 0x0160 */
L_fn_0CDDB_000153:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3F0E);            /* mov ax, 0x3F0E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07683(cpu);                           /* call 0693:0D53 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0CDDB_000160:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x63); /* cmp word ds:[0x3C5C], 0x63 */
    if (cc_e(cpu)) goto L_fn_0CDDB_00016A;   /* je 0x016A */
    RECOMP_TICK(cpu);
    goto L_fn_0CDDB_0000A6;                  /* jmp 0x00A6 */
L_fn_0CDDB_00016A:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10EEB(cpu);                           /* call 10AE:040B */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x1608) | cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x1608, (uint8_t)(_r)); } /* or byte ds:[0x1608], cl */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], bl */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->si) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(_r)); } /* or byte ds:[si], ah */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) | cpu->ch; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* or byte ss:[bp+di], ch */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(_r)); } /* or byte ss:[bp+si], dh */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) | cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(_r)); } /* or byte ds:[bx+di], bh */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4008], bl */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8), (uint8_t)(_r)); } /* or byte ds:[bx+0x8], al */
    /* wait */                               /* wait */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4F08], bl */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint8_t)(_r)); } /* or byte ss:[bp+0x8], dl */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8)) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8), (uint8_t)(_r)); } /* or byte ds:[si+0x8], ah */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0xCF7, 0x9); return; } /* tail-jcc 0x00CF79 */ /* jb 0x019E */
    { uint16_t _t = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cpu->cx)); cpu->cx = (uint16_t)(_t); } /* xchg word ds:[bx+si], cx */
    cpu->cs = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov cs, word ds:[bx+si] */
    fn_0CF75(cpu); return;                   /* fallthrough 0x00CF75 */
}

int main(void)
{
    fid_init(0x0CDDB);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x7000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        for (int k = 0; k < 21; k++)
            fid_poke16(SEG_0C6A, (uint16_t)(0x8AB + 2 * k), table[k]);
        fid_poke16(c.ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp + 1 + fid_rand() % 50) : (uint16_t)(c.sp - fid_rand() % 50));
        fid_poke16(c.ds, 0x97F9, (uint16_t)(fid_rand() % 0x8000));
        fid_poke16(c.ds, 0x97FB, (uint16_t)(0x9000 + fid_rand() % 0x4000));
        fid_poke16(c.ds, 0x3DFC, (i % 2) ? 0 : fid_rand16());
        fid_run(fn_0CDDB_lifted, CLEANED, &c);
    }
    fid_done("fn_0CDDB");
    return 0;
}
