/*
 * game_startup.c - cleaned body of fn_0C6A6 (linear 0x0C6A6).
 *
 * Far, entry 0C6A:0006. Arguments: argc ss:[bp+6] (DI) and the far
 * argv pointer ss:[bp+8]:[bp+0xA]. Frame of 0xB4 bytes. SI and DI are
 * saved. Stack check. Called from the C runtime start (recomp_000.c).
 *
 * The game's startup, which ends by running the game and exiting:
 *   [bp-5] = 1 (read dino.cfg). Drive fn_01699(): if <= 1 (signed; A: or
 *     B:), print "This program must be installed on a hard drive" and
 *     exit(0); else byte ds:[0x3DE7] = 0.
 *   free memory fn_023A1() + 0x00040B28 -> [bp-0x1E]; if it is below
 *     0x00083590 (32-bit signed/unsigned compare), print "You need %ld
 *     more bytes free to play." and exit(0).
 *   [bp-0x22] = 0x0008C000; fn_028B0(0x12B2, 0xD88);
 *   getcwd fn_04CB2(ds:0x9A0A, 0x50); strcat "\\";
 *   split argv[0] (fn_04266); build ds:0x99BA from its drive and
 *     directory (fn_0423B); strcpy ds:0x996A = ds:0x99BA;
 *     check_save_path(1); split ds:0x99BA; build ds:0xCD10 with
 *     "product.pf"; fn_2E79A(0x14A, 1, ds:0x9806).
 *   ds:[0x3C4A] = video adapter fn_1B55B(); unless it is 3 or 4, print
 *     "This program can only run on an MCGA or VGA system" and exit(0).
 *   for i = 1 .. argc-1 (signed): argv[i]
 *     length 1: letter = toupper(argv[i][0]) - 'M'; if 0..9 (unsigned),
 *       jump table cs:0x578: M -> ds:[0x3C4A] = 3; R -> [bp-5] = 0;
 *       S -> word ds:[0x3DFA] = 1; V -> ds:[0x3C4A] = 4; others ignored.
 *     otherwise: strcpy ds:0x996A = argv[i]; uppercase (fn_06115); unless
 *       it ends in '\\' or is "X:", strcat "\\"; unless it is "X:",
 *       chdir: on failure print "Invalid path '%s'" and exit(0), else
 *       getcwd into ds:0x996A; check_save_path(2): if 0, print
 *       "Invalid path '%s'" and exit(0).
 *   strcpy [bp-0xB4] = get_path_buffer(2); strcat "dino.cfg".
 *   if [bp-5] != 0: [bp-5] = (fn_033BB(path, 0) == 0).
 *   if [bp-5] == 0: strcpy [bp-0xB4] = ds:0x99BA; strcat "config.exe";
 *     fn_03211(path).
 *   fn_034EB();
 *   strcpy [bp-0xB4] = get_path_buffer(2); strcat "dino.cfg";
 *   [bp-5] = (fn_033BB(path, 0) == 0); if 0: print "Unable to create
 *     configuration file '%s'." and exit(1).
 *   file = fopen(path, "rb"); read 0x15 bytes into ds:0x8E7C, drop the
 *     last char; ds:[0x3DEC] = ds:[0x3DEB] = (strcmp with "NONE" != 0);
 *     read 0x15 bytes into ds:0x8E68, drop the last char; ds:[0x3DED] =
 *     ds:[0x3DEA] = (strcmp with "NONE" != 0); fclose.
 *   check_save_path(1); fn_01B3C(fn_01D09(0, 0)).
 *   if fn_0D825() != 0: clear ds:[0x3DEC], ds:[0x3DED], ds:[0x3DEB],
 *     ds:[0x3DEA]. If word ds:[0x3DFA] != 0: clear ds:[0x3DEB], ds:[0x3DEA].
 *   fade_out_palette; fn_2E634 (swap file).
 *   if ds:[0x3DEC] != 0 and [bp-0x1E] < [bp-0x22] (32-bit): ds:[0x3DEC] =
 *     0, ds:[0x3DEB] = 1.
 *   init_graphics_driver; run_game_state_machine; fn_08A72;
 *     exit_with_farewell.
 *
 * The near calls within segment 0C6A (check_save_path, get_path_buffer,
 * fn_0D825, run_game_state_machine, exit_with_farewell) are push cs /
 * call near (written with near_call after the push cs). The lifted body
 * runs on past its retf into the jump table cs:0x578 decoded as
 * instructions and the next function. The tail cannot run from this
 * entry and is kept verbatim, as is the unreachable duplicate
 * "jmp 0x031E" after the V case (not represented).
 *
 * The name game_startup is inferred from behavior. fn_0C6A6 is a
 * one-line shim.
 *
 * src/recomp/fn_0C6A6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C6A6(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0C6A6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xB4)); /* sub sp, 0xB4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C6A6_000017;   /* ja 0x0017 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C6A6_000017:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x5], 0x1 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01699(cpu);                           /* call 0000:1699 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x6], al */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp byte ss:[bp+-0x6], 0x1 */
