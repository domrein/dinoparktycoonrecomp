/*
 * run_object_script_command.c - cleaned body of fn_1A649 (linear 0x1A649, 1A4E:0169).
 *
 * Near call with CS pushed (retf), from step_object_script (fn_1A4EA).
 * Arguments: command word ss:[bp+6] (the caller passes the command byte
 * with AH = 0), operand 1 ss:[bp+8], operand 2 ss:[bp+0xA]. BP, SI and DI
 * saved; 0x78 bytes of locals (string buffers [bp-0x78], [bp-0x26],
 * [bp-6]). Stack check.
 *
 * Runs one object script command for the current object ds:[0x580E]:
 *   is_script_action_cmd(cmd): set_act_wait_condition(cmd, op1, op2), return 1
 *   is_script_cond_cmd(cmd):   eval_act_script_condition(cmd, op1, op2), return 0
 *   otherwise dispatch on the command word:
 *     0x03: DI = 1
 *     0x05 / 0x06 / 0x07: set_act_anim_mode(5 / 6 / 7)
 *     0x10 set_act_object_priority, 0x11 set_act_frame, 0x12 set_act_visible,
 *     0x13 set_act_field_ce, 0x14 set_act_velocity_x, 0x15 set_act_velocity_y,
 *     0x16 clear_act_flag, 0x18 set_act_move_delay, 0x1A set_act_anim_delay,
 *     0x1B set_act_shape, 0x1C set_act_frame_count (each with op1)
 *     0x1F set_act_mirror(op1)
 *     0x40 set_act_object_x, 0x41 set_act_object_y, 0x43 set_act_target_x,
 *     0x44 set_act_target_y (op1)
 *     0x47 set_act_object_id(op1)
 *     0x4E set_act_wait_timer(op1), DI = 1
 *     0x5D set_script_flag(op1 byte, op2), 0x61 add_act_flag(op1 byte, op2)
 *     0xF2..0xF6 set_act_custom_anim(op1, cmd byte)
 *     0xF7: nothing
 *     anything else: "Unknown opcode error. opcode: " + itoa(cmd) , then
 *       sprintf("%s actor = %d", that, ds:[0x580E]), printf("%s\n"), and
 *       inc word ds:[0x7644]; if that is still negative, byte 7 is stored
 *       through far ds:[0x7650] and the offset incremented, else
 *       fn_05298(7, ds:0x7644). Returns AX = 0xFFFF.
 *   Commands 0x03..0x1C use the jump table at cs:0x451, 0xF2..0xF7 the one
 *   at cs:0x445; both are switches on the table word, and an unknown word
 *   goes to recomp_dispatch as in the lift.
 *   Other handled commands return AX = DI (0, or 1 for 0x03 and 0x4E).
 *
 * The bytes after the final retf are the two jump tables (cs:0x445 and
 * cs:0x451) decoded as instructions; they are data and stay in the comment.
 *
 * The name run_object_script_command is inferred from behavior. fn_1A649 is
 * a one-line shim.
 *
 * src/recomp/fn_1A649_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1A649(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A649");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x78)); /* sub sp, 0x78 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A649_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A649_000016:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A566(cpu);                           /* call 0xFF1D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1A649_00003F;   /* je 0x003F */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AE7F(cpu);                           /* call 0x0836 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1A649_00003F:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A5DA(cpu);                           /* call 0xFF91 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1A649_000065;   /* je 0x0065 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AEE6(cpu);                           /* call 0x089D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1A649_000065:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x1F);         /* cmp bx, 0x1F */
