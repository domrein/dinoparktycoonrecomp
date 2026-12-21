/*
 * load_sprite_control.c - cleaned body of fn_0E359 (linear 0x0E359).
 *
 * Far (retf), entry 0D88:0AD9; reached by near calls that push CS and
 * 0xFFFF. Arguments: file handle ss:[bp+6]:[bp+8] (far) and the
 * destination 0x19-byte entry ss:[bp+0xA]:[bp+0xC] (far). BP, SI, DI
 * saved; 0x64 bytes of locals (message buffer at [bp-0x64]). Stack check.
 * Called from fn_0E281 and from fn_0E4CB (once per entry of a level).
 *
 * Reads one sprite control record from the open file into the entry:
 *   - read_file(ds:0xA15C, 2, 8, handle): 8-byte header into ds:0xA15C;
 *     if not 8 bytes: fn_05BE8 formats the message and fatal_exit;
 *   - copy the header into the entry: +0 word, +2 byte, +3 word, +5 word,
 *     +7 byte, +8 byte, +0x11 word (ds:[0xA168]), +0x13 word (ds:[0xA16A]);
 *   - DI = ds:[0xA168] + ds:[0xA16A]; entry handle at +0x15 =
 *     alloc_handle(DI, 0, 0x20, 0, 0); data pointer at +0xD and +9 =
 *     lock_handle(handle);
 *   - entry word +0xD += ds:[0xA168]; read_file(entry +9, 1, ds:[0xA168],
 *     file); read_file(entry +0xD, 1, ds:[0xA16A], file); each short read
 *     calls fatal_exit with ds:0x40EB;
 *   - if byte ds:[0x3C4A] (video mode) == 2: entry word +0x13 = DI;
 *   - unlock_handle(entry handle at +0x15).
 * Returns AX = 1.
 *
 * The name load_sprite_control is inferred from behavior (the fatal
 * message at ds:0x40EB). fn_0E359 is a one-line shim.
 *
 * src/recomp/fn_0E359_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FILE_OFF   0x6
#define ARG_FILE_SEG   0x8
#define ARG_ENTRY_OFF  0xA
#define ARG_ENTRY_SEG  0xC
#define LOCAL_MSG      (-0x64)  /* message buffer */
#define DG_HEADER      0xA15C   /* 8-byte header read from the file */
#define HDR_LEN_A      0xA168   /* word: first data length */
#define HDR_LEN_B      0xA16A   /* word: second data length */
#define DG_VIDEO_MODE  0x3C4A   /* byte */
#define MSG_HEADER     0x40D2
#define MSG_DATA       0x40EB
#define ALLOC_FLAGS    0x20

