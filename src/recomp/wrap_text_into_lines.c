/*
 * wrap_text_into_lines.c - cleaned body of fn_27C84 (linear 0x27C84).
 *
 * Near call (push cs / call near), entry 27B0:0184; also reached by far
 * calls. Arguments ss:[bp+0x6]:[bp+0x8]: far pointer to the text. SI and
 * DI are saved; frame of 0x10 bytes. Called from start_day_report
 * (fn_1BA8F), setup_auction_scene, auction_bid_step (fn_27ECA) and
 * animate_auction_scene (fn_28063).
 *
 * Word-wraps the text in place into at most 3 lines in the buffer
 * ds:0xBE7C, recording a far pointer to each line in ds:0xBE70:
 *   select_font(0); ds:[0x6C40] (line count) = 0
 *   strcpy(ds:0xBE7C, text); len = strlen(ds:0xBE7C)
 *   DI = 0 (start index of the current line)
 *   while DI < len (signed) and line count != 3:
 *     line start = BREAK = ds:0xBE7C + DI
 *     ds:0xBE70[line count] = line start; line count++
 *     for SI = DI; SI <= len (signed); SI++, scanning pointer++:
 *       at a NUL or space: if chars_pixel_width(line start, SI - DI) >
 *       ds:[0xBE5E] (signed): write NUL at BREAK and end the line;
 *       otherwise BREAK = scanning pointer
 *     DI = BREAK offset + 1 - 0xBE7C (next line starts after the break)
 *
 * The name wrap_text_into_lines is inferred from behavior. fn_27C84 is kept as a one-line shim.
 *
 * src/recomp/fn_27C84_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27C84(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27C84");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27C84_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27C84_000013:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x6C40, (uint16_t)(0x0)); /* mov word ds:[0x6C40], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBE7C);            /* mov ax, 0xBE7C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBE7C);            /* mov ax, 0xBE7C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_27C84_0000E7;                  /* jmp 0x00E7 */
// L_fn_27C84_00004C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C40), 0x3); /* cmp word ds:[0x6C40], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_27C84_000056;  /* jne 0x0056 */
//     goto L_fn_27C84_0000EF;                  /* jmp 0x00EF */
// L_fn_27C84_000056:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBE7C)); /* add ax, 0xBE7C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6C40)); /* mov bx, word ds:[0x6C40] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x418E], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4190], dx */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6C40, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6C40), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6C40] */
//     cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBE7C)); /* add ax, 0xBE7C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_27C84_0000D4;                  /* jmp 0x00D4 */
// L_fn_27C84_000090:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_27C84_00009F;   /* je 0x009F */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
//     if (cc_ne(cpu)) goto L_fn_27C84_0000D0;  /* jne 0x00D0 */
// L_fn_27C84_00009F:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F77(cpu);                           /* call 10AE:0497 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE5E)); /* cmp ax, word ds:[0xBE5E] */
//     if (cc_le(cpu)) goto L_fn_27C84_0000C4;  /* jle 0x00C4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
//     goto L_fn_27C84_0000D9;                  /* jmp 0x00D9 */
// L_fn_27C84_0000C4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
// L_fn_27C84_0000D0:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
// L_fn_27C84_0000D4:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp si, word ss:[bp+-0x4] */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_27C84_000090;  /* jle 0x0090 */
// L_fn_27C84_0000D9:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0xBE7C)); /* sub ax, 0xBE7C */
//     cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_27C84_0000E7:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
//     if (cc_ge(cpu)) goto L_fn_27C84_0000EF;  /* jge 0x00EF */
//     RECOMP_TICK(cpu);
//     goto L_fn_27C84_00004C;                  /* jmp 0x004C */
// L_fn_27C84_0000EF:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_TEXT_OFF        0x6         /* far pointer to the text: offset */
#define ARG_TEXT_SEG        0x8         /* far pointer to the text: segment */

/* Frame slots */
#define FRAME_LOCALS        0x10
#define LOCAL_WIDTH         (-0x2)      /* pixel width of the line so far */
#define LOCAL_LEN           (-0x4)      /* strlen of the text */
#define LOCAL_SCAN_SEG      (-0x6)      /* scanning pointer: segment */
#define LOCAL_SCAN_OFF      (-0x8)      /* scanning pointer: offset */
#define LOCAL_START_SEG     (-0xA)      /* start of the current line: segment */
#define LOCAL_START_OFF     (-0xC)      /* start of the current line: offset */
#define LOCAL_BREAK_SEG     (-0xE)      /* last fitting break (space or NUL): segment */
#define LOCAL_BREAK_OFF     (-0x10)     /* last fitting break (space or NUL): offset */

/* DGROUP globals */
#define LINE_COUNT          0x6C40      /* number of lines produced, at most 3 */
#define LINE_PTRS_SEG       0xBE72      /* ds:0xBE70: far pointer to each line (segment) */
#define LINE_PTRS_OFF       0xBE70      /* ds:0xBE70: far pointer to each line (offset) */
#define TEXT_BUFFER         0xBE7C      /* copy of the text, split in place with NULs */
#define TEXT_WRAP_WIDTH     0xBE5E      /* pixel width set by set_text_wrap_width (fn_27B39) */

