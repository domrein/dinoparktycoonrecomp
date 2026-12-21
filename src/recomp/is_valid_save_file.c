/*
 * is_valid_save_file.c - cleaned body of fn_29462 (linear 0x29462).
 *
 * Near call (push cs / call near), entry 28FF:0472. Arguments
 * ss:[bp+0x6]:[bp+0x8]: far pointer to the file name. Frame of 0xE bytes:
 * FILE * at [bp-4], 6 header bytes at [bp-0xE]. SI saved. Called from
 * fn_2994D.
 *
 *   fn_033BB(name, 0) != 0 (file not accessible): return 0
 *   file = open_file(name, ds:0x7051 "r")
 *   read_file(&[bp-0xE], 1, 6, file); close_file(file)
 *   byte [bp-8] = 0
 *   return strcmp(&[bp-0xE], ds:0x7053 "DINOSG") == 0 ? 1 : 0
 *
 * The name is_valid_save_file is inferred from behavior. fn_29462 is kept as a one-line shim.
 *
 * src/recomp/fn_29462_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_29462(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_29462");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_29462_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_29462_000012:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_29462_00002B;   /* je 0x002B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_29462_00008A;                  /* jmp 0x008A */
// L_fn_29462_00002B:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7051);            /* mov ax, 0x7051 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x8], 0x0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7053);            /* mov ax, 0x7053 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_29462_000087;   /* je 0x0087 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_29462_00008A;                  /* jmp 0x008A */
// L_fn_29462_000087:;
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_29462_00008A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_NAME_OFF        0x6         /* far pointer to the file name: offset */
#define ARG_NAME_SEG        0x8         /* far pointer to the file name: segment */

/* Frame slots */
#define FRAME_LOCALS        0xE
#define LOCAL_FILE_SEG      (-0x2)      /* FILE * from open_file: segment */
#define LOCAL_FILE_OFF      (-0x4)      /* FILE * from open_file: offset */
#define LOCAL_HEADER_END    (-0x8)      /* header[6]: set to NUL */
#define LOCAL_HEADER        (-0xE)      /* 6 header bytes read from the file */

/* DGROUP strings */
#define MODE_READ           0x7051      /* open mode "r" */
#define SAVE_MAGIC          0x7053      /* "DINOSG" */

/* Linear 0x29462. */
void is_valid_save_file(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29462");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_28FF);

    /* SI = result */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_NAME_SEG));
    push16(cpu, bp16(cpu, ARG_NAME_OFF));
    far_call(cpu, SEG_28FF, fn_033BB); /* access */
    pop_args(cpu, 0x6);
    cpu->ax = or16(cpu, cpu->ax, cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->si = logic16(cpu, 0); /* xor si, si */
    } else {
        /* file = open_file(name, "r") */
        push16(cpu, cpu->ds);
        cpu->ax = MODE_READ;
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, ARG_NAME_SEG));
        push16(cpu, bp16(cpu, ARG_NAME_OFF));
        far_call(cpu, SEG_28FF, open_file);
        pop_args(cpu, 0x8);
        set_bp16(cpu, LOCAL_FILE_SEG, cpu->dx);
        set_bp16(cpu, LOCAL_FILE_OFF, cpu->ax);

        /* read_file(&[bp-0xE], 1, 6, file) */
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        cpu->ax = 1;
        push16(cpu, cpu->ax);
        cpu->ax = 6;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_HEADER); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_28FF, read_file);
        pop_args(cpu, 0xC);

        push16(cpu, bp16(cpu, LOCAL_FILE_SEG));
        push16(cpu, bp16(cpu, LOCAL_FILE_OFF));
        far_call(cpu, SEG_28FF, close_file);
        pop_args(cpu, 0x4);

        set_bp8(cpu, LOCAL_HEADER_END, 0x0);
        push16(cpu, cpu->ds);
        cpu->ax = SAVE_MAGIC;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_HEADER); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_28FF, fn_05E49); /* strcmp */
        pop_args(cpu, 0x8);
        cpu->ax = or16(cpu, cpu->ax, cpu->ax); /* or ax, ax */
        if (!cc_e(cpu)) {
            cpu->si = logic16(cpu, 0); /* xor si, si */
        } else {
            cpu->si = 1;
        }
    }

    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x29462: address shim for existing call sites. */
void fn_29462(CPU *cpu) { is_valid_save_file(cpu); }
