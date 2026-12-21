/*
 * handle_ctrl_hotkeys.c - cleaned body of fn_0B4E7 (linear 0x0B4E7).
 *
 * Far, entry 0B29:0257. No arguments, no frame. Stack check. Called once
 * per frame from run_view_event_loop (fn_0B73A).
 *
 * Ctrl + key shortcuts. If ctrl_key_down (fn_0B4CC) returns 0, nothing
 * happens. Otherwise, by the scan code word ds:[0x9AB3] (DG_SCAN):
 *   0x1F (Ctrl-S): if byte ds:[0x3DED] (music available) != 0: when byte
 *       ds:[0x3DEA] (music on) is 0, set it to 1, fn_089F8(0) and
 *       fn_087F5(byte ds:[0x3DFF] * 9, 1); else fn_08A72() and set it 0.
 *       Then if byte ds:[0x3DEC] (sound hardware) != 0: if byte
 *       ds:[0x3DEB] (sound effects on) != 0, fn_08C17(); ds:[0x3DEB] =
 *       1 - (ds:[0x3DEB] != 0) (neg / sbb / inc).
 *   0x2D (Ctrl-X): exit_with_farewell (fn_0CC2C).
 *   0x2F (Ctrl-V): show_message_box (fn_13336)(ds:0x3D1B, 0, 0, 0).
 *   0x32 (Ctrl-M): init_mouse (fn_07488).
 *   anything else: nothing.
 *
 * The lifted body has an unreachable duplicate retf after the Ctrl-S
 * path's retf; it is not represented.
 *
 * The name handle_ctrl_hotkeys is inferred from behavior. fn_0B4E7 is a
 * one-line shim.
 *
 * src/recomp/fn_0B4E7_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_SCAN        0x9AB3 /* word: scan code of the last key */
