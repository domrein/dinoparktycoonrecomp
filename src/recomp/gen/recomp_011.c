#include "recomp_all.h"
#include "screen.h"

/* mirror_object_frame_rows (fn_1B1C4), linear 0x1B1C4, is cleaned in mirror_object_frame_rows.c. */

/* decode_object_script_command (fn_1B2AC), linear 0x1B2AC, is cleaned in decode_object_script_command.c. */

/* detect_tandy_bios, linear 0x1B51C, is cleaned in detect_tandy_bios.c. */

/* detect_video_adapter, linear 0x1B55B, is cleaned in detect_video_adapter.c. */

/* show_key_help_message (fn_1B5D1), linear 0x1B5D1, is cleaned in show_key_help_message.c. */

/* show_next_ticker_message, linear 0x1B677, is cleaned in show_next_ticker_message.c. */

/* run_mall_scene (fn_1B793), linear 0x1B793, is in run_mall_scene.c. */


void fn_1BDA2(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1BDA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1BDA2_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1BDA2_000013:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D14B(cpu);                           /* call 1D0A:00AB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000038;   /* je 0x0038 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_1BDA2_000044;                  /* jmp 0x0044 */
L_fn_1BDA2_000038:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1BDA2_000044:;
    cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
    goto L_fn_1BDA2_000053;                  /* jmp 0x0053 */
L_fn_1BDA2_000049:;
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BDA2_000053:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_1BDA2_000049;  /* jle 0x0049 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E7)); /* push word ds:[0xB8E7] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1C161(cpu);                           /* call 0x03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CE0B(cpu);                           /* call 0x1069 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CD27(cpu);                           /* call 0x0F85 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08B4A(cpu);                           /* call 0862:052A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1BDA2_00008A;   /* je 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
L_fn_1BDA2_00008A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000094;  /* jne 0x0094 */
    goto L_fn_1BDA2_000113;                  /* jmp 0x0113 */
L_fn_1BDA2_000094:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1D4)); /* add dx, 0x1D4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    if (cc_ge(cpu)) goto L_fn_1BDA2_0000BD;  /* jge 0x00BD */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_1BDA2_0000D1;                  /* jmp 0x00D1 */
L_fn_1BDA2_0000BD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
L_fn_1BDA2_0000D1:;
    flags_cmp16(cpu, cpu->ax, 0x7F);         /* cmp ax, 0x7F */
    if (cc_ge(cpu)) goto L_fn_1BDA2_000104;  /* jge 0x0104 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    if (cc_ge(cpu)) goto L_fn_1BDA2_0000EE;  /* jge 0x00EE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_1BDA2_000102;                  /* jmp 0x0102 */
L_fn_1BDA2_0000EE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
L_fn_1BDA2_000102:;
    goto L_fn_1BDA2_000107;                  /* jmp 0x0107 */
L_fn_1BDA2_000104:;
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
L_fn_1BDA2_000107:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08FB5(cpu);                           /* call 0862:0995 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_1BDA2_000113:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x492)); /* add dx, 0x492 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000155;  /* jne 0x0155 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF)), 0x0); /* cmp byte es:[bx+0xCF], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000155;   /* je 0x0155 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
    goto L_fn_1BDA2_000190;                  /* jmp 0x0190 */
L_fn_1BDA2_000155:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_000190;   /* je 0x0190 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5D0(cpu);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x1)); /* mov byte es:[bx+0xCF], 0x1 */
L_fn_1BDA2_000190:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 0x0); /* cmp byte ds:[0x584C], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_0001A1;   /* je 0x01A1 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x584C] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1BDA2_0001A1:;
    mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x48)); /* mov byte ds:[0x584C], 0x48 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x590F] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x3); /* cmp byte ds:[0x590F], 0x3 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0001B6;  /* jne 0x01B6 */
    mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(0x0)); /* mov byte ds:[0x590F], 0x0 */
L_fn_1BDA2_0001B6:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_037A4(cpu);                           /* call 0000:37A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x590F)); /* mov al, byte ds:[0x590F] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000212;  /* jne 0x0212 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01EA; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0001F5;  /* jne 0x01F5 */
    cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
L_fn_1BDA2_0001F5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A08);            /* mov ax, 0x5A08 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_1BDA2_00033C;                  /* jmp 0x033C */
L_fn_1BDA2_000212:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    if (cc_ne(cpu)) goto L_fn_1BDA2_00022A;  /* jne 0x022A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00022A;   /* je 0x022A */
    goto L_fn_1BDA2_0002FC;                  /* jmp 0x02FC */
