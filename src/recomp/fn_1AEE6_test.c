/*
 * Fidelity test for eval_act_script_condition (fn_1AEE6).
 * Far function, 3 stack argument word(s). fn_031FF is a recording stub.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void eval_act_script_condition(CPU *cpu);
static void fn_1AEE6_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AEE6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1AEE6_000011;   /* ja 0x0011 */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1AEE6_000011:;
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, 0x6D);         /* cmp ax, 0x6D */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000031;  /* jne 0x0031 */
    goto L_fn_1AEE6_00015F;                  /* jmp 0x015F */
L_fn_1AEE6_000031:;
    if (cc_g(cpu)) goto L_fn_1AEE6_000080;   /* jg 0x0080 */
    flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00003B;  /* jne 0x003B */
    goto L_fn_1AEE6_00021D;                  /* jmp 0x021D */
L_fn_1AEE6_00003B:;
    if (cc_g(cpu)) goto L_fn_1AEE6_000065;   /* jg 0x0065 */
    flags_cmp16(cpu, cpu->ax, 0x5F);         /* cmp ax, 0x5F */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000045;  /* jne 0x0045 */
    goto L_fn_1AEE6_000266;                  /* jmp 0x0266 */
L_fn_1AEE6_000045:;
    if (cc_g(cpu)) goto L_fn_1AEE6_00005A;   /* jg 0x005A */
    flags_cmp16(cpu, cpu->ax, 0x17);         /* cmp ax, 0x17 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00004F;  /* jne 0x004F */
    goto L_fn_1AEE6_000294;                  /* jmp 0x0294 */
L_fn_1AEE6_00004F:;
    flags_cmp16(cpu, cpu->ax, 0x5E);         /* cmp ax, 0x5E */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000057;  /* jne 0x0057 */
    goto L_fn_1AEE6_00024D;                  /* jmp 0x024D */
L_fn_1AEE6_000057:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00005A:;
    flags_cmp16(cpu, cpu->ax, 0x60);         /* cmp ax, 0x60 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000062;  /* jne 0x0062 */
    goto L_fn_1AEE6_00027D;                  /* jmp 0x027D */
L_fn_1AEE6_000062:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000065:;
    flags_cmp16(cpu, cpu->ax, 0x67);         /* cmp ax, 0x67 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00006D;  /* jne 0x006D */
    goto L_fn_1AEE6_000235;                  /* jmp 0x0235 */
L_fn_1AEE6_00006D:;
    flags_cmp16(cpu, cpu->ax, 0x6B);         /* cmp ax, 0x6B */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000075;  /* jne 0x0075 */
    goto L_fn_1AEE6_00012D;                  /* jmp 0x012D */
L_fn_1AEE6_000075:;
    flags_cmp16(cpu, cpu->ax, 0x6C);         /* cmp ax, 0x6C */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00007D;  /* jne 0x007D */
    goto L_fn_1AEE6_000146;                  /* jmp 0x0146 */
L_fn_1AEE6_00007D:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000080:;
    flags_cmp16(cpu, cpu->ax, 0xD3);         /* cmp ax, 0xD3 */
    if (cc_e(cpu)) goto L_fn_1AEE6_0000E7;   /* je 0x00E7 */
    if (cc_g(cpu)) goto L_fn_1AEE6_0000AC;   /* jg 0x00AC */
    flags_cmp16(cpu, cpu->ax, 0xD0);         /* cmp ax, 0xD0 */
    if (cc_e(cpu)) goto L_fn_1AEE6_0000C4;   /* je 0x00C4 */
    if (cc_g(cpu)) goto L_fn_1AEE6_0000A1;   /* jg 0x00A1 */
    flags_cmp16(cpu, cpu->ax, 0x6E);         /* cmp ax, 0x6E */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000096;  /* jne 0x0096 */
    goto L_fn_1AEE6_000178;                  /* jmp 0x0178 */
L_fn_1AEE6_000096:;
    flags_cmp16(cpu, cpu->ax, 0x90);         /* cmp ax, 0x90 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00009E;  /* jne 0x009E */
    goto L_fn_1AEE6_000203;                  /* jmp 0x0203 */
L_fn_1AEE6_00009E:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0000A1:;
    flags_cmp16(cpu, cpu->ax, 0xD1);         /* cmp ax, 0xD1 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_0000A9;  /* jne 0x00A9 */
    goto L_fn_1AEE6_000191;                  /* jmp 0x0191 */
L_fn_1AEE6_0000A9:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0000AC:;
    flags_cmp16(cpu, cpu->ax, 0xD4);         /* cmp ax, 0xD4 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_0000B4;  /* jne 0x00B4 */
    goto L_fn_1AEE6_0001B7;                  /* jmp 0x01B7 */
