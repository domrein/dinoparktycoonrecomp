/*
 * dialog_event_handler.c - cleaned body of fn_1280E (linear 0x1280E).
 *
 * Far, entry 10AE:1D2E. 2 word arguments: (id, message) at ss:[bp+0x6]
 * and ss:[bp+0x8]. DI = id. Locals: [bp-0x4..-0x2] control record far
 * pointer, [bp-0x8..-0x6] parameter pair. run_dialog (dialog.c) stores
 * this function's far pointer at ds:[0x97EB].
 *
 * - message == 3 and id == 0x41A: fn_08AB8(ds:[0xA2D2..0xA2D4]).
 * - pending control ds:[0x42C8] != 0xFFFF: record =
 *   find_dialog_control(pending); if record[+0] == 7,
 *   send_control_message(pending, 3, 0, 0); ds:[0x42C8] = 0xFFFF.
 * - if id != 0 and message != 0: record = find_dialog_control(id); params
 *   = 0:0 if record[+0] == 7, else (mouse x ds:[0x7BBA] sign-extended,
 *   mouse y ds:[0x7BBC]) combined as the lift does (pushed y, xor dx,
 *   pushed x, cwd, pop bx, or bx ax, pop ax, or ax dx); then
 *   send_control_message(id, message, params) and restore_cursor()
 *   (fn_06A12).
 * - otherwise keyboard: DG_SCAN ds:[0x9AB3] == 0: nothing.
 *   1 (Escape): dispatch_dialog_callback(4, 3, 0, 0), set_dialog_result(4).
 *   0x1C (Enter): SI = first record (stride 0x16 from DG_DIALOG) whose
 *   word +0xE == 6, scanning SI = 0 .. count-1 (count = DG_DIALOG[0]);
 *   if none, the first whose word +0xE == 1; if still none, nothing.
 *   Else dispatch_dialog_callback(record[+0x10], 3, 0, 0) and
 *   set_dialog_result(record[+0x10]). (The lift has a second, unreachable
 *   jump to the exit right after the first.)
 *   other keys: dispatch_dialog_callback(0xFFFF, 0x3E, DG_SCAN sign-extended).
 * Returns AX = 0.
 *
 * The name dialog_event_handler is inferred from behavior (no symbols or
 * debug info). fn_1280E is a one-line shim.
 *
 * src/recomp/fn_1280E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1280E(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1280E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1280E_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1280E_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1280E_000032;  /* jne 0x0032 */
