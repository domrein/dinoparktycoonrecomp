/*
 * Fidelity test for fn_1A649 (run_object_script_command).
 * DS = 0x2000, CS segment SEG_1A4E. Called as step_object_script does, by a
 * near call that pushed CS, with three word arguments: command ss:[bp+6],
 * operand 1 ss:[bp+8], operand 2 ss:[bp+0xA]. The command is each value
 * 0..0xFF in turn (plus a random high byte on some cases), so every arm of
 * the compare tree, every jump-table entry and the unknown-opcode path are
 * reached. is_script_action_cmd fn_1A566 and is_script_cond_cmd fn_1A5DA
 * return non-zero on one eighth of the 256-case command cycles each, chosen by cycle so every command is also seen with both returning 0. The jump tables at cs:0x445
 * and cs:0x451 hold the image values, except on every 13th case where one
 * entry is random, and on every 29th case (when neither classifier says
 * yes) the entry the command indexes is an unknown word, so both switch
 * defaults (recomp_dispatch recorded) are reached. ds:[0x7644] is
 * 0x7FFF, 0xFFFF, 0x8000 or random, so the inc is negative or not.
 * ds:[0x7650] points into DS:0x3000. Every callee and the stack check
 * fn_031FF are recording stubs. Stack limit low or high; return IP 0xFFFF,
 * 0 and a real IP. Stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy
 * across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_action, g_cond;

void fn_1A566(CPU *cpu) { fid_stub(cpu, 0x1A566, 1); cpu->ax = g_action ? 1 : 0; }
void fn_1A5DA(CPU *cpu) { fid_stub(cpu, 0x1A5DA, 1); cpu->ax = g_cond ? 1 : 0; }
FID_FAR_STUB(fn_04E4F, 0x04E4F)
FID_FAR_STUB(fn_0527D, 0x0527D)
FID_FAR_STUB(fn_05298, 0x05298)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_05DCD, 0x05DCD)
FID_FAR_STUB(fn_05E79, 0x05E79)
FID_FAR_STUB(fn_1A965, 0x1A965)
FID_FAR_STUB(fn_1A986, 0x1A986)
FID_FAR_STUB(fn_1A9A7, 0x1A9A7)
FID_FAR_STUB(fn_1A9E4, 0x1A9E4)
FID_FAR_STUB(fn_1AA17, 0x1AA17)
FID_FAR_STUB(fn_1AAAE, 0x1AAAE)
FID_FAR_STUB(fn_1AB88, 0x1AB88)
FID_FAR_STUB(fn_1ABAC, 0x1ABAC)
FID_FAR_STUB(fn_1ABD0, 0x1ABD0)
FID_FAR_STUB(fn_1ABF4, 0x1ABF4)
FID_FAR_STUB(fn_1AC18, 0x1AC18)
FID_FAR_STUB(fn_1AC58, 0x1AC58)
FID_FAR_STUB(fn_1AD18, 0x1AD18)
FID_FAR_STUB(fn_1AD4C, 0x1AD4C)
FID_FAR_STUB(fn_1AD70, 0x1AD70)
FID_FAR_STUB(fn_1ADA7, 0x1ADA7)
FID_FAR_STUB(fn_1ADCB, 0x1ADCB)
FID_FAR_STUB(fn_1ADEF, 0x1ADEF)
FID_FAR_STUB(fn_1AE13, 0x1AE13)
FID_FAR_STUB(fn_1AE37, 0x1AE37)
FID_FAR_STUB(fn_1AE5B, 0x1AE5B)
FID_FAR_STUB(fn_1AE7F, 0x1AE7F)
FID_FAR_STUB(fn_1AEC5, 0x1AEC5)
FID_FAR_STUB(fn_1AEE6, 0x1AEE6)

void run_object_script_command(CPU *cpu);

static void fn_1A649_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A649");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x78)); /* sub sp, 0x78 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A649_000016;   /* ja 0x0016 */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A649_000016:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A566(cpu);                           /* call 0xFF1D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1A649_00003F;   /* je 0x003F */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AE7F(cpu);                           /* call 0x0836 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1A649_00003F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A5DA(cpu);                           /* call 0xFF91 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1A649_000065;   /* je 0x0065 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AEE6(cpu);                           /* call 0x089D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1A649_000065:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x1F);         /* cmp bx, 0x1F */
    if (cc_ne(cpu)) goto L_fn_1A649_000070;  /* jne 0x0070 */
    goto L_fn_1A649_00015C;                  /* jmp 0x015C */
