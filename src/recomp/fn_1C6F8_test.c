/*
 * Fidelity test for fn_1C6F8. The lifted body is copied verbatim as
 * fn_1C6F8_lifted. Harness: src/recomp/test/harness.h with the fn_031FF
 * stub. The real 4-word jump table (the bytes after the retf) is placed
 * at cs:0x14BB for the lifted copy. Every callee records SP, its argument
 * words and the state word, returns scripted DX:AX and flags, and
 * sometimes moves the state; show_message_box answers 2 a third of the
 * time; fn_0C5D0 returns zero or not. Ids are drawn from every handled
 * value and around the range edges; the strip x is drawn around both
 * screen edges. Full CPU, full memory and the event log are compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
int tutorial_mall_block_click(CPU *cpu, uint16_t id) { (void)cpu; (void)id; return 0; }

#define CLEANED fn_1C6F8

static const uint16_t table[4] = { 0x1342, 0x13B4, 0x13BD, 0x1476 };

static void stub(CPU *cpu, uint32_t tag, int n)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', tag, cpu->sp);
    fid_rec(cpu, 'M', tag, mem_read16(cpu, cpu->ds, 0x3C5C));
    for (int k = 0; k < n; k++)
        fid_rec(cpu, 'C', tag, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    if (v % 11 == 0)
        mem_write16(cpu, cpu->ds, 0x3C5C, (v & 0x100) ? 0xFFFF : (uint16_t)(v >> 12));
    cpu->ax = (uint16_t)fid_input();
    cpu->dx = (uint16_t)fid_input();
    if (v & 0x10) cpu->flags ^= (uint16_t)(v >> 16);
    (void)pop16(cpu);
    (void)pop16(cpu);
}

void fn_0C392(CPU *cpu) { stub(cpu, 0x0C392, 5); }
void fn_27D79(CPU *cpu) { stub(cpu, 0x27D79, 2); }
void fn_09729(CPU *cpu) { stub(cpu, 0x09729, 9); }
void fn_0B198(CPU *cpu) { stub(cpu, 0x0B198, 10); }
void fn_1B677(CPU *cpu) { stub(cpu, 0x1B677, 0); }
void fn_195ED(CPU *cpu) { stub(cpu, 0x195ED, 1); }
void fn_29A05(CPU *cpu) { stub(cpu, 0x29A05, 1); }
void fn_290BC(CPU *cpu) { stub(cpu, 0x290BC, 0); }
void fn_0C5AC(CPU *cpu) { stub(cpu, 0x0C5AC, 0); }
void fn_2DC93(CPU *cpu) { stub(cpu, 0x2DC93, 0); }
void fn_0B4CC(CPU *cpu) { stub(cpu, 0x0B4CC, 0); }
void fn_13336(CPU *cpu)
{
    uint32_t v = fid_input();
    stub(cpu, 0x13336, 5);
    if (v % 3 == 0) cpu->ax = 2;
}

void fn_0C5D0(CPU *cpu)
{
    uint32_t v = fid_input();
    fid_rec(cpu, 'S', 0x0C5D0, cpu->sp);
    cpu->ax = (v % 3 == 0) ? (uint16_t)(v >> 4 | 1) : 0;
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void fn_1C6F8_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1C6F8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1C6F8_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1C6F8_000013:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
    if (cc_le(cpu)) goto L_fn_1C6F8_00005B;  /* jle 0x005B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DB)); /* push word ds:[0xB8DB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DD)); /* push word ds:[0xB8DD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DF)); /* push word ds:[0xB8DF] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8DF)); /* mov di, word ds:[0xB8DF] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB8DB), 0x0); /* cmp word ds:[0xB8DB], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000049;  /* jne 0x0049 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xD)); /* add di, 0xD */
    goto L_fn_1C6F8_00004C;                  /* jmp 0x004C */