L_fn_1AEE6_0000B4:;
    flags_cmp16(cpu, cpu->ax, 0xD5);         /* cmp ax, 0xD5 */
    if (cc_e(cpu)) goto L_fn_1AEE6_00010A;   /* je 0x010A */
    flags_cmp16(cpu, cpu->ax, 0xD6);         /* cmp ax, 0xD6 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_0000C1;  /* jne 0x00C1 */
    goto L_fn_1AEE6_0001DD;                  /* jmp 0x01DD */
L_fn_1AEE6_0000C1:;
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0000C4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_1AEE6_0000DE;   /* je 0x00DE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_e(cpu)) goto L_fn_1AEE6_0000DE;   /* je 0x00DE */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0000DE:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0000E7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_l(cpu)) goto L_fn_1AEE6_000101;   /* jl 0x0101 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_l(cpu)) goto L_fn_1AEE6_000101;   /* jl 0x0101 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000101:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00010A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_g(cpu)) goto L_fn_1AEE6_000124;   /* jg 0x0124 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_g(cpu)) goto L_fn_1AEE6_000124;   /* jg 0x0124 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000124:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00012D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ge(cpu)) goto L_fn_1AEE6_00013D;  /* jge 0x013D */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_00013D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000146:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_le(cpu)) goto L_fn_1AEE6_000156;  /* jle 0x0156 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_000156:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00015F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ge(cpu)) goto L_fn_1AEE6_00016F;  /* jge 0x016F */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_00016F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000178:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_le(cpu)) goto L_fn_1AEE6_000188;  /* jle 0x0188 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_000188:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000191:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_1AEE6_0001A1;   /* je 0x01A1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001A1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_e(cpu)) goto L_fn_1AEE6_0001AE;   /* je 0x01AE */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001AE:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001B7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_l(cpu)) goto L_fn_1AEE6_0001C7;   /* jl 0x01C7 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001C7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_l(cpu)) goto L_fn_1AEE6_0001D4;   /* jl 0x01D4 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001D4:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001DD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_g(cpu)) goto L_fn_1AEE6_0001ED;   /* jg 0x01ED */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001ED:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_g(cpu)) goto L_fn_1AEE6_0001FA;   /* jg 0x01FA */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_0001FA:;
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000203:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748))); /* mov ax, word ds:[bx+-0x5748] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000214;  /* jne 0x0214 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_000214:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00021D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00022D;  /* jne 0x022D */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_00022D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000235:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000245;  /* jne 0x0245 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_000245:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00024D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00025E;  /* jne 0x025E */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_00025E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000266:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x1); /* cmp word ds:[bx+-0x5748], 0x1 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_000275;  /* jne 0x0275 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_000275:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00027D:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1AEE6_00028C;  /* jne 0x028C */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
L_fn_1AEE6_00028C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_000294:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    mem_write8(cpu, cpu->ds, 0xB882, (uint8_t)(cpu->al)); /* mov byte ds:[0xB882], al */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_1AEE6_00029F;                  /* jmp 0x029F */
L_fn_1AEE6_00029F:;
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_e(cpu)) goto L_fn_1AEE6_0002D8;   /* je 0x02D8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xB882), 0x7F); /* cmp byte ds:[0xB882], 0x7F */
    if (cc_be(cpu)) goto L_fn_1AEE6_0002C4;  /* jbe 0x02C4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB882)); /* mov al, byte ds:[0xB882] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF82)); /* add ax, 0xFF82 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)), cpu->ax))); /* sub word ds:[bx+-0x5708], ax */
    goto L_fn_1AEE6_0002D8;                  /* jmp 0x02D8 */
L_fn_1AEE6_0002C4:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB882)); /* mov al, byte ds:[0xB882] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)), cpu->ax))); /* add word ds:[bx+-0x5708], ax */
L_fn_1AEE6_0002D8:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
        static const uint8_t cmds[] = { 0x17, 0x5E, 0x5F, 0x60, 0x66, 0x67, 0x6B, 0x6C,
                                        0x6D, 0x6E, 0x90, 0xD0, 0xD1, 0xD3, 0xD4, 0xD5, 0xD6, 0x00, 0xFF };
    fid_init(0x1AEE60001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x580E, (i % 5 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 10));
        fid_poke8(c.ds, 0xB882, (uint8_t)(fid_rand() & 0xFF));
        uint16_t args[3];
        args[0] = (i % 4) ? cmds[(i / 4) % 19] : (uint16_t)(fid_rand() & 0xFF);
        args[1] = (i % 3) ? (uint16_t)(fid_rand() % 8) : fid_rand16();
        args[2] = (i % 5) ? (uint16_t)(fid_rand() % 0x180) : fid_rand16();
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 3, 0x1111, ret_ip);
        fid_run(fn_1AEE6_lifted, eval_act_script_condition, &c);
    }
    fid_done("fn_1AEE6");
    return 0;
}
