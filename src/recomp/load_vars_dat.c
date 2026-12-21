/*
 * load_vars_dat.c - cleaned body of fn_28FF0 (linear 0x28FF0).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "economy.h"

/* DGROUP globals */
#define ALLOC_LO             0xBF5D   /* far pointer returned by the allocator */
#define ALLOC_HI             0xBF5F
#define VARS                 0xBFC7   /* far pointer to the VARS.DAT table (91 int32) */
#define VARS_SEG             0xBFC9

/* strings, message ids and addresses loaded as immediates */
#define MODE_RB              0x7005   /* "rb" */
#define FILE_VARS_DAT        0x6FFC   /* "vars.dat" */
#define MSG_NO_VARS          0x7008   /* "Can't find file vars.dat" */
#define MSG_BAD_VARS         0x7021   /* "Invalid vars.dat file (read %d vars, wanted %d)" */

/* frame slots */
#define LOCAL_FILE_HI        (-0x2)   /* file handle, high */
#define LOCAL_FILE_LO        (-0x4)   /* file handle, low */
#define LOCAL_BUFFER         0x68   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_28FF0(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_28FF0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x68)); /* sub sp, 0x68 */
    /* Allocate the VARS table (0x16C bytes = 91 int32) and keep its far pointer in VARS. */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28FF0_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28FF0_000012:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x16C);             /* mov dx, 0x16C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF5F, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF5F], dx */
    /* Open "vars.dat" for reading. */
//     mem_write16(cpu, cpu->ds, 0xBF5D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF5D], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBFC9, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFC9], dx */
//     mem_write16(cpu, cpu->ds, 0xBFC7, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC7], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7005);            /* mov ax, 0x7005 */
//     push16(cpu, cpu->ax);                    /* push ax */
    /* File opened: read the table. */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FFC);            /* mov ax, 0x6FFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_28FF0_00006F;  /* jne 0x006F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7008);            /* mov ax, 0x7008 */
//     push16(cpu, cpu->ax);                    /* push ax */
        /* Full table read. */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_28FF0_0000B9;                  /* jmp 0x00B9 */
// L_fn_28FF0_00006F:;
        /* Short read: format and show "Invalid vars.dat file". */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFC9)); /* push word ds:[0xBFC9] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFC7)); /* push word ds:[0xBFC7] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x16C);        /* cmp si, 0x16C */
//     if (cc_e(cpu)) {
//         /* The 91 integers are in the guest buffer. Swap in the rebalanced
//          * table when Economy is on. The file on disk is not written. */
//         { extern void economy_loaded(CPU *cpu);
//           economy_loaded(cpu); }
    /* File missing: show "Can't find file vars.dat". */