L_fn_1C6F8_000049:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x13)); /* add di, 0x13 */
L_fn_1C6F8_00004C:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8DD)); /* push word ds:[0xB8DD] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27D79(cpu);                           /* call 27B0:0279 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1C6F8_000073;                  /* jmp 0x0073 */
L_fn_1C6F8_00005B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
    if (cc_ge(cpu)) goto L_fn_1C6F8_000073;  /* jge 0x0073 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov ax, word ds:[0x584E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
L_fn_1C6F8_000073:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_00007D;  /* jne 0x007D */
    goto L_fn_1C6F8_000167;                  /* jmp 0x0167 */
L_fn_1C6F8_00007D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x17)); /* add ax, 0x17 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(0x2C);              /* mov si, 0x2C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ge(cpu)) goto L_fn_1C6F8_0000B2;  /* jge 0x00B2 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
    cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax))); /* add word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_1C6F8_0000D8;                  /* jmp 0x00D8 */
L_fn_1C6F8_0000B2:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
    if (cc_l(cpu)) goto L_fn_1C6F8_0000D8;   /* jl 0x00D8 */
    flags_cmp16(cpu, cpu->di, 0x140);        /* cmp di, 0x140 */
    if (cc_l(cpu)) goto L_fn_1C6F8_0000C6;   /* jl 0x00C6 */
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
L_fn_1C6F8_0000C6:;
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
    goto L_fn_1C6F8_0000D2;                  /* jmp 0x00D2 */
L_fn_1C6F8_0000D1:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_1C6F8_0000D2:;
    flags_logic16(cpu, cpu->si & 0x3);       /* test si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1C6F8_0000D1;  /* jne 0x00D1 */
L_fn_1C6F8_0000D8:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_le(cpu)) goto L_fn_1C6F8_00014A;  /* jle 0x014A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C6F8_000119;   /* je 0x0119 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E3)); /* push word ds:[0xB8E3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_09729(cpu);                           /* call 091D:0559 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    goto L_fn_1C6F8_00014A;                  /* jmp 0x014A */
L_fn_1C6F8_000119:;
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E3)); /* push word ds:[0xB8E3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B198(cpu);                           /* call 091D:1FC8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
L_fn_1C6F8_00014A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov ax, word ds:[0x258] */
    { uint16_t _r = cpu->ax & 0x1; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1 */
    { uint16_t _r = cpu->ax | 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x0 */
    if (cc_e(cpu)) goto L_fn_1C6F8_00015A;   /* je 0x015A */
    mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x2))); /* add word ds:[0x5850], 0x2 */
L_fn_1C6F8_00015A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB8D9)); /* cmp ax, word ds:[0xB8D9] */
    if (cc_l(cpu)) goto L_fn_1C6F8_000167;   /* jl 0x0167 */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1B677(cpu);                           /* call 0xEF7F */
L_fn_1C6F8_000167:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_1C6F8_000170;   /* je 0x0170 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000170:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000179;  /* jne 0x0179 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000179:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x64); /* cmp word ss:[bp+0x6], 0x64 */
    if (cc_l(cpu)) goto L_fn_1C6F8_0001B6;   /* jl 0x01B6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x69); /* cmp word ss:[bp+0x6], 0x69 */
    if (cc_g(cpu)) goto L_fn_1C6F8_0001B6;   /* jg 0x01B6 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x547E)), 0x0); /* cmp word ds:[bx+0x547E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001B6;  /* jne 0x01B6 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xDE);              /* mov ax, 0xDE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_0001B6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(cpu->ax)); /* mov word ds:[0x5858], ax */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001D6;  /* jne 0x01D6 */
    goto L_fn_1C6F8_00027A;                  /* jmp 0x027A */
L_fn_1C6F8_0001D6:;
    if (cc_g(cpu)) goto L_fn_1C6F8_000208;   /* jg 0x0208 */
    flags_cmp16(cpu, cpu->bx, 0xB);          /* cmp bx, 0xB */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001E0;  /* jne 0x01E0 */
    goto L_fn_1C6F8_0002A7;                  /* jmp 0x02A7 */
L_fn_1C6F8_0001E0:;
    if (cc_g(cpu)) goto L_fn_1C6F8_0001F5;   /* jg 0x01F5 */
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001EA;  /* jne 0x01EA */
    goto L_fn_1C6F8_000346;                  /* jmp 0x0346 */
