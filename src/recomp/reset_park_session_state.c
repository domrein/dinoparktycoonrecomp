/*
 * reset_park_session_state.c - cleaned body of fn_290BC (linear 0x290BC).
 *
 * Far. Entry 28FF:00CC (linear 0x290BC). No arguments, no frame (only SI
 * is saved). Resets a large set of DGROUP globals and tables:
 *
 * - zeroes a list of words (0x6FB4, 0x6FB2, 0xBF63, ...);
 * - clears 22 tables with fn_05000 (memset(far ds:off, 0, len); the list
 *   is the CLEARS table below, in the lift's order);
 * - copies the dword at +4 of the record that the far pointer ds:[0xBFC7]
 *   points to into the four dword slots at ds:0xBFCB + 4*i;
 * - byte ds:[0xBB37] = 1; the dword at +0 of that record goes to
 *   0xBFBB, 0x5C3A, 0xBAD4 and 0x6FB8;
 * - for i < ds:[0x444C] (signed), the 20-byte record at ds:0x438E + 20*i
 *   gets 0xFFFE, 0, 0xFFFF, 0, 0 in its first five words (IMUL index);
 * - fn_04FB8(far ds:0xB91C, far ds:0x4384, 0xC8): a 200-byte block copy;
 * - more words and bytes set to 0 or 0xFFFF, memset(ds:0xBB24, 1, 0x14),
 *   a far call to fn_0C596, then the rest of the words.
 *
 * Exit: AX = 0xFFFF; BX, CX, DX, ES as fn_0C596 left them; flags from
 * add sp, 8 after the last memset, then the three xor ax, ax that follow.
 * SI popped.
 *
 * Widescreen: the survey's 0xC8 hit here is the length of the fn_04FB8
 * copy (200 bytes), not a screen height. No screen constant.
 *
 * The name reset_park_session_state is inferred from behavior (no symbols or debug info).
 * fn_290BC is a one-line shim.
 *
 * src/recomp/fn_290BC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "economy.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_290BC(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_290BC");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_290BC_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_290BC_00000C:;
//     mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
//     mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF61], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFA], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFC, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFC], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFE], ax */
//     mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDB], ax */
//     mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDD], ax */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_290BC_000226;                  /* jmp 0x0226 */
// L_fn_290BC_00020B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4033], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4035], dx */
//     { extern void economy_note_ticket(unsigned cents);
//       if (cpu->si == 0) economy_note_ticket(cpu->dx); }
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_290BC_000226:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_290BC_00020B;   /* jl 0x020B */
//     mem_write8(cpu, cpu->ds, 0xBB37, (uint8_t)(0x1)); /* mov byte ds:[0xBB37], 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBD], ax */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFBB], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
//     mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
//     mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(0x0)); /* mov word ds:[0x6FBE], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(0x0)); /* mov word ds:[0x6FBC], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_290BC_0002B3;                  /* jmp 0x02B3 */
// L_fn_290BC_000267:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(0xFFFE)); /* mov word ds:[bx+0x438E], 0xFFFE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390), (uint16_t)(0x0)); /* mov word ds:[bx+0x4390], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392), (uint16_t)(0xFFFF)); /* mov word ds:[bx+0x4392], 0xFFFF */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394), (uint16_t)(0x0)); /* mov word ds:[bx+0x4394], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396), (uint16_t)(0x0)); /* mov word ds:[bx+0x4396], 0x0 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_290BC_0002B3:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_290BC_000267;   /* jl 0x0267 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
//     mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0x6FC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FC6], ax */
//     mem_write16(cpu, cpu->ds, 0x6FC4, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FC4], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
//     mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
//     mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
//     mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(0x0)); /* mov byte ds:[0xBFBA], 0x0 */
//     mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
//     mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFB7, (uint16_t)(0x0)); /* mov word ds:[0xBFB7], 0x0 */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D17], ax */
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C60], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
//     mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF97], ax */
//     mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9B], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9D], ax */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(0x0)); /* mov word ds:[0xBF24], 0x0 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(cpu->ax)); /* mov word ds:[0x6864], ax */
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(cpu->ax)); /* mov word ds:[0x6860], ax */
//     mem_write16(cpu, cpu->ds, 0x6862, (uint16_t)(cpu->ax)); /* mov word ds:[0x6862], ax */
//     mem_write16(cpu, cpu->ds, 0x5EE1, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EE1], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x685C, (uint16_t)(0x0)); /* mov word ds:[0x685C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(0xFFFF)); /* mov word ds:[0x5852], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(0x0)); /* mov word ds:[0x5856], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(0x0)); /* mov word ds:[0x5854], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0xFFFF)); /* mov word ds:[0x5858], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

