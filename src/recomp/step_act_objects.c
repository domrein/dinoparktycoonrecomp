/*
 * step_act_objects.c - cleaned body of fn_19D34 (linear 0x19D34).
 *
 * Far, segment 1984. One byte argument ss:[bp+6] (passed on to
 * fn_19962). SI and DI are saved; a 0x32-byte frame holds a result, a
 * scan index, the object pointer, the object index range and a local
 * word array done[index] at ss:[bp-0x32]. Stack check.
 * Called from run_view_event_loop, play_mecc_card and fn_180AF.
 *
 * Steps the 0xEA-byte act objects in the range for ds:[0x3F62]:
 *   first = word ds:[0x3F62 * 2 - 0x5E56], end = first + word ds:[0x3F62 * 2 - 0x5E92]
 *   pass 1, objects with byte +0xE9 == 0: done[i] = 0;
 *     dword +0xD1/+0xD3 nonzero and <= time ds:[0x258]/[0x25A]: clear it,
 *       byte +0x93 = 0, done[i] = 1
 *     signed byte +0xD6 sign-extended <= time: save position, move by
 *       signed bytes +0x91 / +0x92, +0xD6 = byte +0xD5 * 2 + byte ds:[0x258]
 *   fn_19962(arg, 0)
 *   pass 2, objects with +0xE9 == 0 and condition byte +0x94 != 0:
 *     compare tree / jump table cs:0xB4C on the signed condition;
 *     if done[i] != 0: +0x94 = 0, +0x95 = 0, +0x97 = 0, +0x93 = 0
 *   pass 3: if +0xE9 == 0 and done[i] != 0: ds:[0x580E] = i around
 *     fn_1A4EA(0); +0xD1/+0xD3 = time; result = 1
 *   returns the result.
 *
 * The jump table is read from CS memory, as in the lifted code.
 * The lifted body continues after the retf with table data and the next
 * routine; they are not reached and stay in the commented lifted copy.
 *
 * The name step_act_objects is inferred from behavior. fn_19D34 is a
 * one-line shim.
 *
 * src/recomp/fn_19D34_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PAGE 0x6
#define LOCAL_SCAN (-0x2)
#define LOCAL_RESULT (-0x4)
#define LOCAL_MARK (-0x5)
#define LOCAL_OBJ_SEG (-0x8)
#define LOCAL_OBJ_OFF (-0xA)
#define LOCAL_FIRST (-0xC)
#define LOCAL_END (-0xE)
#define LOCAL_SAVED (-0x10)
#define LOCAL_DONE (-0x32)
#define DG_3F62 0x3F62
#define RANGE_START (-0x5E56)
#define RANGE_COUNT (-0x5E92)
#define OBJECTS 0xA8F8
#define OBJ_SIZE 0xEA
#define OBJ_DISABLED 0xE9
#define FLAG_TABLE (-0x5748)
#define DG_580E 0x580E

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_19D34(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_19D34");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x32)); /* sub sp, 0x32 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19D34_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19D34_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0xFF)); /* mov byte ss:[bp+-0x5], 0xFF */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)))); /* add ax, word ds:[bx+-0x5E92] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov di, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     goto L_fn_19D34_000130;                  /* jmp 0x0130 */
// L_fn_19D34_00004D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE9)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_00005B;   /* je 0x005B */
//     goto L_fn_19D34_00012A;                  /* jmp 0x012A */
// L_fn_19D34_00005B:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov ax, word es:[bx+0xD1] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xD3] */
//     if (cc_e(cpu)) goto L_fn_19D34_0000BF;   /* je 0x00BF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* mov ax, word es:[bx+0xD3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov dx, word es:[bx+0xD1] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
//     if (cc_le(cpu)) goto L_fn_19D34_00008B;  /* jle 0x008B */
//     goto L_fn_19D34_00012A;                  /* jmp 0x012A */
// L_fn_19D34_00008B:;
//     if (cc_ne(cpu)) goto L_fn_19D34_000096;  /* jne 0x0096 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
//     if (cc_be(cpu)) goto L_fn_19D34_000096;  /* jbe 0x0096 */
//     goto L_fn_19D34_00012A;                  /* jmp 0x012A */
// L_fn_19D34_000096:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3), (uint16_t)(0x0)); /* mov word es:[bx+0xD3], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1), (uint16_t)(0x0)); /* mov word es:[bx+0xD1], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0000BF;                  /* jmp 0x00BF */
//     goto L_fn_19D34_00012A;                  /* jmp 0x012A */
// L_fn_19D34_0000BF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6))); /* mov al, byte es:[bx+0xD6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp dx, word ds:[0x25A] */
//     if (cc_g(cpu)) goto L_fn_19D34_00012A;   /* jg 0x012A */
//     if (cc_ne(cpu)) goto L_fn_19D34_0000D7;  /* jne 0x00D7 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258)); /* cmp ax, word ds:[0x258] */
//     if (cc_a(cpu)) goto L_fn_19D34_00012A;   /* ja 0x012A */
// L_fn_19D34_0000D7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8D), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8D], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8F], ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91)), 0x0); /* cmp byte es:[bx+0x91], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_000101;   /* je 0x0101 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91))); /* mov al, byte es:[bx+0x91] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), cpu->ax))); /* add word es:[bx+0x89], ax */
// L_fn_19D34_000101:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92)), 0x0); /* cmp byte es:[bx+0x92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_000117;   /* je 0x0117 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92))); /* mov al, byte es:[bx+0x92] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), cpu->ax))); /* add word es:[bx+0x8B], ax */
// L_fn_19D34_000117:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD5))); /* mov al, byte es:[bx+0xD5] */
//     { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0x258))); /* add al, byte ds:[0x258] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xD6], al */
// L_fn_19D34_00012A:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0xEA))); /* add word ss:[bp+-0xA], 0xEA */
// L_fn_19D34_000130:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp di, word ss:[bp+-0xE] */
//     if (cc_ge(cpu)) goto L_fn_19D34_000138;  /* jge 0x0138 */
//     RECOMP_TICK(cpu);
//     goto L_fn_19D34_00004D;                  /* jmp 0x004D */
// L_fn_19D34_000138:;
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_19962(cpu);                           /* call 0xFC2E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov di, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     goto L_fn_19D34_0005E4;                  /* jmp 0x05E4 */
// L_fn_19D34_00015D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE9)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_00016B;   /* je 0x016B */
//     goto L_fn_19D34_0005DE;                  /* jmp 0x05DE */
// L_fn_19D34_00016B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94)), 0x0); /* cmp byte es:[bx+0x94], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19D34_000179;  /* jne 0x0179 */
//     goto L_fn_19D34_0005DE;                  /* jmp 0x05DE */
// L_fn_19D34_000179:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94))); /* mov al, byte es:[bx+0x94] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, 0x4D);         /* cmp ax, 0x4D */
//     if (cc_ne(cpu)) goto L_fn_19D34_000187;  /* jne 0x0187 */
//     goto L_fn_19D34_0003D8;                  /* jmp 0x03D8 */
// L_fn_19D34_000187:;
//     if (cc_g(cpu)) goto L_fn_19D34_0001CC;   /* jg 0x01CC */
//     flags_cmp16(cpu, cpu->ax, 0x45);         /* cmp ax, 0x45 */
//     if (cc_ne(cpu)) goto L_fn_19D34_000191;  /* jne 0x0191 */
//     goto L_fn_19D34_0004CC;                  /* jmp 0x04CC */
// L_fn_19D34_000191:;
//     if (cc_g(cpu)) goto L_fn_19D34_0001B8;   /* jg 0x01B8 */
//     flags_cmp16(cpu, cpu->ax, 0x1D);         /* cmp ax, 0x1D */
//     if (cc_ne(cpu)) goto L_fn_19D34_00019B;  /* jne 0x019B */
//     goto L_fn_19D34_00053D;                  /* jmp 0x053D */
// L_fn_19D34_00019B:;
//     if (cc_g(cpu)) goto L_fn_19D34_0001AD;   /* jg 0x01AD */
//     flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
//     if (cc_e(cpu)) goto L_fn_19D34_000219;   /* je 0x0219 */
//     flags_cmp16(cpu, cpu->ax, 0x19);         /* cmp ax, 0x19 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001AA;  /* jne 0x01AA */
//     goto L_fn_19D34_000518;                  /* jmp 0x0518 */
// L_fn_19D34_0001AA:;
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0001AD:;
//     flags_cmp16(cpu, cpu->ax, 0x1E);         /* cmp ax, 0x1E */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001B5;  /* jne 0x01B5 */
//     goto L_fn_19D34_000560;                  /* jmp 0x0560 */
// L_fn_19D34_0001B5:;
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0001B8:;
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x46)); /* sub ax, 0x46 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_19D34_0001C5;  /* jbe 0x01C5 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0001C5:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1984, (uint16_t)(cpu->bx + 0xB4C)); /* jmp word cs:[bx+0xB4C] */
//       switch (_t) {
//         case 0x09E6: goto L_fn_19D34_0004F2;
//         case 0x0AA6: goto L_fn_19D34_0005B2;
//         case 0x085A: goto L_fn_19D34_000366;
//         case 0x0880: goto L_fn_19D34_00038C;
//         case 0x08A6: goto L_fn_19D34_0003B2;
//         default: recomp_dispatch(cpu, SEG_1984, _t); return;
//       } }
// L_fn_19D34_0001CC:;
//     flags_cmp16(cpu, cpu->ax, 0xB4);         /* cmp ax, 0xB4 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001D4;  /* jne 0x01D4 */
//     goto L_fn_19D34_000302;                  /* jmp 0x0302 */
// L_fn_19D34_0001D4:;
//     if (cc_g(cpu)) goto L_fn_19D34_0001FE;   /* jg 0x01FE */
//     flags_cmp16(cpu, cpu->ax, 0xB1);         /* cmp ax, 0xB1 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001DE;  /* jne 0x01DE */
//     goto L_fn_19D34_0002D0;                  /* jmp 0x02D0 */
// L_fn_19D34_0001DE:;
//     if (cc_g(cpu)) goto L_fn_19D34_0001F3;   /* jg 0x01F3 */
//     flags_cmp16(cpu, cpu->ax, 0x4E);         /* cmp ax, 0x4E */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001E8;  /* jne 0x01E8 */
//     goto L_fn_19D34_000583;                  /* jmp 0x0583 */
// L_fn_19D34_0001E8:;
//     flags_cmp16(cpu, cpu->ax, 0x5C);         /* cmp ax, 0x5C */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001F0;  /* jne 0x01F0 */
//     goto L_fn_19D34_00049D;                  /* jmp 0x049D */
// L_fn_19D34_0001F0:;
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0001F3:;
//     flags_cmp16(cpu, cpu->ax, 0xB2);         /* cmp ax, 0xB2 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0001FB;  /* jne 0x01FB */
//     goto L_fn_19D34_0003FE;                  /* jmp 0x03FE */
// L_fn_19D34_0001FB:;
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0001FE:;
//     flags_cmp16(cpu, cpu->ax, 0xB5);         /* cmp ax, 0xB5 */
//     if (cc_ne(cpu)) goto L_fn_19D34_000206;  /* jne 0x0206 */
//     goto L_fn_19D34_000433;                  /* jmp 0x0433 */
// L_fn_19D34_000206:;
//     flags_cmp16(cpu, cpu->ax, 0xB6);         /* cmp ax, 0xB6 */
//     if (cc_ne(cpu)) goto L_fn_19D34_00020E;  /* jne 0x020E */
//     goto L_fn_19D34_000334;                  /* jmp 0x0334 */
// L_fn_19D34_00020E:;
//     flags_cmp16(cpu, cpu->ax, 0xB7);         /* cmp ax, 0xB7 */
//     if (cc_ne(cpu)) goto L_fn_19D34_000216;  /* jne 0x0216 */
//     goto L_fn_19D34_000468;                  /* jmp 0x0468 */
// L_fn_19D34_000216:;
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000219:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB))); /* mov al, byte es:[bx+0xAB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_e(cpu)) goto L_fn_19D34_000235;   /* je 0x0235 */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_19D34_000262;   /* je 0x0262 */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_19D34_000284;   /* je 0x0284 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000235:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
//     if (cc_e(cpu)) goto L_fn_19D34_00024E;   /* je 0x024E */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00024E:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000262:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A)), 0x0); /* cmp byte es:[bx+0x9A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_000270;   /* je 0x0270 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000270:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000284:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     goto L_fn_19D34_00029E;                  /* jmp 0x029E */
// L_fn_19D34_00028B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add bx, word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD))); /* mov al, byte es:[bx+0xAD] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* cmp al, byte ss:[bp+-0x5] */
//     if (cc_e(cpu)) goto L_fn_19D34_0002A4;   /* je 0x02A4 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_19D34_00029E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x20); /* cmp word ss:[bp+-0x2], 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19D34_00028B;   /* jl 0x028B */
// L_fn_19D34_0002A4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_e(cpu)) goto L_fn_19D34_0002B9;   /* je 0x02B9 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0002B9:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0002D0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_e(cpu)) goto L_fn_19D34_0002EE;   /* je 0x02EE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_e(cpu)) goto L_fn_19D34_0002EE;   /* je 0x02EE */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0002EE:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000302:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_l(cpu)) goto L_fn_19D34_000320;   /* jl 0x0320 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_l(cpu)) goto L_fn_19D34_000320;   /* jl 0x0320 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000320:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000334:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_g(cpu)) goto L_fn_19D34_000352;   /* jg 0x0352 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_g(cpu)) goto L_fn_19D34_000352;   /* jg 0x0352 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000352:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000366:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_l(cpu)) goto L_fn_19D34_000378;   /* jl 0x0378 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000378:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00038C:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_g(cpu)) goto L_fn_19D34_00039E;   /* jg 0x039E */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00039E:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0003B2:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_l(cpu)) goto L_fn_19D34_0003C4;   /* jl 0x03C4 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0003C4:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0003D8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_g(cpu)) goto L_fn_19D34_0003EA;   /* jg 0x03EA */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0003EA:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0003FE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_e(cpu)) goto L_fn_19D34_000410;   /* je 0x0410 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000410:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_e(cpu)) goto L_fn_19D34_00041F;   /* je 0x041F */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00041F:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000433:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_l(cpu)) goto L_fn_19D34_000445;   /* jl 0x0445 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000445:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_l(cpu)) goto L_fn_19D34_000454;   /* jl 0x0454 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000454:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000468:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_g(cpu)) goto L_fn_19D34_00047A;   /* jg 0x047A */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00047A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_g(cpu)) goto L_fn_19D34_000489;   /* jg 0x0489 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000489:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00049D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748))); /* mov ax, word ds:[bx+-0x5748] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
//     if (cc_e(cpu)) goto L_fn_19D34_0004B8;   /* je 0x04B8 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0004B8:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0004CC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_e(cpu)) goto L_fn_19D34_0004DE;   /* je 0x04DE */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0004DE:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0004F2:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_e(cpu)) goto L_fn_19D34_000504;   /* je 0x0504 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000504:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000518:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
//     if (cc_e(cpu)) goto L_fn_19D34_00052B;   /* je 0x052B */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00052B:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_00053D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x1); /* cmp word ds:[bx+-0x5748], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0005B2;  /* jne 0x05B2 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000560:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19D34_0005B2;  /* jne 0x05B2 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_000583:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* mov ax, word es:[bx+0xD3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov dx, word es:[bx+0xD1] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
//     if (cc_g(cpu)) goto L_fn_19D34_0005B2;   /* jg 0x05B2 */
//     if (cc_l(cpu)) goto L_fn_19D34_00059E;   /* jl 0x059E */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
//     if (cc_ae(cpu)) goto L_fn_19D34_0005B2;  /* jae 0x05B2 */
// L_fn_19D34_00059E:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
//     goto L_fn_19D34_0005B2;                  /* jmp 0x05B2 */
// L_fn_19D34_0005B2:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_0005DE;   /* je 0x05DE */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x0)); /* mov byte es:[bx+0x94], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95), (uint16_t)(0x0)); /* mov word es:[bx+0x95], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97), (uint16_t)(0x0)); /* mov word es:[bx+0x97], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
// L_fn_19D34_0005DE:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0xEA))); /* add word ss:[bp+-0xA], 0xEA */
// L_fn_19D34_0005E4:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp di, word ss:[bp+-0xE] */
//     if (cc_ge(cpu)) goto L_fn_19D34_0005EC;  /* jge 0x05EC */
//     RECOMP_TICK(cpu);
//     goto L_fn_19D34_00015D;                  /* jmp 0x015D */
// L_fn_19D34_0005EC:;
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov di, word ss:[bp+-0xC] */
//     goto L_fn_19D34_00064A;                  /* jmp 0x064A */
// L_fn_19D34_0005F1:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19D34_000649;  /* jne 0x0649 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_000649;   /* je 0x0649 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     mem_write16(cpu, cpu->ds, 0x580E, (uint16_t)(cpu->di)); /* mov word ds:[0x580E], di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4EA(cpu);                           /* call 1A4E:000A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->ds, 0x580E, (uint16_t)(cpu->ax)); /* mov word ds:[0x580E], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov dx, word ds:[0x25A] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov bx, word ds:[0x258] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x565F), (uint16_t)(cpu->dx)); /* mov word ds:[si+-0x565F], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5661), (uint16_t)(cpu->bx)); /* mov word ds:[si+-0x5661], bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
// L_fn_19D34_000649:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_19D34_00064A:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp di, word ss:[bp+-0xE] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19D34_0005F1;   /* jl 0x05F1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     port_out8(cpu, 0x09, cpu->al);           /* out 0x9, al */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
//     { uint8_t _r = cpu->ah | mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x59F6)); flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* or ah, byte ss:[bp+-0x59F6] */
//     { uint8_t _r = cpu->bl | mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x8)); flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* or bl, byte ss:[bp+si+0x8] */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)) | 0xA6; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(_r)); } /* or byte ds:[bx+si], 0xA6 */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(_r)); } /* or byte ds:[di+-0x75], dl */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x28)); /* sub sp, 0x28 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19D34_000679;   /* ja 0x0679 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19D34_000679:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)))); /* add ax, word ds:[bx+-0x5E92] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov si, word ss:[bp+-0x6] */
//     goto L_fn_19D34_00072E;                  /* jmp 0x072E */
// L_fn_19D34_0006A3:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19D34_00072D;  /* jne 0x072D */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x580E, (uint16_t)(cpu->si)); /* mov word ds:[0x580E], si */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5675)), 0x0); /* cmp byte ds:[bx+-0x5675], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19D34_0006E5;   /* je 0x06E5 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_19D34_00072D;                  /* jmp 0x072D */
// L_fn_19D34_0006E5:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x5708) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+-0x5708] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3); /* cmp byte es:[bx], 0x3 */
//     if (cc_e(cpu)) goto L_fn_19D34_00072D;   /* je 0x072D */
// L_fn_19D34_0006F8:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4EA(cpu);                           /* call 1A4E:000A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea dx, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_19D34_0006F8;   /* je 0x06F8 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5675), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x5675], 0x1 */
// L_fn_19D34_00072D:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_19D34_00072E:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     if (cc_ge(cpu)) goto L_fn_19D34_000735;  /* jge 0x0735 */
//     RECOMP_TICK(cpu);
//     goto L_fn_19D34_0006A3;                  /* jmp 0x06A3 */
// L_fn_19D34_000735:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov si, word ss:[bp+-0x6] */
//     goto L_fn_19D34_00075F;                  /* jmp 0x075F */
// L_fn_19D34_00073A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19D34_00075E;  /* jne 0x075E */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_19D34_00075E;  /* jne 0x075E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
// L_fn_19D34_00075E:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_19D34_00075F:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19D34_00073A;   /* jl 0x073A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x580E, (uint16_t)(cpu->ax)); /* mov word ds:[0x580E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
#define LES_OBJ { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = bp16(cpu, LOCAL_OBJ_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */

