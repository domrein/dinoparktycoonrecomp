/*
 * top_ten_insert.c - cleaned body of fn_1834F (linear 0x1834F).
 *
 * Far, entry 17E5:04FF. No arguments. Frame of 0x15E bytes:
 *   ss:[bp-0x15E]  message buffer
 *   ss:[bp-0xFA]   top-ten table: 10 entries of 0x19 bytes
 *                    entry +0x00  name (up to 0x15 bytes, inferred)
 *                    entry +0x15  int32 score
 * SI and DI are saved. DI is the rank the new score takes.
 *
 *   fn_0C596()                     (sets ds:0x3C60 = 1, ds:0x3D17++)
 *   ds:0x3E02 = 0
 *   load the top-ten table into ss:[bp-0xFA]   (fn_18228, reads topten.dat)
 *   DI = first rank 0..9 whose score < committed cash ds:0x5C3A
 *        (signed 32-bit compare: high word signed, low word unsigned);
 *        DI = 10 if the cash does not beat any entry
 *   if DI == 10: ds:0x3C5C = 0x11; return
 *   buffer = get_string(0x97) "You have made the top ten list!"
 *            + ds:0x56FC "\n" + ds:0x56FE "What is your name?"
 *   message_box(buffer, ds:0xCCE3, 0x14)   (text input into ds:0xCCE3)
 *   if DI != 9: move entries DI..8 down to DI+1..9 ((9 - DI) * 0x19 bytes,
 *        fn_05071), dropping the old last entry
 *   entry[DI].name = ds:0xCCE3; entry[DI].score = committed cash
 *   save the table (fn_181AB, writes topten.dat)
 *   if DI == 0: ds:0x3C5C = 0x10; ds:0xA8A2 = ds:0xCCE3
 *   else:       ds:0x3C5C = 0x0E
 *
 * ds:0x3C5C is the game state / next screen selector (inferred).
 * The name top_ten_insert is inferred from behavior. fn_1834F is a
 * one-line shim.
 *
 * src/recomp/fn_1834F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define GAME_STATE      0x3C5C   /* next screen selector (inferred) */
#define FLAG_3E02       0x3E02
#define CASH_LO         0x5C3A   /* int32 committed cash */
#define CASH_HI         0x5C3C
#define STR_NEWLINE     0x56FC   /* "\n" */
#define STR_YOUR_NAME   0x56FE   /* "What is your name?" */
#define NAME_INPUT      0xCCE3   /* name typed in the message box */
#define TOP_NAME        0xA8A2   /* name of the top scorer (inferred) */
#define LOCAL_BUFFER    (-0x15E)
#define LOCAL_TABLE     (-0xFA)
#define LOCAL_SCORE     (-0xE5)  /* table + 0x15 */
#define LOCAL_NEXT      (-0xE1)  /* table + 0x19 */
#define STR_TOP_TEN     0x97

static void inc_reg16_di(CPU *cpu)
{
    int c = cf(cpu);
    cpu->di = flags_add16(cpu, cpu->di, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}

/* AX = DI * 0x19 (entry offset). */
static void entry_offset(CPU *cpu)
{
    cpu->ax = cpu->di;                       /* mov ax, di */
    cpu->dx = 0x19;                          /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);                    /* imul dx */
}