//     if (cc_le(cpu)) goto L_fn_0C6A6_000030;  /* jle 0x0030 */
//     mem_write8(cpu, cpu->ds, 0x3DE7, (uint8_t)(0x0)); /* mov byte ds:[0x3DE7], 0x0 */
//     goto L_fn_0C6A6_000048;                  /* jmp 0x0048 */
// L_fn_0C6A6_000030:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E03);            /* mov ax, 0x3E03 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0C6A6_000048:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_023A1(cpu);                           /* call 0000:23A1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB28)); /* add ax, 0xB28 */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x4, 16)); /* adc dx, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1C], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(0x8)); /* mov word ss:[bp+-0x20], 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(0x3590)); /* mov word ss:[bp+-0x22], 0x3590 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov dx, word ss:[bp+-0x1E] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* cmp ax, word ss:[bp+-0x20] */
//     if (cc_g(cpu)) goto L_fn_0C6A6_00009B;   /* jg 0x009B */
//     if (cc_l(cpu)) goto L_fn_0C6A6_000075;   /* jl 0x0075 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* cmp dx, word ss:[bp+-0x22] */
//     if (cc_ae(cpu)) goto L_fn_0C6A6_00009B;  /* jae 0x009B */
// L_fn_0C6A6_000075:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov ax, word ss:[bp+-0x20] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* mov dx, word ss:[bp+-0x22] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)))); /* sub dx, word ss:[bp+-0x1E] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), 16)); /* sbb ax, word ss:[bp+-0x1C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E35);            /* mov ax, 0x3E35 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0C6A6_00009B:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(0x8)); /* mov word ss:[bp+-0x20], 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(0xC000)); /* mov word ss:[bp+-0x22], 0xC000 */
//     cpu->ax = (uint16_t)(0xD88);             /* mov ax, 0xD88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x12B2);            /* mov ax, 0x12B2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_028B0(cpu);                           /* call 0000:28B0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9A0A);            /* mov ax, 0x9A0A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04CB2(cpu);                           /* call 0000:4CB2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E5C);            /* mov ax, 0x3E5C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9A0A);            /* mov ax, 0x9A0A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04266(cpu);                           /* call 0000:4266 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0423B(cpu);                           /* call 0000:423B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CCD7(cpu);                           /* call 0x0631 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04266(cpu);                           /* call 0000:4266 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E5E);            /* mov ax, 0x3E5E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0423B(cpu);                           /* call 0000:423B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9806);            /* mov ax, 0x9806 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x14A);             /* mov dx, 0x14A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2E79A(cpu);                           /* call 2E79:000A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1B55B(cpu);                           /* call 1B51:004B */
//     mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C4A], al */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0001C4;   /* je 0x01C4 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0001C4;   /* je 0x01C4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E69);            /* mov ax, 0x3E69 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0C6A6_0001C4:;
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_0C6A6_00031F;                  /* jmp 0x031F */
// L_fn_0C6A6_0001CA:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0C6A6_00023B;  /* jne 0x023B */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D61(cpu);                           /* call 0000:1D61 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x4D)); /* sub ax, 0x4D */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, cpu->bx, 0x9);          /* cmp bx, 0x9 */
//     if (cc_be(cpu)) goto L_fn_0C6A6_000211;  /* jbe 0x0211 */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
// L_fn_0C6A6_000211:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_0C6A, (uint16_t)(cpu->bx + 0x578)); /* jmp word cs:[bx+0x578] */
//       switch (_t) {
//         case 0x022E: goto L_fn_0C6A6_000228;
//         case 0x0324: goto L_fn_0C6A6_00031E;
//         case 0x021E: goto L_fn_0C6A6_000218;
//         case 0x0225: goto L_fn_0C6A6_00021F;
//         case 0x0236: goto L_fn_0C6A6_000230;
//         default: recomp_dispatch(cpu, SEG_0C6A, _t); return;
//       } }
// L_fn_0C6A6_000218:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x5], 0x0 */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
// L_fn_0C6A6_00021F:;
//     mem_write16(cpu, cpu->ds, 0x3DFA, (uint16_t)(0x1)); /* mov word ds:[0x3DFA], 0x1 */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
// L_fn_0C6A6_000228:;
//     mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(0x3)); /* mov byte ds:[0x3C4A], 0x3 */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
// L_fn_0C6A6_000230:;
//     mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(0x4)); /* mov byte ds:[0x3C4A], 0x4 */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
//     goto L_fn_0C6A6_00031E;                  /* jmp 0x031E */
// L_fn_0C6A6_00023B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06115(cpu);                           /* call 0000:6115 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6696)), 0x5C); /* cmp byte ds:[bx+-0x6696], 0x5C */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0002A9;   /* je 0x02A9 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0C6A6_000297;  /* jne 0x0297 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x996B), 0x3A); /* cmp byte ds:[0x996B], 0x3A */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0002A9;   /* je 0x02A9 */
// L_fn_0C6A6_000297:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E5C);            /* mov ax, 0x3E5C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0C6A6_0002A9:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x996B), 0x3A); /* cmp byte ds:[0x996B], 0x3A */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0002F1;   /* je 0x02F1 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_012A9(cpu);                           /* call 0000:12A9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0002E0;   /* je 0x02E0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E9E);            /* mov ax, 0x3E9E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0C6A6_0002F1;                  /* jmp 0x02F1 */
// L_fn_0C6A6_0002E0:;
//     cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04CB2(cpu);                           /* call 0000:4CB2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
// L_fn_0C6A6_0002F1:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CCD7(cpu);                           /* call 0x0631 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0C6A6_00031E;  /* jne 0x031E */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3E9E);            /* mov ax, 0x3E9E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0C6A6_00031E:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0C6A6_00031F:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     if (cc_ge(cpu)) goto L_fn_0C6A6_000326;  /* jge 0x0326 */
//     RECOMP_TICK(cpu);
//     goto L_fn_0C6A6_0001CA;                  /* jmp 0x01CA */
// L_fn_0C6A6_000326:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CC83(cpu);                           /* call 0x05DD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EB1);            /* mov ax, 0x3EB1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5)), 0x0); /* cmp byte ss:[bp+-0x5], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C6A6_000374;   /* je 0x0374 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
// L_fn_0C6A6_000374:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0C6A6_0003B1;  /* jne 0x03B1 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EBA);            /* mov ax, 0x3EBA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_03211(cpu);                           /* call 0000:3211 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0C6A6_0003B1:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034EB(cpu);                           /* call 0000:34EB */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CC83(cpu);                           /* call 0x05DD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EB1);            /* mov ax, 0x3EB1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0C6A6_000423;  /* jne 0x0423 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EC5);            /* mov ax, 0x3EC5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0C6A6_000423:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EF0);            /* mov ax, 0x3EF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x15);              /* mov ax, 0x15 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_040BC(cpu);                           /* call 0000:40BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7184), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x7184], 0x0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EF3);            /* mov ax, 0x3EF3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EA2(cpu);                           /* call 0000:5EA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C6A6_00047E;   /* je 0x047E */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     goto L_fn_0C6A6_000480;                  /* jmp 0x0480 */
// L_fn_0C6A6_00047E:;
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
// L_fn_0C6A6_000480:;
//     mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEC], al */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x15);              /* mov ax, 0x15 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_040BC(cpu);                           /* call 0000:40BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7198), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x7198], 0x0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EF3);            /* mov ax, 0x3EF3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EA2(cpu);                           /* call 0000:5EA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C6A6_0004CC;   /* je 0x04CC */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     goto L_fn_0C6A6_0004CE;                  /* jmp 0x04CE */
// L_fn_0C6A6_0004CC:;
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
// L_fn_0C6A6_0004CE:;
//     mem_write8(cpu, cpu->ds, 0x3DED, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DED], al */
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CCD7(cpu);                           /* call 0x0631 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B3C(cpu);                           /* call 0000:1B3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D825(cpu);                           /* call 0x117F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C6A6_00051C;   /* je 0x051C */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEC], al */
//     mem_write8(cpu, cpu->ds, 0x3DED, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DED], al */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
// L_fn_0C6A6_00051C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DFA), 0x0); /* cmp word ds:[0x3DFA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C6A6_00052B;   /* je 0x052B */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
// L_fn_0C6A6_00052B:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2E634(cpu);                           /* call 2E5C:0074 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C6A6_000558;   /* je 0x0558 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov dx, word ss:[bp+-0x1E] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* cmp ax, word ss:[bp+-0x20] */
//     if (cc_g(cpu)) goto L_fn_0C6A6_000558;   /* jg 0x0558 */
//     if (cc_l(cpu)) goto L_fn_0C6A6_00054E;   /* jl 0x054E */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* cmp dx, word ss:[bp+-0x22] */
//     if (cc_ae(cpu)) goto L_fn_0C6A6_000558;  /* jae 0x0558 */
// L_fn_0C6A6_00054E:;
//     mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(0x0)); /* mov byte ds:[0x3DEC], 0x0 */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(0x1)); /* mov byte ds:[0x3DEB], 0x1 */
// L_fn_0C6A6_000558:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F0C5(cpu);                           /* call 0F0B:0015 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CDDB(cpu);                           /* call 0x0735 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08A72(cpu);                           /* call 0862:0452 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CC2C(cpu);                           /* call 0x0586 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, SEG_0C6A, cpu->si))); /* add ah, byte cs:[si] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x2502))); /* add bx, word ds:[0x2502] */
//     cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, cpu->ds, cpu->si))); /* add ah, byte ds:[si] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5502))); /* add si, word ds:[0x5502] */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x96)); /* sub sp, 0x96 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C6A6_000598;   /* ja 0x0598 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C6A6_000598:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0C6A; cpu->ip = 0x05A1; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xE1)); /* add dx, 0xE1 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CCD7(cpu);                           /* call 0x0631 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void game_startup(CPU *cpu)
{
cpu->cs = SEG_0C6A;
RECOMP_ENTER("fn_0C6A6");
push16(cpu, cpu->bp);                    /* push bp */
cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xB4)); /* sub sp, 0xB4 */
push16(cpu, cpu->si);                    /* push si */
push16(cpu, cpu->di);                    /* push di */
cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
stack_check(cpu, SEG_0C6A);