L_fn_1BDA2_00022A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
L_fn_1BDA2_00023E:;
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(0x50)); /* mov byte ds:[0xB8D2], 0x50 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFA)); /* add ax, 0xFFFA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov dl, byte ds:[0xB8D2] */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->dl)); /* mov byte ds:[0xB8D2], dl */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0269; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->dl)); /* add al, dl */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->al)); /* mov byte ds:[0xB8D2], al */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0002EE;  /* jne 0x02EE */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(cpu->ax)); /* mov word ds:[0x584A], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CB77(cpu);                           /* call 0x0DD5 */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
    goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
L_fn_1BDA2_000288:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x11); /* cmp byte ds:[0x5910], 0x11 */
    if (cc_ae(cpu)) goto L_fn_1BDA2_000296;  /* jae 0x0296 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x3); /* cmp byte ds:[0x5910], 0x3 */
    if (cc_a(cpu)) goto L_fn_1BDA2_0002B8;   /* ja 0x02B8 */
L_fn_1BDA2_000296:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x2); /* cmp word ds:[0x584A], 0x2 */
    if (cc_le(cpu)) goto L_fn_1BDA2_0002AE;  /* jle 0x02AE */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02A6; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* sub word ds:[0x584A], dx */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
L_fn_1BDA2_0002AE:;
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(0x1)); /* mov word ds:[0x584A], 0x1 */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
    goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
L_fn_1BDA2_0002B8:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0xD); /* cmp byte ds:[0x5910], 0xD */
    if (cc_a(cpu)) goto L_fn_1BDA2_0002D9;   /* ja 0x02D9 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x584A)); /* cmp ax, word ds:[0x584A] */
    if (cc_le(cpu)) goto L_fn_1BDA2_0002D9;  /* jle 0x02D9 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02D3; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* add word ds:[0x584A], dx */
L_fn_1BDA2_0002D9:;
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x5910] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x18); /* cmp byte ds:[0x5910], 0x18 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_0002E9;  /* jne 0x02E9 */
    mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(0x0)); /* mov byte ds:[0x5910], 0x0 */
L_fn_1BDA2_0002E9:;
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CB77(cpu);                           /* call 0x0DD5 */
L_fn_1BDA2_0002EE:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1BDA2_000288;  /* jne 0x0288 */
L_fn_1BDA2_0002FC:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x1); /* cmp byte ds:[0x590F], 0x1 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000308;  /* jne 0x0308 */
    cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
    goto L_fn_1BDA2_00030B;                  /* jmp 0x030B */
L_fn_1BDA2_000308:;
    cpu->ax = (uint16_t)(0x43);              /* mov ax, 0x43 */
L_fn_1BDA2_00030B:;
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x2); /* cmp byte ds:[0x590F], 0x2 */
    if (cc_ne(cpu)) goto L_fn_1BDA2_000326;  /* jne 0x0326 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
    cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF60)); /* add ax, 0xFF60 */
    cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0322; recomp_div0("idiv16"); } } /* idiv bx */
    goto L_fn_1BDA2_000329;                  /* jmp 0x0329 */
L_fn_1BDA2_000326:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
L_fn_1BDA2_000329:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A10);            /* mov ax, 0x5A10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_1BDA2_00033C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xFB);               /* mov al, 0xFB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0xB0);              /* mov dx, 0xB0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* tick_script_flag_timer, linear 0x1C161, is cleaned in tick_script_flag_timer.c. */


/* reset_click_state, linear 0x1C27D, is cleaned in reset_click_state.c. */

/* Linear 0x1C2A6. One pass of the park. fn_13638 calls this with the scroll
 * at ds:0x3DEE, and Escape here opens the menu. Body still lifted. */
/* park_frame, linear 0x1C2A6, is cleaned in park_frame.c. */


/* advance_day_night_palette, linear 0x1CB77, is cleaned in advance_day_night_palette.c. */

/* update_mall_sound, linear 0x1CD27, is cleaned in update_mall_sound.c. */

/* animate_mall_object (fn_1CE0B), linear 0x1CE0B, is in animate_mall_object.c. */

/* draw_right_cash_caption, linear 0x1D11F, is cleaned in draw_right_cash_caption.c. */

/* draw_bottom_cash_caption, linear 0x1D14B, is cleaned in draw_bottom_cash_caption.c. */

/* draw_land_slot_border (fn_1D1A4), linear 0x1D1A4, is cleaned in draw_land_slot_border.c. */

/* draw_land_slot (fn_1D253), linear 0x1D253, is in draw_land_slot.c. */

/* draw_all_land_slots, linear 0x1D591, is cleaned in draw_all_land_slots.c. */

