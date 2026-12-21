
/*
 * Fidelity test for fn_18E69 (title_button_handler).
 * Arguments: button id ss:[bp+6] (0x64, 0x65, 0x66 or another) and event
 * ss:[bp+8] (1, 2, 3 or another). Stubs fn_031FF (stack check), fn_06A12,
 * fn_10224, fn_06939, fn_290BC, fn_29A05, fn_08AB8, fn_0C392 and fn_10032
 * with recording stubs. ds:[0xBA92] is 0, 6, 8, 0xA or random; ds:[0xBB42]
 * is around 0x140 / 0x15E; slide ds:[0xBE58] is -1..3; logo x ds:[0x5850]
 * and target ds:[0xBE54] are near each other; countdown ds:[0xBE4E] is
 * -1..4. The font pointer ds:[0x97F9] points at 3000:0800 with random
 * shape widths/heights. The stack limit sometimes triggers the stack
 * check. The stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void title_button_handler(CPU *cpu);
FID_FAR_STUB(fn_06A12, 0x06A12)
FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_06939, 0x06939)
FID_FAR_STUB(fn_290BC, 0x290BC)
FID_FAR_STUB(fn_29A05, 0x29A05)
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_10032, 0x10032)

static void fn_18E69_lifted(CPU *cpu)
{
        cpu->cs = SEG_17E5;
        RECOMP_ENTER("fn_18E69");
        push16(cpu, cpu->bp);                    /* push bp */
        cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
        cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
        push16(cpu, cpu->si);                    /* push si */
        push16(cpu, cpu->di);                    /* push di */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
        if (cc_a(cpu)) goto L_fn_18E69_000013;   /* ja 0x0013 */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_031FF(cpu);                           /* call 0000:31FF */
    L_fn_18E69_000013:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
        flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
        if (cc_ne(cpu)) goto L_fn_18E69_000024;  /* jne 0x0024 */
        goto L_fn_18E69_0000F2;                  /* jmp 0x00F2 */
    L_fn_18E69_000024:;
        flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
        if (cc_ne(cpu)) goto L_fn_18E69_00002C;  /* jne 0x002C */
        goto L_fn_18E69_000120;                  /* jmp 0x0120 */
    L_fn_18E69_00002C:;
        flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
        if (cc_e(cpu)) goto L_fn_18E69_000034;   /* je 0x0034 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_000034:;
        mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
        flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
        if (cc_e(cpu)) goto L_fn_18E69_00004F;   /* je 0x004F */
        flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
        if (cc_e(cpu)) goto L_fn_18E69_000086;   /* je 0x0086 */
        flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
        if (cc_e(cpu)) goto L_fn_18E69_0000C2;   /* je 0x00C2 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_00004F:;
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06A12(cpu);                           /* call 0693:00E2 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10224(cpu);                           /* call 0F0B:1174 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06939(cpu);                           /* call 0693:0009 */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_290BC(cpu);                           /* call 28FF:00CC */
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
        mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_000086:;
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06A12(cpu);                           /* call 0693:00E2 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10224(cpu);                           /* call 0F0B:1174 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06939(cpu);                           /* call 0693:0009 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_29A05(cpu);                           /* call 28FF:0A15 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0xB4)); /* mov word ds:[0xBB42], 0xB4 */
        mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x1)); /* mov byte ds:[0x3E02], 0x1 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_0000C2:;
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06A12(cpu);                           /* call 0693:00E2 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10224(cpu);                           /* call 0F0B:1174 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06939(cpu);                           /* call 0693:0009 */
        mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x13)); /* mov word ds:[0x3C5C], 0x13 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_0000F2:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
        flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
        if (cc_e(cpu)) goto L_fn_18E69_000106;   /* je 0x0106 */
        flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
        if (cc_e(cpu)) goto L_fn_18E69_00010E;   /* je 0x010E */
        flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
        if (cc_e(cpu)) goto L_fn_18E69_000116;   /* je 0x0116 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_000106:;
        mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x6)); /* mov word ds:[0xBA92], 0x6 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_00010E:;
        mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x8)); /* mov word ds:[0xBA92], 0x8 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_000116:;
        mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0xA)); /* mov word ds:[0xBA92], 0xA */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
        goto L_fn_18E69_000126;                  /* jmp 0x0126 */
    L_fn_18E69_000120:;
        mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
    L_fn_18E69_000126:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
        if (cc_e(cpu)) goto L_fn_18E69_00018D;   /* je 0x018D */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
        flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
        if (cc_e(cpu)) goto L_fn_18E69_000141;   /* je 0x0141 */
        flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
        if (cc_e(cpu)) goto L_fn_18E69_000149;   /* je 0x0149 */
        flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
        if (cc_e(cpu)) goto L_fn_18E69_000151;   /* je 0x0151 */
        goto L_fn_18E69_000157;                  /* jmp 0x0157 */
    L_fn_18E69_000141:;
        cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
        cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
        goto L_fn_18E69_000157;                  /* jmp 0x0157 */
    L_fn_18E69_000149:;
        cpu->si = (uint16_t)(0x88);              /* mov si, 0x88 */
        cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
        goto L_fn_18E69_000157;                  /* jmp 0x0157 */
    L_fn_18E69_000151:;
        cpu->si = (uint16_t)(0xDB);              /* mov si, 0xDB */
        cpu->di = (uint16_t)(0x8E);              /* mov di, 0x8E */
    L_fn_18E69_000157:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
        if (cc_ne(cpu)) goto L_fn_18E69_000179;  /* jne 0x0179 */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06A12(cpu);                           /* call 0693:00E2 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->si);                    /* push si */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10224(cpu);                           /* call 0F0B:1174 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_06939(cpu);                           /* call 0693:0009 */
    L_fn_18E69_000179:;
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->si);                    /* push si */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)); /* push word ds:[0xBA92] */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0C392(cpu);                           /* call 0B29:1102 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    L_fn_18E69_00018D:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x140); /* cmp word ds:[0xBB42], 0x140 */
        if (cc_le(cpu)) goto L_fn_18E69_0001D7;  /* jle 0x01D7 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
        if (cc_ne(cpu)) goto L_fn_18E69_0001AD;  /* jne 0x01AD */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_08AB8(cpu);                           /* call 0862:0498 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    L_fn_18E69_0001AD:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x15E); /* cmp word ds:[0xBB42], 0x15E */
        if (cc_le(cpu)) goto L_fn_18E69_0001B8;  /* jle 0x01B8 */
        goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
    L_fn_18E69_0001B8:;
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0C392(cpu);                           /* call 0B29:1102 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
        goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
    L_fn_18E69_0001D7:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
        if (cc_l(cpu)) goto L_fn_18E69_0001E1;   /* jl 0x01E1 */
        goto L_fn_18E69_0002E7;                  /* jmp 0x02E7 */
    L_fn_18E69_0001E1:;
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
        if (cc_le(cpu)) goto L_fn_18E69_00021A;  /* jle 0x021A */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x140); /* cmp word ds:[0x5850], 0x140 */
        if (cc_ne(cpu)) goto L_fn_18E69_000202;  /* jne 0x0202 */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_08AB8(cpu);                           /* call 0862:0498 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    L_fn_18E69_000202:;
        mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x14))); /* sub word ds:[0x5850], 0x14 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
        if (cc_ge(cpu)) goto L_fn_18E69_000274;  /* jge 0x0274 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE54)); /* mov ax, word ds:[0xBE54] */
        mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
        goto L_fn_18E69_000274;                  /* jmp 0x0274 */
        goto L_fn_18E69_000274;                  /* jmp 0x0274 */
    L_fn_18E69_00021A:;
        mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE52), 0x2))); /* sub word ds:[0xBE52], 0x2 */
        mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x2))); /* sub word ds:[0xBE4E], 0x2 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E), 0x0); /* cmp word ds:[0xBE4E], 0x0 */
        if (cc_g(cpu)) goto L_fn_18E69_000274;   /* jg 0x0274 */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
        cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
        cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov es, word ds:[0x97FB] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
        cpu->dx = (uint16_t)(SCREEN_W);             /* mov dx, 0x140 */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x19)))); /* sub dx, word es:[bx+0x19] */
        { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
        mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE54], dx */
        mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x8B)); /* mov word ds:[0xBE52], 0x8B */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
        cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x97F9))); /* add ax, word ds:[0x97F9] */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4D))); /* mov al, byte es:[bx+0x4D] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5E)); /* add ax, 0x5E */
        mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE4E], ax */
        mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x140)); /* mov word ds:[0x5850], 0x140 */
    L_fn_18E69_000274:;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x2); /* cmp word ds:[0xBE58], 0x2 */
        if (cc_ge(cpu)) goto L_fn_18E69_0002E7;  /* jge 0x02E7 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0C392(cpu);                           /* call 0B29:1102 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE54)); /* cmp ax, word ds:[0xBE54] */
        if (cc_ne(cpu)) goto L_fn_18E69_0002E7;  /* jne 0x02E7 */
        cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8B);              /* mov ax, 0x8B */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10032(cpu);                           /* call 0F0B:0F82 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
        push16(cpu, mem_read16(cpu, cpu->ds, 0x5850)); /* push word ds:[0x5850] */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0C392(cpu);                           /* call 0B29:1102 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
        fn_10032(cpu);                           /* call 0F0B:0F82 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    L_fn_18E69_0002E7:;
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x18E69001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        static const uint16_t btns[] = { 0x64, 0x65, 0x66, 0x60 };
        uint16_t args[2] = { btns[fid_rand() % 4], (uint16_t)(fid_rand() % 5) };
        static const uint16_t hl[] = { 0, 6, 8, 0xA, 7 };
        fid_poke16(c.ds, 0xBA92, (i % 3) ? hl[fid_rand() % 5] : (uint16_t)fid_rand());
        static const uint16_t prog[] = { 0x100, 0x140, 0x141, 0x15E, 0x15F, 0x200 };
        fid_poke16(c.ds, 0xBB42, (i % 4) ? prog[fid_rand() % 6] : (uint16_t)fid_rand());
        fid_poke16(c.ds, 0xBE58, (uint16_t)((int)(fid_rand() % 5) - 1));
        uint16_t tgt = (uint16_t)(0x60 + fid_rand() % 0x40);
        fid_poke16(c.ds, 0xBE54, tgt);
        fid_poke16(c.ds, 0x5850, (i % 5 == 0) ? 0x140 : (uint16_t)(tgt + fid_rand() % 0x30 - 0x10));
        fid_poke16(c.ds, 0xBE4E, (uint16_t)((int)(fid_rand() % 6) - 1));
        fid_poke16(c.ds, 0xBE52, (uint16_t)fid_rand());
        fid_poke16(c.ds, 0x97F9, 0x0800);
        fid_poke16(c.ds, 0x97FB, 0x3000);
        for (int k = 0; k < 0x100; k++)
            fid_poke8(0x3000, (uint16_t)(0x0800 + k), (uint8_t)fid_rand());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x17E5, ret_ip);
        fid_run(fn_18E69_lifted, title_button_handler, &c);
    }
    fid_done("fn_18E69");
    return 0;
}