L_fn_1A649_000070:;
    if (cc_g(cpu)) goto L_fn_1A649_000084;   /* jg 0x0084 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x3)); /* sub bx, 0x3 */
    flags_cmp16(cpu, cpu->bx, 0x19);         /* cmp bx, 0x19 */
    if (cc_be(cpu)) goto L_fn_1A649_00007D;  /* jbe 0x007D */
    goto L_fn_1A649_00023F;                  /* jmp 0x023F */
L_fn_1A649_00007D:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x451)); /* jmp word cs:[bx+0x451] */
      switch (_t) {
        case 0x03A2: goto L_fn_1A649_000239;
        case 0x03A8: goto L_fn_1A649_00023F;
        case 0x0319: goto L_fn_1A649_0001B0;
        case 0x0327: goto L_fn_1A649_0001BE;
        case 0x0335: goto L_fn_1A649_0001CC;
        case 0x0260: goto L_fn_1A649_0000F7;
        case 0x027C: goto L_fn_1A649_000113;
        case 0x02B7: goto L_fn_1A649_00014E;
        case 0x02D3: goto L_fn_1A649_00016A;
        case 0x02E1: goto L_fn_1A649_000178;
        case 0x02EF: goto L_fn_1A649_000186;
        case 0x0343: goto L_fn_1A649_0001DA;
        case 0x0371: goto L_fn_1A649_000208;
        case 0x026E: goto L_fn_1A649_000105;
        case 0x028A: goto L_fn_1A649_000121;
        case 0x0298: goto L_fn_1A649_00012F;
        default: recomp_dispatch(cpu, SEG_1A4E, _t); return;
      } }
L_fn_1A649_000084:;
    flags_cmp16(cpu, cpu->bx, 0x61);         /* cmp bx, 0x61 */
    if (cc_ne(cpu)) goto L_fn_1A649_00008C;  /* jne 0x008C */
    goto L_fn_1A649_0001F8;                  /* jmp 0x01F8 */
L_fn_1A649_00008C:;
    if (cc_g(cpu)) goto L_fn_1A649_0000C8;   /* jg 0x00C8 */
    flags_cmp16(cpu, cpu->bx, 0x44);         /* cmp bx, 0x44 */
    if (cc_ne(cpu)) goto L_fn_1A649_000096;  /* jne 0x0096 */
    goto L_fn_1A649_0001A2;                  /* jmp 0x01A2 */
L_fn_1A649_000096:;
    if (cc_g(cpu)) goto L_fn_1A649_0000AD;   /* jg 0x00AD */
    flags_cmp16(cpu, cpu->bx, 0x40);         /* cmp bx, 0x40 */
    if (cc_e(cpu)) goto L_fn_1A649_0000DB;   /* je 0x00DB */
    flags_cmp16(cpu, cpu->bx, 0x41);         /* cmp bx, 0x41 */
    if (cc_e(cpu)) goto L_fn_1A649_0000E9;   /* je 0x00E9 */
    flags_cmp16(cpu, cpu->bx, 0x43);         /* cmp bx, 0x43 */
    if (cc_ne(cpu)) goto L_fn_1A649_0000AA;  /* jne 0x00AA */
    goto L_fn_1A649_000194;                  /* jmp 0x0194 */
L_fn_1A649_0000AA:;
    goto L_fn_1A649_00023F;                  /* jmp 0x023F */
L_fn_1A649_0000AD:;
    flags_cmp16(cpu, cpu->bx, 0x47);         /* cmp bx, 0x47 */
    if (cc_ne(cpu)) goto L_fn_1A649_0000B5;  /* jne 0x00B5 */
    goto L_fn_1A649_00013D;                  /* jmp 0x013D */
L_fn_1A649_0000B5:;
    flags_cmp16(cpu, cpu->bx, 0x4E);         /* cmp bx, 0x4E */
    if (cc_ne(cpu)) goto L_fn_1A649_0000BD;  /* jne 0x00BD */
    goto L_fn_1A649_000228;                  /* jmp 0x0228 */
L_fn_1A649_0000BD:;
    flags_cmp16(cpu, cpu->bx, 0x5D);         /* cmp bx, 0x5D */
    if (cc_ne(cpu)) goto L_fn_1A649_0000C5;  /* jne 0x00C5 */
    goto L_fn_1A649_0001E8;                  /* jmp 0x01E8 */