/* warn_cart_overspent (fn_1D5B1), linear 0x1D5B1, is in warn_cart_overspent.c. */

/* confirm_cancel_purchases (fn_1D600), linear 0x1D600, is in confirm_cancel_purchases.c. */

/* show_land_screen_help (fn_1D656), linear 0x1D656, is cleaned in show_land_screen_help.c. */

/* reset_land_sprites, linear 0x1D746, is cleaned in reset_land_sprites.c. */

/* step_land_sprite_0 (fn_1D786), linear 0x1D786, is cleaned in step_land_sprite_0.c. */

/* step_land_sprite_1, linear 0x1D8F3, is cleaned in step_land_sprite_1.c. */

/* step_land_sprite_2, linear 0x1DAC2, is cleaned in step_land_sprite_2.c. */

/* animate_land_screen (fn_1DBE5), linear 0x1DBE5, is in animate_land_screen.c. */



/* land_screen_handler (fn_1DFF3), linear 0x1DFF3, is in land_screen_handler.c. */

/* draw_left_cash_caption, linear 0x1E440, is cleaned in draw_left_cash_caption.c. */


/* load_panel_object_view (fn_1E556), linear 0x1E556, is cleaned in load_panel_object_view.c. */

/* draw_staff_tab (fn_1E5D8), linear 0x1E5D8, is in draw_staff_tab.c. */

/* update_staff_hire_icons (fn_1E6DB), linear 0x1E6DB, is cleaned in update_staff_hire_icons.c. */

/* draw_staff_hire_summary (fn_1E74D), linear 0x1E74D, is in draw_staff_hire_summary.c. */

/* show_control_help (fn_1E948), linear 0x1E948, is in show_control_help.c. */




/* setup_staff_screen (fn_1EFD9), linear 0x1EFD9, is in setup_staff_screen.c. */

/* draw_staff_payroll (fn_1F1E2), linear 0x1F1E2, is in draw_staff_payroll.c. */


void fn_1F5FF(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F5FF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1F5FF_00000F;   /* ja 0x000F */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1F5FF_00000F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x72);         /* cmp bx, 0x72 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000065;   /* je 0x0065 */
    if (cc_g(cpu)) goto L_fn_1F5FF_000032;   /* jg 0x0032 */
    flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
    if (cc_g(cpu)) goto L_fn_1F5FF_00002B;   /* jg 0x002B */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_1F5FF_000041;   /* je 0x0041 */
    flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
    goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
L_fn_1F5FF_00002B:;
    flags_cmp16(cpu, cpu->bx, 0x71);         /* cmp bx, 0x71 */
    if (cc_e(cpu)) goto L_fn_1F5FF_000060;   /* je 0x0060 */
    goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
L_fn_1F5FF_000032:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x73)); /* sub bx, 0x73 */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_a(cpu)) goto L_fn_1F5FF_000079;   /* ja 0x0079 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x25FD)); /* jmp word cs:[bx+0x25FD] */
      switch (_t) {
        case 0x25C9: goto L_fn_1F5FF_00006A;
        case 0x25CE: goto L_fn_1F5FF_00006F;
        default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
      } }
L_fn_1F5FF_000041:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F5FF_00004D;  /* jne 0x004D */
    cpu->si = (uint16_t)(0x3F);              /* mov si, 0x3F */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00004D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDF), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1F5FF_000059;  /* jne 0x0059 */
    cpu->si = (uint16_t)(0x45);              /* mov si, 0x45 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000059:;
    cpu->si = (uint16_t)(0x46);              /* mov si, 0x46 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000060:;
    cpu->si = (uint16_t)(0x40);              /* mov si, 0x40 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000065:;
    cpu->si = (uint16_t)(0x41);              /* mov si, 0x41 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00006A:;
    cpu->si = (uint16_t)(0x42);              /* mov si, 0x42 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_00006F:;
    cpu->si = (uint16_t)(0x43);              /* mov si, 0x43 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000074:;
    cpu->si = (uint16_t)(0x44);              /* mov si, 0x44 */
    goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
L_fn_1F5FF_000079:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_1F5FF_00007C:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1F5FF_00009B;   /* je 0x009B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1F5FF_00009B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
    { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
    /* UNHANDLED: into */                    /* into */
    { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
    fn_1F6A5(cpu); return;                   /* fallthrough 0x01F6A5 */
}

/* food_purchase_affordability (fn_1F6A5), linear 0x1F6A5, is in food_purchase_affordability.c. */

/* food_shop_handler (fn_1F773), linear 0x1F773, is in food_shop_handler.c. */