#define SCAN_S         0x1F
#define SCAN_X         0x2D
#define SCAN_V         0x2F
#define SCAN_M         0x32
#define DG_MUSIC_AVAIL 0x3DED /* byte */
#define DG_MUSIC_ON    0x3DEA /* byte */
#define DG_MUSIC_TUNE  0x3DFF /* byte */
#define DG_SFX_HW      0x3DEC /* byte: sound hardware present */
#define DG_SFX         0x3DEB /* byte: sound effects on/off */
#define MSG_CTRL_V     0x3D1B /* message string */

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B4E7(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B4E7");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B4E7_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B4E7_00000B:;
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B4CC(cpu);                           /* call 0xFFE5 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0B4E7_000016;  /* jne 0x0016 */
//     goto L_fn_0B4E7_0000B8;                  /* jmp 0x00B8 */
// L_fn_0B4E7_000016:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
//     flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
//     if (cc_ne(cpu)) goto L_fn_0B4E7_000021;  /* jne 0x0021 */
//     goto L_fn_0B4E7_0000A3;                  /* jmp 0x00A3 */
// L_fn_0B4E7_000021:;
//     if (cc_g(cpu)) goto L_fn_0B4E7_00002E;   /* jg 0x002E */
//     flags_cmp16(cpu, cpu->ax, 0x1F);         /* cmp ax, 0x1F */
//     if (cc_e(cpu)) goto L_fn_0B4E7_00003A;   /* je 0x003A */
//     flags_cmp16(cpu, cpu->ax, 0x2D);         /* cmp ax, 0x2D */
//     if (cc_e(cpu)) goto L_fn_0B4E7_000034;   /* je 0x0034 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_00002E:;
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_0B4E7_00009D;   /* je 0x009D */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_000034:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CC2C(cpu);                           /* call 0C6A:058C */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_00003A:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B4E7_00007B;   /* je 0x007B */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B4E7_000054;   /* je 0x0054 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08A72(cpu);                           /* call 0862:0452 */
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x0)); /* mov byte ds:[0x3DEA], 0x0 */
//     goto L_fn_0B4E7_00007B;                  /* jmp 0x007B */
// L_fn_0B4E7_000054:;
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x1)); /* mov byte ds:[0x3DEA], 0x1 */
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
// L_fn_0B4E7_00007B:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B4E7_0000B8;   /* je 0x00B8 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEB), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B4E7_00008E;   /* je 0x008E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
// L_fn_0B4E7_00008E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_00009D:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07488(cpu);                           /* call 0693:0B58 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_0000A3:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3D1B);            /* mov ax, 0x3D1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B4E7_0000B8:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void handle_ctrl_hotkeys(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B4E7");
    stack_check(cpu, SEG_0B29);

    /* Only while Ctrl is held */
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0B4CC);                /* call 0xFFE5 */
    flags_logic16(cpu, cpu->ax);             /* or ax, ax */
    if (cc_ne(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, DG_SCAN); /* mov ax, word ds:[0x9AB3] */
        flags_cmp16(cpu, cpu->ax, SCAN_V);   /* cmp ax, 0x2F */
        if (cc_e(cpu)) {
            /* Ctrl-V: show the message at ds:0x3D1B */
            cpu->ax = logic16(cpu, 0);       /* xor ax, ax */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->dx = logic16(cpu, 0);       /* xor dx, dx */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->dx);            /* push dx */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = MSG_CTRL_V;            /* mov ax, 0x3D1B */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_0B29, fn_13336); /* call 10AE:2856 */
            pop_args(cpu, 0xA);              /* add sp, 0xA */
        } else if (cc_g(cpu)) {
            /* Ctrl-M: reset the mouse */
            flags_cmp16(cpu, cpu->ax, SCAN_M); /* cmp ax, 0x32 */
            if (cc_e(cpu))
                far_call(cpu, SEG_0B29, fn_07488); /* call 0693:0B58 */
        } else {
            flags_cmp16(cpu, cpu->ax, SCAN_S); /* cmp ax, 0x1F */
            if (cc_e(cpu)) {
                /* Ctrl-S: toggle music */
                flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_MUSIC_AVAIL), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
                if (cc_ne(cpu)) {
                    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_MUSIC_ON), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
                    if (cc_ne(cpu)) {
                        far_call(cpu, SEG_0B29, fn_08A72); /* call 0862:0422 */
                        mem_write8(cpu, cpu->ds, DG_MUSIC_ON, 0x0); /* mov byte ds:[0x3DEA], 0x0 */
                    } else {
                        mem_write8(cpu, cpu->ds, DG_MUSIC_ON, 0x1); /* mov byte ds:[0x3DEA], 0x1 */
                        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                        push16(cpu, cpu->ax);  /* push ax */
                        far_call(cpu, SEG_0B29, fn_089F8); /* call 0862:03A8 */
                        pop_args(cpu, 0x2);    /* add sp, 0x2 */
                        cpu->ax = 0x1;         /* mov ax, 0x1 */
                        push16(cpu, cpu->ax);  /* push ax */
                        cpu->al = mem_read8(cpu, cpu->ds, DG_MUSIC_TUNE); /* mov al, byte ds:[0x3DFF] */
                        cpu->ah = 0x0;         /* mov ah, 0x0 */
                        cpu->dx = 0x9;         /* mov dx, 0x9 */
                        imul16(cpu, cpu->dx);  /* imul dx */
                        push16(cpu, cpu->ax);  /* push ax */
                        far_call(cpu, SEG_0B29, fn_087F5); /* call 0862:01A5 */
                        pop_args(cpu, 0x4);    /* add sp, 0x4 */
                    }
                }
                /* and toggle sound effects */
                flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_SFX_HW), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
                if (cc_ne(cpu)) {
                    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_SFX), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
                    if (cc_ne(cpu))
                        far_call(cpu, SEG_0B29, fn_08C17); /* call 0862:05C7 */
                    cpu->al = mem_read8(cpu, cpu->ds, DG_SFX); /* mov al, byte ds:[0x3DEB] */
                    cpu->ah = 0x0;           /* mov ah, 0x0 */
                    cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
                    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
                    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                    mem_write8(cpu, cpu->ds, DG_SFX, cpu->al); /* mov byte ds:[0x3DEB], al */
                }
            } else {
                /* Ctrl-X: quit with the farewell screen */
                flags_cmp16(cpu, cpu->ax, SCAN_X); /* cmp ax, 0x2D */
                if (cc_e(cpu))
                    far_call(cpu, SEG_0B29, fn_0CC2C); /* call 0C6A:058C */
            }
        }
    }
    far_return(cpu);                         /* retf */
}

void fn_0B4E7(CPU *cpu) { handle_ctrl_hotkeys(cpu); }
