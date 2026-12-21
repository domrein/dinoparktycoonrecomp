/*
 * save_game_to_slot.c - cleaned body of fn_2A6EC (linear 0x2A6EC).
 *
 * Near call (push cs / call near), entry 28FF:16FC. Arguments:
 *   ss:[bp+0x6]            index into the slot byte array
 *   ss:[bp+0x8]:[bp+0xA]   far pointer to the save name
 * Frame of 0x18 bytes: FILE * at [bp-4], ds:0x7053 far at [bp-8], file
 * name at [bp-0x18]. Called from fn_2954F (save/load dialog handling).
 *
 *   check_save_path(2)
 *   sprintf(&[bp-0x18], ds:0x7075 "dinosg.%03d", slot byte ds:[0xBF36][index])
 *   file = open_file(&[bp-0x18], ds:0x7081 "wb+")
 *   fwrite(ds:0x7053 "DINOSG", strlen("DINOSG"), 1, file)
 *   write_save_game(file, name) (near)
 *   close_file(file)
 *   check_save_path(1)
 *   return 1
 *
 * The name save_game_to_slot is inferred from behavior. fn_2A6EC is kept as a one-line shim.
 *
 * src/recomp/fn_2A6EC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2A6EC(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2A6EC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2A6EC_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2A6EC_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x7053)); /* mov word ss:[bp+-0x8], 0x7053 */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7081);            /* mov ax, 0x7081 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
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
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04A5F(cpu);                           /* call 0000:4A5F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_29FEE(cpu);                           /* call 0xF902 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_INDEX           0x6         /* index into the slot byte array */
#define ARG_NAME_OFF        0x8         /* far pointer to the save name: offset */
#define ARG_NAME_SEG        0xA         /* far pointer to the save name: segment */

/* Frame slots */
#define FRAME_LOCALS        0x18
#define LOCAL_FILE_SEG      (-0x2)      /* FILE * from open_file: segment */
#define LOCAL_FILE_OFF      (-0x4)      /* FILE * from open_file: offset */
#define LOCAL_MAGIC_SEG     (-0x6)      /* ds:SAVE_MAGIC: segment */
#define LOCAL_MAGIC_OFF     (-0x8)      /* ds:SAVE_MAGIC: offset */
#define LOCAL_PATH          (-0x18)     /* file name buffer */

/* DGROUP */
#define SLOT_BYTES_OFF      0xBF36      /* far pointer to the slot byte array: offset */
#define SLOT_BYTES_SEG      0xBF38      /* far pointer to the slot byte array: segment */
#define SAVE_MAGIC          0x7053      /* "DINOSG" */
#define SAVE_NAME_FMT       0x7075      /* "dinosg.%03d" */
#define MODE_WRITE          0x7081      /* open mode "wb+" */

/* Linear 0x2A6EC. */
void save_game_to_slot(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2A6EC");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_28FF);

    set_bp16(cpu, LOCAL_MAGIC_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_MAGIC_OFF, SAVE_MAGIC);

    /* check_save_path(2) */
    cpu->ax = 2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, check_save_path);
    pop_args(cpu, 0x2);

    /* sprintf(&[bp-0x18], "dinosg.%03d", slot byte[ARG_INDEX]) */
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
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_PATH); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, fn_05BE8);
    pop_args(cpu, 0xA);

    /* file = open_file(&[bp-0x18], "wb+") */
    push16(cpu, cpu->ds);
    cpu->ax = MODE_WRITE;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_PATH); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, open_file);
    pop_args(cpu, 0x8);
    set_bp16(cpu, LOCAL_FILE_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_FILE_OFF, cpu->ax);

    /* fwrite(SAVE_MAGIC, strlen(SAVE_MAGIC), 1, file) */
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOCAL_MAGIC_SEG));
    push16(cpu, bp16(cpu, LOCAL_MAGIC_OFF));
    far_call(cpu, SEG_28FF, fn_05EE3);
    pop_args(cpu, 0x4);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOCAL_MAGIC_SEG));
    push16(cpu, bp16(cpu, LOCAL_MAGIC_OFF));
    far_call(cpu, SEG_28FF, fn_04A5F);
    pop_args(cpu, 0xC);

    /* write_save_game(file, name) (near call) */
    push16(cpu, bp16(cpu, ARG_NAME_SEG));
    push16(cpu, bp16(cpu, ARG_NAME_OFF));
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG));
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF));
    far_call(cpu, SEG_28FF, write_save_game); /* push cs / call near */
    pop_args(cpu, 0x8);

    push16(cpu, bp16(cpu, LOCAL_FILE_SEG));
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF));
    far_call(cpu, SEG_28FF, close_file);
    pop_args(cpu, 0x4);

    /* check_save_path(1) */
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_28FF, check_save_path);
    pop_args(cpu, 0x2);

    cpu->ax = 1;
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2A6EC: address shim for existing call sites. */
void fn_2A6EC(CPU *cpu) { save_game_to_slot(cpu); }