void fn_1FB8B(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FB8B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1FB8B_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1FB8B_000013:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6153);            /* mov ax, 0x6153 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x0); /* cmp word ds:[0x5EE1], 0x0 */
    if (cc_ge(cpu)) goto L_fn_1FB8B_000037;  /* jge 0x0037 */
    goto L_fn_1FB8B_000112;                  /* jmp 0x0112 */
L_fn_1FB8B_000037:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x2); /* cmp word ds:[0x5EE1], 0x2 */
    if (cc_le(cpu)) goto L_fn_1FB8B_000041;  /* jle 0x0041 */
    goto L_fn_1FB8B_000112;                  /* jmp 0x0112 */
L_fn_1FB8B_000041:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov bx, word ds:[0x5EE1] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5ED7))); /* mov ax, word ds:[bx+0x5ED7] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_1FB8B_00010A;                  /* jmp 0x010A */
L_fn_1FB8B_00005E:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5ECB)); /* add ax, 0x5ECB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* push word ds:[bx+-0x461C] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1FB8B_00010A:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    if (cc_ge(cpu)) goto L_fn_1FB8B_000112;  /* jge 0x0112 */
    RECOMP_TICK(cpu);
    goto L_fn_1FB8B_00005E;                  /* jmp 0x005E */
L_fn_1FB8B_000112:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* setup_critter_screen (fn_1FCA3), linear 0x1FCA3, is in setup_critter_screen.c. */

void fn_1FE28(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FE28");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1FE28_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1FE28_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1FE28_000015;  /* jne 0x0015 */
    goto L_fn_1FE28_0000F3;                  /* jmp 0x00F3 */
L_fn_1FE28_000015:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x11); /* cmp word ds:[0xBA0E], 0x11 */
    if (cc_g(cpu)) goto L_fn_1FE28_00001F;   /* jg 0x001F */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_00001F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0x31); /* cmp word ds:[0xBA0C], 0x31 */
    if (cc_g(cpu)) goto L_fn_1FE28_000029;   /* jg 0x0029 */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_000029:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x96)))); /* sub ax, word es:[bx+0x96] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA0E)); /* cmp ax, word ds:[0xBA0E] */
    if (cc_a(cpu)) goto L_fn_1FE28_00003E;   /* ja 0x003E */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_00003E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov al, byte es:[bx+0x98] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xB1);              /* mov dx, 0xB1 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBA0C)); /* cmp dx, word ds:[0xBA0C] */
    if (cc_g(cpu)) goto L_fn_1FE28_000056;   /* jg 0x0056 */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_000056:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA56)); /* push word ds:[0xBA56] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA54)); /* push word ds:[0xBA54] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov dx, word ds:[0xBA0E] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45F0], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov dx, word ds:[0xBA0C] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EE], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE3)); /* mov dx, word ds:[0x5EE3] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EC], dx */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5EE5] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 0xA); /* cmp word ds:[0x5EE5], 0xA */
    if (cc_ne(cpu)) goto L_fn_1FE28_0000C1;  /* jne 0x00C1 */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA16);            /* mov ax, 0xBA16 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA10);            /* mov ax, 0xBA10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EE5] */
L_fn_1FE28_0000C1:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CA; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1FE28_0000D8:;
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FF1C(cpu);                           /* call 0x00F4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00EC; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
L_fn_1FE28_0000F3:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* update_flyby_sound, linear 0x1FF1C, is cleaned in update_flyby_sound.c. */

void fn_201E8(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_201E8");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_201E8_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_201E8_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D0A0(cpu);                           /* call 0xCEB8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6161);            /* mov ax, 0x6161 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA8A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA8A], ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2605)); /* mov word ds:[0x97E3], 0x2605 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x26D3)); /* mov word ds:[0x97EB], 0x26D3 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x2C03)); /* mov word ds:[0x97EF], 0x2C03 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x255F)); /* mov word ds:[0x97F3], 0x255F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6149);            /* mov ax, 0x6149 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_202CA(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_202CA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_202CA_000011;   /* ja 0x0011 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_202CA_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_202CA_00001A;   /* je 0x001A */
    goto L_fn_202CA_000024;                  /* jmp 0x0024 */
L_fn_202CA_00001A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x644C)); /* mov word ss:[bp+-0x4], 0x644C */
    goto L_fn_202CA_00002E;                  /* jmp 0x002E */
L_fn_202CA_000024:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
L_fn_202CA_00002E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_202CA_00004B;   /* je 0x004B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_202CA_00004B:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_202CA_00005A;   /* ja 0x005A */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_202CA_00005A:;
    cpu->ax = (uint16_t)(0x49);              /* mov ax, 0x49 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E47D(cpu);                           /* call 1D0A:13DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
