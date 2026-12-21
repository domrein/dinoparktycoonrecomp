/*
 * play_demo_record.c - cleaned body of fn_0B5A0 (linear 0x0B5A0).
 *
 * Far, entry 0B29:0310. No arguments. Frame of 0xE bytes: the 11-byte
 * record [bp-0xE] and the read count [bp-2]. Stack check. Called once per
 * frame from run_view_event_loop (fn_0B73A), after fn_0C029.
 *
 * Plays back one step of a demo recording (fn_07683 opens intro.dmo,
 * ds:0x3F0E, as the file ds:[0x3C6B]:[0x3C6D] and sets ds:[0x96]):
 *   if word ds:[0x96] (demo playback active) == 0: nothing.
 *   if word ds:[0x94] (frames left to wait) != 0: decrement it.
 *   otherwise read_file (fn_19767) reads one 11-byte record into [bp-0xE];
 *   when it does not return 1 (end of file), the record type becomes 3.
 *   By the type byte [bp-0xE]:
 *     1: input record: word +1 -> mouse x ds:[0x7BBA] and ds:[0x9AB5];
 *        word +3 -> mouse y ds:[0x7BBC] and ds:[0x9AB7]; byte +5 ->
 *        ds:[0x9AAF]; byte +6 -> ds:[0x9ABB]; word +7 -> ds:[0x9ABD];
 *        word +9 -> scan code ds:[0x9AB3]; fn_0761E(x, y).
 *     2: word +1 -> wait count ds:[0x94]; fn_07A6D() clears the mouse
 *        button state.
 *     3: fn_0772B() ends playback.
 *     other: nothing.
 *
 * The lifted body runs on past its last retf into a copy of
 * play_view_music (fn_0B666, its own dispatch entry). The tail cannot run
 * from this entry and is kept verbatim.
 *
 * The name play_demo_record is inferred from behavior. fn_0B5A0 is a
 * one-line shim.
 *
 * src/recomp/fn_0B5A0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_DEMO_ACTIVE 0x96    /* word: demo playback active */
