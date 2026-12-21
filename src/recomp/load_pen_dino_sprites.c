/*
 * load_pen_dino_sprites.c - cleaned body of fn_17874 (linear 0x17874).
 *
 * Far, entry 13C5:3C24. No stack arguments.
 *
 * Iterates over the 10 park pen slots (di = 0..9). For each pen whose species
 * word at ds:[di*0x14 + 0x4392] is empty (-1) or whose skip flag at
 * ds:[di*2 + 0xA5DA] is non-zero, clears the handle words (+0x15, +0x17) in
 * the 0x19-byte sprite control record at ds:[di*0x19 + 0xA4E0]. Otherwise,
 * searches earlier pens (si = di-1 down to 0) for a matching active species:
 * if found, copies its 0x19-byte sprite record via fn_04FB8; if none matched,
 * loads the species sprite from "dinos.act" (ds:0x562F) via
 * load_sprite_from_file (fn_0E281).
 *
 * Note: The original lifted body had unreachable dead code after retf
 * (a duplicate of fn_17951, which is a separate dispatch entry); that
 * unreachable tail is omitted from the cleaned body and preserved in the
 * commented original below.
 *
 * Name load_pen_dino_sprites is inferred from behavior.
 */
#include "clean_ops.h"

#define PEN_COUNT               10
#define PEN_STRIDE              0x14
#define PEN_EMPTY               0xFFFF
#define SPRITE_REC_SIZE         0x19

#define DG_PEN_SPECIES          0x4392
#define DG_DINOS_ACT_NAME       0x562F
#define DG_SPRITE_TABLE         0xA4E0
#define DG_SPRITE_HANDLE_LO     (-0x5B0B)   /* 0xA4F5: sprite_table + 0x15 */
#define DG_SPRITE_HANDLE_HI     (-0x5B09)   /* 0xA4F7: sprite_table + 0x17 */
#define DG_PEN_SKIP_FLAGS       (-0x5A26)   /* 0xA5DA */