L_fn_1C6F8_0001EA:;
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001F2;  /* jne 0x01F2 */
    goto L_fn_1C6F8_0002D4;                  /* jmp 0x02D4 */
L_fn_1C6F8_0001F2:;
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_0001F5:;
    flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0001FD;  /* jne 0x01FD */
    goto L_fn_1C6F8_000283;                  /* jmp 0x0283 */
L_fn_1C6F8_0001FD:;
    flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000205;  /* jne 0x0205 */
    goto L_fn_1C6F8_00029E;                  /* jmp 0x029E */
L_fn_1C6F8_000205:;
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000208:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x67)); /* sub bx, 0x67 */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_be(cpu)) goto L_fn_1C6F8_000213;  /* jbe 0x0213 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000213:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1B5D, (uint16_t)(cpu->bx + 0x14BB)); /* jmp word cs:[bx+0x14BB] */
      switch (_t) {
        case 0x1342: goto L_fn_1C6F8_00021A;
        case 0x13B4: goto L_fn_1C6F8_00028C;
        case 0x13BD: goto L_fn_1C6F8_000295;
        case 0x1476: goto L_fn_1C6F8_00034E;
        default: recomp_dispatch(cpu, SEG_1B5D, _t); return;
      } }
L_fn_1C6F8_00021A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
    goto L_fn_1C6F8_000242;                  /* jmp 0x0242 */
L_fn_1C6F8_00022E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
    if (cc_le(cpu)) goto L_fn_1C6F8_00023B;  /* jle 0x023B */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_1C6F8_00023B:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
L_fn_1C6F8_000242:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xA); /* cmp word ss:[bp+-0x2], 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1C6F8_00022E;   /* jl 0x022E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA); /* cmp word ss:[bp+-0x4], 0xA */
    if (cc_ne(cpu)) goto L_fn_1C6F8_00026E;  /* jne 0x026E */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_00026E:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x2)); /* mov word ds:[0x3C5C], 0x2 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_00027A:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x3)); /* mov word ds:[0x3C5C], 0x3 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000283:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x4)); /* mov word ds:[0x3C5C], 0x4 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_00028C:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000295:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x7)); /* mov word ds:[0x3C5C], 0x7 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_00029E:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x8)); /* mov word ds:[0x3C5C], 0x8 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_0002A7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1C6F8_0002B1;  /* jne 0x02B1 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_0002B1:;
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBFBA) | 0x2; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(_r)); } /* or byte ds:[0xBFBA], 0x2 */
    goto L_fn_1C6F8_0002BD;                  /* jmp 0x02BD */
L_fn_1C6F8_0002B8:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
L_fn_1C6F8_0002BD:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5D0(cpu);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1C6F8_0002B8;  /* jne 0x02B8 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2DC93(cpu);                           /* call 28FF:4CA3 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_0002D4:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xCF);              /* mov ax, 0xCF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2); /* cmp word ss:[bp+-0x4], 0x2 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000309;  /* jne 0x0309 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_29A05(cpu);                           /* call 28FF:0A15 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1C6F8_000309:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2); /* cmp word ss:[bp+-0x4], 0x2 */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000356;  /* jne 0x0356 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_290BC(cpu);                           /* call 28FF:00CC */
    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000346:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_00034E:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xA)); /* mov word ds:[0x3C5C], 0xA */
    goto L_fn_1C6F8_000356;                  /* jmp 0x0356 */
L_fn_1C6F8_000356:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B4CC(cpu);                           /* call 0B29:023C */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1C6F8_000361;  /* jne 0x0361 */
    goto L_fn_1C6F8_000361;                  /* jmp 0x0361 */