/* done[DI] = 1: word ss:[bp - 0x32 + DI * 2] */
static void mark_done(CPU *cpu)
{
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DONE)); /* lea ax, word ss:[bp+-0x32] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
}

/* Object pointer for index DI: ds:0xA8F8 + DI * 0xEA */
static void object_ptr(CPU *cpu)
{
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_FIRST))); /* mov ax, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(OBJ_SIZE);          /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = flags_add16(cpu, cpu->ax, OBJECTS); /* add ax, 0xA8F8 */
    set_bp16(cpu, LOCAL_OBJ_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
    set_bp16(cpu, LOCAL_OBJ_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
}

static void op_04(CPU *cpu)
{
    LES_OBJ
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB))); /* mov al, byte es:[bx+0xAB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_e(cpu)) {                         /* je 0x0235 */
        LES_OBJ
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        cpu->dx = (uint16_t)(pop16(cpu));    /* pop dx */
        flags_cmp16(cpu, cpu->dx, cpu->ax);  /* cmp dx, ax */
        if (cc_e(cpu))                       /* je 0x024E; jmp 0x05B2 */
            mark_done(cpu);
        return;
    }
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) {                         /* je 0x0262 */
        LES_OBJ
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A)), 0x0); /* cmp byte es:[bx+0x9A], 0x0 */
        if (cc_e(cpu))                       /* je 0x0270; jmp 0x05B2 */
            mark_done(cpu);
        return;
    }
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (!cc_e(cpu))                          /* je 0x0284; jmp 0x05B2 */
        return;
    set_bp16(cpu, LOCAL_SCAN, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_SCAN), 0x20); /* cmp word ss:[bp+-0x2], 0x20 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) break;               /* jl 0x028B */
        LES_OBJ
        cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_SCAN)); /* add bx, word ss:[bp+-0x2] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD))); /* mov al, byte es:[bx+0xAD] */
        flags_cmp8(cpu, cpu->al, bp8(cpu, LOCAL_MARK)); /* cmp al, byte ss:[bp+-0x5] */
        if (cc_e(cpu)) break;                /* je 0x02A4 */
        set_bp16(cpu, LOCAL_SCAN, inc16(cpu, bp16(cpu, LOCAL_SCAN))); /* inc word ss:[bp+-0x2] */
    }
    LES_OBJ
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = bp16(cpu, LOCAL_SCAN);         /* mov dx, word ss:[bp+-0x2] */
    cpu->dx = dec16(cpu, cpu->dx);           /* dec dx */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_e(cpu))                           /* je 0x02B9; jmp 0x05B2 */
        mark_done(cpu);
}

