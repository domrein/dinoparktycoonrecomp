/*
 * step_credits_slide.c - cleaned body of fn_1941C (linear 0x1941C).
 *
 * Far, entry 17E5:15CC, no arguments. SI saved; frame of 8 bytes holding two
 * far pointers: source ss:[bp-0x8] and destination ss:[bp-0x4].
 *
 * Per-frame step of the credits slides:
 *   if countdown ds:[0xBA90] != 0: ds:[0xBA90]--; fn_193F2() (near call).
 *   else if slide index ds:[0xBE58] == 5: ds:[0x3C5C] = 0x12 (leave).
 *   else:
 *     load_picture_slot(ds:0x568B "credits.pic", slide + 3, 0)
 *     copy 0x300 palette bytes ds:0x9ABF -> ds:0xBB44
 *     source = ds:0x9DAD, destination = ds:0x9B34
 *     for si = 0x27 .. 0xEF: copy 3 bytes source -> destination; destination += 3
 *     ds:[0xBE58]++
 *     fill_rect_on_page(0, 0, 0, 320, 200, 0xF5); fill_rect_on_page(3, 0, 0, 320, 200, 0xF5)
 *     fn_0C2EF(); fn_0F659(); ds:[0xBA90] = 0x32
 *
 * The lifted body is followed by unreachable code past its retf (the credits
 * screen setup); it cannot run from this entry, so the cleaned body ends at
 * the retf.
 *
 * The name step_credits_slide is inferred from behavior. fn_1941C is a
 * one-line shim.
 *
 * src/recomp/fn_1941C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

#define SLIDE_COUNTDOWN  0xBA90   /* frames left on the current slide */
#define SLIDE_INDEX      0xBE58   /* slide number */
#define SRC_SEG          (-0x6)   /* far pointer to the 3-byte colour ds:0x9DAD */
#define SRC_OFF          (-0x8)
#define DST_SEG          (-0x2)   /* far pointer into the palette copy, starts ds:0x9B34 */
#define DST_OFF          (-0x4)

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1941C(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_1941C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1941C_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1941C_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0); /* cmp word ds:[0xBA90], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1941C_00001C;   /* je 0x001C */
//     goto L_fn_1941C_0000E0;                  /* jmp 0x00E0 */
// L_fn_1941C_00001C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x5); /* cmp word ds:[0xBE58], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_1941C_00002E;  /* jne 0x002E */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1941C_00002E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x9DAD)); /* mov word ss:[bp+-0x8], 0x9DAD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9B34)); /* mov word ss:[bp+-0x4], 0x9B34 */
//     cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
//     goto L_fn_1941C_00008D;                  /* jmp 0x008D */
// L_fn_1941C_000070:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x3))); /* add word ss:[bp+-0x4], 0x3 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1941C_00008D:;
//     flags_cmp16(cpu, cpu->si, 0xEF);         /* cmp si, 0xEF */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1941C_000070;  /* jle 0x0070 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F659(cpu);                           /* call 0F0B:05A9 */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x32)); /* mov word ds:[0xBA90], 0x32 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1941C_0000E0:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA90] */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_193F2(cpu);                           /* call 0xFFD6 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1941C_0000F8;   /* ja 0x00F8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1941C_0000F8:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x15CC)); /* mov word ds:[0x97E3], 0x15CC */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x157E)); /* mov word ds:[0x97EB], 0x157E */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x1558)); /* mov word ds:[0x97EF], 0x1558 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A43(cpu);                           /* call 0693:1113 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1941C_0001AF;   /* je 0x01AF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1941C_0001AF:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08A72(cpu);                           /* call 0862:0452 */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17E58(cpu);                           /* call 0xEA3C */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_180AF(cpu);                           /* call 0xEC93 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CC2C(cpu);                           /* call 0C6A:058C */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void step_credits_slide(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_1941C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_17E5);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SLIDE_COUNTDOWN), 0x0); /* cmp word ds:[0xBA90], 0x0 */
    /* countdown ds:[0xBA90] is 0: start the next slide (or leave after slide 5) */
    if (cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SLIDE_INDEX), 0x5); /* cmp word ds:[0xBE58], 0x5 */
        /* slide 5 reached: leave to state 0x12 */
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
        /* next slide: credits.pic index ds:[0xBE58] + 3 into slot 0 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SLIDE_INDEX)); /* mov ax, word ds:[0xBE58] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_17E5, fn_0F033); /* call 0D88:17B3 */
        pop_args(cpu, 0x8); /* add sp, 0x8 */
        cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_17E5, fn_04FB8); /* call 0000:4FB8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SRC_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SRC_OFF), (uint16_t)(0x9DAD)); /* mov word ss:[bp+-0x8], 0x9DAD */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_OFF), (uint16_t)(0x9B34)); /* mov word ss:[bp+-0x4], 0x9B34 */
        cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
        /* palette entries 0x27..0xEF: copy the 3-byte colour at ds:0x9DAD to ds:0x9B34 + 3*k */
        for (;;) {
            cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SRC_SEG))); /* push word ss:[bp+-0x6] */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SRC_OFF))); /* push word ss:[bp+-0x8] */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_SEG))); /* push word ss:[bp+-0x2] */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_OFF))); /* push word ss:[bp+-0x4] */
            far_call(cpu, SEG_17E5, fn_04FB8); /* call 0000:4FB8 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_OFF), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DST_OFF)), 0x3))); /* add word ss:[bp+-0x4], 0x3 */
            { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
            flags_cmp16(cpu, cpu->si, 0xEF);         /* cmp si, 0xEF */
            RECOMP_TICK(cpu);
            if (!cc_le(cpu)) break;
        }
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, SLIDE_INDEX, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SLIDE_INDEX), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
        cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_17E5, fn_0FA1E); /* call 0F0B:096E */
        pop_args(cpu, 0xC); /* add sp, 0xC */
        cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_17E5, fn_0FA1E); /* call 0F0B:096E */
        pop_args(cpu, 0xC); /* add sp, 0xC */
        far_call(cpu, SEG_17E5, fn_0C2EF); /* call 0B29:105F */
        far_call(cpu, SEG_17E5, fn_0F659); /* call 0F0B:05A9 */
        mem_write16(cpu, cpu->ds, SLIDE_COUNTDOWN, (uint16_t)(0x32)); /* mov word ds:[0xBA90], 0x32 */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
        return;
    } else {
        /* countdown running: count down and keep showing the slide */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, SLIDE_COUNTDOWN, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, SLIDE_COUNTDOWN), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA90] */
        far_call(cpu, SEG_17E5, fn_193F2);       /* push cs / call near 0xFFD6 */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
    }

}

void fn_1941C(CPU *cpu) { step_credits_slide(cpu); }
