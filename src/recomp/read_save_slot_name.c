/*
 * read_save_slot_name.c - cleaned body of fn_2994D (linear 0x2994D, 28FF:095D).
 *
 * Near call (push cs / call) from run_save_load_dialog (fn_29A05).
 * Arguments: dest far pointer ss:[bp+6]/ss:[bp+8], file name far pointer
 * ss:[bp+0xA]/ss:[bp+0xC], slot byte ss:[bp+0xE]. Frame of 4 bytes (file
 * handle bp-4/bp-2). SI saved. Stack check.
 *
 *   if is_valid_save_file(name) (fn_29462) == 0: return -1
 *   f = open_file(name, ds:0x7051 "r") (fn_196CF)
 *   seek_file(f, 6, 1) (fn_19801)
 *   read_file(dest, 0x1E, 1, f) (fn_19767); dest[0x1E] = 0
 *   close_file(f) (fn_1972E)
 *   slot bytes ds:[0xBF36][ds:[0xBF3A]] = slot byte; ds:[0xBF3A]++
 *   return far_strlen_or_zero(dest) (fn_05EE3)
 *
 * The name read_save_slot_name is inferred from behavior. fn_2994D is a
 * one-line shim.
 *
 * src/recomp/fn_2994D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2994D(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2994D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2994D_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2994D_000012:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_29462(cpu);                           /* call 0xFB15 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2994D_000026;  /* jne 0x0026 */
//     goto L_fn_2994D_0000AE;                  /* jmp 0x00AE */
// L_fn_2994D_000026:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7051);            /* mov ax, 0x7051 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint8_t)(0x0)); /* mov byte es:[bx+0x1E], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_2994D_0000B1;                  /* jmp 0x00B1 */
// L_fn_2994D_0000AE:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_2994D_0000B1:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_DEST_OFF   0x6
#define ARG_DEST_SEG   0x8
#define ARG_FILE_OFF   0xA
#define ARG_FILE_SEG   0xC
#define ARG_SLOT       0xE
#define LOCAL_FH_OFF   (-0x4)
#define LOCAL_FH_SEG   (-0x2)
#define READ_MODE      0x7051  /* ds: "r" */
#define SLOT_BYTES_OFF 0xBF36  /* far pointer to the slot byte array: offset */
#define SLOT_BYTES_SEG 0xBF38
#define SLOT_COUNT     0xBF3A

/* Linear 0x2994D. */
void read_save_slot_name(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2994D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_28FF);

    push16(cpu, bp16(cpu, ARG_FILE_SEG));
    push16(cpu, bp16(cpu, ARG_FILE_OFF));
    push16(cpu, SEG_28FF);                   /* push cs */
    near_call(cpu, fn_29462);                /* is_valid_save_file */
    pop_args(cpu, 0x4);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (cc_ne(cpu)) {
        push16(cpu, cpu->ds);
        cpu->ax = READ_MODE;
        push16(cpu, cpu->ax);                /* ds:0x7051 "r" */
        push16(cpu, bp16(cpu, ARG_FILE_SEG));
        push16(cpu, bp16(cpu, ARG_FILE_OFF));
        far_call(cpu, SEG_28FF, fn_196CF);    /* open_file */
        pop_args(cpu, 0x8);
        set_bp16(cpu, LOCAL_FH_SEG, cpu->dx);
        set_bp16(cpu, LOCAL_FH_OFF, cpu->ax);
        cpu->ax = 0x1;
        push16(cpu, cpu->ax);                /* whence 1 */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->dx = 0x6;
        push16(cpu, cpu->ax);                /* offset high 0 */
        push16(cpu, cpu->dx);                /* offset low 6 */
        push16(cpu, bp16(cpu, LOCAL_FH_SEG));
        push16(cpu, bp16(cpu, LOCAL_FH_OFF));
        far_call(cpu, SEG_28FF, fn_19801);    /* seek_file */
        pop_args(cpu, 0xA);
        push16(cpu, bp16(cpu, LOCAL_FH_SEG));
        push16(cpu, bp16(cpu, LOCAL_FH_OFF));
        cpu->ax = 0x1;
        push16(cpu, cpu->ax);                /* count 1 */
        cpu->ax = 0x1E;
        push16(cpu, cpu->ax);                /* size 0x1E */
        push16(cpu, bp16(cpu, ARG_DEST_SEG));
        push16(cpu, bp16(cpu, ARG_DEST_OFF));
        far_call(cpu, SEG_28FF, fn_19767);    /* read_file */
        pop_args(cpu, 0xC);
        { uint16_t _o = bp16(cpu, ARG_DEST_OFF); uint16_t _s = bp16(cpu, ARG_DEST_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), 0x0);
        push16(cpu, bp16(cpu, LOCAL_FH_SEG));
        push16(cpu, bp16(cpu, LOCAL_FH_OFF));
        far_call(cpu, SEG_28FF, fn_1972E);    /* close_file */
        pop_args(cpu, 0x4);
        { uint16_t _o = mem_read16(cpu, cpu->ds, SLOT_BYTES_OFF); uint16_t _s = mem_read16(cpu, cpu->ds, SLOT_BYTES_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
        cpu->bx = flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, SLOT_COUNT));
        cpu->al = bp8(cpu, ARG_SLOT);
        mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
        mem_write16(cpu, cpu->ds, SLOT_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, SLOT_COUNT)));
        push16(cpu, bp16(cpu, ARG_DEST_SEG));
        push16(cpu, bp16(cpu, ARG_DEST_OFF));
        far_call(cpu, SEG_28FF, fn_05EE3);    /* far_strlen_or_zero */
        pop_args(cpu, 0x4);
        cpu->si = cpu->ax;
    } else {
        cpu->si = 0xFFFF;
    }
    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);
}

/* 0x2994D: address shim for existing call sites. */
void fn_2994D(CPU *cpu) { read_save_slot_name(cpu); }
