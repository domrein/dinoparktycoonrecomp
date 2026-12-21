/*
 * load_game_from_slot.c - cleaned body of fn_2B038 (linear 0x2B038).
 *
 * Near call (push cs / call near), entry 28FF:2048. Argument ss:[bp+0x6]:
 * index into the slot byte array. Frame of 0x1E bytes: FILE * at [bp-4],
 * header bytes at [bp-0xE], file name at [bp-0x1E]. SI saved. Called from
 * fn_2954F (save/load dialog handling) in load mode.
 *
 *   check_save_path(2)
 *   sprintf(&[bp-0x1E], ds:0x7075 "dinosg.%03d", slot byte ds:[0xBF36][index])
 *   file = open_file(&[bp-0x1E], ds:0x7005 "rb")
 *   fread(&[bp-0xE], 6, 1, file)
 *   memcmp(&[bp-0xE], ds:0x7053 "DINOSG", 6) != 0:
 *     check_save_path(1); return 0
 *   reset_park_session_state() (near)
 *   SI = read_save_game(file) (near)
 *   close_file(file)
 *   SI != 0: ds:[0x3C5C] = ds:[0x3C5A]
 *   check_save_path(1)
 *   return SI
 *
 * The name load_game_from_slot is inferred from behavior. fn_2B038 is kept as a one-line shim.
 *
 * src/recomp/fn_2B038_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2B038(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2B038");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1E)); /* sub sp, 0x1E */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2B038_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2B038_000012:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7075);            /* mov ax, 0x7075 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7005);            /* mov ax, 0x7005 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
//     push16(cpu, cpu->ax);                    /* push ax */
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
//     fn_04591(cpu);                           /* call 0000:4591 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7053);            /* mov ax, 0x7053 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05F65(cpu);                           /* call 0000:5F65 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2B038_000099;   /* je 0x0099 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2B038_000099:;
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_290BC(cpu);                           /* call 0xE084 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2A79F(cpu);                           /* call 0xF767 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2B038_0000C4;   /* je 0x00C4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
// L_fn_2B038_0000C4:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_INDEX           0x6         /* index into the slot byte array */

/* Frame slots */
#define FRAME_LOCALS        0x1E
#define LOCAL_FILE_SEG      (-0x2)      /* FILE * from open_file: segment */
#define LOCAL_FILE_OFF      (-0x4)      /* FILE * from open_file: offset */
#define LOCAL_HEADER        (-0xE)      /* header bytes read from the file */
#define LOCAL_PATH          (-0x1E)     /* file name buffer */

/* DGROUP */
#define SLOT_BYTES_OFF      0xBF36      /* far pointer to the slot byte array: offset */
#define SLOT_BYTES_SEG      0xBF38      /* far pointer to the slot byte array: segment */
#define MODE_READ_BIN       0x7005      /* open mode "rb" */
#define SAVE_MAGIC          0x7053      /* "DINOSG" */
#define SAVE_NAME_FMT       0x7075      /* "dinosg.%03d" */
#define PERIOD_DAY          0x3C5A
#define PERIOD_DAY_SAVED    0x3C5C

/* Linear 0x2B038. */
void load_game_from_slot(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B038");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_28FF);

    /* check_save_path(2) */
    cpu->ax = 2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, check_save_path);
    pop_args(cpu, 0x2);

    /* sprintf(&[bp-0x1E], "dinosg.%03d", slot byte[ARG_INDEX]) */
    cpu->bx = mem_read16(cpu, cpu->ds, SLOT_BYTES_OFF);
    cpu->es = mem_read16(cpu, cpu->ds, SLOT_BYTES_SEG);
    cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, ARG_INDEX));
    cpu->al = mem_read8(cpu, cpu->es, cpu->bx);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = SAVE_NAME_FMT;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_PATH); /* lea ax, word ss:[bp+-0x1E] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, fn_05BE8);
    pop_args(cpu, 0xA);

    /* file = open_file(&[bp-0x1E], "rb") */
    push16(cpu, cpu->ds);
    cpu->ax = MODE_READ_BIN;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_PATH); /* lea ax, word ss:[bp+-0x1E] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, open_file);
    pop_args(cpu, 0x8);
    set_bp16(cpu, LOCAL_FILE_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_FILE_OFF, cpu->ax);

    /* fread(&[bp-0xE], 6, 1, file) */
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    cpu->ax = 6;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_HEADER); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, fn_04591);
    pop_args(cpu, 0xC);

    /* memcmp(&[bp-0xE], SAVE_MAGIC, 6) */
    cpu->ax = 6;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = SAVE_MAGIC;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_HEADER); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, fn_05F65);
    pop_args(cpu, 0xA);
    cpu->ax = or16(cpu, cpu->ax, cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {
        /* not a save file: check_save_path(1); return 0 */
        cpu->ax = 1;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_28FF, check_save_path);
        pop_args(cpu, 0x2);
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    far_call(cpu, SEG_28FF, reset_park_session_state); /* push cs / call near */

    /* SI = read_save_game(file) (near call) */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG));
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF));
    far_call(cpu, SEG_28FF, read_save_game); /* push cs / call near */
    pop_args(cpu, 0x4);
    cpu->si = cpu->ax;

    push16(cpu, bp16(cpu, LOCAL_FILE_SEG));
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF));
    far_call(cpu, SEG_28FF, close_file);
    pop_args(cpu, 0x4);

    cpu->si = or16(cpu, cpu->si, cpu->si); /* or si, si */
    if (!cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, PERIOD_DAY);
        mem_write16(cpu, cpu->ds, PERIOD_DAY_SAVED, cpu->ax);
    }

    /* check_save_path(1) */
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, check_save_path);
    pop_args(cpu, 0x2);

    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2B038: address shim for existing call sites. */
void fn_2B038(CPU *cpu) { load_game_from_slot(cpu); }