L_fn_1A649_0000C5:;
    goto L_fn_1A649_00023F;                  /* jmp 0x023F */
L_fn_1A649_0000C8:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xF2)); /* sub bx, 0xF2 */
    flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
    if (cc_be(cpu)) goto L_fn_1A649_0000D4;  /* jbe 0x00D4 */
    goto L_fn_1A649_00023F;                  /* jmp 0x023F */
L_fn_1A649_0000D4:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1A4E, (uint16_t)(cpu->bx + 0x445)); /* jmp word cs:[bx+0x445] */
      switch (_t) {
        case 0x037F: goto L_fn_1A649_000216;
        case 0x043D: goto L_fn_1A649_0002D4;
        default: recomp_dispatch(cpu, SEG_1A4E, _t); return;
      } }
L_fn_1A649_0000DB:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AB88(cpu);                           /* call 0x053F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0000E9:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ABAC(cpu);                           /* call 0x0563 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0000F7:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ABD0(cpu);                           /* call 0x0587 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000105:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ABF4(cpu);                           /* call 0x05AB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000113:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AC18(cpu);                           /* call 0x05CF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000121:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AC58(cpu);                           /* call 0x060F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00012F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AD18(cpu);                           /* call 0x06CF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00013D:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AEC5(cpu);                           /* call 0x087C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00014E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AD70(cpu);                           /* call 0x0727 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00015C:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ADA7(cpu);                           /* call 0x075E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00016A:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ADCB(cpu);                           /* call 0x0782 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000178:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1ADEF(cpu);                           /* call 0x07A6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000186:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AE13(cpu);                           /* call 0x07CA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000194:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AE37(cpu);                           /* call 0x07EE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001A2:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AE5B(cpu);                           /* call 0x0812 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001B0:;
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AAAE(cpu);                           /* call 0x0465 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001BE:;
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AAAE(cpu);                           /* call 0x0465 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001CC:;
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AAAE(cpu);                           /* call 0x0465 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001DA:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A9A7(cpu);                           /* call 0x035E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001E8:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A965(cpu);                           /* call 0x031C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_0001F8:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A986(cpu);                           /* call 0x033D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000208:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AD4C(cpu);                           /* call 0x0703 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000216:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1AA17(cpu);                           /* call 0x03CE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000228:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1A4E);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1A9E4(cpu);                           /* call 0x039B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_000239:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    goto L_fn_1A649_0002D4;                  /* jmp 0x02D4 */
L_fn_1A649_00023F:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5810);            /* mov ax, 0x5810 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04E4F(cpu);                           /* call 0000:4E4F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x580E)); /* push word ds:[0x580E] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x582F);            /* mov ax, 0x582F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x583D);            /* mov ax, 0x583D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0527D(cpu);                           /* call 0000:527D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7644, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7644), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7644] */
    if (cc_ge(cpu)) goto L_fn_1A649_0002BB;  /* jge 0x02BB */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7650); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7650 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7650] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7650, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7650), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7650] */
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_1A649_0002CB;                  /* jmp 0x02CB */
L_fn_1A649_0002BB:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05298(cpu);                           /* call 0000:5298 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
L_fn_1A649_0002CB:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1A649_0002D4:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xA); return; } /* tail-jcc 0x01A92A */ /* jg 0x02E1 */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xC); return; } /* tail-jcc 0x01A92C */ /* jg 0x02E3 */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A92, 0xE); return; } /* tail-jcc 0x01A92E */ /* jg 0x02E5 */
    if (cc_g(cpu)) { recomp_dispatch(cpu, 0x1A93, 0x0); return; } /* tail-jcc 0x01A930 */ /* jg 0x02E7 */
    if (cc_g(cpu)) goto L_fn_1A649_0002E9;   /* jg 0x02E9 */
    flags_cmp16(cpu, cpu->ax, 0xA204);       /* cmp ax, 0xA204 */
L_fn_1A649_0002E9:;
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1903)))); /* add bp, word ds:[bx+si+0x1903] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, cpu->bx))); /* add sp, word ds:[bx] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, cpu->di))); /* add si, word ds:[di] */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x57FD)))); /* add bp, word ds:[bx+si+-0x57FD] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x2)))); /* add sp, word ds:[bx+si+0x2] */
    if (cc_l(cpu)) goto L_fn_1A649_000308;   /* jl 0x0308 */
    cpu->bh = (uint8_t)(0x2);                /* mov bh, 0x2 */
