/*
 * step_level_object_scripts.c - cleaned body of fn_1A39A (linear 0x1A39A).
 *
 * Far, entry 1984:0B5A. No arguments. BP, SI and DI are saved; 0x28 bytes
 * of locals: a word array at [bp-0x28] indexed by object index, start
 * [bp-6], result [bp-4], saved current object ds:[0x580E] at [bp-2].
 * Stack check. Called from run_view_event_loop and the intro cards.
 *
 * Runs the scripts of the current view level's objects, cur =
 * ds:[0x3F62]: objects si = ds:0xA1AA[cur] .. ds:0xA1AA[cur] +
 * ds:0xA16E[cur] - 1 (signed compares). For each object whose 0xEA-byte
 * record ds:0xA8F8[si] has byte +0xE9 == 0:
 *   array[si] = 0
 *   if byte +0x93 != 0: array[si] = 1
 *   else:
 *     ds:[0x580E] = si (current object)
 *     if the first byte of the object's script (far pointer at +0) != 3:
 *       do array[si] = step_object_script fn_1A4EA(1) while it is 0
 *       byte +0x93 = 1
 * Then for the same objects: if byte +0xE9 == 0 and array[si] == 1,
 * result = 1. ds:[0x580E] is restored; AX = result.
 *
 * The name step_level_object_scripts is inferred from behavior. fn_1A39A
 * is a one-line shim.
 *
 * src/recomp/fn_1A39A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1A39A(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_1A39A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x28)); /* sub sp, 0x28 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A39A_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A39A_000013:;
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
//     goto L_fn_1A39A_0000C8;                  /* jmp 0x00C8 */
// L_fn_1A39A_00003D:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1A39A_0000C7;  /* jne 0x00C7 */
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
//     if (cc_e(cpu)) goto L_fn_1A39A_00007F;   /* je 0x007F */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
//     goto L_fn_1A39A_0000C7;                  /* jmp 0x00C7 */
// L_fn_1A39A_00007F:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x5708) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+-0x5708] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3); /* cmp byte es:[bx], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1A39A_0000C7;   /* je 0x00C7 */
// L_fn_1A39A_000092:;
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
//     if (cc_e(cpu)) goto L_fn_1A39A_000092;   /* je 0x0092 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5675), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x5675], 0x1 */
// L_fn_1A39A_0000C7:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1A39A_0000C8:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     if (cc_ge(cpu)) goto L_fn_1A39A_0000CF;  /* jge 0x00CF */
//     RECOMP_TICK(cpu);
//     goto L_fn_1A39A_00003D;                  /* jmp 0x003D */
// L_fn_1A39A_0000CF:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov si, word ss:[bp+-0x6] */
//     goto L_fn_1A39A_0000F9;                  /* jmp 0x00F9 */
// L_fn_1A39A_0000D4:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1A39A_0000F8;  /* jne 0x00F8 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1A39A_0000F8;  /* jne 0x00F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
// L_fn_1A39A_0000F8:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1A39A_0000F9:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1A39A_0000D4;   /* jl 0x00D4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x580E, (uint16_t)(cpu->ax)); /* mov word ds:[0x580E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_ARRAY        (-0x28) /* word array indexed by object index */
#define LOCAL_START        (-0x6)
#define LOCAL_RESULT       (-0x4)
#define LOCAL_SAVED_OBJ    (-0x2)
#define FRAME_LOCALS       0x28
#define CUR_LEVEL          0x3F62   /* current view level */
#define CUR_OBJECT         0x580E   /* current object index */
#define LEVEL_FIRST_ITEM   (-0x5E56) /* ds:0xA1AA[level] */
#define LEVEL_ITEM_COUNT   (-0x5E92) /* ds:0xA16E[level] */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_SCRIPT_PTR     (-0x5708) /* ds:0xA8F8 + 0x00: far pointer to the script */
#define OBJ_STEPPED        (-0x5675) /* ds:0xA8F8 + 0x93: byte */
#define OBJ_SKIP           (-0x561F) /* ds:0xA8F8 + 0xE9: byte */
#define SCRIPT_END         0x3