//     if (cc_ne(cpu)) goto L_fn_1A649_000070;  /* jne 0x0070 */
//     goto L_fn_1A649_00015C;                  /* jmp 0x015C */
// L_fn_1A649_000070:;
//     if (cc_g(cpu)) goto L_fn_1A649_000084;   /* jg 0x0084 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x3)); /* sub bx, 0x3 */
//     flags_cmp16(cpu, cpu->bx, 0x19);         /* cmp bx, 0x19 */
//     if (cc_be(cpu)) goto L_fn_1A649_00007D;  /* jbe 0x007D */
//     goto L_fn_1A649_00023F;                  /* jmp 0x023F */
// L_fn_1A649_00007D:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x451)); /* jmp word cs:[bx+0x451] */
//       switch (_t) {
//         case 0x03A2: goto L_fn_1A649_000239;
//         case 0x03A8: goto L_fn_1A649_00023F;
//         case 0x0319: goto L_fn_1A649_0001B0;
//         case 0x0327: goto L_fn_1A649_0001BE;
//         case 0x0335: goto L_fn_1A649_0001CC;
//         case 0x0260: goto L_fn_1A649_0000F7;
//         case 0x027C: goto L_fn_1A649_000113;
//         case 0x02B7: goto L_fn_1A649_00014E;
//         case 0x02D3: goto L_fn_1A649_00016A;
//         case 0x02E1: goto L_fn_1A649_000178;
//         case 0x02EF: goto L_fn_1A649_000186;
//         case 0x0343: goto L_fn_1A649_0001DA;
//         case 0x0371: goto L_fn_1A649_000208;
//         case 0x026E: goto L_fn_1A649_000105;
//         case 0x028A: goto L_fn_1A649_000121;
//         case 0x0298: goto L_fn_1A649_00012F;
//         default: recomp_dispatch(cpu, SEG_1A4E, _t); return;
//       } }
// L_fn_1A649_000084:;
//     flags_cmp16(cpu, cpu->bx, 0x61);         /* cmp bx, 0x61 */
//     if (cc_ne(cpu)) goto L_fn_1A649_00008C;  /* jne 0x008C */
//     goto L_fn_1A649_0001F8;                  /* jmp 0x01F8 */
// L_fn_1A649_00008C:;
//     if (cc_g(cpu)) goto L_fn_1A649_0000C8;   /* jg 0x00C8 */
//     flags_cmp16(cpu, cpu->bx, 0x44);         /* cmp bx, 0x44 */
//     if (cc_ne(cpu)) goto L_fn_1A649_000096;  /* jne 0x0096 */
//     goto L_fn_1A649_0001A2;                  /* jmp 0x01A2 */
// L_fn_1A649_000096:;
//     if (cc_g(cpu)) goto L_fn_1A649_0000AD;   /* jg 0x00AD */
//     flags_cmp16(cpu, cpu->bx, 0x40);         /* cmp bx, 0x40 */
//     if (cc_e(cpu)) goto L_fn_1A649_0000DB;   /* je 0x00DB */
//     flags_cmp16(cpu, cpu->bx, 0x41);         /* cmp bx, 0x41 */
//     if (cc_e(cpu)) goto L_fn_1A649_0000E9;   /* je 0x00E9 */
//     flags_cmp16(cpu, cpu->bx, 0x43);         /* cmp bx, 0x43 */
//     if (cc_ne(cpu)) goto L_fn_1A649_0000AA;  /* jne 0x00AA */
//     goto L_fn_1A649_000194;                  /* jmp 0x0194 */
// L_fn_1A649_0000AA:;
//     goto L_fn_1A649_00023F;                  /* jmp 0x023F */
// L_fn_1A649_0000AD:;
//     flags_cmp16(cpu, cpu->bx, 0x47);         /* cmp bx, 0x47 */
//     if (cc_ne(cpu)) goto L_fn_1A649_0000B5;  /* jne 0x00B5 */
//     goto L_fn_1A649_00013D;                  /* jmp 0x013D */
// L_fn_1A649_0000B5:;
//     flags_cmp16(cpu, cpu->bx, 0x4E);         /* cmp bx, 0x4E */
//     if (cc_ne(cpu)) goto L_fn_1A649_0000BD;  /* jne 0x00BD */
//     goto L_fn_1A649_000228;                  /* jmp 0x0228 */
// L_fn_1A649_0000BD:;
//     flags_cmp16(cpu, cpu->bx, 0x5D);         /* cmp bx, 0x5D */
//     if (cc_ne(cpu)) goto L_fn_1A649_0000C5;  /* jne 0x00C5 */
//     goto L_fn_1A649_0001E8;                  /* jmp 0x01E8 */
// L_fn_1A649_0000C5:;
//     goto L_fn_1A649_00023F;                  /* jmp 0x023F */
// L_fn_1A649_0000C8:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xF2)); /* sub bx, 0xF2 */
//     flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
//     if (cc_be(cpu)) goto L_fn_1A649_0000D4;  /* jbe 0x00D4 */
//     goto L_fn_1A649_00023F;                  /* jmp 0x023F */
// L_fn_1A649_0000D4:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x445)); /* jmp word cs:[bx+0x445] */
//       switch (_t) {
//         case 0x037F: goto L_fn_1A649_000216;
//         case 0x043D: goto L_fn_1A649_0002D4;
//         default: recomp_dispatch(cpu, SEG_1A4E, _t); return;
//       } }
// L_fn_1A649_0000DB:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AB88(cpu);                           /* call 0x053F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0000E9:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ABAC(cpu);                           /* call 0x0563 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0000F7:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ABD0(cpu);                           /* call 0x0587 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000105:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ABF4(cpu);                           /* call 0x05AB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000113:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AC18(cpu);                           /* call 0x05CF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000121:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AC58(cpu);                           /* call 0x060F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00012F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AD18(cpu);                           /* call 0x06CF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00013D:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AEC5(cpu);                           /* call 0x087C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00014E:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AD70(cpu);                           /* call 0x0727 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00015C:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ADA7(cpu);                           /* call 0x075E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00016A:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ADCB(cpu);                           /* call 0x0782 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000178:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1ADEF(cpu);                           /* call 0x07A6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000186:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AE13(cpu);                           /* call 0x07CA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000194:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AE37(cpu);                           /* call 0x07EE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001A2:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AE5B(cpu);                           /* call 0x0812 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001B0:;
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AAAE(cpu);                           /* call 0x0465 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001BE:;
//     cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AAAE(cpu);                           /* call 0x0465 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001CC:;
//     cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AAAE(cpu);                           /* call 0x0465 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001DA:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A9A7(cpu);                           /* call 0x035E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001E8:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A965(cpu);                           /* call 0x031C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_0001F8:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A986(cpu);                           /* call 0x033D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000208:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AD4C(cpu);                           /* call 0x0703 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000216:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1AA17(cpu);                           /* call 0x03CE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000228:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A9E4(cpu);                           /* call 0x039B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_000239:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
// L_fn_1A649_00023F:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5810);            /* mov ax, 0x5810 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04E4F(cpu);                           /* call 0000:4E4F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x580E)); /* push word ds:[0x580E] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x582F);            /* mov ax, 0x582F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x583D);            /* mov ax, 0x583D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7644, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7644] */
//     if (cc_ge(cpu)) goto L_fn_1A649_0002BB;  /* jge 0x02BB */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7650); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7650 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7650] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7650, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7650] */
//     cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     goto L_fn_1A649_0002CB;                  /* jmp 0x02CB */
// L_fn_1A649_0002BB:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05298(cpu);                           /* call 0000:5298 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
// L_fn_1A649_0002CB:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1A649_0002D4:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xA); return; } /* tail-jcc 0x01A92A */ /* jg 0x02E1 */
//     if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xC); return; } /* tail-jcc 0x01A92C */ /* jg 0x02E3 */
//     if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xE); return; } /* tail-jcc 0x01A92E */ /* jg 0x02E5 */
//     if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A93, 0x0); return; } /* tail-jcc 0x01A930 */ /* jg 0x02E7 */
//     if (cc_g(cpu)) goto L_fn_1A649_0002E9;   /* jg 0x02E9 */
//     flags_cmp16(cpu, cpu->ax, 0xA204);       /* cmp ax, 0xA204 */
// L_fn_1A649_0002E9:;
//     cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1903)))); /* add bp, word ds:[bx+si+0x1903] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->bx))); /* add sp, word ds:[bx] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, cpu->di))); /* add si, word ds:[di] */
//     cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
//     cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
//     cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
//     cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x2)))); /* add sp, word ds:[bx+si+0x2] */
//     if (cc_l(cpu)) goto L_fn_1A649_000308;   /* jl 0x0308 */
//     cpu->bh = (uint8_t)(0x2);                /* mov bh, 0x2 */
// L_fn_1A649_000308:;
//     { uint16_t _v = (uint16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(_r)); } } /* rol word ss:[bp+si], cl */
//     cpu->cx--; if (cpu->cx != 0 && zf(cpu)) { recomp_dispatch(cpu, 0x1A95, 0x7); return; } /* loopz tail 0x01A957 */ /* loopz 0x030E */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x3)))); /* add al, byte ss:[bp+di+0x3] */
//     flags_logic8(cpu, cpu->al & 0x3);        /* test al, 0x3 */
//     if (cc_no(cpu)) goto L_fn_1A649_000317;  /* jno 0x0317 */
//     flags_logic8(cpu, cpu->al & 0x3);        /* test al, 0x3 */
//     port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
// L_fn_1A649_000317:;
//     cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x67FE)))); /* add cl, byte ss:[bp+si+-0x67FE] */
//     cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)))); /* add dl, byte ds:[di+-0x75] */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A649_00032A;   /* ja 0x032A */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A649_00032A:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5748], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_CMD 0x6
#define ARG_OP1 0x8
#define ARG_OP2 0xA

