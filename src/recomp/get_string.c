/*
 * get_string.c - cleaned body of fn_195ED (linear 0x195ED).
 *
 * Far, entry 195E:000D. One word argument: the string number at
 * ss:[bp+0x6]. Four local words.
 *
 * Reads string number n from "strings.dat":
 *   - fn_196CF("strings.dat" ds:0x57CA, "rb" ds:0x57D6) opens the file;
 *   - fn_19801(file, n * 4, 0) seeks to the n-th 4-byte index entry;
 *   - fn_19767 reads the 4-byte file offset of the string into
 *     ss:[bp-8]:[bp-6];
 *   - fn_19801(file, offset, 0) seeks there;
 *   - fn_040BC reads up to 0x100 bytes into the buffer far ds:[0xA27A];
 *   - if the last byte read (length - 1, far_strlen_or_zero) is '\n', it
 *     is replaced by 0;
 *   - close_file(file);
 *   - returns DX:AX = the buffer far ds:[0xA27A].
 *
 * The name get_string is inferred from behavior (callers use it as the
 * string table lookup for messages). fn_195ED is a one-line shim.
 *
 * src/recomp/fn_195ED_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_N         0x6     /* string number */
#define LOCAL_OFS_LO  (-0x8)  /* file offset of the string, low word */
#define LOCAL_OFS_HI  (-0x6)  /* file offset of the string, high word */
#define LOCAL_FILE_OFF (-0x4) /* FILE far pointer */
#define LOCAL_FILE_SEG (-0x2)
#define STR_STRINGS_DAT 0x57CA /* "strings.dat" */
#define STR_RB          0x57D6 /* "rb" */
#define STRING_BUF      0xA27A /* far pointer: string buffer */

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_195ED(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_195ED");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_195ED_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_195ED_000011:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57D6);            /* mov ax, 0x57D6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57CA);            /* mov ax, 0x57CA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_195E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_196CF(cpu);                           /* call 0x00E2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_195E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_19801(cpu);                           /* call 0x0214 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_195E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_19767(cpu);                           /* call 0x017A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_195E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_19801(cpu);                           /* call 0x0214 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27C)); /* push word ds:[0xA27C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27A)); /* push word ds:[0xA27A] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_040BC(cpu);                           /* call 0000:40BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27C)); /* push word ds:[0xA27C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27A)); /* push word ds:[0xA27A] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA27A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA27A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA27A] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xA); /* cmp byte es:[bx], 0xA */
//     if (cc_ne(cpu)) goto L_fn_195ED_0000C9;  /* jne 0x00C9 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27C)); /* push word ds:[0xA27C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA27A)); /* push word ds:[0xA27A] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA27A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA27A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA27A] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
// L_fn_195ED_0000C9:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_195E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1972E(cpu);                           /* call 0x0141 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA27C)); /* mov dx, word ds:[0xA27C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA27A)); /* mov ax, word ds:[0xA27A] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void get_string(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_195ED");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    stack_check(cpu, SEG_195E);

    /* file = fopen("strings.dat", "rb") */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_RB);            /* mov ax, 0x57D6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_STRINGS_DAT);   /* mov ax, 0x57CA */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    far_call(cpu, SEG_195E, fn_196CF); /* push cs / call near 0x00E2 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    set_bp16(cpu, LOCAL_FILE_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_FILE_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */

    /* Seek to the index entry n * 4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_N)); /* mov ax, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF)); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_195E, fn_19801); /* push cs / call near 0x0214 */
    pop_args(cpu, 0xA); /* add sp, 0xA */

    /* Read the 4-byte file offset of the string */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF)); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_OFS_LO)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    far_call(cpu, SEG_195E, fn_19767); /* push cs / call near 0x017A */
    pop_args(cpu, 0xC); /* add sp, 0xC */

    /* Seek to the string */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, LOCAL_OFS_HI)); /* push word ss:[bp+-0x6] */
    push16(cpu, bp16(cpu, LOCAL_OFS_LO)); /* push word ss:[bp+-0x8] */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF)); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_195E, fn_19801); /* push cs / call near 0x0214 */
    pop_args(cpu, 0xA); /* add sp, 0xA */

    /* Read up to 0x100 bytes into the string buffer */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF)); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF + 2)); /* push word ds:[0xA27C] */
    push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF)); /* push word ds:[0xA27A] */
    far_call(cpu, SEG_195E, fn_040BC); /* call 0000:40BC */
    pop_args(cpu, 0xA); /* add sp, 0xA */

    /* Drop a trailing newline */
    push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF + 2)); /* push word ds:[0xA27C] */
    push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF)); /* push word ds:[0xA27A] */
    far_call(cpu, SEG_195E, fn_05EE3); /* call 0000:5EE3 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, STRING_BUF); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(STRING_BUF + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA27A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xA); /* cmp byte es:[bx], 0xA */
    if (cc_e(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF + 2)); /* push word ds:[0xA27C] */
        push16(cpu, mem_read16(cpu, cpu->ds, STRING_BUF)); /* push word ds:[0xA27A] */
        far_call(cpu, SEG_195E, fn_05EE3); /* call 0000:5EE3 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        { uint16_t _o = mem_read16(cpu, cpu->ds, STRING_BUF); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(STRING_BUF + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA27A] */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
        mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    }

    /* Close the file and return the buffer */
    push16(cpu, bp16(cpu, LOCAL_FILE_SEG)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_OFF)); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_195E, fn_1972E); /* push cs / call near 0x0141 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, STRING_BUF + 2)); /* mov dx, word ds:[0xA27C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STRING_BUF)); /* mov ax, word ds:[0xA27A] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_195ED(CPU *cpu) { get_string(cpu); }