// Original lifted body (src/recomp/gen/recomp_009.c):
// void fn_17874(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17874");
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17874_00000D;   /* ja 0x000D */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17874_00000D:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_17874_0000D2;                  /* jmp 0x00D2 */
// L_fn_17874_000012:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_17874_000025;  /* jne 0x0025 */
//     goto L_fn_17874_0000BC;                  /* jmp 0x00BC */
// L_fn_17874_000025:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17874_000033;   /* je 0x0033 */
//     goto L_fn_17874_0000BC;                  /* jmp 0x00BC */
// L_fn_17874_000033:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_17874_00008A;                  /* jmp 0x008A */
// L_fn_17874_00003A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* cmp ax, word ds:[bx+0x4392] */
//     if (cc_ne(cpu)) goto L_fn_17874_000089;  /* jne 0x0089 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17874_000089;  /* jne 0x0089 */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17874_00008E;                  /* jmp 0x008E */
// L_fn_17874_000089:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
// L_fn_17874_00008A:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_17874_00003A;  /* jge 0x003A */
// L_fn_17874_00008E:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_17874_0000D1;  /* jge 0x00D1 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* push word ds:[bx+0x4392] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x562F);            /* mov ax, 0x562F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E281(cpu);                           /* call 0D88:0A01 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17874_0000D1;                  /* jmp 0x00D1 */
//     goto L_fn_17874_0000D1;                  /* jmp 0x00D1 */
// L_fn_17874_0000BC:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B09), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5B09], 0x0 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B0B), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5B0B], 0x0 */
// L_fn_17874_0000D1:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_17874_0000D2:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     if (cc_ge(cpu)) goto L_fn_17874_0000DA;  /* jge 0x00DA */
//     RECOMP_TICK(cpu);
//     goto L_fn_17874_000012;                  /* jmp 0x0012 */
// L_fn_17874_0000DA:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17874_0000E8;   /* ja 0x00E8 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17874_0000E8:;
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA5DA);            /* mov ax, 0xA5DA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17874(cpu);                           /* call 0x0000 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x960);             /* mov dx, 0x960 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA496, (uint16_t)(cpu->dx)); /* mov word ds:[0xA496], dx */
//     mem_write16(cpu, cpu->ds, 0xA494, (uint16_t)(cpu->ax)); /* mov word ds:[0xA494], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA492, (uint16_t)(cpu->dx)); /* mov word ds:[0xA492], dx */
//     mem_write16(cpu, cpu->ds, 0xA490, (uint16_t)(cpu->ax)); /* mov word ds:[0xA490], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x600);             /* mov dx, 0x600 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA5F4, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F4], dx */
//     mem_write16(cpu, cpu->ds, 0xA5F2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA5F2], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA5F0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F0], dx */
//     mem_write16(cpu, cpu->ds, 0xA5EE, (uint16_t)(cpu->ax)); /* mov word ds:[0xA5EE], ax */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17777(cpu);                           /* call 0xFF03 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17257(cpu);                           /* call 0xF9E3 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x1)); /* mov word ds:[0xBA92], 0x1 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x017F; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA90], dx */
//     mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xA4DE, (uint16_t)(0xFFFF)); /* mov word ds:[0xA4DE], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(0xFF9C)); /* mov word ds:[0xA4DA], 0xFF9C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4530)); /* mov ax, word ds:[0x4530] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_pen_dino_sprites(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17874");
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_13C5);

    cpu->di = logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->di, PEN_COUNT);
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);

        /* Check whether pen di has an active, non-skipped species. */
        cpu->ax = cpu->di;
        cpu->dx = PEN_STRIDE;
        imul16(cpu, cpu->dx);
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SPECIES)), PEN_EMPTY);
        int active = cc_ne(cpu);
        if (active) {
            cpu->bx = shl16(cpu, cpu->di, 1);
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SKIP_FLAGS)), 0);
            active = cc_e(cpu);
        }

        if (active) {
            /* Reuse an earlier pen's sprite control record if it shares the species. */
            cpu->ax = dec16(cpu, cpu->di);
            cpu->si = cpu->ax;
            for (;;) {
                cpu->si = logic16(cpu, cpu->si);
                RECOMP_TICK(cpu);
                if (!cc_ge(cpu))
                    break;

                cpu->ax = cpu->si;
                cpu->dx = PEN_STRIDE;
                imul16(cpu, cpu->dx);
                cpu->bx = cpu->ax;
                cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SPECIES));
                push16(cpu, cpu->ax);

                cpu->ax = cpu->di;
                cpu->dx = PEN_STRIDE;
                imul16(cpu, cpu->dx);
                cpu->bx = cpu->ax;
                cpu->ax = pop16(cpu);
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SPECIES)));
                if (cc_e(cpu)) {
                    cpu->bx = shl16(cpu, cpu->si, 1);
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SKIP_FLAGS)), 0);
                    if (cc_e(cpu)) {
                        cpu->ax = SPRITE_REC_SIZE;
                        push16(cpu, cpu->ax);
                        push16(cpu, cpu->ds);
                        cpu->ax = cpu->si;
                        cpu->dx = SPRITE_REC_SIZE;
                        imul16(cpu, cpu->dx);
                        cpu->ax = flags_add16(cpu, cpu->ax, DG_SPRITE_TABLE);
                        push16(cpu, cpu->ax);
                        push16(cpu, cpu->ds);
                        cpu->ax = cpu->di;
                        cpu->dx = SPRITE_REC_SIZE;
                        imul16(cpu, cpu->dx);
                        cpu->ax = flags_add16(cpu, cpu->ax, DG_SPRITE_TABLE);
                        push16(cpu, cpu->ax);
                        far_call(cpu, SEG_13C5, fn_04FB8);
                        pop_args(cpu, 0xA);
                        break;
                    }
                }
                cpu->si = dec16(cpu, cpu->si);
            }

            /* No earlier pen had this species: load it from dinos.act. */
            cpu->si = logic16(cpu, cpu->si);
            if (!cc_ge(cpu)) {
                cpu->ax = cpu->di;
                cpu->dx = SPRITE_REC_SIZE;
                imul16(cpu, cpu->dx);
                cpu->ax = flags_add16(cpu, cpu->ax, DG_SPRITE_TABLE);
                push16(cpu, cpu->ds);
                push16(cpu, cpu->ax);
                cpu->ax = cpu->di;
                cpu->dx = PEN_STRIDE;
                imul16(cpu, cpu->dx);
                cpu->bx = cpu->ax;
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_SPECIES)));
                push16(cpu, cpu->ds);
                cpu->ax = DG_DINOS_ACT_NAME;
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_13C5, fn_0E281);
                pop_args(cpu, 0xA);
            }
        } else {
            /* Inactive or skipped pen: clear sprite record handle words. */
            cpu->ax = cpu->di;
            cpu->dx = SPRITE_REC_SIZE;
            imul16(cpu, cpu->dx);
            cpu->bx = cpu->ax;
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_SPRITE_HANDLE_HI), 0);
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_SPRITE_HANDLE_LO), 0);
        }

        cpu->di = inc16(cpu, cpu->di);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_17874(CPU *cpu) { load_pen_dino_sprites(cpu); }
