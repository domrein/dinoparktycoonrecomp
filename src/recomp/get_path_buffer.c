/*
 * get_path_buffer.c - cleaned body of fn_0CC83 (linear 0x0CC83).
 *
 * Far, entry 0C6A:05E3. Argument: which ss:[bp+6]. Frame of 4 bytes: the
 * local far pointer [bp-4]:[bp-2] (offset, segment). Stack check. Called
 * twice from game_startup (fn_0C6A6), both times with 2.
 *
 * Returns in DX:AX a far pointer to one of the three path buffers that
 * check_save_path (fn_0CCD7) selects by the same index:
 *   0 -> ds:0x9A0A, 1 -> ds:0x99BA, 2 -> ds:0x996A, anything else -> 0:0.
 *
 * The name get_path_buffer is inferred from behavior. fn_0CC83 is a
 * one-line shim.
 *
 * src/recomp/fn_0CC83_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_WHICH   0x6
#define PTR_OFF     (-0x4)  /* local far pointer: offset */
#define PTR_SEG     (-0x2)  /* local far pointer: segment */
#define PATH_BUF_0  0x9A0A
#define PATH_BUF_1  0x99BA
#define PATH_BUF_2  0x996A
// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0CC83(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CC83");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CC83_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CC83_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0CC83_00002E;   /* je 0x002E */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0CC83_000038;   /* je 0x0038 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0CC83_000042;   /* je 0x0042 */
//     goto L_fn_0CC83_00004A;                  /* jmp 0x004A */
// L_fn_0CC83_00002E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9A0A)); /* mov word ss:[bp+-0x4], 0x9A0A */
//     goto L_fn_0CC83_00004A;                  /* jmp 0x004A */
// L_fn_0CC83_000038:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x99BA)); /* mov word ss:[bp+-0x4], 0x99BA */
//     goto L_fn_0CC83_00004A;                  /* jmp 0x004A */
// L_fn_0CC83_000042:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x996A)); /* mov word ss:[bp+-0x4], 0x996A */
// L_fn_0CC83_00004A:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void get_path_buffer(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CC83");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    stack_check(cpu, SEG_0C6A);

    set_bp16(cpu, PTR_SEG, 0x0);             /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, PTR_OFF, 0x0);             /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = bp16(cpu, ARG_WHICH);          /* mov ax, word ss:[bp+0x6] */
    flags_logic16(cpu, cpu->ax);             /* or ax, ax */
    if (cc_e(cpu)) {
        set_bp16(cpu, PTR_SEG, cpu->ds);     /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, PTR_OFF, PATH_BUF_0);  /* mov word ss:[bp+-0x4], 0x9A0A */
    } else {
        flags_cmp16(cpu, cpu->ax, 0x1);      /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            set_bp16(cpu, PTR_SEG, cpu->ds); /* mov word ss:[bp+-0x2], ds */
            set_bp16(cpu, PTR_OFF, PATH_BUF_1); /* mov word ss:[bp+-0x4], 0x99BA */
        } else {
            flags_cmp16(cpu, cpu->ax, 0x2);  /* cmp ax, 0x2 */
            if (cc_e(cpu)) {
                set_bp16(cpu, PTR_SEG, cpu->ds); /* mov word ss:[bp+-0x2], ds */
                set_bp16(cpu, PTR_OFF, PATH_BUF_2); /* mov word ss:[bp+-0x4], 0x996A */
            }
        }
    }
    cpu->dx = bp16(cpu, PTR_SEG);            /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = bp16(cpu, PTR_OFF);            /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0CC83(CPU *cpu) { get_path_buffer(cpu); }