static void epilogue(CPU *cpu)
{
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

// Old lifted code, kept for review:
//
// void fn_1834F(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_1834F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x15E)); /* sub sp, 0x15E */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1834F_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1834F_000014:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea ax, word ss:[bp+-0xFA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_18228(cpu);                           /* call 0xFED9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1834F_000054;                  /* jmp 0x0054 */
// L_fn_1834F_00002F:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE5)); /* lea dx, word ss:[bp+-0xE5] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_g(cpu)) goto L_fn_1834F_000053;   /* jg 0x0053 */
//     if (cc_l(cpu)) goto L_fn_1834F_000059;   /* jl 0x0059 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_b(cpu)) goto L_fn_1834F_000059;   /* jb 0x0059 */
// L_fn_1834F_000053:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1834F_000054:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1834F_00002F;   /* jl 0x002F */
// L_fn_1834F_000059:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     if (cc_ne(cpu)) goto L_fn_1834F_000061;  /* jne 0x0061 */
//     goto L_fn_1834F_00016B;                  /* jmp 0x016B */
// L_fn_1834F_000061:;
//     cpu->ax = (uint16_t)(0x97);              /* mov ax, 0x97 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56FC);            /* mov ax, 0x56FC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56FE);            /* mov ax, 0x56FE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_130A0(cpu);                           /* call 10AE:25C0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, cpu->di, 0x9);          /* cmp di, 0x9 */
//     if (cc_e(cpu)) goto L_fn_1834F_0000F0;   /* je 0x00F0 */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea dx, word ss:[bp+-0xFA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE1)); /* lea dx, word ss:[bp+-0xE1] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05071(cpu);                           /* call 0000:5071 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1834F_0000F0:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea dx, word ss:[bp+-0xFA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE5)); /* lea dx, word ss:[bp+-0xE5] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov bx, word ds:[0x5C3A] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[si+0x2], dx */
//     mem_write16(cpu, cpu->ss, cpu->si, (uint16_t)(cpu->bx)); /* mov word ss:[si], bx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea ax, word ss:[bp+-0xFA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_181AB(cpu);                           /* call 0xFE5C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_1834F_000159;  /* jne 0x0159 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x10)); /* mov word ds:[0x3C5C], 0x10 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA8A2);            /* mov ax, 0xA8A2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1834F_000159:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xE)); /* mov word ds:[0x3C5C], 0xE */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1834F_00016B:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x11)); /* mov word ds:[0x3C5C], 0x11 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1834F. */
void top_ten_insert(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_1834F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x15E); /* sub sp, 0x15E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_17E5);

    far_call(cpu, SEG_17E5, fn_0C596);        /* call 0B29:1306 */
    mem_write8(cpu, cpu->ds, FLAG_3E02, 0x0); /* mov byte ds:[0x3E02], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea ax, word ss:[bp+-0xFA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5);                   /* push cs */
    near_call(cpu, fn_18228);                /* call 0xFED9 (load top ten) */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    /* DI = first rank whose score the cash beats */
    cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */
    for (;;) {
        flags_cmp16(cpu, cpu->di, 0xA);      /* cmp di, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x002F */
            break;
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_SCORE); /* lea dx, word ss:[bp+-0xE5] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        cpu->bx = cpu->ax;                   /* mov bx, ax */
        cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word ss:[bx+0x2] */
        cpu->dx = mem_read16(cpu, cpu->ss, cpu->bx); /* mov dx, word ss:[bx] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_HI)); /* cmp ax, word ds:[0x5C3C] */
        int beats;
        if (cc_g(cpu)) {                     /* jg 0x0053: score > cash */
            beats = 0;
        } else if (cc_l(cpu)) {              /* jl 0x0059: score < cash */
            beats = 1;
        } else {
            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_LO)); /* cmp dx, word ds:[0x5C3A] */
            beats = cc_b(cpu);               /* jb 0x0059 */
        }
        if (beats)
            break;
        inc_reg16_di(cpu);                   /* inc di */
    }

    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    if (cc_e(cpu)) {                         /* not in the top ten */
        mem_write16(cpu, cpu->ds, GAME_STATE, 0x11); /* mov word ds:[0x3C5C], 0x11 */
        epilogue(cpu);
        return;
    }

    /* buffer = get_string(0x97) + "\n" + "What is your name?" */
    cpu->ax = STR_TOP_TEN;                   /* mov ax, 0x97 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_195ED);        /* call 195E:000D */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_05E79);        /* call 0000:5E79 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STR_NEWLINE;                   /* mov ax, 0x56FC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_05DCD);        /* call 0000:5DCD */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STR_YOUR_NAME;                 /* mov ax, 0x56FE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_05DCD);        /* call 0000:5DCD */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    cpu->ax = 0x14;                          /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = NAME_INPUT;                    /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_130A0);        /* call 10AE:25C0 (message_box) */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* make room: entries DI..8 move to DI+1..9 */
    flags_cmp16(cpu, cpu->di, 0x9);          /* cmp di, 0x9 */
    if (!cc_e(cpu)) {
        cpu->ax = 0x9;                       /* mov ax, 0x9 */
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->di); /* sub ax, di */
        cpu->dx = 0x19;                      /* mov dx, 0x19 */
        imul16(cpu, cpu->dx);                /* imul dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea dx, word ss:[bp+-0xFA] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        entry_offset(cpu);
        cpu->dx = (uint16_t)(cpu->bp + LOCAL_NEXT); /* lea dx, word ss:[bp+-0xE1] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_17E5, fn_05071);    /* call 0000:5071 */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    }

    /* entry[DI].name = ds:0xCCE3 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = NAME_INPUT;                    /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    entry_offset(cpu);
    cpu->dx = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea dx, word ss:[bp+-0xFA] */
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_05E79);        /* call 0000:5E79 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    /* entry[DI].score = committed cash */
    entry_offset(cpu);
    cpu->dx = (uint16_t)(cpu->bp + LOCAL_SCORE); /* lea dx, word ss:[bp+-0xE5] */
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
    cpu->dx = mem_read16(cpu, cpu->ds, CASH_HI); /* mov dx, word ds:[0x5C3C] */
    cpu->bx = mem_read16(cpu, cpu->ds, CASH_LO); /* mov bx, word ds:[0x5C3A] */
    cpu->si = cpu->ax;                       /* mov si, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), cpu->dx); /* mov word ss:[si+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->si, cpu->bx); /* mov word ss:[si], bx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_TABLE); /* lea ax, word ss:[bp+-0xFA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5);                   /* push cs */
    near_call(cpu, fn_181AB);                /* call 0xFE5C (save top ten) */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    cpu->di = logic16(cpu, cpu->di | cpu->di); /* or di, di */
    if (cc_ne(cpu)) {
        mem_write16(cpu, cpu->ds, GAME_STATE, 0xE); /* mov word ds:[0x3C5C], 0xE */
        epilogue(cpu);
        return;
    }
    mem_write16(cpu, cpu->ds, GAME_STATE, 0x10); /* mov word ds:[0x3C5C], 0x10 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = NAME_INPUT;                    /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = TOP_NAME;                      /* mov ax, 0xA8A2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_17E5, fn_05E79);        /* call 0000:5E79 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    epilogue(cpu);
}

/* 0x1834F: address shim for existing call sites. */
void fn_1834F(CPU *cpu) { top_ten_insert(cpu); }
