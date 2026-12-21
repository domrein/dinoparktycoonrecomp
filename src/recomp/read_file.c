/*
 * read_file.c - cleaned body of fn_19767 (linear 0x19767).
 *
 * Far, entry 195E:0187. Arguments: [bp+6]:[bp+8] far buffer,
 * [bp+0xA] size, [bp+0xC] count, [bp+0xE]:[bp+0x10] far FILE.
 * SI = size, DI = count. One local word [bp-2] (the result).
 *
 * fread(buffer, size, count, file): unless size is 1, the byte count
 * size * count (signed imul) replaces count and size becomes 1; then
 * fn_04591(buffer, size, count, file) does the read. The result AX is
 * stored in [bp-2] but not reloaded, so AX is fn_04591's return value.
 * Used by get_string and the picture / save-game readers.
 *
 * The name read_file is inferred from behavior. fn_19767 is a one-line
 * shim.
 *
 * src/recomp/fn_19767_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_BUF_OFF   0x6    /* far pointer to the buffer */
#define ARG_BUF_SEG   0x8
#define ARG_SIZE      0xA
#define ARG_COUNT     0xC
#define ARG_FILE_OFF  0xE    /* far pointer to the FILE */
#define ARG_FILE_SEG  0x10
#define LOCAL_RESULT  (-0x2) /* fn_04591 result */


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_19767(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_19767");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19767_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19767_000019:;
//     flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
//     if (cc_e(cpu)) goto L_fn_19767_000027;   /* je 0x0027 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->si; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul si */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_19767_000027:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04591(cpu);                           /* call 0000:4591 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void read_file(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_19767");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(bp16(cpu, ARG_SIZE)); /* mov si, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(bp16(cpu, ARG_COUNT)); /* mov di, word ss:[bp+0xC] */
    stack_check(cpu, SEG_195E);

    /* size != 1: read size * count bytes of size 1 */
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (!cc_e(cpu)) {
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        imul16(cpu, cpu->si); /* imul si */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
        cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    }

    /* fn_04591(buffer, size, count, file) */
    push16(cpu, bp16(cpu, ARG_FILE_SEG)); /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF)); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, bp16(cpu, ARG_BUF_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_BUF_OFF)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_195E, fn_04591); /* call 0000:4591 */
    pop_args(cpu, 0xC); /* add sp, 0xC */
    set_bp16(cpu, LOCAL_RESULT, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_19767(CPU *cpu) { read_file(cpu); }