static void set_dg(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }
static void set_dg_list(CPU *cpu, const uint16_t *offs, int n, uint16_t v)
{
    for (int i = 0; i < n; i++)
        set_dg(cpu, offs[i], v);
}

/* fn_05000(far ds:off, val, len): memset, called as the lift does. */
static void memset_dg(CPU *cpu, uint16_t off, uint16_t val, uint16_t len)
{
    cpu->ax = len;
    push16(cpu, cpu->ax);
    cpu->ax = val;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = off;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_28FF);
    push16(cpu, 0xFFFF);
    fn_05000(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);
}

/* Tables cleared to 0, in the lift's order: { offset, length }. */
static const uint16_t CLEARS[][2] = {
    { 0x6F94, 0x12 }, { 0x6FA6, 0x08 }, { 0x6F88, 0x0C }, { 0xCBF3, 0xF0 },
    { 0xCB03, 0xF0 }, { 0xBFE3, 0x28 }, { 0xC00B, 0x30 }, { 0xCA13, 0x78 },
    { 0xC99B, 0x78 }, { 0xCA8B, 0x78 }, { 0xC8AB, 0xF0 }, { 0xC7BB, 0xF0 },
    { 0xC6CB, 0xF0 }, { 0xC5DB, 0xF0 }, { 0xC3FB, 0xF0 }, { 0xC30B, 0xF0 },
    { 0xC21B, 0xF0 }, { 0xC12B, 0xF0 }, { 0xC03B, 0xF0 }, { 0xC4EB, 0xF0 },
    { 0x689D, 0x08 }, { 0xBF4E, 0x08 },
};

static const uint16_t ZERO_WORDS_1[] = { 0xBF63, 0xBF61, 0xCCFA, 0xCCFC, 0xCCFE, 0x6FB0,
    0xBFDB, 0xBFDD, 0xBFE1, 0xBFDF, 0x6FCB, 0x6FC9 };
static const uint16_t MINUS1_WORDS_2[] = { 0x6864, 0x6860, 0x6862, 0x5EE1 };