L_fn_1A649_000308:;
    { uint16_t _v = (uint16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v << _c) | (_v >> (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((_r & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ _r) & 1) ? FLAG_OF : 0); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(_r)); } } /* rol word ss:[bp+si], cl */
    cpu->cx--; if (cpu->cx != 0 && zf(cpu)) { recomp_dispatch(cpu, 0x1A95, 0x7); return; } /* loopz tail 0x01A957 */ /* loopz 0x030E */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x3)))); /* add al, byte ss:[bp+di+0x3] */
    flags_logic8(cpu, cpu->al & 0x3);        /* test al, 0x3 */
    if (cc_no(cpu)) goto L_fn_1A649_000317;  /* jno 0x0317 */
    flags_logic8(cpu, cpu->al & 0x3);        /* test al, 0x3 */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
L_fn_1A649_000317:;
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x67FE)))); /* add cl, byte ss:[bp+si+-0x67FE] */
    cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)))); /* add dl, byte ds:[di+-0x75] */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A649_00032A;   /* ja 0x032A */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A649_00032A:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5748], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

static const uint16_t table1[26] = {
    0x03A2, 0x03A8, 0x0319, 0x0327, 0x0335, 0x03A8, 0x03A8, 0x03A8, 0x03A8,
    0x03A8, 0x03A8, 0x03A8, 0x03A8, 0x0260, 0x027C, 0x02B7, 0x02D3, 0x02E1,
    0x02EF, 0x0343, 0x03A8, 0x0371, 0x03A8, 0x026E, 0x028A, 0x0298 };
static const uint16_t table2[6] = { 0x037F, 0x037F, 0x037F, 0x037F, 0x037F, 0x043D };

int main(void)
{
    fid_init(0x1A6490001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[3];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        args[0] = (uint16_t)(i % 256);
        if ((i / 256) % 3 == 2)
            args[0] |= (uint16_t)(fid_rand16() & 0xFF00);
        args[1] = fid_rand16();
        args[2] = fid_rand16();
        g_action = ((i / 256) % 8) == 5;
        g_cond = ((i / 256) % 8) == 6;
        for (int k = 0; k < 26; k++)
            fid_poke16(SEG_1A4E, (uint16_t)(0x451 + 2 * k), table1[k]);
        for (int k = 0; k < 6; k++)
            fid_poke16(SEG_1A4E, (uint16_t)(0x445 + 2 * k), table2[k]);
        /* Every 29th case: put an unknown word in the entry this command
         * indexes, so both switch defaults (recomp_dispatch) are reached. */
        if (i % 29 == 28 && !g_action && !g_cond) {
            uint16_t cmd = (uint16_t)(args[0] & 0xFF);
            if (cmd >= 0xF2 && cmd <= 0xF7)
                fid_poke16(SEG_1A4E, (uint16_t)(0x445 + 2 * (cmd - 0xF2)), 0x0123);
            else if (cmd >= 0x03 && cmd <= 0x1C)
                fid_poke16(SEG_1A4E, (uint16_t)(0x451 + 2 * (cmd - 0x03)), 0x0123);
        }
        if (i % 13 == 12) {
            if (i & 16)
                fid_poke16(SEG_1A4E, (uint16_t)(0x451 + 2 * (fid_rand() % 26)), fid_rand16());
            else
                fid_poke16(SEG_1A4E, (uint16_t)(0x445 + 2 * (fid_rand() % 6)), fid_rand16());
        }
        switch (i % 4) {
        case 0: fid_poke16(c.ds, 0x7644, 0x7FFF); break;
        case 1: fid_poke16(c.ds, 0x7644, 0xFFFF); break;
        case 2: fid_poke16(c.ds, 0x7644, 0x8000); break;
        default: fid_poke16(c.ds, 0x7644, fid_rand16()); break;
        }
        fid_poke16(c.ds, 0x7650, 0x3000);
        fid_poke16(c.ds, 0x7652, 0x2000);
        fid_poke16(c.ds, 0x580E, fid_rand16());
        fid_far_frame(&c, args, 3, SEG_1A4E, ret_ip_for(i));
        fid_run(fn_1A649_lifted, run_object_script_command, &c);
    }
    fid_done("fn_1A649");
    return 0;
}