/* Compare x +0x89 / y +0x8B with the target +0x95 / +0x97. */
#define CMP_X LES_OBJ; cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95)))
#define CMP_Y LES_OBJ; cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97)))
#define CMP_Y_X LES_OBJ; cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95)))

/* Returns 1 when the jump table dispatched elsewhere and the function must return. */
static int dispatch_op(CPU *cpu)
{
    int mark, left = 0;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94))); /* mov al, byte es:[bx+0x94] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, 0x4D);         /* cmp ax, 0x4D */
    if (cc_e(cpu)) {                         /* jne 0x0187; jmp 0x03D8 */
        CMP_Y_X;                             /* cmp ax, word es:[bx+0x95] */
        if (cc_g(cpu)) mark_done(cpu);       /* jg 0x03EA; jmp 0x05B2 */
        return left;
    }
    if (!cc_g(cpu)) {                        /* jg 0x01CC */
        flags_cmp16(cpu, cpu->ax, 0x45);     /* cmp ax, 0x45 */
        if (cc_e(cpu)) {                     /* jne 0x0191; jmp 0x04CC */
            CMP_X;
            if (cc_e(cpu)) mark_done(cpu);   /* je 0x04DE; jmp 0x05B2 */
            return left;
        }
        if (!cc_g(cpu)) {                    /* jg 0x01B8 */
            flags_cmp16(cpu, cpu->ax, 0x1D); /* cmp ax, 0x1D */
            if (cc_e(cpu)) {                 /* jne 0x019B; jmp 0x053D */
                LES_OBJ
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
                cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_TABLE)), 0x1); /* cmp word ds:[bx+-0x5748], 0x1 */
                if (cc_e(cpu)) mark_done(cpu); /* jne 0x05B2 */
                return left;
            }
            if (!cc_g(cpu)) {                /* jg 0x01AD */
                flags_cmp16(cpu, cpu->ax, 0x4); /* cmp ax, 0x4 */
                if (cc_e(cpu)) {             /* je 0x0219 */
                    op_04(cpu);
                    return left;
                }
                flags_cmp16(cpu, cpu->ax, 0x19); /* cmp ax, 0x19 */
                if (cc_e(cpu)) {             /* jne 0x01AA; jmp 0x0518 */
                    LES_OBJ
                    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
                    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* cmp ax, word es:[bx+0x95] */
                    if (cc_e(cpu)) mark_done(cpu); /* je 0x052B; jmp 0x05B2 */
                }
                return 0;                      /* jmp 0x05B2 */
            }
            flags_cmp16(cpu, cpu->ax, 0x1E); /* cmp ax, 0x1E */
            if (cc_e(cpu)) {                 /* jne 0x01B5; jmp 0x0560 */
                LES_OBJ
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
                cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_TABLE)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
                if (cc_e(cpu)) mark_done(cpu); /* jne 0x05B2 */
            }
            return 0;                          /* jmp 0x05B2 */
        }
        /* opcodes 0x46..0x4C: jump table cs:0xB4C */
        cpu->ax = flags_sub16(cpu, cpu->ax, 0x46); /* sub ax, 0x46 */
        cpu->bx = (uint16_t)(cpu->ax);       /* mov bx, ax */
        flags_cmp16(cpu, cpu->bx, 0x6);      /* cmp bx, 0x6 */
        if (!cc_be(cpu))                     /* jbe 0x01C5; jmp 0x05B2 */
            return left;
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        { uint16_t _t = mem_read16(cpu, SEG_1984, (uint16_t)(cpu->bx + 0xB4C)); /* jmp word cs:[bx+0xB4C] */
          switch (_t) {
          case 0x09E6:                       /* 0x46 */
            CMP_Y_X;
            if (cc_e(cpu)) mark_done(cpu);   /* je 0x0504; jmp 0x05B2 */
            break;
          case 0x0AA6:                       /* 0x47: nothing */
            break;
          case 0x085A:                       /* 0x48 */
            CMP_X;
            if (cc_l(cpu)) mark_done(cpu);   /* jl 0x0378; jmp 0x05B2 */
            break;
          case 0x0880:                       /* 0x49 */
            CMP_X;
            if (cc_g(cpu)) mark_done(cpu);   /* jg 0x039E; jmp 0x05B2 */
            break;
          case 0x08A6:                       /* 0x4A */
            CMP_Y_X;
            if (cc_l(cpu)) mark_done(cpu);   /* jl 0x03C4; jmp 0x05B2 */
            break;
          default:
            recomp_dispatch(cpu, SEG_1984, _t);
            left = 1;
            break;
          } }
        return left;
    }
    /* opcode > 0x4D */
    flags_cmp16(cpu, cpu->ax, 0xB4);         /* cmp ax, 0xB4 */
    if (cc_e(cpu)) {                         /* jne 0x01D4; jmp 0x0302 */
        CMP_X;
        mark = 1;
        if (!cc_l(cpu)) { CMP_Y; mark = cc_l(cpu); } /* jl 0x0320 */
        if (mark) mark_done(cpu);
        return left;
    }
    if (!cc_g(cpu)) {                        /* jg 0x01FE */
        flags_cmp16(cpu, cpu->ax, 0xB1);     /* cmp ax, 0xB1 */
        if (cc_e(cpu)) {                     /* jne 0x01DE; jmp 0x02D0 */
            CMP_X;
            mark = 1;
            if (!cc_e(cpu)) { CMP_Y; mark = cc_e(cpu); } /* je 0x02EE */
            if (mark) mark_done(cpu);
            return left;
        }
        if (!cc_g(cpu)) {                    /* jg 0x01F3 */
            flags_cmp16(cpu, cpu->ax, 0x4E); /* cmp ax, 0x4E */
            if (cc_e(cpu)) {                 /* jne 0x01E8; jmp 0x0583 */
                LES_OBJ
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* mov ax, word es:[bx+0xD3] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov dx, word es:[bx+0xD1] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
                if (cc_g(cpu)) return 0;       /* jg 0x05B2 */
                if (!cc_l(cpu)) {            /* jl 0x059E */
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
                    if (cc_ae(cpu)) return 0;  /* jae 0x05B2 */
                }
                mark_done(cpu);
                return left;
            }
            flags_cmp16(cpu, cpu->ax, 0x5C); /* cmp ax, 0x5C */
            if (cc_e(cpu)) {                 /* jne 0x01F0; jmp 0x049D */
                LES_OBJ
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95))); /* mov bx, word es:[bx+0x95] */
                cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_TABLE))); /* mov ax, word ds:[bx+-0x5748] */
                cpu->bx = bp16(cpu, LOCAL_OBJ_OFF); /* mov bx, word ss:[bp+-0xA] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97))); /* cmp ax, word es:[bx+0x97] */
                if (cc_e(cpu)) mark_done(cpu); /* je 0x04B8; jmp 0x05B2 */
            }
            return 0;                          /* jmp 0x05B2 */
        }
        flags_cmp16(cpu, cpu->ax, 0xB2);     /* cmp ax, 0xB2 */
        if (cc_e(cpu)) {                     /* jne 0x01FB; jmp 0x03FE */
            CMP_X;
            if (!cc_e(cpu)) return 0;          /* je 0x0410; jmp 0x05B2 */
            CMP_Y;
            if (cc_e(cpu)) mark_done(cpu);   /* je 0x041F; jmp 0x05B2 */
        }
        return left;
    }
    flags_cmp16(cpu, cpu->ax, 0xB5);         /* cmp ax, 0xB5 */
    if (cc_e(cpu)) {                         /* jne 0x0206; jmp 0x0433 */
        CMP_X;
        if (!cc_l(cpu)) return 0;              /* jl 0x0445; jmp 0x05B2 */
        CMP_Y;
        if (cc_l(cpu)) mark_done(cpu);       /* jl 0x0454; jmp 0x05B2 */
        return left;
    }
    flags_cmp16(cpu, cpu->ax, 0xB6);         /* cmp ax, 0xB6 */
    if (cc_e(cpu)) {                         /* jne 0x020E; jmp 0x0334 */
        CMP_X;
        mark = 1;
        if (!cc_g(cpu)) { CMP_Y; mark = cc_g(cpu); } /* jg 0x0352 */
        if (mark) mark_done(cpu);
        return left;
    }
    flags_cmp16(cpu, cpu->ax, 0xB7);         /* cmp ax, 0xB7 */
    if (cc_e(cpu)) {                         /* jne 0x0216; jmp 0x0468 */
        CMP_X;
        if (!cc_g(cpu)) return 0;              /* jg 0x047A; jmp 0x05B2 */
        CMP_Y;
        if (cc_g(cpu)) mark_done(cpu);       /* jg 0x0489; jmp 0x05B2 */
    }
    return left;
}