#define DG_DEMO_WAIT   0x94    /* word: frames left to wait */
#define DG_DEMO_FILE_OFF 0x3C6B /* far FILE of the demo: offset */
#define DG_DEMO_FILE_SEG 0x3C6D /* far FILE of the demo: segment */
#define DG_MOUSE_X     0x7BBA
#define DG_MOUSE_Y     0x7BBC
#define DG_EVENT_X     0x9AB5
#define DG_EVENT_Y     0x9AB7
#define DG_BUTTON      0x9AAF
#define DG_CLICK       0x9ABB
#define DG_HOTSPOT     0x9ABD
#define DG_SCAN        0x9AB3
#define REC            (-0xE)  /* 11-byte record: +0 type */
#define REC_W1         (-0xD)
#define REC_W3         (-0xB)
#define REC_B5         (-0x9)
#define REC_B6         (-0x8)
#define REC_W7         (-0x7)
#define REC_W9         (-0x5)
#define READ_COUNT     (-0x2)
// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B5A0(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B5A0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B5A0_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B5A0_000011:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0B5A0_00001B;  /* jne 0x001B */
//     goto L_fn_0B5A0_0000C2;                  /* jmp 0x00C2 */
// L_fn_0B5A0_00001B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x94), 0x0); /* cmp word ds:[0x94], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B5A0_00002A;   /* je 0x002A */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x94), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x94] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B5A0_00002A:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x1); /* cmp word ss:[bp+-0x2], 0x1 */
//     if (cc_e(cpu)) goto L_fn_0B5A0_000054;   /* je 0x0054 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint8_t)(0x3)); /* mov byte ss:[bp+-0xE], 0x3 */
// L_fn_0B5A0_000054:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov al, byte ss:[bp+-0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0B5A0_00006C;   /* je 0x006C */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0B5A0_0000AE;   /* je 0x00AE */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_0B5A0_0000BD;   /* je 0x00BD */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B5A0_00006C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xD))); /* mov ax, word ss:[bp+-0xD] */
//     mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
//     mem_write16(cpu, cpu->ds, 0x9AB5, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB5], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov ax, word ss:[bp+-0xB] */
//     mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
//     mem_write16(cpu, cpu->ds, 0x9AB7, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB7], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9))); /* mov al, byte ss:[bp+-0x9] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABB], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov ax, word ss:[bp+-0x7] */
//     mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABD], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov ax, word ss:[bp+-0x5] */
//     mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB3], ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0761E(cpu);                           /* call 0693:0CEE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B5A0_0000AE:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xD))); /* mov ax, word ss:[bp+-0xD] */
//     mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(cpu->ax)); /* mov word ds:[0x94], ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A6D(cpu);                           /* call 0693:113D */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B5A0_0000BD:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0772B(cpu);                           /* call 0693:0DFB */
// L_fn_0B5A0_0000C2:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B5A0_0000D1;   /* ja 0x00D1 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B5A0_0000D1:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
//     if (cc_e(cpu)) goto L_fn_0B5A0_00010A;   /* je 0x010A */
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
// L_fn_0B5A0_00010A:;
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
void play_demo_record(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B5A0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE); /* sub sp, 0xE */
    stack_check(cpu, SEG_0B29);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_DEMO_ACTIVE), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_ne(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_DEMO_WAIT), 0x0); /* cmp word ds:[0x94], 0x0 */
        if (cc_ne(cpu)) {
            /* still waiting */
            mem_write16(cpu, cpu->ds, DG_DEMO_WAIT, dec16(cpu, mem_read16(cpu, cpu->ds, DG_DEMO_WAIT))); /* dec word ds:[0x94] */
            cpu->sp = cpu->bp;               /* mov sp, bp */
            cpu->bp = pop16(cpu);            /* pop bp */
            far_return(cpu);                 /* retf */
            return;
        }

        /* read one 11-byte record */
        push16(cpu, mem_read16(cpu, cpu->ds, DG_DEMO_FILE_SEG)); /* push word ds:[0x3C6D] */
        push16(cpu, mem_read16(cpu, cpu->ds, DG_DEMO_FILE_OFF)); /* push word ds:[0x3C6B] */
        cpu->ax = 0x1;                       /* mov ax, 0x1 */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = 0xB;                       /* mov ax, 0xB */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + REC); /* lea ax, word ss:[bp+-0xE] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0B29, fn_19767);    /* call 195E:0187 */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */
        set_bp16(cpu, READ_COUNT, cpu->ax);  /* mov word ss:[bp+-0x2], ax */
        flags_cmp16(cpu, bp16(cpu, READ_COUNT), 0x1); /* cmp word ss:[bp+-0x2], 0x1 */
        if (!cc_e(cpu))
            set_bp8(cpu, REC, 0x3);          /* mov byte ss:[bp+-0xE], 0x3 */

        cpu->al = bp8(cpu, REC);             /* mov al, byte ss:[bp+-0xE] */
        cpu->ah = 0x0;                       /* mov ah, 0x0 */
        flags_cmp16(cpu, cpu->ax, 0x1);      /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            /* input record */
            cpu->ax = bp16(cpu, REC_W1);     /* mov ax, word ss:[bp+-0xD] */
            mem_write16(cpu, cpu->ds, DG_MOUSE_X, cpu->ax); /* mov word ds:[0x7BBA], ax */
            mem_write16(cpu, cpu->ds, DG_EVENT_X, cpu->ax); /* mov word ds:[0x9AB5], ax */
            cpu->ax = bp16(cpu, REC_W3);     /* mov ax, word ss:[bp+-0xB] */
            mem_write16(cpu, cpu->ds, DG_MOUSE_Y, cpu->ax); /* mov word ds:[0x7BBC], ax */
            mem_write16(cpu, cpu->ds, DG_EVENT_Y, cpu->ax); /* mov word ds:[0x9AB7], ax */
            cpu->al = bp8(cpu, REC_B5);      /* mov al, byte ss:[bp+-0x9] */
            cpu->ah = 0x0;                   /* mov ah, 0x0 */
            mem_write16(cpu, cpu->ds, DG_BUTTON, cpu->ax); /* mov word ds:[0x9AAF], ax */
            cpu->al = bp8(cpu, REC_B6);      /* mov al, byte ss:[bp+-0x8] */
            cpu->ah = 0x0;                   /* mov ah, 0x0 */
            mem_write16(cpu, cpu->ds, DG_CLICK, cpu->ax); /* mov word ds:[0x9ABB], ax */
            cpu->ax = bp16(cpu, REC_W7);     /* mov ax, word ss:[bp+-0x7] */
            mem_write16(cpu, cpu->ds, DG_HOTSPOT, cpu->ax); /* mov word ds:[0x9ABD], ax */
            cpu->ax = bp16(cpu, REC_W9);     /* mov ax, word ss:[bp+-0x5] */
            mem_write16(cpu, cpu->ds, DG_SCAN, cpu->ax); /* mov word ds:[0x9AB3], ax */
            push16(cpu, mem_read16(cpu, cpu->ds, DG_MOUSE_Y)); /* push word ds:[0x7BBC] */
            push16(cpu, mem_read16(cpu, cpu->ds, DG_MOUSE_X)); /* push word ds:[0x7BBA] */
            far_call(cpu, SEG_0B29, fn_0761E); /* call 0693:0CEE */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
            cpu->sp = cpu->bp;               /* mov sp, bp */
            cpu->bp = pop16(cpu);            /* pop bp */
            far_return(cpu);                 /* retf */
            return;
        }
        flags_cmp16(cpu, cpu->ax, 0x2);      /* cmp ax, 0x2 */
        if (cc_e(cpu)) {
            /* wait record */
            cpu->ax = bp16(cpu, REC_W1);     /* mov ax, word ss:[bp+-0xD] */
            mem_write16(cpu, cpu->ds, DG_DEMO_WAIT, cpu->ax); /* mov word ds:[0x94], ax */
            far_call(cpu, SEG_0B29, fn_07A6D); /* call 0693:113D */
            cpu->sp = cpu->bp;               /* mov sp, bp */
            cpu->bp = pop16(cpu);            /* pop bp */
            far_return(cpu);                 /* retf */
            return;
        }
        flags_cmp16(cpu, cpu->ax, 0x3);      /* cmp ax, 0x3 */
        if (cc_e(cpu))
            far_call(cpu, SEG_0B29, fn_0772B); /* call 0693:0DFB */
    }
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: a copy of play_view_music
     * (fn_0B666). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B5A0_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B5A0_0000D1:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
    if (cc_e(cpu)) goto L_fn_0B5A0_00010A;   /* je 0x010A */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C73))); /* push word ds:[bx+0x3C73] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C71))); /* push word ds:[bx+0x3C71] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_086FD(cpu);                           /* call 0862:00DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C89, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C89], ax */
L_fn_0B5A0_00010A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_089F8(cpu);                           /* call 0862:03D8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_087F5(cpu);                           /* call 0862:01D5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0B5A0(CPU *cpu) { play_demo_record(cpu); }