/* word ss:[bp-0x28 + si * 2]: bx = si << 1; bx += &array; */
#define ARRAY_AT_SI(cpu) \
    do { \
        cpu->bx = (uint16_t)(cpu->si); \
        cpu->bx = shl16(cpu, cpu->bx, 0x1); \
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_ARRAY)); \
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); \
    } while (0)

/* bx = si * 0xEA */
#define BX_RECORD_SI(cpu) \
    do { \
        cpu->ax = (uint16_t)(cpu->si); \
        cpu->dx = (uint16_t)(OBJECT_RECORD_SIZE); \
        imul16(cpu, cpu->dx); \
        cpu->bx = (uint16_t)(cpu->ax); \
    } while (0)

void step_level_object_scripts(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_1A39A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x28 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1984);

    /* start = ds:0xA1AA[cur]; end (DI) = start + ds:0xA16E[cur] */
    set_bp16(cpu, LOCAL_RESULT, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ITEM))); /* mov ax, word ds:[bx+-0x5E56] */
    set_bp16(cpu, LOCAL_START, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_ITEM_COUNT)))); /* add ax, word ds:[bx+-0x5E92] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_OBJECT)); /* mov ax, word ds:[0x580E] */
    set_bp16(cpu, LOCAL_SAVED_OBJ, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->si = (uint16_t)(bp16(cpu, LOCAL_START)); /* mov si, word ss:[bp+-0x6] */

    /* First pass: step each object's script. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);  /* cmp si, di */
        if (!cc_l(cpu))                      /* jge 0x00CF */
            break;
        RECOMP_TICK(cpu);

        BX_RECORD_SI(cpu);
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SKIP)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x00C7 */
            ARRAY_AT_SI(cpu);
            mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
            mem_write16(cpu, cpu->ds, CUR_OBJECT, (uint16_t)(cpu->si)); /* mov word ds:[0x580E], si */
            BX_RECORD_SI(cpu);
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_STEPPED)), 0x0); /* cmp byte ds:[bx+-0x5675], 0x0 */
            if (!cc_e(cpu)) {                /* je 0x007F */
                ARRAY_AT_SI(cpu);
                mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
            } else {
                BX_RECORD_SI(cpu);
                { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SCRIPT_PTR)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + OBJ_SCRIPT_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+-0x5708] */
                flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), SCRIPT_END); /* cmp byte es:[bx], 0x3 */
                if (!cc_e(cpu)) {            /* je 0x00C7 */
                    do {
                        cpu->ax = (uint16_t)(0x1); /* mov ax, 0x1 */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_1984, fn_1A4EA); /* call 1A4E:000A */
                        pop_args(cpu, 0x2);  /* add sp, 0x2 */
                        uint16_t result = cpu->ax; /* AX (the result) is kept across the lea below */
                        ARRAY_AT_SI(cpu);
                        mem_write16(cpu, cpu->ss, cpu->bx, result); /* mov word ss:[bx], ax */
                        ARRAY_AT_SI(cpu);
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
                        RECOMP_TICK(cpu);
                    } while (cc_e(cpu));     /* je 0x0092 */
                    BX_RECORD_SI(cpu);
                    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_STEPPED), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x5675], 0x1 */
                }
            }
        }
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }

    /* Second pass: result = 1 if any object has array[si] == 1. */
    cpu->si = (uint16_t)(bp16(cpu, LOCAL_START)); /* mov si, word ss:[bp+-0x6] */
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);  /* cmp si, di */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x00D4 */
            break;
        BX_RECORD_SI(cpu);
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SKIP)), 0x0); /* cmp byte ds:[bx+-0x561F], 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x00F8 */
            ARRAY_AT_SI(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
            if (cc_e(cpu))                   /* jne 0x00F8 */
                set_bp16(cpu, LOCAL_RESULT, (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
        }
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }

    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_SAVED_OBJ)); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, CUR_OBJECT, (uint16_t)(cpu->ax)); /* mov word ds:[0x580E], ax */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_RESULT)); /* mov ax, word ss:[bp+-0x4] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1A39A(CPU *cpu) { step_level_object_scripts(cpu); }