L_fn_1C6F8_000361:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C6F8_00038A;   /* je 0x038A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C6F8_00038A;   /* je 0x038A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(cpu->ax)); /* mov word ds:[0x584E], ax */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C5C], 0xFFFF */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64B), (uint8_t)(0x0)); /* mov byte es:[bx+0x64B], 0x0 */
L_fn_1C6F8_00038A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x42ED)), 16)); /* adc si, word ds:[si+-0x42ED] */
    cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)), 16)); /* adc si, word ss:[bp+0x14] */
    fn_1CA93(cpu); return;                   /* fallthrough 0x01CA93 */
}

static const uint16_t ids[] = { 0, 1, 2, 3, 4, 10, 11, 12, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C };

int main(void)
{
    fid_init(0x1C6F8);
    for (int i = 0; i < 8000; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 7 == 0) ? 0xFFFF : (i % 7 == 1) ? 0 : fid_rand16();
        uint16_t id = (i % 5 == 4) ? fid_rand16() : ids[fid_rand() % (sizeof ids / sizeof ids[0])];
        uint16_t args[2] = { id, (i % 6 == 5) ? (uint16_t)(fid_rand() % 6) : 0x3 };
        c.ds = (uint16_t)(0x1000 + fid_rand() % 0x7000);
        fid_far_frame(&c, args, 2, fid_rand16(), ret);
        {
            uint32_t lin = ((uint32_t)c.ss << 4) + c.sp;
            if (lin + 0x40 > 0x1CA8B && lin < 0x1CA93 + 0x40) { i--; continue; }
        }
        uint16_t ds = c.ds;
        int m = fid_rand() % 4;
        fid_poke16(ds, 0x584E, m == 0 ? 0xFFFF : m == 1 ? (uint16_t)(0xFFFE - fid_rand() % 30) : m == 2 ? (uint16_t)(fid_rand() % 30) : fid_rand16());
        fid_poke16(ds, 0xB8DB, (i % 2) ? 0 : fid_rand16());
        fid_poke16(ds, 0xA8B8, (i % 4 == 0) ? 0 : fid_rand16());
        uint16_t ro = (uint16_t)(fid_rand() % 0x8000), rs = (uint16_t)(0x9000 + fid_rand() % 0x4000);
        fid_poke16(ds, 0x91D1, ro);
        fid_poke16(ds, 0x91D3, rs);
        int xs = fid_rand() % 3;
        int16_t x = xs == 0 ? (int16_t)(-90 + (int)(fid_rand() % 120)) : xs == 1 ? (int16_t)(240 + fid_rand() % 120) : (int16_t)fid_rand16();
        fid_poke16(rs, (uint16_t)(ro + 0x89), (uint16_t)x);
        fid_poke16(ds, 0xA27E, (i % 2) ? 0 : fid_rand16());
        fid_poke8(ds, 0x4292, (i % 3) ? 0 : (uint8_t)fid_rand());
        uint16_t col = fid_rand16();
        fid_poke16(ds, 0x5850, col);
        fid_poke16(ds, 0xB8D9, (i % 3 == 0) ? (uint16_t)(col + (fid_rand() % 5)) : fid_rand16());
        fid_poke16(ds, (uint16_t)(0x547E + (uint16_t)(id * 10)), (i % 2) ? 0 : fid_rand16());
        int full = (i % 3 == 0);
        for (int k = 0; k < 10; k++)
            fid_poke16(ds, (uint16_t)(0x4384 + 0x14 * k + 0xA), full ? (uint16_t)(0xFFFF - fid_rand() % 3) : (uint16_t)(0xFFFD + fid_rand() % 5));
        fid_poke16(ds, 0xBA96, (i % 3 == 0) ? 0xFFFF : fid_rand16());
        fid_poke16(ds, 0x3C5C, (i % 3 == 0) ? 0xFFFF : fid_rand16());
        fid_poke16(ds, 0x3DE4, (i % 3) ? (uint16_t)(c.sp - 24 - fid_rand() % 50) : (uint16_t)(c.sp + fid_rand() % 50));
        for (int k = 0; k < 4; k++)
            fid_poke16(SEG_1B5D, (uint16_t)(0x14BB + 2 * k), table[k]);
        fid_run(fn_1C6F8_lifted, CLEANED, &c);
    }
    fid_done("fn_1C6F8");
    return 0;
}
