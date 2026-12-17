/*
 * Fidelity test for fn_06C43. The lifted body is copied verbatim as
 * fn_06C43_lifted (with its unreachable epilogue and the fn_06F48 copy
 * past its retf). Harness: src/recomp/test/harness.h with the fn_031FF
 * stub; the four cursor slots go through the harness dispatch_far.
 * Stubs record SP and their argument words and return scripted values:
 * fn_075AA also rewrites the button word and the driver position,
 * fn_0BB29 returns a hotspot (often the hovered or last-clicked one, or
 * -1), fn_0BBB0 returns -1 or not. The tick dword is set near the 9-tick
 * double-click window. Full CPU, full memory and the event log are
 * compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

#define CLEANED fn_06C43_lifted

static void rec_args(CPU *cpu, uint32_t tag, int n)
{
    fid_rec(cpu, 'S', tag, cpu->sp);
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
}

static void ret_frame(CPU *cpu)
{
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void settings_paint_under_cursor(CPU *cpu)
{
    fid_rec(cpu, 'H', 0x5E77, cpu->sp);
    cpu->ax = (uint16_t)fid_input();
}

void fn_0B099(CPU *cpu) { rec_args(cpu, 0x0B099, 1); cpu->ax = (uint16_t)fid_input(); ret_frame(cpu); }
void fn_079CB(CPU *cpu) { rec_args(cpu, 0x079CB, 0); cpu->ax = (uint16_t)fid_input(); ret_frame(cpu); }
void fn_0BF31(CPU *cpu) { rec_args(cpu, 0x0BF31, 2); cpu->ax = (uint16_t)fid_input(); ret_frame(cpu); }
void fn_072B0(CPU *cpu) { rec_args(cpu, 0x072B0, 1); cpu->ax = (uint16_t)fid_input(); ret_frame(cpu); }

void fn_075AA(CPU *cpu)
{
    uint32_t v = fid_input();
    rec_args(cpu, 0x075AA, 0);
    if (v & 1) mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)fid_input());
    if (v & 2) mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)(fid_input() % 330));
    if (v & 4) mem_write16(cpu, cpu->ds, 0x7BAE, (uint16_t)(fid_input() % 210));
    cpu->ax = (uint16_t)fid_input();
    ret_frame(cpu);
}

void fn_0BB29(CPU *cpu)
{
    uint32_t v = fid_input();
    rec_args(cpu, 0x0BB29, 2);
    cpu->ax = (v % 5 == 0) ? 0xFFFF : (v % 5 == 1) ? mem_read16(cpu, cpu->ds, 0x9ABD)
            : (v % 5 == 2) ? mem_read16(cpu, cpu->ds, 0xB9) : (uint16_t)((v >> 3) % 6);
    ret_frame(cpu);
}

void fn_0BBB0(CPU *cpu)
{
    uint32_t v = fid_input();
    rec_args(cpu, 0x0BBB0, 1);
    cpu->ax = (v % 3 == 0) ? 0xFFFF : (uint16_t)(v >> 2);
    ret_frame(cpu);
}

static void fn_06C43_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06C43");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06C43_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06C43_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00001D;  /* jne 0x001D */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00001D:;
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075AA(cpu);                           /* call 0x0967 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x9A) & 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(_r)); } /* and word ds:[0x9A], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00004A;   /* je 0x004A */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00004A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BB0)); /* cmp ax, word ds:[0x7BB0] */
    if (cc_ne(cpu)) goto L_fn_06C43_00005C;  /* jne 0x005C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BAE)); /* cmp ax, word ds:[0x7BAE] */
    if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
L_fn_06C43_00005C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BB0)); /* mov ax, word ds:[0x7BB0] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAE)); /* mov ax, word ds:[0x7BAE] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_079CB(cpu);                           /* call 0x0D88 */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    goto L_fn_06C43_000077;                  /* jmp 0x0077 */
    goto L_fn_06C43_000077;                  /* jmp 0x0077 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06C43_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000081;   /* je 0x0081 */
    goto L_fn_06C43_000173;                  /* jmp 0x0173 */
L_fn_06C43_000081:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB29(cpu);                           /* call 0B29:0899 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_0000A1;   /* je 0x00A1 */
    goto L_fn_06C43_000124;                  /* jmp 0x0124 */
L_fn_06C43_0000A1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000124;   /* je 0x0124 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
L_fn_06C43_0000D7:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
    if (cc_e(cpu)) goto L_fn_06C43_0000E0;   /* je 0x00E0 */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
