/*
 * copy_huge_words.c - cleaned body of fn_2F9E2 (linear 0x2F9E2).
 *
 * Near, entry 2EE1:0BD2. Register arguments: DS:SI source, ES:DI
 * destination, DX:CX count of words (32-bit). ES, DS and BX saved.
 *
 * Copies DX:CX words from DS:SI to ES:DI, across segment boundaries:
 * while the remaining count is more than 0x7FF8 words, copy 0x7FF8 words
 * with rep movsw, add 0xFFF to DS and ES (0xFFF0 bytes, the chunk size),
 * restore SI and DI, and subtract 0x7FF8 from the count; then copy the
 * rest. Called by the heap code (fn_2F0C3 area) to move block contents.
 *
 * The name copy_huge_words is inferred from behavior. fn_2F9E2 is a
 * one-line shim.
 *
 * src/recomp/fn_2F9E2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define CHUNK_WORDS 0x7FF8 /* words per chunk */
#define CHUNK_PARAS 0xFFF  /* segment advance per chunk (0xFFF0 bytes) */


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F9E2(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F9E2");
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
// L_fn_2F9E2_000005:;
//     flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F9E2_000018;  /* jne 0x0018 */
//     flags_cmp16(cpu, cpu->bx, 0x7FF8);       /* cmp bx, 0x7FF8 */
//     if (cc_a(cpu)) goto L_fn_2F9E2_000018;   /* ja 0x0018 */
//     cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2F9E2_000018:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->cx = (uint16_t)(0x7FF8);            /* mov cx, 0x7FF8 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF)); /* add ax, 0xFFF */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF)); /* add ax, 0xFFF */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x7FF8)); /* sub bx, 0x7FF8 */
//     cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F9E2_000005;                  /* jmp 0x0005 */
// }
void copy_huge_words(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F9E2");
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    for (;;) {
        /* Fits in one chunk (DX == 0 and BX <= 0x7FF8 words): copy and return */
        flags_cmp16(cpu, cpu->dx, 0x0);      /* cmp dx, 0x0 */
        int chunk = cc_ne(cpu);              /* jne 0x0018 */
        if (!chunk) {
            flags_cmp16(cpu, cpu->bx, CHUNK_WORDS); /* cmp bx, 0x7FF8 */
            chunk = cc_a(cpu);               /* ja 0x0018 */
        }
        if (!chunk) {
            cpu->cx = (uint16_t)(cpu->bx);   /* mov cx, bx */
            while (cpu->cx != 0) { cpu->cx--; /* rep movsw */
                movsw(cpu);                  /* movsw */
            }
            cpu->bx = (uint16_t)(pop16(cpu)); /* pop bx */
            cpu->ds = (uint16_t)(pop16(cpu)); /* pop ds */
            cpu->es = (uint16_t)(pop16(cpu)); /* pop es */
            near_return(cpu);                /* ret */
            return;
        }

        /* Copy one 0x7FF8-word chunk, then advance both segments by 0xFFF0 bytes */
        push16(cpu, cpu->si);                /* push si */
        push16(cpu, cpu->di);                /* push di */
        cpu->cx = (uint16_t)(CHUNK_WORDS);   /* mov cx, 0x7FF8 */
        while (cpu->cx != 0) { cpu->cx--;    /* rep movsw */
            movsw(cpu);                      /* movsw */
        }
        cpu->ax = (uint16_t)(cpu->ds);       /* mov ax, ds */
        cpu->ax = flags_add16(cpu, cpu->ax, CHUNK_PARAS); /* add ax, 0xFFF */
        cpu->ds = (uint16_t)(cpu->ax);       /* mov ds, ax */
        cpu->ax = (uint16_t)(cpu->es);       /* mov ax, es */
        cpu->ax = flags_add16(cpu, cpu->ax, CHUNK_PARAS); /* add ax, 0xFFF */
        cpu->es = (uint16_t)(cpu->ax);       /* mov es, ax */
        cpu->bx = flags_sub16(cpu, cpu->bx, CHUNK_WORDS); /* sub bx, 0x7FF8 */
        cpu->dx = flags_sbb(cpu, cpu->dx, 0x0, 16); /* sbb dx, 0x0 */
        cpu->di = (uint16_t)(pop16(cpu));    /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));    /* pop si */
        RECOMP_TICK(cpu);
    }                                        /* jmp 0x0005 */
}

void fn_2F9E2(CPU *cpu) { copy_huge_words(cpu); }