/* Must run from a hard drive */
mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x5], 0x1 */
push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
fn_01699(cpu);                           /* call 0000:1699 */
mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x6], al */
flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp byte ss:[bp+-0x6], 0x1 */
if (cc_le(cpu)) {
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x3E03);            /* mov ax, 0x3E03 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0527D(cpu);                           /* call 0000:527D */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_01604(cpu);                           /* call 0000:1604 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    } else {
        mem_write8(cpu, cpu->ds, 0x3DE7, (uint8_t)(0x0)); /* mov byte ds:[0x3DE7], 0x0 */
    }

    /* Enough free memory: 32-bit compare of [bp-0x1E] with 0x00083590 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_023A1(cpu);                           /* call 0000:23A1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB28)); /* add ax, 0xB28 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x4, 16)); /* adc dx, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1C], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(0x8)); /* mov word ss:[bp+-0x20], 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(0x3590)); /* mov word ss:[bp+-0x22], 0x3590 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov dx, word ss:[bp+-0x1E] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* cmp ax, word ss:[bp+-0x20] */
    if (!cc_g(cpu)) {
        if (!cc_l(cpu)) {
            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* cmp dx, word ss:[bp+-0x22] */
        }
        if (cc_l(cpu) || !cc_ae(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov ax, word ss:[bp+-0x20] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* mov dx, word ss:[bp+-0x22] */
            cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)))); /* sub dx, word ss:[bp+-0x1E] */
            cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), 16)); /* sbb ax, word ss:[bp+-0x1C] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x3E35);            /* mov ax, 0x3E35 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_0527D(cpu);                           /* call 0000:527D */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_01604(cpu);                           /* call 0000:1604 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        }
    }

    /* Paths: current directory, program directory, product.pf; video adapter */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(0x8)); /* mov word ss:[bp+-0x20], 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(0xC000)); /* mov word ss:[bp+-0x22], 0xC000 */
    cpu->ax = (uint16_t)(0xD88);             /* mov ax, 0xD88 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x12B2);            /* mov ax, 0x12B2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_028B0(cpu);                           /* call 0000:28B0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9A0A);            /* mov ax, 0x9A0A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04CB2(cpu);                           /* call 0000:4CB2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3E5C);            /* mov ax, 0x3E5C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9A0A);            /* mov ax, 0x9A0A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04266(cpu);                           /* call 0000:4266 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0423B(cpu);                           /* call 0000:423B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CCD7(cpu);                           /* call 0x0631 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04266(cpu);                           /* call 0000:4266 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3E5E);            /* mov ax, 0x3E5E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0423B(cpu);                           /* call 0000:423B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9806);            /* mov ax, 0x9806 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x14A);             /* mov dx, 0x14A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2E79A(cpu);                           /* call 2E79:000A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1B55B(cpu);                           /* call 1B51:004B */
    mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C4A], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
    if (!cc_e(cpu)) {
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
        if (!cc_e(cpu)) {
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x3E69);            /* mov ax, 0x3E69 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_0527D(cpu);                           /* call 0000:527D */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_01604(cpu);                           /* call 0000:1604 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
        }
    }

    /* Command line arguments argv[1 .. argc-1] */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);

        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
        push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_05EE3(cpu);                           /* call 0000:5EE3 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            /* One-character argument: upper-case letter M..V (jump table cs:0x578) */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            { uint16_t _o = mem_read16(cpu, cpu->es, cpu->bx); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_01D61(cpu);                           /* call 0000:1D61 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x4D)); /* sub ax, 0x4D */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            flags_cmp16(cpu, cpu->bx, 0x9);          /* cmp bx, 0x9 */
            if (cc_be(cpu)) {
                { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
                { uint16_t _t = mem_read16(cpu, SEG_0C6A, (uint16_t)(cpu->bx + 0x578)); /* jmp word cs:[bx+0x578] */
                  switch (_t) {
                  case 0x022E:  /* M: MCGA */
                    mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(0x3)); /* mov byte ds:[0x3C4A], 0x3 */
                    break;
                  case 0x021E:  /* R */
                    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x5], 0x0 */
                    break;
                  case 0x0225:  /* S */
                    mem_write16(cpu, cpu->ds, 0x3DFA, (uint16_t)(0x1)); /* mov word ds:[0x3DFA], 0x1 */
                    break;
                  case 0x0236:  /* V: VGA */
                    mem_write8(cpu, cpu->ds, 0x3C4A, (uint8_t)(0x4)); /* mov byte ds:[0x3C4A], 0x4 */
                    break;
                  case 0x0324:  /* N, O, P, Q, T, U: ignored */
                    break;
                  default: recomp_dispatch(cpu, SEG_0C6A, _t); return;
                  } }
            }
            } else {
                /* Longer argument: a path for the save directory */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_05E79(cpu);                           /* call 0000:5E79 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_06115(cpu);                           /* call 0000:6115 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
            fn_05EE3(cpu);                           /* call 0000:5EE3 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
            { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6696)), 0x5C); /* cmp byte ds:[bx+-0x6696], 0x5C */
            if (!cc_e(cpu)) {
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                fn_05EE3(cpu);                           /* call 0000:5EE3 */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
                flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                if (!cc_ne(cpu)) {
                    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x996B), 0x3A); /* cmp byte ds:[0x996B], 0x3A */
                }
                if (cc_ne(cpu) || !cc_e(cpu)) {
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x3E5C);            /* mov ax, 0x3E5C */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                    fn_05DCD(cpu);                           /* call 0000:5DCD */
                    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
                }
            }
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x996B), 0x3A); /* cmp byte ds:[0x996B], 0x3A */
            if (!cc_e(cpu)) {
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                fn_012A9(cpu);                           /* call 0000:12A9 */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_e(cpu)) {
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x3E9E);            /* mov ax, 0x3E9E */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                    fn_0527D(cpu);                           /* call 0000:527D */
                    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
                    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                    fn_01604(cpu);                           /* call 0000:1604 */
                    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
                } else {
                    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                    fn_04CB2(cpu);                           /* call 0000:4CB2 */
                    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
                }
            }
            cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            /* nop */                                /* nop */
            push16(cpu, SEG_0C6A);                   /* push cs */
            push16(cpu, 0xFFFF);                     /* near call return addr */
            fn_0CCD7(cpu);                           /* call 0x0631 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_ne(cpu)) {
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x996A);            /* mov ax, 0x996A */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x3E9E);            /* mov ax, 0x3E9E */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                fn_0527D(cpu);                           /* call 0000:527D */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
                fn_01604(cpu);                           /* call 0000:1604 */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
            }
        }
        { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }

    /* Configuration file dino.cfg */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CC83(cpu);                           /* call 0x05DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EB1);            /* mov ax, 0x3EB1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5)), 0x0); /* cmp byte ss:[bp+-0x5], 0x0 */
    if (!cc_e(cpu)) {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_033BB(cpu);                           /* call 0000:33BB */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
        cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
    }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_ne(cpu)) {
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x99BA);            /* mov ax, 0x99BA */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_05E79(cpu);                           /* call 0000:5E79 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x3EBA);            /* mov ax, 0x3EBA */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_05DCD(cpu);                           /* call 0000:5DCD */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_03211(cpu);                           /* call 0000:3211 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    }
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034EB(cpu);                           /* call 0000:34EB */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CC83(cpu);                           /* call 0x05DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EB1);            /* mov ax, 0x3EB1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033BB(cpu);                           /* call 0000:33BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_ne(cpu)) {
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x3EC5);            /* mov ax, 0x3EC5 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0527D(cpu);                           /* call 0000:527D */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
        fn_01604(cpu);                           /* call 0000:1604 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    }

    /* Read dino.cfg: sound and music settings */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EF0);            /* mov ax, 0x3EF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB4)); /* lea ax, word ss:[bp+-0xB4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x15);              /* mov ax, 0x15 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_040BC(cpu);                           /* call 0000:40BC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7184), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x7184], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EF3);            /* mov ax, 0x3EF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EA2(cpu);                           /* call 0000:5EA2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    } else {
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    }
    mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEC], al */
    mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x15);              /* mov ax, 0x15 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_040BC(cpu);                           /* call 0000:40BC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7198), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x7198], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3EF3);            /* mov ax, 0x3EF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EA2(cpu);                           /* call 0000:5EA2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    } else {
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    }
    mem_write8(cpu, cpu->ds, 0x3DED, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DED], al */
    mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CCD7(cpu);                           /* call 0x0631 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B3C(cpu);                           /* call 0000:1B3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D825(cpu);                           /* call 0x117F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
        mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEC], al */
        mem_write8(cpu, cpu->ds, 0x3DED, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DED], al */
        mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
        mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DFA), 0x0); /* cmp word ds:[0x3DFA], 0x0 */
    if (!cc_e(cpu)) {
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
        mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
        mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEA], al */
    }

    /* Sound needs enough memory */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2E634(cpu);                           /* call 2E5C:0074 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (!cc_e(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov dx, word ss:[bp+-0x1E] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* cmp ax, word ss:[bp+-0x20] */
        if (!cc_g(cpu)) {
            if (!cc_l(cpu)) {
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* cmp dx, word ss:[bp+-0x22] */
            }
            if (cc_l(cpu) || !cc_ae(cpu)) {
                mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(0x0)); /* mov byte ds:[0x3DEC], 0x0 */
                mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(0x1)); /* mov byte ds:[0x3DEB], 0x1 */
            }
        }
    }

    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F0C5(cpu);                           /* call 0F0B:0015 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CDDB(cpu);                           /* call 0x0735 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08A72(cpu);                           /* call 0862:0452 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CC2C(cpu);                           /* call 0x0586 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: the jump table cs:0x578 decoded as
     * instructions, then the next function of the segment. */
    cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, SEG_0C6A, cpu->si))); /* add ah, byte cs:[si] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x2502))); /* add bx, word ds:[0x2502] */
    cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, cpu->ds, cpu->si))); /* add ah, byte ds:[si] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->si))); /* add sp, word ds:[si] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5502))); /* add si, word ds:[0x5502] */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x96)); /* sub sp, 0x96 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C6A6_000598;   /* ja 0x0598 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C6A6_000598:;
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0C6A; cpu->ip = 0x05A1; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xE1)); /* add dx, 0xE1 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CCD7(cpu);                           /* call 0x0631 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    }

void fn_0C6A6(CPU *cpu) { game_startup(cpu); }