L_fn_06C43_0000E0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB9), cpu->si); /* cmp word ds:[0xB9], si */
    if (cc_ne(cpu)) goto L_fn_06C43_000108;  /* jne 0x0108 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA0))); /* sub dx, word ds:[0xA0] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2), 16)); /* sbb ax, word ds:[0xA2] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_g(cpu)) goto L_fn_06C43_000108;   /* jg 0x0108 */
    if (cc_l(cpu)) goto L_fn_06C43_000100;   /* jl 0x0100 */
    flags_cmp16(cpu, cpu->dx, 0x9);          /* cmp dx, 0x9 */
    if (cc_ae(cpu)) goto L_fn_06C43_000108;  /* jae 0x0108 */
L_fn_06C43_000100:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x2)); /* mov word ds:[0x9ABB], 0x2 */
    goto L_fn_06C43_00010E;                  /* jmp 0x010E */
L_fn_06C43_000108:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
L_fn_06C43_00010E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ds, 0xA2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2], ax */
    mem_write16(cpu, cpu->ds, 0xA0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0], dx */
    mem_write16(cpu, cpu->ds, 0xB9, (uint16_t)(cpu->si)); /* mov word ds:[0xB9], si */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
L_fn_06C43_000124:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00016D;  /* jne 0x016D */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2)); /* mov word ss:[bp+-0x4], 0x2 */
L_fn_06C43_00015D:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
    if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->si)); /* mov word ds:[0x9ABD], si */
L_fn_06C43_00016D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9A)); /* mov ax, word ds:[0x9A] */
    mem_write16(cpu, cpu->ds, 0x9E, (uint16_t)(cpu->ax)); /* mov word ds:[0x9E], ax */
L_fn_06C43_000173:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00017D;   /* je 0x017D */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00017D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB1), 0x0); /* cmp word ds:[0xB1], 0x0 */
    if (cc_ge(cpu)) goto L_fn_06C43_000196;  /* jge 0x0196 */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(0x0)); /* mov word ds:[0xB1], 0x0 */
    goto L_fn_06C43_0001AD;                  /* jmp 0x01AD */
L_fn_06C43_000196:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1)); /* cmp ax, word ds:[0xB1] */
    if (cc_ge(cpu)) goto L_fn_06C43_0001AD;  /* jge 0x01AD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
L_fn_06C43_0001AD:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA9)); /* cmp ax, word ds:[0xA9] */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB)); /* cmp ax, word ds:[0xAB] */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_0001D3:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x2], di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06C43_0001F2;  /* jle 0x01F2 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06C43_0001F2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06C43_000205;  /* jle 0x0205 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB3))); /* sub ax, word ds:[0xB3] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06C43_000205:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB5))); /* add ax, word ds:[0xB5] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_le(cpu)) goto L_fn_06C43_000224;  /* jle 0x0224 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1))); /* sub ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
L_fn_06C43_000224:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000250;   /* je 0x0250 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06C43_00026E;                  /* jmp 0x026E */
L_fn_06C43_000250:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06C43_00026E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00029C;   /* je 0x029C */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x2)); /* mov word ds:[0xAF], 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x98)); /* push word ds:[0x98] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x1); /* cmp word ss:[bp+-0x4], 0x1 */
    if (cc_ne(cpu)) goto L_fn_06C43_00029C;  /* jne 0x029C */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
L_fn_06C43_00029C:;
    /* The save below is what the next restore puts back. The plaque
     * has to be in that rectangle, or the park shows through the button. */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_0002C6;   /* je 0x02C6 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06C43_0002E2;                  /* jmp 0x02E2 */
