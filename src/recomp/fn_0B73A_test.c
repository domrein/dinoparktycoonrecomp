/*
 * Fidelity test for fn_0B73A (run_view_event_loop).
 * Arguments: mode ss:[bp+6], level ss:[bp+8]. Stubs every callee with a
 * recording stub. The indirect far calls through ds:[0x97E3] and
 * ds:[0x97E7] are recorded by the harness dispatch_far.
 * Loop control: fn_08BDF leaves state 0xFFFF with probability 3/4 (so the
 * frame loop repeats) and otherwise sets a new state; fn_07BA2 returns
 * nonzero with probability 1/4 (key-release wait). The timer dword and
 * ds:[0x3C69] are chosen so the frame wait runs 0..3 turns. Mode is 0..3,
 * level 0..5. The stack limit sometimes triggers the stack check. The
 * stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void run_view_event_loop(CPU *cpu);
FID_FAR_STUB(fn_0B2D4, 0x0B2D4)
FID_FAR_STUB(fn_10032, 0x10032)
FID_FAR_STUB(fn_087F5, 0x087F5)
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)
FID_FAR_STUB(fn_0B666, 0x0B666)
FID_FAR_STUB(fn_07A6D, 0x07A6D)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)
FID_FAR_STUB(fn_0C1F6, 0x0C1F6)
FID_FAR_STUB(fn_1005A, 0x1005A)
FID_FAR_STUB(fn_1A39A, 0x1A39A)
FID_FAR_STUB(fn_19962, 0x19962)
FID_FAR_STUB(fn_0B40A, 0x0B40A)
FID_FAR_STUB(fn_0C029, 0x0C029)
FID_FAR_STUB(fn_06939, 0x06939)
FID_FAR_STUB(fn_0F6A4, 0x0F6A4)
/* cursor/idle poll: advances the BIOS timer so the frame wait ends */
void fn_06C43(CPU *cpu)
{
    fid_stub(cpu, 0x06C43, 1);
    mem_write16(cpu, cpu->ds, 0x258, (uint16_t)(mem_read16(cpu, cpu->ds, 0x258) + 1));
}
FID_FAR_STUB(fn_19D34, 0x19D34)
FID_FAR_STUB(fn_0B5A0, 0x0B5A0)
FID_FAR_STUB(fn_0B4E7, 0x0B4E7)
FID_FAR_STUB(fn_0C5D0, 0x0C5D0)
FID_FAR_STUB(fn_2DC93, 0x2DC93)
FID_FAR_STUB(fn_2CA18, 0x2CA18)
FID_FAR_STUB(fn_2D817, 0x2D817)
FID_FAR_STUB(fn_06A12, 0x06A12)

void fn_08BDF(CPU *cpu)
{
    fid_stub(cpu, 0x08BDF, 1);
    if (fid_input() % 4)
        mem_write16(cpu, cpu->ds, 0x3C5C, 0xFFFF);
    else
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(fid_input() % 0x20));
}

void fn_07BA2(CPU *cpu)
{
    fid_stub(cpu, 0x07BA2, 1);
    cpu->ax = (fid_input() % 4) ? 0 : 1;
}