//     flags_cmp16(cpu, cpu->di, 0x41A);        /* cmp di, 0x41A */
//     if (cc_ne(cpu)) goto L_fn_1280E_000032;  /* jne 0x0032 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D4)); /* push word ds:[0xA2D4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D2)); /* push word ds:[0xA2D2] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1280E_000032:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42C8), 0xFFFF); /* cmp word ds:[0x42C8], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1280E_000073;   /* je 0x0073 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x42C8)); /* push word ds:[0x42C8] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1277C(cpu);                           /* call 0xFF6E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_1280E_000057;   /* je 0x0057 */
//     goto L_fn_1280E_00006D;                  /* jmp 0x006D */
// L_fn_1280E_000057:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x42C8)); /* push word ds:[0x42C8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x0DAC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1280E_00006D:;
//     mem_write16(cpu, cpu->ds, 0x42C8, (uint16_t)(0xFFFF)); /* mov word ds:[0x42C8], 0xFFFF */
// L_fn_1280E_000073:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_1280E_0000D1;   /* je 0x00D1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1280E_0000D1;   /* je 0x00D1 */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1277C(cpu);                           /* call 0xFF6E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x7); /* cmp word es:[bx], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_1280E_0000A0;  /* jne 0x00A0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     goto L_fn_1280E_0000B7;                  /* jmp 0x00B7 */
// L_fn_1280E_0000A0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
// L_fn_1280E_0000B7:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x0DAC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
// L_fn_1280E_0000D1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x0); /* cmp word ds:[0x9AB3], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1280E_0000DB;  /* jne 0x00DB */
//     goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
// L_fn_1280E_0000DB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1280E_0000E6;  /* jne 0x00E6 */
//     goto L_fn_1280E_00017F;                  /* jmp 0x017F */
// L_fn_1280E_0000E6:;
//     flags_cmp16(cpu, cpu->ax, 0x1C);         /* cmp ax, 0x1C */
//     if (cc_e(cpu)) goto L_fn_1280E_0000EE;   /* je 0x00EE */
//     goto L_fn_1280E_0001A2;                  /* jmp 0x01A2 */
// L_fn_1280E_0000EE:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1280E_000107;                  /* jmp 0x0107 */
// L_fn_1280E_0000F2:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x6); /* cmp word es:[bx+0xE], 0x6 */
//     if (cc_e(cpu)) goto L_fn_1280E_000110;   /* je 0x0110 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1280E_000107:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1280E_0000F2;   /* jg 0x00F2 */
// L_fn_1280E_000110:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
//     if (cc_ne(cpu)) goto L_fn_1280E_00013B;  /* jne 0x013B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1280E_000132;                  /* jmp 0x0132 */
// L_fn_1280E_00011D:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x1); /* cmp word es:[bx+0xE], 0x1 */
//     if (cc_e(cpu)) goto L_fn_1280E_00013B;   /* je 0x013B */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1280E_000132:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1280E_00011D;   /* jg 0x011D */
// L_fn_1280E_00013B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
//     if (cc_e(cpu)) goto L_fn_1280E_0001B7;   /* je 0x01B7 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0xFFAD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13622(cpu);                           /* call 0x0E14 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
//     goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
// L_fn_1280E_00017F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0xFFAD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13622(cpu);                           /* call 0x0E14 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
// L_fn_1280E_0001A2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0xFFAD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1280E_0001B7:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1280E. */
void dialog_event_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("dialog_event_handler");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (bp16(cpu, 0x6)); /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_10AE);
    flags_cmp16(cpu, bp16(cpu, 0x8), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_ne(cpu)) goto L_fn_1280E_000032;  /* jne 0x0032 */
    flags_cmp16(cpu, cpu->di, 0x41A);        /* cmp di, 0x41A */
    if (cc_ne(cpu)) goto L_fn_1280E_000032;  /* jne 0x0032 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D4)); /* push word ds:[0xA2D4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D2)); /* push word ds:[0xA2D2] */
    far_call(cpu, SEG_10AE, fn_08AB8);
    pop_args(cpu, 0x4);
L_fn_1280E_000032:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42C8), 0xFFFF); /* cmp word ds:[0x42C8], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1280E_000073;   /* je 0x0073 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x42C8)); /* push word ds:[0x42C8] */
    far_call(cpu, SEG_10AE, fn_1277C);
    pop_args(cpu, 0x2);
    set_bp16(cpu, -0x2, cpu->dx); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = bp16(cpu, -0x4); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_1280E_000057;   /* je 0x0057 */
    goto L_fn_1280E_00006D;                  /* jmp 0x006D */
L_fn_1280E_000057:;
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = 0x3;               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x42C8)); /* push word ds:[0x42C8] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_10AE, fn_135BA);
    pop_args(cpu, 0x8);
L_fn_1280E_00006D:;
    mem_write16(cpu, cpu->ds, 0x42C8, (uint16_t)(0xFFFF)); /* mov word ds:[0x42C8], 0xFFFF */
L_fn_1280E_000073:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_1280E_0000D1;   /* je 0x00D1 */
    flags_cmp16(cpu, bp16(cpu, 0x8), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_1280E_0000D1;   /* je 0x00D1 */
    push16(cpu, cpu->di);                    /* push di */
    far_call(cpu, SEG_10AE, fn_1277C);
    pop_args(cpu, 0x2);
    set_bp16(cpu, -0x2, cpu->dx); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = bp16(cpu, -0x4); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x7); /* cmp word es:[bx], 0x7 */
    if (cc_ne(cpu)) goto L_fn_1280E_0000A0;  /* jne 0x00A0 */
    set_bp16(cpu, -0x6, 0x0); /* mov word ss:[bp+-0x6], 0x0 */
    set_bp16(cpu, -0x8, 0x0); /* mov word ss:[bp+-0x8], 0x0 */
    goto L_fn_1280E_0000B7;                  /* jmp 0x00B7 */