/* les bx, ss:[bp+off] */
#define LES_BX_BP(off) do { \
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + (off))); \
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + (off) + 2)); \
} while (0)

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E359(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E359");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E359_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E359_000013:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA15C);            /* mov ax, 0xA15C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x10);         /* cmp si, 0x10 */
//     if (cc_e(cpu)) goto L_fn_0E359_000054;   /* je 0x0054 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x40D2);            /* mov ax, 0x40D2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0E359_000054:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA15C)); /* mov ax, word ds:[0xA15C] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA15E)); /* mov al, byte ds:[0xA15E] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x2], al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA160)); /* mov ax, word ds:[0xA160] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x3], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA162)); /* mov ax, word ds:[0xA162] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x5], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA164)); /* mov al, byte ds:[0xA164] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x7], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA166)); /* mov al, byte ds:[0xA166] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x8], al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x11], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov ax, word ds:[0xA16A] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x13], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x17], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x15], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xF], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xB], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB))); /* push word es:[bx+0xB] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9))); /* push word es:[bx+0x9] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA168)); /* cmp si, word ds:[0xA168] */
//     if (cc_e(cpu)) goto L_fn_0E359_000112;   /* je 0x0112 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x40EB);            /* mov ax, 0x40EB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0E359_000112:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA16A)); /* push word ds:[0xA16A] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF))); /* push word es:[bx+0xF] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD))); /* push word es:[bx+0xD] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA16A)); /* cmp si, word ds:[0xA16A] */
//     if (cc_e(cpu)) goto L_fn_0E359_000148;   /* je 0x0148 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x40EB);            /* mov ax, 0x40EB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0E359_000148:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0E359_000156;  /* jne 0x0156 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), (uint16_t)(cpu->di)); /* mov word es:[bx+0x13], di */
// L_fn_0E359_000156:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void load_sprite_control(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E359");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x64); /* sub sp, 0x64 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0D88);

    /* Read the 8-byte header into ds:0xA15C */
    push16(cpu, bp16(cpu, ARG_FILE_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF));    /* push word ss:[bp+0x6] */
    cpu->ax = 0x8;                           /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x2;                           /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = DG_HEADER;                     /* mov ax, 0xA15C */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    cpu->si = cpu->ax;                       /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x10);         /* cmp si, 0x10 */
    if (cc_ne(cpu)) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = MSG_HEADER;                /* mov ax, 0x40D2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_MSG); /* lea ax, [bp-0x64] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_05BE8);   /* call 0000:5BE8 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_MSG); /* lea ax, [bp-0x64] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_0F4FE);   /* call fatal_exit */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
    }

    /* Copy the header into the entry */
    LES_BX_BP(ARG_ENTRY_OFF);                /* les bx, [bp+0xA] */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_HEADER); /* mov ax, word ds:[0xA15C] */
    mem_write16(cpu, cpu->es, cpu->bx, cpu->ax); /* mov es:[bx], ax */
    cpu->al = mem_read8(cpu, cpu->ds, DG_HEADER + 2); /* mov al, byte ds:[0xA15E] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->al); /* mov es:[bx+0x2], al */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_HEADER + 4); /* mov ax, word ds:[0xA160] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), cpu->ax); /* mov es:[bx+0x3], ax */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_HEADER + 6); /* mov ax, word ds:[0xA162] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5), cpu->ax); /* mov es:[bx+0x5], ax */
    cpu->al = mem_read8(cpu, cpu->ds, DG_HEADER + 8); /* mov al, byte ds:[0xA164] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7), cpu->al); /* mov es:[bx+0x7], al */
    cpu->al = mem_read8(cpu, cpu->ds, DG_HEADER + 10); /* mov al, byte ds:[0xA166] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), cpu->al); /* mov es:[bx+0x8], al */
    cpu->ax = mem_read16(cpu, cpu->ds, HDR_LEN_A); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11), cpu->ax); /* mov es:[bx+0x11], ax */
    cpu->ax = mem_read16(cpu, cpu->ds, HDR_LEN_B); /* mov ax, word ds:[0xA16A] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), cpu->ax); /* mov es:[bx+0x13], ax */

    /* DI = length A + length B; allocate and lock a handle of that size */
    cpu->ax = mem_read16(cpu, cpu->ds, HDR_LEN_A); /* mov ax, word ds:[0xA168] */
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HDR_LEN_B)); /* add ax, word ds:[0xA16A] */
    cpu->di = cpu->ax;                       /* mov di, ax */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    cpu->dx = logic16(cpu, 0);               /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = ALLOC_FLAGS;                   /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    far_call(cpu, SEG_0D88, fn_2EF2B);       /* call alloc_handle */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */
    LES_BX_BP(ARG_ENTRY_OFF);                /* les bx, [bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17), cpu->dx); /* mov es:[bx+0x17], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15), cpu->ax); /* mov es:[bx+0x15], ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    far_call(cpu, SEG_0D88, fn_2F498);       /* call lock_handle */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    LES_BX_BP(ARG_ENTRY_OFF);                /* les bx, [bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), cpu->dx); /* mov es:[bx+0xF], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), cpu->ax); /* mov es:[bx+0xD], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), cpu->dx); /* mov es:[bx+0xB], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), cpu->ax); /* mov es:[bx+0x9], ax */

    /* Read length A bytes at the data pointer */
    cpu->ax = mem_read16(cpu, cpu->ds, HDR_LEN_A); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add es:[bx+0xD], ax */
    push16(cpu, bp16(cpu, ARG_FILE_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF));    /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB))); /* push word es:[bx+0xB] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9))); /* push word es:[bx+0x9] */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    cpu->si = cpu->ax;                       /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HDR_LEN_A)); /* cmp si, word ds:[0xA168] */
    if (cc_ne(cpu)) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = MSG_DATA;                  /* mov ax, 0x40EB */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_0F4FE);   /* call fatal_exit */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
    }

    /* Read length B bytes at the second pointer */
    push16(cpu, bp16(cpu, ARG_FILE_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF));    /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, HDR_LEN_B)); /* push word ds:[0xA16A] */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    LES_BX_BP(ARG_ENTRY_OFF);                /* les bx, [bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF))); /* push word es:[bx+0xF] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD))); /* push word es:[bx+0xD] */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    cpu->si = cpu->ax;                       /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HDR_LEN_B)); /* cmp si, word ds:[0xA16A] */
    if (cc_ne(cpu)) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = MSG_DATA;                  /* mov ax, 0x40EB */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_0F4FE);   /* call fatal_exit */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
    }

    /* Video mode 2: entry word +0x13 = total length */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_VIDEO_MODE), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_e(cpu)) {
        LES_BX_BP(ARG_ENTRY_OFF);            /* les bx, [bp+0xA] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13), cpu->di); /* mov es:[bx+0x13], di */
    }
    LES_BX_BP(ARG_ENTRY_OFF);                /* les bx, [bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
    far_call(cpu, SEG_0D88, fn_2F5A7);       /* call unlock_handle */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0E359(CPU *cpu) { load_sprite_control(cpu); }