static void fn_0B73A_lifted(CPU *cpu)
{
        cpu->cs = SEG_0B29;
        RECOMP_ENTER("fn_0B73A");
        push16(cpu, cpu->bp);                    /* push bp */
        cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
        cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
        push16(cpu, cpu->si);                    /* push si */
        cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
        if (cc_a(cpu)) goto L_fn_0B73A_000015;   /* ja 0x0015 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_031FF(cpu);                           /* call 0000:31FF */
    L_fn_0B73A_000015:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
        mem_write16(cpu, cpu->ds, 0x97F7, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F7], ax */
        mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
        mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
        mem_write16(cpu, cpu->ds, 0x3C50, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C50], ax */
        mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x0)); /* mov word ds:[0x97DD], 0x0 */
        mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x0)); /* mov word ds:[0x3C58], 0x0 */
        push16(cpu, cpu->si);                    /* push si */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B2D4(cpu);                           /* call 0xFB9A */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10032(cpu);                           /* call 0F0B:0F82 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
        cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3C8B))); /* mov al, byte ds:[si+0x3C8B] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
        if (cc_e(cpu)) goto L_fn_0B73A_00007D;   /* je 0x007D */
        cpu->ax = (uint16_t)(0x3E8);             /* mov ax, 0x3E8 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_087F5(cpu);                           /* call 0862:01D5 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    L_fn_0B73A_00007D:;
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0F5C8(cpu);                           /* call 0F0B:0518 */
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C5C], 0xFFFF */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B666(cpu);                           /* call 0xFF2C */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_07A6D(cpu);                           /* call 0693:113D */
        mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(0x33)); /* mov word ds:[0x3C64], 0x33 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
        { uint16_t _o=0x97E7; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C2EF(cpu);                           /* call 0x0BB5 */
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C1F6(cpu);                           /* call 0x0ABC */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1005A(cpu);                           /* call 0F0B:0FAA */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C1F6(cpu);                           /* call 0x0ABC */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1A39A(cpu);                           /* call 1984:0B5A */
        cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_19962(cpu);                           /* call 1984:0122 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
        cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C62), 0x0); /* cmp word ds:[0x3C62], 0x0 */
        if (cc_e(cpu)) goto L_fn_0B73A_0000EF;   /* je 0x00EF */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B40A(cpu);                           /* call 0xFCD0 */
    L_fn_0B73A_0000EF:;
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C029(cpu);                           /* call 0x08EF */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1005A(cpu);                           /* call 0F0B:0FAA */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06939(cpu);                           /* call 0693:0009 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
        mem_write16(cpu, cpu->ds, 0x8E92, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
        mem_write16(cpu, cpu->ds, 0x8E90, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
        mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    L_fn_0B73A_00011D:;
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
        cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06C43(cpu);                           /* call 0693:0313 */
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C1F6(cpu);                           /* call 0x0ABC */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06C43(cpu);                           /* call 0693:0313 */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06C43(cpu);                           /* call 0693:0313 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C62), 0x0); /* cmp word ds:[0x3C62], 0x0 */
        if (cc_e(cpu)) goto L_fn_0B73A_00015D;   /* je 0x015D */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B40A(cpu);                           /* call 0xFCD0 */
        goto L_fn_0B73A_00015D;                  /* jmp 0x015D */
        goto L_fn_0B73A_00015D;                  /* jmp 0x015D */
    L_fn_0B73A_000158:;
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06C43(cpu);                           /* call 0693:0313 */
    L_fn_0B73A_00015D:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C69)); /* mov ax, word ds:[0x3C69] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
        cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
        cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x8E90))); /* sub cx, word ds:[0x8E90] */
        cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x8E92), 16)); /* sbb bx, word ds:[0x8E92] */
        flags_cmp16(cpu, cpu->dx, cpu->bx);      /* cmp dx, bx */
        RECOMP_TICK(cpu);
        if (cc_g(cpu)) goto L_fn_0B73A_000158;   /* jg 0x0158 */
        if (cc_ne(cpu)) goto L_fn_0B73A_00017B;  /* jne 0x017B */
        flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
        RECOMP_TICK(cpu);
        if (cc_a(cpu)) goto L_fn_0B73A_000158;   /* ja 0x0158 */
    L_fn_0B73A_00017B:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
        mem_write16(cpu, cpu->ds, 0x8E92, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
        mem_write16(cpu, cpu->ds, 0x8E90, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06C43(cpu);                           /* call 0693:0313 */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_19D34(cpu);                           /* call 1984:04F4 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) goto L_fn_0B73A_0001A2;   /* je 0x01A2 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1A39A(cpu);                           /* call 1984:0B5A */
    L_fn_0B73A_0001A2:;
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C029(cpu);                           /* call 0x08EF */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B5A0(cpu);                           /* call 0xFE66 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
        { uint16_t _o=0x97E7; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_1005A(cpu);                           /* call 0F0B:0FAA */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C58)); /* mov ax, word ds:[0x3C58] */
        mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0B4E7(cpu);                           /* call 0xFDAD */
        /* nop */                                /* nop */
        push16(cpu, SEG_0B29);                   /* push cs */
        push16(cpu, 0xFFFF);                     /* near call return addr */
        fn_0C5D0(cpu);                           /* call 0x0E96 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_ne(cpu)) goto L_fn_0B73A_000204;  /* jne 0x0204 */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C4E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C4E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C4E] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C4E)); /* mov ax, word ds:[0x3C4E] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C4C)); /* cmp ax, word ds:[0x3C4C] */
        if (cc_l(cpu)) goto L_fn_0B73A_0001EF;   /* jl 0x01EF */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_2DC93(cpu);                           /* call 28FF:4CA3 */
        mem_write16(cpu, cpu->ds, 0x3C4E, (uint16_t)(0x0)); /* mov word ds:[0x3C4E], 0x0 */
    L_fn_0B73A_0001EF:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDD), 0x0); /* cmp word ds:[0xBFDD], 0x0 */
        if (cc_e(cpu)) goto L_fn_0B73A_000204;   /* je 0x0204 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_2CA18(cpu);                           /* call 28FF:3A28 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_ne(cpu)) goto L_fn_0B73A_000204;  /* jne 0x0204 */
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_2D817(cpu);                           /* call 28FF:4827 */
    L_fn_0B73A_000204:;
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_08BDF(cpu);                           /* call 0862:05BF */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
        if (cc_ne(cpu)) goto L_fn_0B73A_000213;  /* jne 0x0213 */
        RECOMP_TICK(cpu);
        goto L_fn_0B73A_00011D;                  /* jmp 0x011D */
    L_fn_0B73A_000213:;
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06A12(cpu);                           /* call 0693:00E2 */
    L_fn_0B73A_000218:;
        push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
        fn_07BA2(cpu);                           /* call 07AC:00E2 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        RECOMP_TICK(cpu);
        if (cc_ne(cpu)) goto L_fn_0B73A_000218;  /* jne 0x0218 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
        if (cc_ne(cpu)) goto L_fn_0B73A_000232;  /* jne 0x0232 */
        { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
        if (cc_ne(cpu)) goto L_fn_0B73A_000232;  /* jne 0x0232 */
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    L_fn_0B73A_000232:;
        mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B73A001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t mode = (uint16_t)(i % 4);
        uint16_t level = (uint16_t)(fid_rand() % 6);
        fid_poke8(c.ds, 0x4292, (uint8_t)(fid_rand() % 3));
        fid_poke8(c.ds, (uint16_t)(0x3C8B + mode), (uint8_t)(fid_rand() % 3));
        fid_poke16(c.ds, 0x3C89, (uint16_t)(fid_rand() % 3));
        fid_poke16(c.ds, (uint16_t)(0xA204 + 2 * level), (uint16_t)fid_rand());
        fid_poke16(c.ds, 0x3C5C, (uint16_t)fid_rand());
        fid_poke16(c.ds, 0x3C62, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x9AB3, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0xBFDD, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x3C4E, (uint16_t)(fid_rand() % 4));
        fid_poke16(c.ds, 0x3C4C, (uint16_t)(1 + fid_rand() % 4));
        /* timer: elapsed 0, frame ticks -1..2 */
        fid_poke16(c.ds, 0x258, 0x1234);
        fid_poke16(c.ds, 0x25A, 0x0001);
        fid_poke16(c.ds, 0x3C69, (uint16_t)((int)(fid_rand() % 4) - 1));
        uint16_t args[2] = { mode, level };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x0B29, ret_ip);
        fid_run(fn_0B73A_lifted, run_view_event_loop, &c);
    }
    fid_done("fn_0B73A");
    return 0;
}
