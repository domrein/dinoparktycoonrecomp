/*
 * play_view_music.c - cleaned body of fn_0B666 (linear 0x0B666).
 *
 * Far, entry 0B29:03D6. No arguments, no frame (no push bp). Stack check.
 * Called from run_view_event_loop (fn_0B73A), office_report_handler and
 * the port's settings code.
 *
 * Starts the music of the current view: the view mode ds:[0x3C5A]
 * indexes the byte table ds:0x3C8B of music numbers. When that number
 * differs from the loaded one ds:[0x3C89], fn_086FD loads the tune named
 * by the far pointer table ds:0x3C71 (4-byte entries: DINO5A.XMI,
 * DINOCITY.XMI, DINOFKEY.XMI, EXTINCT.XMI, DINOPARK.XMI, AUCTION.XMI) and
 * ds:[0x3C89] takes the new number. Then fn_089F8(0) and
 * fn_087F5(byte ds:[0x3DFF] * 9, 1).
 *
 * The name play_view_music is inferred from behavior. fn_0B666 is a
 * one-line shim.
 *
 * src/recomp/fn_0B666_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_VIEW_MODE    0x3C5A  /* word: current view mode */
#define VIEW_MUSIC      0x3C8B  /* byte table: music number per view mode */
#define DG_MUSIC_LOADED 0x3C89  /* word: music number currently loaded */
#define MUSIC_NAMES     0x3C71  /* far pointer table of tune file names */
#define DG_MUSIC_VOL    0x3DFF  /* byte: music volume */
// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B666(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B666");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B666_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B666_00000B:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
//     if (cc_e(cpu)) goto L_fn_0B666_000044;   /* je 0x0044 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C73))); /* push word ds:[bx+0x3C73] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C71))); /* push word ds:[bx+0x3C71] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_086FD(cpu);                           /* call 0862:00DD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C89, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C89], ax */
// L_fn_0B666_000044:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_089F8(cpu);                           /* call 0862:03D8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_087F5(cpu);                           /* call 0862:01D5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void play_view_music(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B666");
    stack_check(cpu, SEG_0B29);

    /* Load the view's tune when it is not the loaded one */
    cpu->bx = mem_read16(cpu, cpu->ds, DG_VIEW_MODE); /* mov bx, word ds:[0x3C5A] */
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + VIEW_MUSIC)); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_MUSIC_LOADED)); /* cmp ax, word ds:[0x3C89] */
    if (!cc_e(cpu)) {
        cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + VIEW_MUSIC)); /* mov al, byte ds:[bx+0x3C8B] */
        cpu->ah = 0x0;                       /* mov ah, 0x0 */
        cpu->cl = 0x2;                       /* mov cl, 0x2 */
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
        cpu->bx = cpu->ax;                   /* mov bx, ax */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MUSIC_NAMES + 2))); /* push word ds:[bx+0x3C73] */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MUSIC_NAMES))); /* push word ds:[bx+0x3C71] */
        far_call(cpu, SEG_0B29, fn_086FD);    /* call 0862:00DD */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        cpu->bx = mem_read16(cpu, cpu->ds, DG_VIEW_MODE); /* mov bx, word ds:[0x3C5A] */
        cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + VIEW_MUSIC)); /* mov al, byte ds:[bx+0x3C8B] */
        cpu->ah = 0x0;                       /* mov ah, 0x0 */
        mem_write16(cpu, cpu->ds, DG_MUSIC_LOADED, cpu->ax); /* mov word ds:[0x3C89], ax */
    }

    /* Start it */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_089F8);        /* call 0862:03D8 */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = mem_read8(cpu, cpu->ds, DG_MUSIC_VOL); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->dx = 0x9;                           /* mov dx, 0x9 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_087F5);        /* call 0862:01D5 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    far_return(cpu);                         /* retf */
}

void fn_0B666(CPU *cpu) { play_view_music(cpu); }