//         goto L_fn_28FF0_0000B9;
//     }
//     cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7021);            /* mov ax, 0x7021 */
    /* Close the file and return. */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_28FF0_0000B9:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28FF0_0000D8;   /* ja 0x00D8 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28FF0_0000D8:;
//     mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
//     mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF61], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFA], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFC, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFC], ax */
//     mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFE], ax */
//     mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDB], ax */
//     mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDD], ax */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_28FF0_0002F2;                  /* jmp 0x02F2 */
// L_fn_28FF0_0002D7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4033], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4035], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_28FF0_0002F2:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_28FF0_0002D7;   /* jl 0x02D7 */
//     mem_write8(cpu, cpu->ds, 0xBB37, (uint8_t)(0x1)); /* mov byte ds:[0xBB37], 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBD], ax */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFBB], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
//     mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
//     mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(0x0)); /* mov word ds:[0x6FBE], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(0x0)); /* mov word ds:[0x6FBC], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_28FF0_00037F;                  /* jmp 0x037F */
// L_fn_28FF0_000333:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(0xFFFE)); /* mov word ds:[bx+0x438E], 0xFFFE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390), (uint16_t)(0x0)); /* mov word ds:[bx+0x4390], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392), (uint16_t)(0xFFFF)); /* mov word ds:[bx+0x4392], 0xFFFF */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394), (uint16_t)(0x0)); /* mov word ds:[bx+0x4394], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396), (uint16_t)(0x0)); /* mov word ds:[bx+0x4396], 0x0 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_28FF0_00037F:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_28FF0_000333;   /* jl 0x0333 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
//     mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0x6FC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FC6], ax */
//     mem_write16(cpu, cpu->ds, 0x6FC4, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FC4], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
//     mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
//     mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
//     mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(0x0)); /* mov byte ds:[0xBFBA], 0x0 */
//     mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
//     mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFB7, (uint16_t)(0x0)); /* mov word ds:[0xBFB7], 0x0 */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D17], ax */
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C60], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
//     mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF97], ax */
//     mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9B], ax */
//     mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9D], ax */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(0x0)); /* mov word ds:[0xBF24], 0x0 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(cpu->ax)); /* mov word ds:[0x6864], ax */
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(cpu->ax)); /* mov word ds:[0x6860], ax */
//     mem_write16(cpu, cpu->ds, 0x6862, (uint16_t)(cpu->ax)); /* mov word ds:[0x6862], ax */
//     mem_write16(cpu, cpu->ds, 0x5EE1, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EE1], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x685C, (uint16_t)(0x0)); /* mov word ds:[0x685C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(0xFFFF)); /* mov word ds:[0x5852], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(0x0)); /* mov word ds:[0x5856], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(0x0)); /* mov word ds:[0x5854], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0xFFFF)); /* mov word ds:[0x5858], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_vars_dat(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_28FF0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x68)); /* sub sp, 0x68 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_28FF);
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x16C);             /* mov dx, 0x16C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_28FF, fn_2EF2B);           /* call 2EE1:011B */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, ALLOC_HI, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF5F], dx */
    mem_write16(cpu, cpu->ds, ALLOC_LO, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF5D], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_2F498);           /* call 2EE1:0688 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, VARS_SEG, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFC9], dx */
    mem_write16(cpu, cpu->ds, VARS, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC7], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(MODE_RB);            /* mov ax, 0x7005 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(FILE_VARS_DAT);            /* mov ax, 0x6FFC */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_196CF);           /* call 195E:00EF */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    set_bp16(cpu, LOCAL_FILE_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x2], dx */
    set_bp16(cpu, LOCAL_FILE_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x4], ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | bp16(cpu, LOCAL_FILE_HI))); /* or ax, word ss:[bp-0x2] */
    if (cc_ne(cpu)) {
        push16(cpu, bp16(cpu, LOCAL_FILE_HI)); /* push word ss:[bp-0x2] */
        push16(cpu, bp16(cpu, LOCAL_FILE_LO)); /* push word ss:[bp-0x4] */
        cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, VARS_SEG)); /* push word ds:[0xBFC9] */
        push16(cpu, mem_read16(cpu, cpu->ds, VARS)); /* push word ds:[0xBFC7] */
        far_call(cpu, SEG_28FF, fn_19767);           /* call 195E:0187 */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        flags_cmp16(cpu, cpu->si, 0x16C);        /* cmp si, 0x16C */
        if (cc_e(cpu)) {
            /* The 91 integers are in the guest buffer. Swap in the rebalanced
            * table when Economy is on. The file on disk is not written. */
            { extern void economy_loaded(CPU *cpu);
                economy_loaded(cpu); }
        } else {
            cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->si);                    /* push si */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(MSG_BAD_VARS);            /* mov ax, 0x7021 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x68] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_05BE8);           /* call 0000:5BE8 */
            pop_args(cpu, 0xC);                          /* add sp, 0xC */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x68] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_0F4FE);           /* call 0F0B:044E */
            pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    } else {
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(MSG_NO_VARS);            /* mov ax, 0x7008 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_0F4FE);           /* call 0F0B:044E */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    }
    push16(cpu, bp16(cpu, LOCAL_FILE_HI)); /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FILE_LO)); /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_28FF, fn_1972E);           /* call 195E:014E */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable code (not reached from the entry), kept verbatim. */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28FF0_0000D8;   /* ja 0x00D8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    L_fn_28FF0_0000D8:;
    mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
    mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF61], ax */
    mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFA], ax */
    mem_write16(cpu, cpu->ds, 0xCCFC, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFC], ax */
    mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFE], ax */
    mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDB], ax */
    mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDD], ax */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_28FF0_0002F2;                  /* jmp 0x02F2 */
    L_fn_28FF0_0002D7:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4033], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4035], dx */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    L_fn_28FF0_0002F2:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28FF0_0002D7;   /* jl 0x02D7 */
    mem_write8(cpu, cpu->ds, 0xBB37, (uint8_t)(0x1)); /* mov byte ds:[0xBB37], 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBD], ax */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFBB], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
    mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
    mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(0x0)); /* mov word ds:[0x6FBE], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(0x0)); /* mov word ds:[0x6FBC], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_28FF0_00037F;                  /* jmp 0x037F */
    L_fn_28FF0_000333:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(0xFFFE)); /* mov word ds:[bx+0x438E], 0xFFFE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390), (uint16_t)(0x0)); /* mov word ds:[bx+0x4390], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392), (uint16_t)(0xFFFF)); /* mov word ds:[bx+0x4392], 0xFFFF */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394), (uint16_t)(0x0)); /* mov word ds:[bx+0x4394], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396), (uint16_t)(0x0)); /* mov word ds:[bx+0x4396], 0x0 */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    L_fn_28FF0_00037F:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28FF0_000333;   /* jl 0x0333 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
    mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
    mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0x6FC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FC6], ax */
    mem_write16(cpu, cpu->ds, 0x6FC4, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FC4], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
    mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
    mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
    mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(0x0)); /* mov byte ds:[0xBFBA], 0x0 */
    mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
    mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFB7, (uint16_t)(0x0)); /* mov word ds:[0xBFB7], 0x0 */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D17], ax */
    mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C60], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
    mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
    mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF97], ax */
    mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
    mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9B], ax */
    mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9D], ax */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(0x0)); /* mov word ds:[0xBF24], 0x0 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(cpu->ax)); /* mov word ds:[0x6864], ax */
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(cpu->ax)); /* mov word ds:[0x6860], ax */
    mem_write16(cpu, cpu->ds, 0x6862, (uint16_t)(cpu->ax)); /* mov word ds:[0x6862], ax */
    mem_write16(cpu, cpu->ds, 0x5EE1, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EE1], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x685C, (uint16_t)(0x0)); /* mov word ds:[0x685C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(0xFFFF)); /* mov word ds:[0x5852], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(0x0)); /* mov word ds:[0x5856], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(0x0)); /* mov word ds:[0x5854], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0xFFFF)); /* mov word ds:[0x5858], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_28FF0(CPU *cpu) { load_vars_dat(cpu); }
