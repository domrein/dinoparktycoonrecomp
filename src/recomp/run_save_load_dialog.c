/*
 * run_save_load_dialog.c - cleaned body of fn_29A05 (linear 0x29A05).
 *
 * Far, entry 28FF:0A15. Argument ss:[bp+0x6]: 0 = load, nonzero = save.
 * SI and DI are saved. Called from escape_menu, the title buttons and
 * park_tick_and_click.
 *
 *   - copies "Untitled" (ds:0x705A) to ss:[bp-0x210]; stores the mode in
 *     ds:[0xBF3C]; allocates three blocks (0xC1C, 0x194 and 0x64 bytes);
 *     the 100-byte block ds:[0xBF36] is filled with 0xFF;
 *   - scans "dinosg.*" (ds:0x7063): for each file, the slot number after
 *     '.' is parsed; slots below 100 are remembered (highest in
 *     ss:[bp-0x26]) and the name is stored;
 *   - builds the list of saved games: for each slot, the name pointer and
 *     the slot byte; used slots are marked in ss:[bp-0x2A0];
 *   - save mode: if fewer than 100 saves, adds an "Untitled" entry in the
 *     first free slot and selects it; otherwise message 0xC9;
 *     load mode: if there are no saves, message 0xCA and returns 4;
 *   - builds the dialog (template 0xCD for save, 0xCC for load), centred
 *     on SCREEN_CX / SCREEN_CY; save mode adds the name edit control;
 *     then the list and three controls;
 *   - dialog loop: run_dialog; result 0 in load mode shows message 0x1A
 *     and ends; result -1 shows message 0xF1, sets ds:[0x6FCD] and
 *     repeats; anything else ends;
 *   - frees the three blocks and returns the dialog result.
 *
 * Widescreen: centring uses SCREEN_CX and SCREEN_CY.
 *
 * The name run_save_load_dialog is inferred from behavior. fn_29A05 is a
 * one-line shim.
 *
 * src/recomp/fn_29A05_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

#define ARG_MODE         0x6

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_29A05(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_29A05");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x304)); /* sub sp, 0x304 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_29A05_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_29A05_000014:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C4EE(cpu);                           /* call 0B29:125E */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x705A);            /* mov ax, 0x705A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xBF3C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3C], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xC1C);             /* mov dx, 0xC1C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF4C], dx */
//     mem_write16(cpu, cpu->ds, 0xBF4A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF4A], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBF44, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF44], dx */
//     mem_write16(cpu, cpu->ds, 0xBF42, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF42], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x194);             /* mov dx, 0x194 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF48, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF48], dx */
//     mem_write16(cpu, cpu->ds, 0xBF46, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF46], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBF40, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF40], dx */
//     mem_write16(cpu, cpu->ds, 0xBF3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3E], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1A], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1C], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBF38, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF38], dx */
//     mem_write16(cpu, cpu->ds, 0xBF36, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF36], ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF36)); /* push word ds:[0xBF36] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(0x0)); /* mov word ds:[0xBF3A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x0)); /* mov word ds:[0x6FCD], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x26], 0xFFFF */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7063);            /* mov ax, 0x7063 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04158(cpu);                           /* call 0000:4158 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_29A05_00019B;                  /* jmp 0x019B */
// L_fn_29A05_00011E:;
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x21E)); /* lea ax, word ss:[bp+-0x21E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x22], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
//     cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* push word ss:[bp+-0x22] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E0C(cpu);                           /* call 0000:5E0C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1E], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x1E] */
//     if (cc_e(cpu)) goto L_fn_29A05_00018B;   /* je 0x018B */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x20] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* push word ss:[bp+-0x1E] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033F2(cpu);                           /* call 0000:33F2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
//     if (cc_ge(cpu)) goto L_fn_29A05_00019B;  /* jge 0x019B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* cmp ax, word ss:[bp+-0x26] */
//     if (cc_le(cpu)) goto L_fn_29A05_00016A;  /* jle 0x016A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
// L_fn_29A05_00016A:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* push word ss:[bp+-0x22] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2994D(cpu);                           /* call 0xFF48 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_29A05_00018B;   /* je 0x018B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
// L_fn_29A05_00018B:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0418B(cpu);                           /* call 0000:418B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_29A05_00019B:;
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_29A05_0001A3;   /* je 0x01A3 */
//     RECOMP_TICK(cpu);
//     goto L_fn_29A05_00011E;                  /* jmp 0x011E */
// L_fn_29A05_0001A3:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF40)); /* mov ax, word ds:[0xBF40] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3E)); /* mov dx, word ds:[0xBF3E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_29A05_000222;                  /* jmp 0x0222 */
// L_fn_29A05_0001E5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x64); /* cmp word ss:[bp+-0x6], 0x64 */
//     if (cc_ge(cpu)) goto L_fn_29A05_00021F;  /* jge 0x021F */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x1)); /* mov byte ss:[bx], 0x1 */
// L_fn_29A05_00021F:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_29A05_000222:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF3A)); /* cmp ax, word ds:[0xBF3A] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_29A05_0001E5;   /* jl 0x01E5 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_29A05_000235;  /* jne 0x0235 */
//     goto L_fn_29A05_0002C2;                  /* jmp 0x02C2 */
// L_fn_29A05_000235:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x64); /* cmp word ds:[0xBF3A], 0x64 */
//     if (cc_ge(cpu)) goto L_fn_29A05_0002A1;  /* jge 0x02A1 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_29A05_000280;                  /* jmp 0x0280 */
// L_fn_29A05_00026B:;
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_29A05_000286;   /* je 0x0286 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_29A05_000280:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_29A05_00026B;   /* jl 0x026B */
// L_fn_29A05_000286:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3A)); /* mov ax, word ds:[0xBF3A] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF34], ax */
//     goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
// L_fn_29A05_0002A1:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
//     goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
// L_fn_29A05_0002C2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x0); /* cmp word ds:[0xBF3A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_29A05_0002EF;  /* jne 0x02EF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xCA);              /* mov ax, 0xCA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_29A05_0002EF:;
//     mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(0x0)); /* mov word ds:[0xBF34], 0x0 */
// L_fn_29A05_0002F5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x82)); /* mov word ss:[bp+-0xA], 0x82 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xFA)); /* mov word ss:[bp+-0x8], 0xFA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(SCREEN_CX);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(SCREEN_CY);              /* mov dx, 0x64 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E8), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x1E8], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0), (uint16_t)(0x6)); /* mov word ss:[bp+-0x1F0], 0x6 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_29A05_000362;   /* je 0x0362 */
//     cpu->ax = (uint16_t)(0xCD);              /* mov ax, 0xCD */
//     goto L_fn_29A05_000365;                  /* jmp 0x0365 */
// L_fn_29A05_000362:;
//     cpu->ax = (uint16_t)(0xCC);              /* mov ax, 0xCC */
// L_fn_29A05_000365:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EC), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x1EC], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(0x28FF)); /* mov word ss:[bp+-0x28], 0x28FF */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(0x55F)); /* mov word ss:[bp+-0x2A], 0x55F */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x1E2)); /* lea dx, word ss:[bp+-0x1E2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_29A05_000415;   /* je 0x0415 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x7)); /* mov word es:[bx], 0x7 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x66)); /* mov word es:[bx+0x2], 0x66 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ss)); /* mov word es:[bx+0x14], ss */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x19)); /* mov word es:[bx+0xC], 0x19 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4)), cpu->ax))); /* add word ss:[bp+-0x1E4], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x1F0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
// L_fn_29A05_000415:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x5)); /* mov word es:[bx], 0x5 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x67)); /* mov word es:[bx+0x2], 0x67 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xAA)); /* mov word es:[bx+0x8], 0xAA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x8)); /* add si, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x2)); /* mov word es:[bx+0x2], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6)))); /* add ax, word ss:[bp+-0x1E6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x4)); /* mov word es:[bx+0x2], 0x4 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6)))); /* add ax, word ss:[bp+-0x1E6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1C)); /* add ax, 0x1C */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_29A05_000549;                  /* jmp 0x0549 */
// L_fn_29A05_0004FA:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x68)); /* add ax, 0x68 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6))); /* mov ax, word ss:[bp+-0x1E6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_29A05_000549:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x3); /* cmp word ss:[bp+-0x4], 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_29A05_0004FA;   /* jl 0x04FA */
// L_fn_29A05_00054F:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1F0)); /* lea ax, word ss:[bp+-0x1F0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     run_dialog(cpu);                           /* call 10AE:1EED */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_29A05_000589;  /* jne 0x0589 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_29A05_000589;  /* jne 0x0589 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_29A05_0005B3;                  /* jmp 0x05B3 */
// L_fn_29A05_000589:;
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_29A05_0005B3;  /* jne 0x05B3 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x1)); /* mov word ds:[0x6FCD], 0x1 */
//     RECOMP_TICK(cpu);
//     goto L_fn_29A05_00054F;                  /* jmp 0x054F */
// L_fn_29A05_0005B3:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4C)); /* push word ds:[0xBF4C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4A)); /* push word ds:[0xBF4A] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF48)); /* push word ds:[0xBF48] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBF46)); /* push word ds:[0xBF46] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* push word ss:[bp+-0x1C] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void run_save_load_dialog(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29A05");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x304)); /* sub sp, 0x304 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    far_call(cpu, SEG_28FF, fn_0C4EE); /* call 0B29:125E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x705A);            /* mov ax, 0x705A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05E79); /* call 0000:5E79 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(bp16(cpu, 0x6)); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xBF3C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3C], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0xC1C);             /* mov dx, 0xC1C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_2EF2B); /* call 2EE1:011B */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBF4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF4C], dx */
    mem_write16(cpu, cpu->ds, 0xBF4A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF4A], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_2F498); /* call 2EE1:0688 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF44, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF44], dx */
    mem_write16(cpu, cpu->ds, 0xBF42, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF42], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x194);             /* mov dx, 0x194 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_2EF2B); /* call 2EE1:011B */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBF48, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF48], dx */
    mem_write16(cpu, cpu->ds, 0xBF46, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF46], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_2F498); /* call 2EE1:0688 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF40, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF40], dx */
    mem_write16(cpu, cpu->ds, 0xBF3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3E], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_2EF2B); /* call 2EE1:011B */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    set_bp16(cpu, -0x1A, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1A], dx */
    set_bp16(cpu, -0x1C, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1C], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_2F498); /* call 2EE1:0688 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF38, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF38], dx */
    mem_write16(cpu, cpu->ds, 0xBF36, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF36], ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF36)); /* push word ds:[0xBF36] */
    far_call(cpu, SEG_28FF, fn_05000); /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
    set_bp16(cpu, -0x12, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    set_bp16(cpu, -0x14, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(0x0)); /* mov word ds:[0xBF3A], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x0)); /* mov word ds:[0x6FCD], 0x0 */
    set_bp16(cpu, -0x26, (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x26], 0xFFFF */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_0CCD7); /* call 0C6A:0637 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7063);            /* mov ax, 0x7063 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_04158); /* call 0000:4158 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    /* Scan the save directory: each entry's name holds the slot number */
    for (;;) {
        flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
        RECOMP_TICK(cpu);
        if (cc_e(cpu))
            break;
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x21E)); /* lea ax, word ss:[bp+-0x21E] */
        set_bp16(cpu, -0x22, (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x22], ss */
        set_bp16(cpu, -0x24, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
        cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, -0x22)); /* push word ss:[bp+-0x22] */
        push16(cpu, bp16(cpu, -0x24)); /* push word ss:[bp+-0x24] */
        far_call(cpu, SEG_28FF, fn_05E0C); /* call 0000:5E0C */
        pop_args(cpu, 0x6); /* add sp, 0x6 */
        set_bp16(cpu, -0x1E, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1E], dx */
        set_bp16(cpu, -0x20, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
        { uint16_t _r = cpu->ax | bp16(cpu, -0x1E); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x1E] */
        if (!cc_e(cpu)) {
            { int _cf = cf(cpu); set_bp16(cpu, -0x20, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x20), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x20] */
            push16(cpu, bp16(cpu, -0x1E)); /* push word ss:[bp+-0x1E] */
            push16(cpu, bp16(cpu, -0x20)); /* push word ss:[bp+-0x20] */
            far_call(cpu, SEG_28FF, fn_033F2); /* call 0000:33F2 */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
            set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
            flags_cmp16(cpu, bp16(cpu, -0x4), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
            if (cc_ge(cpu))
                continue;
            cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x26)); /* cmp ax, word ss:[bp+-0x26] */
            if (!cc_le(cpu))
                set_bp16(cpu, -0x26, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
            push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
            push16(cpu, bp16(cpu, -0x22)); /* push word ss:[bp+-0x22] */
            push16(cpu, bp16(cpu, -0x24)); /* push word ss:[bp+-0x24] */
            push16(cpu, bp16(cpu, -0x12)); /* push word ss:[bp+-0x12] */
            push16(cpu, bp16(cpu, -0x14)); /* push word ss:[bp+-0x14] */
            far_call(cpu, SEG_28FF, fn_2994D); /* push cs / call near 0xFF48 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
            flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
            if (!cc_e(cpu))
                set_bp16(cpu, -0x14, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x14), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
        }
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_0418B); /* call 0000:418B */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    }
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_0CCD7); /* call 0C6A:0637 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
    set_bp16(cpu, -0x12, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    set_bp16(cpu, -0x14, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF40)); /* mov ax, word ds:[0xBF40] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3E)); /* mov dx, word ds:[0xBF3E] */
    set_bp16(cpu, -0x16, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    set_bp16(cpu, -0x18, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05000); /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    set_bp16(cpu, -0x4, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    for (;;) {
        cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF3A)); /* cmp ax, word ds:[0xBF3A] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        { uint16_t _o = bp16(cpu, -0x18); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
        cpu->ax = (uint16_t)(bp16(cpu, -0x12)); /* mov ax, word ss:[bp+-0x12] */
        cpu->dx = (uint16_t)(bp16(cpu, -0x14)); /* mov dx, word ss:[bp+-0x14] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
        mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
        set_bp16(cpu, -0x14, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x14), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
        set_bp16(cpu, -0x18, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x18), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
        { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, bp16(cpu, -0x4))); /* add bx, word ss:[bp+-0x4] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        set_bp16(cpu, -0x6, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
        flags_cmp16(cpu, bp16(cpu, -0x6), 0x64); /* cmp word ss:[bp+-0x6], 0x64 */
        if (!cc_ge(cpu)) {
            cpu->bx = (uint16_t)(bp16(cpu, -0x6)); /* mov bx, word ss:[bp+-0x6] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x1)); /* mov byte ss:[bx], 0x1 */
        }
        { int _cf = cf(cpu); set_bp16(cpu, -0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_ne(cpu)) {
        /* save mode */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x64); /* cmp word ds:[0xBF3A], 0x64 */
        if (!cc_ge(cpu)) {
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, bp16(cpu, -0x12)); /* push word ss:[bp+-0x12] */
            push16(cpu, bp16(cpu, -0x14)); /* push word ss:[bp+-0x14] */
            far_call(cpu, SEG_28FF, fn_05E79); /* call 0000:5E79 */
            pop_args(cpu, 0x8); /* add sp, 0x8 */
            { uint16_t _o = bp16(cpu, -0x18); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
            cpu->ax = (uint16_t)(bp16(cpu, -0x12)); /* mov ax, word ss:[bp+-0x12] */
            cpu->dx = (uint16_t)(bp16(cpu, -0x14)); /* mov dx, word ss:[bp+-0x14] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
            mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
            set_bp16(cpu, -0x18, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x18), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
            set_bp16(cpu, -0x4, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
            for (;;) {
                flags_cmp16(cpu, bp16(cpu, -0x4), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))
                    break;
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
                cpu->bx = (uint16_t)(bp16(cpu, -0x4)); /* mov bx, word ss:[bp+-0x4] */
                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_e(cpu))
                    break;
                { int _cf = cf(cpu); set_bp16(cpu, -0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
            }
            { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
            cpu->al = (uint8_t)(bp8(cpu, -0x4)); /* mov al, byte ss:[bp+-0x4] */
            mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
            { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3A)); /* mov ax, word ds:[0xBF3A] */
            { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
            mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF34], ax */
        } else {
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_13336); /* call 10AE:2856 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
        }
    } else {
        /* load mode */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x0); /* cmp word ds:[0xBF3A], 0x0 */
        if (cc_ne(cpu)) {
            mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(0x0)); /* mov word ds:[0xBF34], 0x0 */
        } else {
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = (uint16_t)(0xCA);              /* mov ax, 0xCA */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_13336); /* call 10AE:2856 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
    }
    { uint16_t _o = bp16(cpu, -0x18); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    far_call(cpu, SEG_28FF, fn_10F4A); /* call 10AE:046A */
    set_bp16(cpu, -0xC, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    set_bp16(cpu, -0xA, (uint16_t)(0x82)); /* mov word ss:[bp+-0xA], 0x82 */
    set_bp16(cpu, -0x8, (uint16_t)(0xFA)); /* mov word ss:[bp+-0x8], 0xFA */
    cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(SCREEN_CX);              /* mov dx, 0xA0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    set_bp16(cpu, -0x2, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(bp16(cpu, -0xA)); /* mov ax, word ss:[bp+-0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(SCREEN_CY);              /* mov dx, 0x64 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
    set_bp16(cpu, -0x1EA, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EA], ax */
    set_bp16(cpu, -0x1E8, (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x1E8], si */
    cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
    set_bp16(cpu, -0x1E6, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E6], ax */
    cpu->ax = (uint16_t)(bp16(cpu, -0xA)); /* mov ax, word ss:[bp+-0xA] */
    set_bp16(cpu, -0x1E4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E4], ax */
    set_bp16(cpu, -0x1F0, (uint16_t)(0x6)); /* mov word ss:[bp+-0x1F0], 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu))
    cpu->ax = (uint16_t)(0xCC);              /* mov ax, 0xCC */
    else
    cpu->ax = (uint16_t)(0xCD);              /* mov ax, 0xCD */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05E79); /* call 0000:5E79 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    set_bp16(cpu, -0x1EC, (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x1EC], ss */
    set_bp16(cpu, -0x1EE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EE], ax */
    set_bp16(cpu, -0x28, (uint16_t)(0x28FF)); /* mov word ss:[bp+-0x28], 0x28FF */
    set_bp16(cpu, -0x2A, (uint16_t)(0x55F)); /* mov word ss:[bp+-0x2A], 0x55F */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
    set_bp16(cpu, -0x4, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x1E2)); /* lea dx, word ss:[bp+-0x1E2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    set_bp16(cpu, -0xE, (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
    set_bp16(cpu, -0x10, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    { int _cf = cf(cpu); set_bp16(cpu, -0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    flags_cmp16(cpu, bp16(cpu, 0x6), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (!cc_e(cpu)) {
        { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
        mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x7)); /* mov word es:[bx], 0x7 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x66)); /* mov word es:[bx+0x2], 0x66 */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ss)); /* mov word es:[bx+0x14], ss */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x1EA)); /* mov ax, word ss:[bp+-0x1EA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
        cpu->ax = (uint16_t)(bp16(cpu, -0xC)); /* mov ax, word ss:[bp+-0xC] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x19)); /* mov word es:[bx+0xC], 0x19 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
        cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        set_bp16(cpu, -0x1E4, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x1E4), cpu->ax))); /* add word ss:[bp+-0x1E4], ax */
        { int _cf = cf(cpu); set_bp16(cpu, -0x1F0, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x1F0), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x1F0] */
        set_bp16(cpu, -0x10, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x10), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    }
    { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x5)); /* mov word es:[bx], 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x67)); /* mov word es:[bx+0x2], 0x67 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xAA)); /* mov word es:[bx+0x8], 0xAA */
    cpu->ax = (uint16_t)(bp16(cpu, -0x1EA)); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    far_call(cpu, SEG_28FF, fn_10F4A); /* call 10AE:046A */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x8)); /* add si, 0x8 */
    set_bp16(cpu, -0x10, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x10), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x2)); /* mov word es:[bx+0x2], 0x2 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(bp16(cpu, -0x1EA)); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x1E6))); /* add ax, word ss:[bp+-0x1E6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    set_bp16(cpu, -0x10, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x10), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x4)); /* mov word es:[bx+0x2], 0x4 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(bp16(cpu, -0x1EA)); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x1E6))); /* add ax, word ss:[bp+-0x1E6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1C)); /* add ax, 0x1C */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    set_bp16(cpu, -0x4, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, -0x4), 0x3); /* cmp word ss:[bp+-0x4], 0x3 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        set_bp16(cpu, -0x10, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x10), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
        { uint16_t _o = bp16(cpu, -0x10); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
        mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
        cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x68)); /* add ax, 0x68 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x1E6)); /* mov ax, word ss:[bp+-0x1E6] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x1EA)); /* mov ax, word ss:[bp+-0x1EA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
        cpu->ax = (uint16_t)(bp16(cpu, -0xC)); /* mov ax, word ss:[bp+-0xC] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
        { int _cf = cf(cpu); set_bp16(cpu, -0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x4), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    }
    /* dialog loop */
    for (;;) {
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1F0)); /* lea ax, word ss:[bp+-0x1F0] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, run_dialog); /* call 10AE:1EED */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
        { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
        if (cc_e(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
            if (cc_e(cpu)) {
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
                pop_args(cpu, 0x2); /* add sp, 0x2 */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_13336); /* call 10AE:2856 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                break;
            }
        }
        flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
        if (!cc_ne(cpu)) {
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_13336); /* call 10AE:2856 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x1)); /* mov word ds:[0x6FCD], 0x1 */
            RECOMP_TICK(cpu);
            continue;
        }
        break;
    }
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4C)); /* push word ds:[0xBF4C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4A)); /* push word ds:[0xBF4A] */
    far_call(cpu, SEG_28FF, fn_2F28C); /* call 2EE1:047C */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF48)); /* push word ds:[0xBF48] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF46)); /* push word ds:[0xBF46] */
    far_call(cpu, SEG_28FF, fn_2F28C); /* call 2EE1:047C */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    push16(cpu, bp16(cpu, -0x1A)); /* push word ss:[bp+-0x1A] */
    push16(cpu, bp16(cpu, -0x1C)); /* push word ss:[bp+-0x1C] */
    far_call(cpu, SEG_28FF, fn_2F28C); /* call 2EE1:047C */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_29A05(CPU *cpu) { run_save_load_dialog(cpu); }