void reset_park_session_state(CPU *cpu)
{
    uint16_t far_off, far_seg;

    cpu->cs = SEG_28FF;
    RECOMP_ENTER("reset_park_session_state");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_28FF);

    set_dg(cpu, 0x6FB4, 0);
    set_dg(cpu, 0x6FB2, 0);
    cpu->ax = 0;
    set_dg_list(cpu, ZERO_WORDS_1, (int)(sizeof ZERO_WORDS_1 / sizeof ZERO_WORDS_1[0]), 0);
    for (unsigned i = 0; i < sizeof CLEARS / sizeof CLEARS[0]; i++)
        memset_dg(cpu, CLEARS[i][0], 0, CLEARS[i][1]);

    /* Four copies of the dword at +4 of the record at far ds:[0xBFC7]. */
    for (cpu->si = 0; (int16_t)cpu->si < 4; cpu->si++) {
        far_off = mem_read16(cpu, cpu->ds, 0xBFC7);
        far_seg = mem_read16(cpu, cpu->ds, 0xBFC9);
        cpu->bx = far_off;
        cpu->es = far_seg;
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 6));
        cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4));
        cpu->cl = 2;
        cpu->bx = (uint16_t)(cpu->si << 2);
        set_dg(cpu, (uint16_t)(cpu->bx + 0xBFCD), cpu->ax);
        set_dg(cpu, (uint16_t)(cpu->bx + 0xBFCB), cpu->dx);
        /* Host hook kept from the lifted code (economy.c): the first
         * copy reports the low word to the economy tracker. */
        if (cpu->si == 0)
            economy_note_ticket(cpu->dx);
        RECOMP_TICK(cpu);
    }

    mem_write8(cpu, cpu->ds, 0xBB37, 1);
    cpu->bx = mem_read16(cpu, cpu->ds, 0xBFC7);
    cpu->es = mem_read16(cpu, cpu->ds, 0xBFC9);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    cpu->dx = mem_read16(cpu, cpu->es, cpu->bx);
    set_dg(cpu, 0xBFBD, cpu->ax); set_dg(cpu, 0xBFBB, cpu->dx);
    set_dg(cpu, 0x5C3C, cpu->ax); set_dg(cpu, 0x5C3A, cpu->dx);
    set_dg(cpu, 0xBAD6, cpu->ax); set_dg(cpu, 0xBAD4, cpu->dx);
    set_dg(cpu, 0x6FBA, cpu->ax); set_dg(cpu, 0x6FB8, cpu->dx);
    set_dg(cpu, 0x6FBE, 0);
    set_dg(cpu, 0x6FBC, 0);

    /* Reset the 20-byte records at ds:0x438E, ds:[0x444C] of them. */
    for (cpu->si = 0; (int16_t)cpu->si < (int16_t)mem_read16(cpu, cpu->ds, 0x444C); cpu->si++) {
        static const uint16_t init[5] = { 0xFFFE, 0, 0xFFFF, 0, 0 };
        for (int k = 0; k < 5; k++) {
            int32_t p = (int32_t)(int16_t)cpu->si * 0x14;
            cpu->ax = (uint16_t)p;
            cpu->dx = (uint16_t)((uint32_t)p >> 16);
            cpu->bx = cpu->ax;
            set_dg(cpu, (uint16_t)(cpu->bx + 0x438E + 2 * k), init[k]);
        }
        RECOMP_TICK(cpu);
    }

    /* fn_04FB8(far ds:0xB91C, far ds:0x4384, 0xC8): copy 200 bytes. */
    cpu->ax = 0xC8;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x4384;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0xB91C;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_28FF);
    push16(cpu, 0xFFFF);
    fn_04FB8(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);

    cpu->ax = 0xFFFF;
    set_dg(cpu, 0xBA96, cpu->ax);
    set_dg(cpu, 0x6FAE, cpu->ax);
    set_dg(cpu, 0x6FC2, 0);
    set_dg(cpu, 0x6FC0, 0);
    set_dg(cpu, 0x6FB6, 0);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x5C3C);
    cpu->dx = mem_read16(cpu, cpu->ds, 0x5C3A);
    set_dg(cpu, 0x6FC6, cpu->ax);
    set_dg(cpu, 0x6FC4, cpu->dx);
    cpu->ax = 0;
    set_dg(cpu, 0xBFBF, 0);
    set_dg(cpu, 0xBFC3, 0);
    set_dg(cpu, 0xBFC5, 0);
    mem_write8(cpu, cpu->ds, 0xBFBA, 0);
    { extern void tutorial_on_new_game(void); tutorial_on_new_game(); }
    mem_write8(cpu, cpu->ds, 0xBFB9, 0);
    mem_write8(cpu, cpu->ds, 0xBF5C, 0);
    set_dg(cpu, 0xBF5A, 0);
    set_dg(cpu, 0xBFB7, 0);
    memset_dg(cpu, 0xBB24, 1, 0x14);

    cpu->ax = 0;
    flags_logic16(cpu, 0);                      /* xor ax, ax */
    set_dg(cpu, 0x3D17, 0);
    set_dg(cpu, 0x3C60, 0);
    flags_logic16(cpu, 0);                      /* xor ax, ax */
    set_dg(cpu, 0x4530, 0);
    set_dg(cpu, 0x6870, 0);
    set_dg(cpu, 0xBF9F, 0);
    push16(cpu, SEG_28FF);
    push16(cpu, 0xFFFF);
    fn_0C596(cpu);

    cpu->ax = 0;
    flags_logic16(cpu, 0);                      /* xor ax, ax */
    set_dg(cpu, 0xBF97, 0);
    set_dg(cpu, 0xBF99, 0);
    set_dg(cpu, 0xBF9B, 0);
    set_dg(cpu, 0xBF9D, 0);
    set_dg(cpu, 0x6BFE, 0xFFFF);
    set_dg(cpu, 0xBF24, 0);
    cpu->ax = 0xFFFF;
    set_dg_list(cpu, MINUS1_WORDS_2, 4, 0xFFFF);
    set_dg(cpu, 0x685C, 0);
    set_dg(cpu, 0x5852, 0xFFFF);
    set_dg(cpu, 0x5856, 0);
    set_dg(cpu, 0x5854, 0);
    set_dg(cpu, 0x5858, 0xFFFF);
    set_dg(cpu, 0x585C, 0);
    set_dg(cpu, 0x585A, 0);

    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_290BC(CPU *cpu) { reset_park_session_state(cpu); }