void step_act_objects(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19D34");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x32); /* sub sp, 0x32 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1984);               /* cmp word ds:[0x3DE4], sp; ja; call 0000:31FF */
    set_bp16(cpu, LOCAL_RESULT, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    set_bp8(cpu, LOCAL_MARK, (uint8_t)(0xFF)); /* mov byte ss:[bp+-0x5], 0xFF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_3F62)); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + RANGE_START))); /* mov ax, word ds:[bx+-0x5E56] */
    set_bp16(cpu, LOCAL_FIRST, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_3F62)); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + RANGE_COUNT))); /* add ax, word ds:[bx+-0x5E92] */
    set_bp16(cpu, LOCAL_END, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    cpu->di = bp16(cpu, LOCAL_FIRST);        /* mov di, word ss:[bp+-0xC] */
    object_ptr(cpu);

    /* First pass: timers and movement */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_END)); /* cmp di, word ss:[bp+-0xE] */
        if (cc_ge(cpu)) break;               /* jge 0x0138 */
        RECOMP_TICK(cpu);
        LES_OBJ
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_DISABLED)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
        if (cc_e(cpu)) {                     /* je 0x005B; jmp 0x012A */
            cpu->bx = (uint16_t)(cpu->di);   /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DONE)); /* lea ax, word ss:[bp+-0x32] */
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
            mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
            LES_OBJ
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov ax, word es:[bx+0xD1] */
            cpu->ax = logic16(cpu, cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* or ax, word es:[bx+0xD3] */
            int skip = 0;
            if (!cc_e(cpu)) {                /* je 0x00BF */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* mov ax, word es:[bx+0xD3] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov dx, word es:[bx+0xD1] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
                int due = 1;
                if (!cc_le(cpu)) due = 0;    /* jle 0x008B; jmp 0x012A */
                else if (cc_ne(cpu)) {       /* jne 0x0096 */
                } else {
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
                    if (!cc_be(cpu)) due = 0; /* jbe 0x0096; jmp 0x012A */
                }
                if (due) {
                    LES_OBJ
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3), (uint16_t)(0x0)); /* mov word es:[bx+0xD3], 0x0 */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1), (uint16_t)(0x0)); /* mov word es:[bx+0xD1], 0x0 */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
                    mark_done(cpu);
                } else {
                    skip = 1;
                }
            }
            if (!skip) {
                LES_OBJ
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6))); /* mov al, byte es:[bx+0xD6] */
                cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp dx, word ds:[0x25A] */
                int move = 1;
                if (cc_g(cpu)) move = 0;     /* jg 0x012A */
                else if (!cc_ne(cpu)) {      /* jne 0x00D7 */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258)); /* cmp ax, word ds:[0x258] */
                    if (cc_a(cpu)) move = 0; /* ja 0x012A */
                }
                if (move) {
                    LES_OBJ
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8D), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8D], ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8F], ax */
                    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91)), 0x0); /* cmp byte es:[bx+0x91], 0x0 */
                    if (!cc_e(cpu)) {        /* je 0x0101 */
                        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91))); /* mov al, byte es:[bx+0x91] */
                        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), cpu->ax)); /* add word es:[bx+0x89], ax */
                    }
                    LES_OBJ
                    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92)), 0x0); /* cmp byte es:[bx+0x92], 0x0 */
                    if (!cc_e(cpu)) {        /* je 0x0117 */
                        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92))); /* mov al, byte es:[bx+0x92] */
                        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), cpu->ax)); /* add word es:[bx+0x8B], ax */
                    }
                    LES_OBJ
                    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD5))); /* mov al, byte es:[bx+0xD5] */
                    cpu->al = shl8(cpu, cpu->al, 0x1); /* shl al, 0x1 */
                    cpu->al = flags_add8(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0x258)); /* add al, byte ds:[0x258] */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xD6], al */
                }
            }
        }
        cpu->di = inc16(cpu, cpu->di);      /* inc di */
        set_bp16(cpu, LOCAL_OBJ_OFF, flags_add16(cpu, bp16(cpu, LOCAL_OBJ_OFF), OBJ_SIZE)); /* add word ss:[bp+-0xA], 0xEA */
    }

    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1984);                   /* push cs */
    near_call(cpu, fn_19962);                /* call 0xFC2E */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->di = bp16(cpu, LOCAL_FIRST);        /* mov di, word ss:[bp+-0xC] */
    object_ptr(cpu);

    /* Second pass: pending conditions */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_END)); /* cmp di, word ss:[bp+-0xE] */
        if (cc_ge(cpu)) break;               /* jge 0x05EC */
        RECOMP_TICK(cpu);
        LES_OBJ
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_DISABLED)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
        int run = cc_e(cpu);                 /* je 0x016B; jmp 0x05DE */
        if (run) {
            LES_OBJ
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94)), 0x0); /* cmp byte es:[bx+0x94], 0x0 */
            run = cc_ne(cpu);                /* jne 0x0179; jmp 0x05DE */
        }
        if (run) {
            if (dispatch_op(cpu)) return;
            cpu->bx = (uint16_t)(cpu->di);   /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DONE)); /* lea ax, word ss:[bp+-0x32] */
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
            if (!cc_e(cpu)) {                /* je 0x05DE */
                LES_OBJ
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x0)); /* mov byte es:[bx+0x94], 0x0 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95), (uint16_t)(0x0)); /* mov word es:[bx+0x95], 0x0 */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97), (uint16_t)(0x0)); /* mov word es:[bx+0x97], 0x0 */
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
            }
        }
        cpu->di = inc16(cpu, cpu->di);      /* inc di */
        set_bp16(cpu, LOCAL_OBJ_OFF, flags_add16(cpu, bp16(cpu, LOCAL_OBJ_OFF), OBJ_SIZE)); /* add word ss:[bp+-0xA], 0xEA */
    }

    /* Third pass: run the actions of objects whose condition fired */
    cpu->di = bp16(cpu, LOCAL_FIRST);        /* mov di, word ss:[bp+-0xC] */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_END)); /* cmp di, word ss:[bp+-0xE] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) break;               /* jl 0x05F1 */
        cpu->ax = (uint16_t)(cpu->di);       /* mov ax, di */
        cpu->dx = (uint16_t)(OBJ_SIZE);      /* mov dx, 0xEA */
        imul16(cpu, cpu->dx);                /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);       /* mov bx, ax */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJECTS + OBJ_DISABLED)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
        int run = cc_e(cpu);                 /* jne 0x0649 */
        if (run) {
            cpu->bx = (uint16_t)(cpu->di);   /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DONE)); /* lea ax, word ss:[bp+-0x32] */
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
            run = !cc_e(cpu);                /* je 0x0649 */
        }
        if (run) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_580E)); /* mov ax, word ds:[0x580E] */
            set_bp16(cpu, LOCAL_SAVED, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
            mem_write16(cpu, cpu->ds, DG_580E, (uint16_t)(cpu->di)); /* mov word ds:[0x580E], di */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1984, fn_1A4EA); /* call 1A4E:000A */
            pop_args(cpu, 0x2);              /* add sp, 0x2 */
            cpu->ax = bp16(cpu, LOCAL_SAVED); /* mov ax, word ss:[bp+-0x10] */
            mem_write16(cpu, cpu->ds, DG_580E, (uint16_t)(cpu->ax)); /* mov word ds:[0x580E], ax */
            cpu->ax = (uint16_t)(cpu->di);   /* mov ax, di */
            cpu->dx = (uint16_t)(OBJ_SIZE);  /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov dx, word ds:[0x25A] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov bx, word ds:[0x258] */
            cpu->si = (uint16_t)(cpu->ax);   /* mov si, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x565F), (uint16_t)(cpu->dx)); /* mov word ds:[si+-0x565F], dx */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5661), (uint16_t)(cpu->bx)); /* mov word ds:[si+-0x5661], bx */
            set_bp16(cpu, LOCAL_RESULT, (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
        }
        cpu->di = inc16(cpu, cpu->di);      /* inc di */
    }

    cpu->ax = bp16(cpu, LOCAL_RESULT);       /* mov ax, word ss:[bp+-0x4] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_19D34(CPU *cpu) { step_act_objects(cpu); }