L_fn_06C43_0002C6:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB5)); /* push word ds:[0xB5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
    { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06C43_0002E2:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x066D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
L_fn_06C43_0002FF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06C43_000310;   /* ja 0x0310 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06C43_000310:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0 */
    flags_cmp16(cpu, cpu->ax, 0xF0);         /* cmp ax, 0xF0 */
    if (cc_e(cpu)) goto L_fn_06C43_000325;   /* je 0x0325 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(0x0)); /* mov word ds:[0x7B8A], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06C43_000325:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C6F(cpu);                           /* call 07C3:003F */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x032F; recomp_div0("div16"); } } /* div bx */
    mem_write16(cpu, cpu->ds, 0x7BA6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BA6], ax */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0x30)); /* mov word ds:[0x7BA0], 0x30 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x1)); /* mov word ds:[0x7BA4], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x2)); /* mov word ds:[0x7BA2], 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x0370 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B8A), 0x0); /* cmp word ds:[0x7B8A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00036F;  /* jne 0x036F */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0xC0)); /* mov word ds:[0x7BA0], 0xC0 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x4)); /* mov word ds:[0x7BA4], 0x4 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x8)); /* mov word ds:[0x7BA2], 0x8 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x0370 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
L_fn_06C43_00036F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x06C43);
    for (int i = 0; i < 8000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        int big = (i % 10 == 0);
        uint16_t ds;
        c.ds = ds = (uint16_t)(0x1000 + fid_rand() % 0x8000);
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_poke16(ds, 0x3DE4, (i % 2) ? (uint16_t)(c.sp - 10 + 1 + fid_rand() % 50) : (uint16_t)(c.sp - 10 - fid_rand() % 50));
        fid_poke16(ds, 0xAF, (i % 9 == 0) ? 0 : (i % 9 == 1) ? fid_rand16() : 1);
        fid_poke16(ds, 0x7BAC, (i % 4 == 0) ? 0 : fid_rand16());
        fid_poke16(ds, 0x9A, (uint16_t)((i % 3 == 0) ? fid_rand16() : (fid_rand() & 1)));
        fid_poke16(ds, 0x9E, (uint16_t)((i % 5 == 0) ? fid_rand16() : (fid_rand() & 1)));
        fid_poke16(ds, 0x96, (i % 6 == 0) ? fid_rand16() : 0);
        fid_poke16(ds, 0x4295, (i % 8 == 0) ? fid_rand16() : 0);
        fid_poke16(ds, 0x9ABD, (i % 4 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % 6));
        fid_poke16(ds, 0xB9, (i % 3 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 6));
        {
            uint32_t t0 = fid_rand() * 7919u + fid_rand();
            uint32_t dt = (i % 4 == 0) ? (uint32_t)fid_rand() * 65536u + fid_rand() : (uint32_t)(fid_rand() % 14) - ((i % 11 == 0) ? 20u : 0u);
            uint32_t t1 = t0 + dt;
            fid_poke16(ds, 0xA0, (uint16_t)t0);
            fid_poke16(ds, 0xA2, (uint16_t)(t0 >> 16));
            fid_poke16(ds, 0x258, (uint16_t)t1);
            fid_poke16(ds, 0x25A, (uint16_t)(t1 >> 16));
        }
        uint16_t mx = big ? fid_rand16() : (uint16_t)(fid_rand() % 330);
        uint16_t my = big ? fid_rand16() : (uint16_t)(fid_rand() % 210);
        uint16_t hx = big ? fid_rand16() : (uint16_t)(fid_rand() % 16);
        uint16_t hy = big ? fid_rand16() : (uint16_t)(fid_rand() % 16);
        fid_poke16(ds, 0x7BBA, mx);
        fid_poke16(ds, 0x7BBC, my);
        fid_poke16(ds, 0x7BB0, (i % 3 == 0) ? mx : (uint16_t)(fid_rand() % 330));
        fid_poke16(ds, 0x7BAE, (i % 3 == 0) ? my : (uint16_t)(fid_rand() % 210));
        fid_poke16(ds, 0x7BBE, hx);
        fid_poke16(ds, 0x7BC0, hy);
        fid_poke8(ds, 0x7BC2, (uint8_t)fid_rand());
        fid_poke8(ds, 0x7BC3, (uint8_t)fid_rand());
        fid_poke16(ds, 0x7BCC, (i % 3 == 0) ? 0x140 : (i % 3 == 1) ? 0x145 : fid_rand16());
        if (i % 5 == 0) {
            fid_poke16(ds, 0xA9, (uint16_t)(mx - hx));
            fid_poke16(ds, 0xAB, (uint16_t)(my - hy));
        } else {
            fid_poke16(ds, 0xA9, big ? fid_rand16() : (uint16_t)(fid_rand() % 330));
            fid_poke16(ds, 0xAB, big ? fid_rand16() : (uint16_t)(fid_rand() % 210));
        }
        fid_poke16(ds, 0xAD, (uint16_t)(fid_rand() % 40));
        fid_poke16(ds, 0xA27E, (i % 2) ? 0 : fid_rand16());
        fid_run(fn_06C43_lifted, CLEANED, &c);
    }
    fid_done("fn_06C43");
    return 0;
}