L_fn_1280E_0000A0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    set_bp16(cpu, -0x6, cpu->ax); /* mov word ss:[bp+-0x6], ax */
    set_bp16(cpu, -0x8, cpu->bx); /* mov word ss:[bp+-0x8], bx */
L_fn_1280E_0000B7:;
    push16(cpu, bp16(cpu, -0x6)); /* push word ss:[bp+-0x6] */
    push16(cpu, bp16(cpu, -0x8)); /* push word ss:[bp+-0x8] */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    far_call(cpu, SEG_10AE, fn_135BA);
    pop_args(cpu, 0x8);
    far_call(cpu, SEG_10AE, fn_06A12);
    goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
L_fn_1280E_0000D1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x0); /* cmp word ds:[0x9AB3], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1280E_0000DB;  /* jne 0x00DB */
    goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
L_fn_1280E_0000DB:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_1280E_0000E6;  /* jne 0x00E6 */
    goto L_fn_1280E_00017F;                  /* jmp 0x017F */
L_fn_1280E_0000E6:;
    flags_cmp16(cpu, cpu->ax, 0x1C);         /* cmp ax, 0x1C */
    if (cc_e(cpu)) goto L_fn_1280E_0000EE;   /* je 0x00EE */
    goto L_fn_1280E_0001A2;                  /* jmp 0x01A2 */
L_fn_1280E_0000EE:;
    cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    goto L_fn_1280E_000107;                  /* jmp 0x0107 */
L_fn_1280E_0000F2:;
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->dx = 0x16;              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x6); /* cmp word es:[bx+0xE], 0x6 */
    if (cc_e(cpu)) goto L_fn_1280E_000110;   /* je 0x0110 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1280E_000107:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_1280E_0000F2;   /* jg 0x00F2 */
L_fn_1280E_000110:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
    if (cc_ne(cpu)) goto L_fn_1280E_00013B;  /* jne 0x013B */
    cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    goto L_fn_1280E_000132;                  /* jmp 0x0132 */
L_fn_1280E_00011D:;
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->dx = 0x16;              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x1); /* cmp word es:[bx+0xE], 0x1 */
    if (cc_e(cpu)) goto L_fn_1280E_00013B;   /* je 0x013B */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1280E_000132:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_1280E_00011D;   /* jg 0x011D */
L_fn_1280E_00013B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
    if (cc_e(cpu)) goto L_fn_1280E_0001B7;   /* je 0x01B7 */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = 0x3;               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->dx = 0x16;              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
    far_call(cpu, SEG_10AE, fn_127BB);
    pop_args(cpu, 0x8);
    cpu->ax = cpu->si;           /* mov ax, si */
    cpu->dx = 0x16;              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2D6); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2D6 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2D6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_10AE, fn_13622);
    pop_args(cpu, 0x2);
    goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
    goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
L_fn_1280E_00017F:;
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = 0x3;               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x4;               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_127BB);
    pop_args(cpu, 0x8);
    cpu->ax = 0x4;               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    far_call(cpu, SEG_10AE, fn_13622);
    pop_args(cpu, 0x2);
    goto L_fn_1280E_0001B7;                  /* jmp 0x01B7 */
L_fn_1280E_0001A2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x3E;              /* mov ax, 0x3E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0xFFFF;            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_127BB);
    pop_args(cpu, 0x8);
L_fn_1280E_0001B7:;
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = pop16(cpu);        /* pop si */
    cpu->sp = cpu->bp;           /* mov sp, bp */
    cpu->bp = pop16(cpu);        /* pop bp */
    far_return(cpu);
}

/* 0x1280E: address shim for existing call sites. */
void fn_1280E(CPU *cpu) { dialog_event_handler(cpu); }
