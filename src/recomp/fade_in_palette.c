/*
 * fade_in_palette.c - cleaned body of fn_0F6A4 (linear 0x0F6A4).
 *
 * Far, entry 0F0B:05F4. No arguments. SI and DI are saved; an 8-byte
 * frame holds two far pointers. Stack check.
 *
 * Fades the screen in from black, only while byte ds:[0x3DF2] says the
 * palette is faded out (set by fade_out_palette, fn_0F5C8):
 *   - memset(ds:0x9DBF, 0, 0x300): current palette to black;
 *   - for level DI = 1..16: for each of the 0x300 components SI,
 *     current[SI] = source[SI] * DI / 16 (source palette ds:0x9ABF,
 *     imul / sar 4), then set palette [ds:0xA2AA](ds:0x9DBF, 0, 0xFF);
 *   - byte ds:[0x3DF2] = 0.
 * Called from the view event loop (fn_0B73A) and the intro cards
 * (fn_17E58, fn_180AF) after they draw with the palette faded.
 *
 * The name fade_in_palette is inferred from behavior. fn_0F6A4 is a
 * one-line shim.
 *
 * src/recomp/fn_0F6A4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_DST_SEG   (-0x6)  /* far pointer to the current palette */
#define LOCAL_DST_OFF   (-0x8)
#define LOCAL_SRC_SEG   (-0x2)  /* far pointer to the source palette */
#define LOCAL_SRC_OFF   (-0x4)
#define FADED           0x3DF2  /* byte: 1 while faded to black */
#define CUR_PALETTE     0x9DBF  /* current palette, 0x300 bytes */
#define SRC_PALETTE     0x9ABF  /* source palette, 0x300 bytes */
#define SET_PALETTE     0xA2AA  /* far pointer: set palette slot */
#define PALETTE_BYTES   0x300


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F6A4(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F6A4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F6A4_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F6A4_000013:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0F6A4_000088;   /* je 0x0088 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x9DBF)); /* mov word ss:[bp+-0x8], 0x9DBF */
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9ABF)); /* mov word ss:[bp+-0x4], 0x9ABF */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_0F6A4_00007E;                  /* jmp 0x007E */
// L_fn_0F6A4_000046:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0F6A4_000063;                  /* jmp 0x0063 */
// L_fn_0F6A4_00004A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul di */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0F6A4_000063:;
//     flags_cmp16(cpu, cpu->si, 0x300);        /* cmp si, 0x300 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0F6A4_00004A;   /* jl 0x004A */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0F6A4_00007E:;
//     flags_cmp16(cpu, cpu->di, 0x10);         /* cmp di, 0x10 */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_0F6A4_000046;  /* jle 0x0046 */
//     mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x0)); /* mov byte ds:[0x3DF2], 0x0 */
// L_fn_0F6A4_000088:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
void fade_in_palette(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F6A4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0F0B);

    /* Only fade in while byte ds:[0x3DF2] says the palette is faded out */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, FADED)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {                        /* je 0x0088 */
        /* memset(ds:0x9DBF, 0, 0x300): current palette to black */
        set_bp16(cpu, LOCAL_DST_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
        set_bp16(cpu, LOCAL_DST_OFF, (uint16_t)(CUR_PALETTE)); /* mov word ss:[bp+-0x8], 0x9DBF */
        cpu->ax = (uint16_t)(PALETTE_BYTES);  /* mov ax, 0x300 */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_DST_SEG)); /* push word ss:[bp+-0x6] */
        push16(cpu, bp16(cpu, LOCAL_DST_OFF)); /* push word ss:[bp+-0x8] */
        far_call(cpu, SEG_0F0B, fn_05000);   /* call 0000:5000 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */

        /* Source palette ds:0x9ABF; levels DI = 1..16 */
        set_bp16(cpu, LOCAL_SRC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, LOCAL_SRC_OFF, (uint16_t)(SRC_PALETTE)); /* mov word ss:[bp+-0x4], 0x9ABF */
        cpu->di = (uint16_t)(0x1);           /* mov di, 0x1 */
        for (;;) {
            /* current[SI] = source[SI] * DI / 16, for SI = 0..0x2FF */
            cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
            for (;;) {
                { uint16_t _o = bp16(cpu, LOCAL_SRC_OFF); uint16_t _s = bp16(cpu, LOCAL_SRC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->si); /* add bx, si */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
                cpu->ah = (uint8_t)(0x0);    /* mov ah, 0x0 */
                imul16(cpu, cpu->di);        /* imul di */
                cpu->cl = (uint8_t)(0x4);    /* mov cl, 0x4 */
                cpu->ax = sar16(cpu, cpu->ax, cpu->cl); /* sar ax, cl */
                { uint16_t _o = bp16(cpu, LOCAL_DST_OFF); uint16_t _s = bp16(cpu, LOCAL_DST_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->si); /* add bx, si */
                mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
                cpu->si = inc16(cpu, cpu->si); /* inc si */
                flags_cmp16(cpu, cpu->si, PALETTE_BYTES); /* cmp si, 0x300 */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) break;       /* jl 0x004A */
            }
            /* set palette [ds:0xA2AA](ds:0x9DBF, 0, 0xFF) */
            cpu->ax = (uint16_t)(0xFF);      /* mov ax, 0xFF */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, bp16(cpu, LOCAL_DST_SEG)); /* push word ss:[bp+-0x6] */
            push16(cpu, bp16(cpu, LOCAL_DST_OFF)); /* push word ss:[bp+-0x8] */
            { uint16_t _o=SET_PALETTE; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
            pop_args(cpu, 0x8);              /* add sp, 0x8 */
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
            flags_cmp16(cpu, cpu->di, 0x10); /* cmp di, 0x10 */
            RECOMP_TICK(cpu);
            if (!cc_le(cpu)) break;          /* jle 0x0046 */
        }
        mem_write8(cpu, cpu->ds, FADED, (uint8_t)(0x0)); /* mov byte ds:[0x3DF2], 0x0 */
    }

    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0F6A4(CPU *cpu) { fade_in_palette(cpu); }