#define LES_SCAN(cpu)  do { (cpu)->bx = bp16((cpu), LOCAL_SCAN_OFF);  (cpu)->es = bp16((cpu), LOCAL_SCAN_SEG);  } while (0)
#define LES_BREAK(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_BREAK_OFF); (cpu)->es = bp16((cpu), LOCAL_BREAK_SEG); } while (0)

/* Linear 0x27C84. */
void wrap_text_into_lines(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27C84");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_27B0);

    /* select_font(0); LINE_COUNT = 0; copy the text into ds:0xBE7C; LEN = strlen */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, select_font);
    pop_args(cpu, 0x2);
    mem_write16(cpu, cpu->ds, LINE_COUNT, 0);
    push16(cpu, bp16(cpu, ARG_TEXT_SEG));
    push16(cpu, bp16(cpu, ARG_TEXT_OFF));
    push16(cpu, cpu->ds);
    cpu->ax = TEXT_BUFFER;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, fn_05E79);
    pop_args(cpu, 0x8);
    push16(cpu, cpu->ds);
    cpu->ax = TEXT_BUFFER;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, fn_05EE3);
    pop_args(cpu, 0x4);
    set_bp16(cpu, LOCAL_LEN, cpu->ax);

    /* DI = index of the current line start */
    cpu->di = logic16(cpu, 0); /* xor di, di */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_LEN)); /* cmp di, word ss:[bp+-0x4] */
        if (cc_ge(cpu)) {
            break;
        }
        RECOMP_TICK(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LINE_COUNT), 0x3);
        if (cc_e(cpu)) {
            break;
        }

        /* line start = ds:TEXT_BUFFER + DI; BREAK = START; record it in ds:0xBE70[LINE_COUNT] */
        cpu->ax = cpu->di;
        cpu->ax = flags_add16(cpu, cpu->ax, TEXT_BUFFER);
        set_bp16(cpu, LOCAL_START_SEG, cpu->ds);
        set_bp16(cpu, LOCAL_START_OFF, cpu->ax);
        cpu->ax = bp16(cpu, LOCAL_START_SEG);
        cpu->dx = bp16(cpu, LOCAL_START_OFF);
        set_bp16(cpu, LOCAL_BREAK_SEG, cpu->ax);
        set_bp16(cpu, LOCAL_BREAK_OFF, cpu->dx);
        cpu->bx = mem_read16(cpu, cpu->ds, LINE_COUNT);
        cpu->cl = 0x2;
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LINE_PTRS_SEG), cpu->ax);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LINE_PTRS_OFF), cpu->dx);
        mem_write16(cpu, cpu->ds, LINE_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, LINE_COUNT)));

        /* SI = DI; SCAN = ds:TEXT_BUFFER + SI */
        cpu->si = cpu->di;
        cpu->ax = cpu->si;
        cpu->ax = flags_add16(cpu, cpu->ax, TEXT_BUFFER);
        set_bp16(cpu, LOCAL_SCAN_SEG, cpu->ds);
        set_bp16(cpu, LOCAL_SCAN_OFF, cpu->ax);
        for (;;) {
            flags_cmp16(cpu, cpu->si, bp16(cpu, LOCAL_LEN)); /* cmp si, word ss:[bp+-0x4] */
            RECOMP_TICK(cpu);
            if (!cc_le(cpu)) {
                break;
            }
            LES_SCAN(cpu);
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0);
            if (cc_e(cpu) || (flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20), cc_e(cpu))) {
                /* at a space or NUL: width of TEXT_BUFFER[DI..SI) */
                cpu->ax = cpu->si;
                cpu->ax = flags_sub16(cpu, cpu->ax, cpu->di);
                push16(cpu, cpu->ax);
                push16(cpu, bp16(cpu, LOCAL_START_SEG));
                push16(cpu, bp16(cpu, LOCAL_START_OFF));
                far_call(cpu, SEG_27B0, chars_pixel_width);
                pop_args(cpu, 0x6);
                set_bp16(cpu, LOCAL_WIDTH, cpu->ax);
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, TEXT_WRAP_WIDTH));
                if (!cc_le(cpu)) {
                    /* too wide: end the line at the last fitting break */
                    LES_BREAK(cpu);
                    mem_write8(cpu, cpu->es, cpu->bx, 0x0);
                    break;
                }
                /* fits: BREAK = SCAN */
                cpu->ax = bp16(cpu, LOCAL_SCAN_SEG);
                cpu->dx = bp16(cpu, LOCAL_SCAN_OFF);
                set_bp16(cpu, LOCAL_BREAK_SEG, cpu->ax);
                set_bp16(cpu, LOCAL_BREAK_OFF, cpu->dx);
            }
            cpu->si = inc16(cpu, cpu->si);
            set_bp16(cpu, LOCAL_SCAN_OFF, inc16(cpu, bp16(cpu, LOCAL_SCAN_OFF)));
        }
        /* DI = BREAK offset + 1 - TEXT_BUFFER */
        cpu->ax = bp16(cpu, LOCAL_BREAK_OFF);
        cpu->ax = inc16(cpu, cpu->ax);
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        cpu->ax = flags_sub16(cpu, cpu->ax, TEXT_BUFFER);
        cpu->dx = flags_sbb(cpu, cpu->dx, 0x0, 16);
        cpu->di = cpu->ax;
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x27C84: address shim for existing call sites. */
void fn_27C84(CPU *cpu) { wrap_text_into_lines(cpu); }