/* Linear 0x1A649. */
void run_object_script_command(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A649");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x78);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, ARG_OP2);
    stack_check(cpu, SEG_1A4E);
    cpu->di = logic16(cpu, cpu->di ^ cpu->di);   /* xor di, di */

    /* Blocking/action commands: set_act_wait_condition(cmd, op1, op2), AX = 1. */
    cpu->al = bp8(cpu, ARG_CMD);
    push16(cpu, cpu->ax);
    push16(cpu, SEG_1A4E);                   /* push cs */
    near_call(cpu, fn_1A566);                /* is_script_action_cmd */
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (!cc_e(cpu)) {
        push16(cpu, cpu->si);
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, bp16(cpu, ARG_CMD));
        push16(cpu, SEG_1A4E);               /* push cs */
        near_call(cpu, fn_1AE7F);            /* set_act_wait_condition */
        pop_args(cpu, 0x6);
        cpu->ax = 0x1;
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    /* Conditional commands: eval_act_script_condition(cmd, op1, op2), AX = 0. */
    cpu->al = bp8(cpu, ARG_CMD);
    push16(cpu, cpu->ax);
    push16(cpu, SEG_1A4E);                   /* push cs */
    near_call(cpu, fn_1A5DA);                /* is_script_cond_cmd */
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (!cc_e(cpu)) {
        push16(cpu, cpu->si);
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, bp16(cpu, ARG_CMD));
        push16(cpu, SEG_1A4E);               /* push cs */
        near_call(cpu, fn_1AEE6);            /* eval_act_script_condition */
        pop_args(cpu, 0x6);
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    /* The remaining commands: the compiler's compare tree, kept in order so
     * BX and the flags are left as in the lift, then two jump tables. */
    cpu->bx = bp16(cpu, ARG_CMD);
    flags_cmp16(cpu, cpu->bx, 0x1F);
    if (cc_e(cpu)) {
            push16(cpu, bp16(cpu, ARG_OP1));
            push16(cpu, SEG_1A4E);                   /* push cs */
            near_call(cpu, fn_1ADA7);                    /* set_act_mirror */
            pop_args(cpu, 0x2);
        cpu->ax = cpu->di;
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }
    if (cc_g(cpu)) {
        flags_cmp16(cpu, cpu->bx, 0x61);
        if (cc_e(cpu)) {
                push16(cpu, cpu->si);
                cpu->al = bp8(cpu, ARG_OP1);
                push16(cpu, cpu->ax);                    /* AH kept */
                push16(cpu, SEG_1A4E);                   /* push cs */
                near_call(cpu, fn_1A986);                    /* add_act_flag */
                pop_args(cpu, 0x4);
            cpu->ax = cpu->di;
            cpu->di = pop16(cpu);
            cpu->si = pop16(cpu);
            cpu->sp = cpu->bp;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
        if (!cc_g(cpu)) {
            flags_cmp16(cpu, cpu->bx, 0x44);
            if (cc_e(cpu)) {
                    push16(cpu, bp16(cpu, ARG_OP1));
                    push16(cpu, SEG_1A4E);                   /* push cs */
                    near_call(cpu, fn_1AE5B);                    /* set_act_target_y */
                    pop_args(cpu, 0x2);
                cpu->ax = cpu->di;
                cpu->di = pop16(cpu);
                cpu->si = pop16(cpu);
                cpu->sp = cpu->bp;
                cpu->bp = pop16(cpu);
                far_return(cpu);
                return;
            }
            if (!cc_g(cpu)) {
                flags_cmp16(cpu, cpu->bx, 0x40);
                if (cc_e(cpu)) {
                        push16(cpu, bp16(cpu, ARG_OP1));
                        push16(cpu, SEG_1A4E);                   /* push cs */
                        near_call(cpu, fn_1AB88);                    /* set_act_object_x */
                        pop_args(cpu, 0x2);
                    cpu->ax = cpu->di;
                    cpu->di = pop16(cpu);
                    cpu->si = pop16(cpu);
                    cpu->sp = cpu->bp;
                    cpu->bp = pop16(cpu);
                    far_return(cpu);
                    return;
                }
                flags_cmp16(cpu, cpu->bx, 0x41);
                if (cc_e(cpu)) {
                        push16(cpu, bp16(cpu, ARG_OP1));
                        push16(cpu, SEG_1A4E);                   /* push cs */
                        near_call(cpu, fn_1ABAC);                    /* set_act_object_y */
                        pop_args(cpu, 0x2);
                    cpu->ax = cpu->di;
                    cpu->di = pop16(cpu);
                    cpu->si = pop16(cpu);
                    cpu->sp = cpu->bp;
                    cpu->bp = pop16(cpu);
                    far_return(cpu);
                    return;
                }
                flags_cmp16(cpu, cpu->bx, 0x43);
                if (cc_e(cpu)) {
                        push16(cpu, bp16(cpu, ARG_OP1));
                        push16(cpu, SEG_1A4E);                   /* push cs */
                        near_call(cpu, fn_1AE37);                    /* set_act_target_x */
                        pop_args(cpu, 0x2);
                    cpu->ax = cpu->di;
                    cpu->di = pop16(cpu);
                    cpu->si = pop16(cpu);
                    cpu->sp = cpu->bp;
                    cpu->bp = pop16(cpu);
                    far_return(cpu);
                    return;
                }
                /* Unknown opcode: build and print an error message, AX = 0xFFFF. */
                push16(cpu, cpu->ds);
                cpu->ax = 0x5810;                           /* "Unknown opcode error. opcode: " */
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x26);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_05E79);          /* strcpy */
                pop_args(cpu, 0x8);
                cpu->ax = 0xA;
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x6);
                push16(cpu, cpu->ax);
                push16(cpu, bp16(cpu, ARG_CMD));
                far_call(cpu, SEG_1A4E, fn_04E4F);          /* itoa */
                pop_args(cpu, 0x8);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x6);
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x26);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_05DCD);          /* strcat */
                pop_args(cpu, 0x8);
                push16(cpu, mem_read16(cpu, cpu->ds, 0x580E));
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x26);
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ds);
                cpu->ax = 0x582F;                           /* "%s actor = %d" */
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x78);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_05BE8);          /* sprintf */
                pop_args(cpu, 0xE);
                push16(cpu, cpu->ss);
                cpu->ax = (uint16_t)(cpu->bp - 0x78);
                push16(cpu, cpu->ax);
                push16(cpu, cpu->ds);
                cpu->ax = 0x583D;                           /* "%s\n" */
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_0527D);          /* printf */
                pop_args(cpu, 0x8);
                {
                    int c = cf(cpu);
                    mem_write16(cpu, cpu->ds, 0x7644,
                                flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1));
                    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
                }                                           /* inc word ds:[0x7644] */
                if (!cc_ge(cpu)) {
                    /* Still negative: store 7 through the far pointer ds:[0x7650] and advance it. */
                    cpu->bx = mem_read16(cpu, cpu->ds, 0x7650);
                    cpu->es = mem_read16(cpu, cpu->ds, 0x7652);  /* les bx, word ds:[0x7650] */
                    {
                        int c = cf(cpu);
                        mem_write16(cpu, cpu->ds, 0x7650,
                                    flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1));
                        cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
                    }
                    cpu->al = 0x7;
                    mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
                    cpu->ah = 0x0;
                } else {
                    push16(cpu, cpu->ds);
                    cpu->ax = 0x7644;
                    push16(cpu, cpu->ax);
                    cpu->al = 0x7;
                    push16(cpu, cpu->ax);
                    far_call(cpu, SEG_1A4E, fn_05298);
                    pop_args(cpu, 0x6);
                }
                cpu->ax = 0xFFFF;
                cpu->di = pop16(cpu);
                cpu->si = pop16(cpu);
                cpu->sp = cpu->bp;
                cpu->bp = pop16(cpu);
                far_return(cpu);
                return;
            }
            flags_cmp16(cpu, cpu->bx, 0x47);
            if (cc_e(cpu)) {
                    push16(cpu, bp16(cpu, ARG_OP1));
                    push16(cpu, SEG_1A4E);                   /* push cs */
                    near_call(cpu, fn_1AEC5);                    /* set_act_object_id */
                    pop_args(cpu, 0x2);
                cpu->ax = cpu->di;
                cpu->di = pop16(cpu);
                cpu->si = pop16(cpu);
                cpu->sp = cpu->bp;
                cpu->bp = pop16(cpu);
                far_return(cpu);
                return;
            }
            flags_cmp16(cpu, cpu->bx, 0x4E);
            if (cc_e(cpu)) {
                    push16(cpu, bp16(cpu, ARG_OP1));
                    push16(cpu, SEG_1A4E);                   /* push cs */
                    near_call(cpu, fn_1A9E4);                    /* set_act_wait_timer */
                    pop_args(cpu, 0x2);
                cpu->di = 0x1;
                cpu->ax = cpu->di;
                cpu->di = pop16(cpu);
                cpu->si = pop16(cpu);
                cpu->sp = cpu->bp;
                cpu->bp = pop16(cpu);
                far_return(cpu);
                return;
            }
            flags_cmp16(cpu, cpu->bx, 0x5D);
            if (cc_e(cpu)) {
                    push16(cpu, cpu->si);
                    cpu->al = bp8(cpu, ARG_OP1);
                    push16(cpu, cpu->ax);                    /* AH kept */
                    push16(cpu, SEG_1A4E);                   /* push cs */
                    near_call(cpu, fn_1A965);                    /* set_script_flag */
                    pop_args(cpu, 0x4);
                cpu->ax = cpu->di;
                cpu->di = pop16(cpu);
                cpu->si = pop16(cpu);
                cpu->sp = cpu->bp;
                cpu->bp = pop16(cpu);
                far_return(cpu);
                return;
            }
            /* Unknown opcode: build and print an error message, AX = 0xFFFF. */
            push16(cpu, cpu->ds);
            cpu->ax = 0x5810;                           /* "Unknown opcode error. opcode: " */
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05E79);          /* strcpy */
            pop_args(cpu, 0x8);
            cpu->ax = 0xA;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x6);
            push16(cpu, cpu->ax);
            push16(cpu, bp16(cpu, ARG_CMD));
            far_call(cpu, SEG_1A4E, fn_04E4F);          /* itoa */
            pop_args(cpu, 0x8);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x6);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05DCD);          /* strcat */
            pop_args(cpu, 0x8);
            push16(cpu, mem_read16(cpu, cpu->ds, 0x580E));
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ds);
            cpu->ax = 0x582F;                           /* "%s actor = %d" */
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05BE8);          /* sprintf */
            pop_args(cpu, 0xE);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ds);
            cpu->ax = 0x583D;                           /* "%s\n" */
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_0527D);          /* printf */
            pop_args(cpu, 0x8);
            {
                int c = cf(cpu);
                mem_write16(cpu, cpu->ds, 0x7644,
                            flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1));
                cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
            }                                           /* inc word ds:[0x7644] */
            if (!cc_ge(cpu)) {
                /* Still negative: store 7 through the far pointer ds:[0x7650] and advance it. */
                cpu->bx = mem_read16(cpu, cpu->ds, 0x7650);
                cpu->es = mem_read16(cpu, cpu->ds, 0x7652);  /* les bx, word ds:[0x7650] */
                {
                    int c = cf(cpu);
                    mem_write16(cpu, cpu->ds, 0x7650,
                                flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1));
                    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
                }
                cpu->al = 0x7;
                mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
                cpu->ah = 0x0;
            } else {
                push16(cpu, cpu->ds);
                cpu->ax = 0x7644;
                push16(cpu, cpu->ax);
                cpu->al = 0x7;
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_05298);
                pop_args(cpu, 0x6);
            }
            cpu->ax = 0xFFFF;
            cpu->di = pop16(cpu);
            cpu->si = pop16(cpu);
            cpu->sp = cpu->bp;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
        /* cmd > 0x61: 0xF2..0xF7 through the table at cs:0x445. */
        cpu->bx = flags_sub16(cpu, cpu->bx, 0xF2);
        flags_cmp16(cpu, cpu->bx, 0x5);
        if (!cc_be(cpu)) {
            /* Unknown opcode: build and print an error message, AX = 0xFFFF. */
            push16(cpu, cpu->ds);
            cpu->ax = 0x5810;                           /* "Unknown opcode error. opcode: " */
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05E79);          /* strcpy */
            pop_args(cpu, 0x8);
            cpu->ax = 0xA;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x6);
            push16(cpu, cpu->ax);
            push16(cpu, bp16(cpu, ARG_CMD));
            far_call(cpu, SEG_1A4E, fn_04E4F);          /* itoa */
            pop_args(cpu, 0x8);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x6);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05DCD);          /* strcat */
            pop_args(cpu, 0x8);
            push16(cpu, mem_read16(cpu, cpu->ds, 0x580E));
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x26);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ds);
            cpu->ax = 0x582F;                           /* "%s actor = %d" */
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05BE8);          /* sprintf */
            pop_args(cpu, 0xE);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ds);
            cpu->ax = 0x583D;                           /* "%s\n" */
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_0527D);          /* printf */
            pop_args(cpu, 0x8);
            {
                int c = cf(cpu);
                mem_write16(cpu, cpu->ds, 0x7644,
                            flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1));
                cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
            }                                           /* inc word ds:[0x7644] */
            if (!cc_ge(cpu)) {
                /* Still negative: store 7 through the far pointer ds:[0x7650] and advance it. */
                cpu->bx = mem_read16(cpu, cpu->ds, 0x7650);
                cpu->es = mem_read16(cpu, cpu->ds, 0x7652);  /* les bx, word ds:[0x7650] */
                {
                    int c = cf(cpu);
                    mem_write16(cpu, cpu->ds, 0x7650,
                                flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1));
                    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
                }
                cpu->al = 0x7;
                mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
                cpu->ah = 0x0;
            } else {
                push16(cpu, cpu->ds);
                cpu->ax = 0x7644;
                push16(cpu, cpu->ax);
                cpu->al = 0x7;
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1A4E, fn_05298);
                pop_args(cpu, 0x6);
            }
            cpu->ax = 0xFFFF;
            cpu->di = pop16(cpu);
            cpu->si = pop16(cpu);
            cpu->sp = cpu->bp;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        {
            uint16_t target = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x445));
            switch (target) {
        case 0x037F:                              /* cmd 0xF2..0xF6 */
            push16(cpu, bp16(cpu, ARG_OP1));
            cpu->al = bp8(cpu, ARG_CMD);
            push16(cpu, cpu->ax);                    /* AH kept */
            push16(cpu, SEG_1A4E);                   /* push cs */
            near_call(cpu, fn_1AA17);                    /* set_act_custom_anim */
            pop_args(cpu, 0x4);
        cpu->ax = cpu->di;
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
        case 0x043D:                              /* cmd 0xF7 */
        cpu->ax = cpu->di;
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
            default:
                recomp_dispatch(cpu, SEG_1A4E, target);
                return;
            }
        }
        return;
    }

    /* cmd < 0x1F: 0x03..0x1C through the table at cs:0x451. */
    cpu->bx = flags_sub16(cpu, cpu->bx, 0x3);
    flags_cmp16(cpu, cpu->bx, 0x19);
    if (!cc_be(cpu)) {
        /* Unknown opcode: build and print an error message, AX = 0xFFFF. */
        push16(cpu, cpu->ds);
        cpu->ax = 0x5810;                           /* "Unknown opcode error. opcode: " */
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x26);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1A4E, fn_05E79);          /* strcpy */
        pop_args(cpu, 0x8);
        cpu->ax = 0xA;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x6);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, ARG_CMD));
        far_call(cpu, SEG_1A4E, fn_04E4F);          /* itoa */
        pop_args(cpu, 0x8);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x6);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x26);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1A4E, fn_05DCD);          /* strcat */
        pop_args(cpu, 0x8);
        push16(cpu, mem_read16(cpu, cpu->ds, 0x580E));
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x26);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = 0x582F;                           /* "%s actor = %d" */
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x78);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1A4E, fn_05BE8);          /* sprintf */
        pop_args(cpu, 0xE);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x78);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = 0x583D;                           /* "%s\n" */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1A4E, fn_0527D);          /* printf */
        pop_args(cpu, 0x8);
        {
            int c = cf(cpu);
            mem_write16(cpu, cpu->ds, 0x7644,
                        flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1));
            cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
        }                                           /* inc word ds:[0x7644] */
        if (!cc_ge(cpu)) {
            /* Still negative: store 7 through the far pointer ds:[0x7650] and advance it. */
            cpu->bx = mem_read16(cpu, cpu->ds, 0x7650);
            cpu->es = mem_read16(cpu, cpu->ds, 0x7652);  /* les bx, word ds:[0x7650] */
            {
                int c = cf(cpu);
                mem_write16(cpu, cpu->ds, 0x7650,
                            flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1));
                cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
            }
            cpu->al = 0x7;
            mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
            cpu->ah = 0x0;
        } else {
            push16(cpu, cpu->ds);
            cpu->ax = 0x7644;
            push16(cpu, cpu->ax);
            cpu->al = 0x7;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_05298);
            pop_args(cpu, 0x6);
        }
        cpu->ax = 0xFFFF;
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    {
        uint16_t target = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x451));
        switch (target) {
    case 0x03A2:                              /* cmd 0x03 */
        cpu->di = 0x1;
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x03A8:                              /* default entry: unknown opcode */
    /* Unknown opcode: build and print an error message, AX = 0xFFFF. */
    push16(cpu, cpu->ds);
    cpu->ax = 0x5810;                           /* "Unknown opcode error. opcode: " */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x26);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_05E79);          /* strcpy */
    pop_args(cpu, 0x8);
    cpu->ax = 0xA;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x6);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_CMD));
    far_call(cpu, SEG_1A4E, fn_04E4F);          /* itoa */
    pop_args(cpu, 0x8);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x6);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x26);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_05DCD);          /* strcat */
    pop_args(cpu, 0x8);
    push16(cpu, mem_read16(cpu, cpu->ds, 0x580E));
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x26);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x582F;                           /* "%s actor = %d" */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x78);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_05BE8);          /* sprintf */
    pop_args(cpu, 0xE);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x78);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x583D;                           /* "%s\n" */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_0527D);          /* printf */
    pop_args(cpu, 0x8);
    {
        int c = cf(cpu);
        mem_write16(cpu, cpu->ds, 0x7644,
                    flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1));
        cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    }                                           /* inc word ds:[0x7644] */
    if (!cc_ge(cpu)) {
        /* Still negative: store 7 through the far pointer ds:[0x7650] and advance it. */
        cpu->bx = mem_read16(cpu, cpu->ds, 0x7650);
        cpu->es = mem_read16(cpu, cpu->ds, 0x7652);  /* les bx, word ds:[0x7650] */
        {
            int c = cf(cpu);
            mem_write16(cpu, cpu->ds, 0x7650,
                        flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1));
            cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
        }
        cpu->al = 0x7;
        mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
        cpu->ah = 0x0;
    } else {
        push16(cpu, cpu->ds);
        cpu->ax = 0x7644;
        push16(cpu, cpu->ax);
        cpu->al = 0x7;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1A4E, fn_05298);
        pop_args(cpu, 0x6);
    }
    cpu->ax = 0xFFFF;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0319:                              /* cmd 0x05 */
        cpu->al = 0x5;
        push16(cpu, cpu->ax);                    /* AH kept */
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AAAE);                    /* set_act_anim_mode */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0327:                              /* cmd 0x06 */
        cpu->al = 0x6;
        push16(cpu, cpu->ax);                    /* AH kept */
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AAAE);                    /* set_act_anim_mode */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0335:                              /* cmd 0x07 */
        cpu->al = 0x7;
        push16(cpu, cpu->ax);                    /* AH kept */
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AAAE);                    /* set_act_anim_mode */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0260:                              /* cmd 0x10 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1ABD0);                    /* set_act_object_priority */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x027C:                              /* cmd 0x11 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AC18);                    /* set_act_frame */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x02B7:                              /* cmd 0x12 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AD70);                    /* set_act_visible */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x02D3:                              /* cmd 0x13 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1ADCB);                    /* set_act_field_ce */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x02E1:                              /* cmd 0x14 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1ADEF);                    /* set_act_velocity_x */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x02EF:                              /* cmd 0x15 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AE13);                    /* set_act_velocity_y */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0343:                              /* cmd 0x16 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1A9A7);                    /* clear_act_flag */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0371:                              /* cmd 0x18 */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AD4C);                    /* set_act_move_delay */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x026E:                              /* cmd 0x1A */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1ABF4);                    /* set_act_anim_delay */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x028A:                              /* cmd 0x1B */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AC58);                    /* set_act_shape */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
    case 0x0298:                              /* cmd 0x1C */
        push16(cpu, bp16(cpu, ARG_OP1));
        push16(cpu, SEG_1A4E);                   /* push cs */
        near_call(cpu, fn_1AD18);                    /* set_act_frame_count */
        pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;
        default:
            recomp_dispatch(cpu, SEG_1A4E, target);
            return;
        }
    }
}

/* 0x1A649: address shim for existing call sites. */
void fn_1A649(CPU *cpu) { run_object_script_command(cpu); }
