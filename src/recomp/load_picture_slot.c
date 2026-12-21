/*
 * load_picture_slot.c - cleaned body of fn_0F033 (linear 0x0F033).
 *
 * Far, entry 0D88:17B3. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  far pointer to the picture file name
 *   ss:[bp+0xA]           picture index
 *   ss:[bp+0xC]           slot (SI): 0 or 1, the 320 px half of window 2
 * SI is saved.
 *
 *   load_picture(name, 0:0, 0, byte ds:[0x3FAF] == slot, index)  (near call)
 *   set_plane_stride(640)
 *   blit_rect_to_window(far ds:[0xA240], 0, 0, slot * 320, 0, 320, 200, 2)
 *   set_plane_stride(320)
 *   fn_0C2EF()
 *
 * Under DINO_DYNAMIC_VGA the widescreen hook wide_wings_set_load_slot(slot)
 * brackets the load_picture call, so the side-wing art follows the slot the
 * picture is loaded into (dual-slot screens). The hook is kept unchanged.
 *
 * The lifted body is followed by unreachable code past its retf (copies of
 * later routines); it cannot run from this entry, so the cleaned body ends
 * at the retf.
 *
 * The name load_picture_slot is inferred from behavior. fn_0F033 is a
 * one-line shim.
 *
 * src/recomp/fn_0F033_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "wide_wings.h"
#include "clean_ops.h"

#define PALETTE_SLOT   0x3FAF   /* byte: slot whose picture supplies the palette */
#define WORK_BUF_OFF   0xA240   /* far pointer to the work buffer */
#define WORK_BUF_SEG   0xA242
#define ARG_NAME_OFF   0x6
#define ARG_NAME_SEG   0x8
#define ARG_INDEX      0xA
#define ARG_SLOT       0xC

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F033(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0F033");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov si, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F033_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F033_000012:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3FAF)); /* mov al, byte ds:[0x3FAF] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_ne(cpu)) goto L_fn_0F033_000023;  /* jne 0x0023 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_0F033_000025;                  /* jmp 0x0025 */
// L_fn_0F033_000023:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_0F033_000025:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
// #ifdef DINO_DYNAMIC_VGA
//     wide_wings_set_load_slot((int)cpu->si);
// #endif
//     fn_0E7F5(cpu);                           /* call 0xF7C2 */
// #ifdef DINO_DYNAMIC_VGA
//     wide_wings_set_load_slot(-1);
// #endif
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(PIC_W)   ;             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(PIC_W)   ;             /* mov dx, 0x140 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F033_000091;   /* ja 0x0091 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F033_000091:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F033_00009D;   /* ja 0x009D */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F033_00009D:;
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_090C9(cpu);                           /* call 0907:0059 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06F48(cpu);                           /* call 0693:0618 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07488(cpu);                           /* call 0693:0B58 */
//     cpu->ax = (uint16_t)(0x1C);              /* mov ax, 0x1C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x52);              /* mov ax, 0x52 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07AC8(cpu);                           /* call 07AC:0008 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07CAC(cpu);                           /* call 07CA:000C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x100);             /* mov dx, 0x100 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA270, (uint16_t)(cpu->dx)); /* mov word ds:[0xA270], dx */
//     mem_write16(cpu, cpu->ds, 0xA26E, (uint16_t)(cpu->ax)); /* mov word ds:[0xA26E], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA27C, (uint16_t)(cpu->dx)); /* mov word ds:[0xA27C], dx */
//     mem_write16(cpu, cpu->ds, 0xA27A, (uint16_t)(cpu->ax)); /* mov word ds:[0xA27A], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->dx = (uint16_t)(0x6E8);             /* mov dx, 0x6E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA278, (uint16_t)(cpu->dx)); /* mov word ds:[0xA278], dx */
//     mem_write16(cpu, cpu->ds, 0xA276, (uint16_t)(cpu->ax)); /* mov word ds:[0xA276], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA242, (uint16_t)(cpu->dx)); /* mov word ds:[0xA242], dx */
//     mem_write16(cpu, cpu->ds, 0xA240, (uint16_t)(cpu->ax)); /* mov word ds:[0xA240], ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0F033_000143;  /* jne 0x0143 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     mem_write16(cpu, cpu->ds, 0xA0C5, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0C5], ax */
//     mem_write16(cpu, cpu->ds, 0xA0C3, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0C3], dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA242, (uint16_t)(cpu->ax)); /* mov word ds:[0xA242], ax */
//     mem_write16(cpu, cpu->ds, 0xA240, (uint16_t)(cpu->dx)); /* mov word ds:[0xA240], dx */
// L_fn_0F033_000143:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C4A)); /* mov al, byte ds:[0x3C4A] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0F033_000150;  /* jne 0x0150 */
//     goto L_fn_0F033_0002C9;                  /* jmp 0x02C9 */
// L_fn_0F033_000150:;
//     flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
//     if (cc_e(cpu)) goto L_fn_0F033_000158;   /* je 0x0158 */
//     goto L_fn_0F033_000496;                  /* jmp 0x0496 */
// L_fn_0F033_000158:;
//     mem_write16(cpu, cpu->ds, 0xA2C8, (uint16_t)(0x91D)); /* mov word ds:[0xA2C8], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2C6, (uint16_t)(0x3E)); /* mov word ds:[0xA2C6], 0x3E */
//     mem_write16(cpu, cpu->ds, 0xA2C4, (uint16_t)(0x91D)); /* mov word ds:[0xA2C4], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2C2, (uint16_t)(0xB3)); /* mov word ds:[0xA2C2], 0xB3 */
//     mem_write16(cpu, cpu->ds, 0xA2C0, (uint16_t)(0xD88)); /* mov word ds:[0xA2C0], 0xD88 */
//     mem_write16(cpu, cpu->ds, 0xA2BE, (uint16_t)(0x1289)); /* mov word ds:[0xA2BE], 0x1289 */
//     mem_write16(cpu, cpu->ds, 0xA2BC, (uint16_t)(0x91D)); /* mov word ds:[0xA2BC], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2BA, (uint16_t)(0x1A68)); /* mov word ds:[0xA2BA], 0x1A68 */
//     mem_write16(cpu, cpu->ds, 0xA2B8, (uint16_t)(0x91D)); /* mov word ds:[0xA2B8], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2B6, (uint16_t)(0x1478)); /* mov word ds:[0xA2B6], 0x1478 */
//     mem_write16(cpu, cpu->ds, 0xA2B4, (uint16_t)(0xF0B)); /* mov word ds:[0xA2B4], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2B2, (uint16_t)(0x9)); /* mov word ds:[0xA2B2], 0x9 */
//     mem_write16(cpu, cpu->ds, 0xA2B0, (uint16_t)(0x91D)); /* mov word ds:[0xA2B0], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2AE, (uint16_t)(0x1A18)); /* mov word ds:[0xA2AE], 0x1A18 */
//     mem_write16(cpu, cpu->ds, 0xA2AC, (uint16_t)(0xF0B)); /* mov word ds:[0xA2AC], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2AA, (uint16_t)(0x1140)); /* mov word ds:[0xA2AA], 0x1140 */
//     mem_write16(cpu, cpu->ds, 0xA2A8, (uint16_t)(0x91D)); /* mov word ds:[0xA2A8], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2A6, (uint16_t)(0x331)); /* mov word ds:[0xA2A6], 0x331 */
//     mem_write16(cpu, cpu->ds, 0xA2A4, (uint16_t)(0x91D)); /* mov word ds:[0xA2A4], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2A2, (uint16_t)(0x678)); /* mov word ds:[0xA2A2], 0x678 */
//     mem_write16(cpu, cpu->ds, 0xA2A0, (uint16_t)(0x91D)); /* mov word ds:[0xA2A0], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA29E, (uint16_t)(0x78A)); /* mov word ds:[0xA29E], 0x78A */
//     mem_write16(cpu, cpu->ds, 0xA29C, (uint16_t)(0x91D)); /* mov word ds:[0xA29C], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA29A, (uint16_t)(0x8FB)); /* mov word ds:[0xA29A], 0x8FB */
//     mem_write16(cpu, cpu->ds, 0xA25E, (uint16_t)(0x91D)); /* mov word ds:[0xA25E], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA25C, (uint16_t)(0xABE)); /* mov word ds:[0xA25C], 0xABE */
//     mem_write16(cpu, cpu->ds, 0xA298, (uint16_t)(0x91D)); /* mov word ds:[0xA298], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA296, (uint16_t)(0x4F6)); /* mov word ds:[0xA296], 0x4F6 */
//     mem_write16(cpu, cpu->ds, 0xA294, (uint16_t)(0x91D)); /* mov word ds:[0xA294], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA292, (uint16_t)(0x1391)); /* mov word ds:[0xA292], 0x1391 */
//     mem_write16(cpu, cpu->ds, 0xA25A, (uint16_t)(0x91D)); /* mov word ds:[0xA25A], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA258, (uint16_t)(0x3A0)); /* mov word ds:[0xA258], 0x3A0 */
//     mem_write16(cpu, cpu->ds, 0xA256, (uint16_t)(0x91D)); /* mov word ds:[0xA256], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA254, (uint16_t)(0x456)); /* mov word ds:[0xA254], 0x456 */
//     mem_write16(cpu, cpu->ds, 0xA290, (uint16_t)(0x91D)); /* mov word ds:[0xA290], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA28E, (uint16_t)(0x1D9F)); /* mov word ds:[0xA28E], 0x1D9F */
//     mem_write16(cpu, cpu->ds, 0xA28C, (uint16_t)(0x91D)); /* mov word ds:[0xA28C], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA28A, (uint16_t)(0xFA2)); /* mov word ds:[0xA28A], 0xFA2 */
//     cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F4E8(cpu);                           /* call 0x04B5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09429(cpu);                           /* call 091D:0259 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ds, 0xA27E, (uint16_t)(0x1)); /* mov word ds:[0xA27E], 0x1 */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xFBF4);            /* mov dx, 0xFBF4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA274, (uint16_t)(cpu->dx)); /* mov word ds:[0xA274], dx */
//     mem_write16(cpu, cpu->ds, 0xA272, (uint16_t)(cpu->ax)); /* mov word ds:[0xA272], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA0C1, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0C1], dx */
//     mem_write16(cpu, cpu->ds, 0xA0BF, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0BF], ax */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_0F033_000496;                  /* jmp 0x0496 */
// L_fn_0F033_0002C9:;
//     mem_write16(cpu, cpu->ds, 0xA2C8, (uint16_t)(0xF0B)); /* mov word ds:[0xA2C8], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2C6, (uint16_t)(0x9)); /* mov word ds:[0xA2C6], 0x9 */
//     mem_write16(cpu, cpu->ds, 0xA2C4, (uint16_t)(0xF0B)); /* mov word ds:[0xA2C4], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2C2, (uint16_t)(0x9)); /* mov word ds:[0xA2C2], 0x9 */
//     mem_write16(cpu, cpu->ds, 0xA252, (uint16_t)(0x91D)); /* mov word ds:[0xA252], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA250, (uint16_t)(0x128)); /* mov word ds:[0xA250], 0x128 */
//     mem_write16(cpu, cpu->ds, 0xA24A, (uint16_t)(0x91D)); /* mov word ds:[0xA24A], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA248, (uint16_t)(0x16A)); /* mov word ds:[0xA248], 0x16A */
//     mem_write16(cpu, cpu->ds, 0xA24E, (uint16_t)(0x91D)); /* mov word ds:[0xA24E], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA24C, (uint16_t)(0x1AC)); /* mov word ds:[0xA24C], 0x1AC */
//     mem_write16(cpu, cpu->ds, 0xA246, (uint16_t)(0x91D)); /* mov word ds:[0xA246], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA244, (uint16_t)(0x202)); /* mov word ds:[0xA244], 0x202 */
//     mem_write16(cpu, cpu->ds, 0xA2C0, (uint16_t)(0xD88)); /* mov word ds:[0xA2C0], 0xD88 */
//     mem_write16(cpu, cpu->ds, 0xA2BE, (uint16_t)(0x1289)); /* mov word ds:[0xA2BE], 0x1289 */
//     mem_write16(cpu, cpu->ds, 0xA2BC, (uint16_t)(0x91D)); /* mov word ds:[0xA2BC], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2BA, (uint16_t)(0x1A68)); /* mov word ds:[0xA2BA], 0x1A68 */
//     mem_write16(cpu, cpu->ds, 0xA2AC, (uint16_t)(0xF0B)); /* mov word ds:[0xA2AC], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2AA, (uint16_t)(0x1140)); /* mov word ds:[0xA2AA], 0x1140 */
//     mem_write16(cpu, cpu->ds, 0xA2B8, (uint16_t)(0x91D)); /* mov word ds:[0xA2B8], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2B6, (uint16_t)(0x1478)); /* mov word ds:[0xA2B6], 0x1478 */
//     mem_write16(cpu, cpu->ds, 0xA262, (uint16_t)(0x91D)); /* mov word ds:[0xA262], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA260, (uint16_t)(0x1735)); /* mov word ds:[0xA260], 0x1735 */
//     mem_write16(cpu, cpu->ds, 0xA2B4, (uint16_t)(0x91D)); /* mov word ds:[0xA2B4], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2B2, (uint16_t)(0x18BF)); /* mov word ds:[0xA2B2], 0x18BF */
//     mem_write16(cpu, cpu->ds, 0xA2B0, (uint16_t)(0x91D)); /* mov word ds:[0xA2B0], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2AE, (uint16_t)(0x1A18)); /* mov word ds:[0xA2AE], 0x1A18 */
//     mem_write16(cpu, cpu->ds, 0xA2A4, (uint16_t)(0x91D)); /* mov word ds:[0xA2A4], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA2A2, (uint16_t)(0x1037)); /* mov word ds:[0xA2A2], 0x1037 */
//     mem_write16(cpu, cpu->ds, 0xA2A8, (uint16_t)(0xF0B)); /* mov word ds:[0xA2A8], 0xF0B */
//     mem_write16(cpu, cpu->ds, 0xA2A6, (uint16_t)(0x9)); /* mov word ds:[0xA2A6], 0x9 */
//     mem_write16(cpu, cpu->ds, 0xA298, (uint16_t)(0x91D)); /* mov word ds:[0xA298], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA296, (uint16_t)(0xFF5)); /* mov word ds:[0xA296], 0xFF5 */
//     mem_write16(cpu, cpu->ds, 0xA294, (uint16_t)(0x91D)); /* mov word ds:[0xA294], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA292, (uint16_t)(0x1391)); /* mov word ds:[0xA292], 0x1391 */
//     mem_write16(cpu, cpu->ds, 0xA29C, (uint16_t)(0x91D)); /* mov word ds:[0xA29C], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA29A, (uint16_t)(0x1478)); /* mov word ds:[0xA29A], 0x1478 */
//     mem_write16(cpu, cpu->ds, 0xA25A, (uint16_t)(0x91D)); /* mov word ds:[0xA25A], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA258, (uint16_t)(0x11A9)); /* mov word ds:[0xA258], 0x11A9 */
//     mem_write16(cpu, cpu->ds, 0xA256, (uint16_t)(0x91D)); /* mov word ds:[0xA256], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA254, (uint16_t)(0x12F0)); /* mov word ds:[0xA254], 0x12F0 */
//     mem_write16(cpu, cpu->ds, 0xA290, (uint16_t)(0x91D)); /* mov word ds:[0xA290], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA28E, (uint16_t)(0x1B6B)); /* mov word ds:[0xA28E], 0x1B6B */
//     mem_write16(cpu, cpu->ds, 0xA28C, (uint16_t)(0x91D)); /* mov word ds:[0xA28C], 0x91D */
//     mem_write16(cpu, cpu->ds, 0xA28A, (uint16_t)(0x117C)); /* mov word ds:[0xA28A], 0x117C */
//     cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F4E8(cpu);                           /* call 0x04B5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA27E, (uint16_t)(0x0)); /* mov word ds:[0xA27E], 0x0 */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_W);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA2AE; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AE] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->dx = (uint16_t)(0xF7E8);            /* mov dx, 0xF7E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA274, (uint16_t)(cpu->dx)); /* mov word ds:[0xA274], dx */
//     mem_write16(cpu, cpu->ds, 0xA272, (uint16_t)(cpu->ax)); /* mov word ds:[0xA272], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA0C1, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0C1], dx */
//     mem_write16(cpu, cpu->ds, 0xA0BF, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0BF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x3E8);             /* mov dx, 0x3E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA266, (uint16_t)(cpu->dx)); /* mov word ds:[0xA266], dx */
//     mem_write16(cpu, cpu->ds, 0xA264, (uint16_t)(cpu->ax)); /* mov word ds:[0xA264], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x4290, (uint16_t)(cpu->dx)); /* mov word ds:[0x4290], dx */
//     mem_write16(cpu, cpu->ds, 0x428E, (uint16_t)(cpu->ax)); /* mov word ds:[0x428E], ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(WORLD_W);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA2AE; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AE] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0D88); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0F033_000496:;
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0881A(cpu);                           /* call 0862:01FA */
//     mem_write8(cpu, cpu->ds, 0x3DE6, (uint8_t)(0x1)); /* mov byte ds:[0x3DE6], 0x1 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10C86(cpu);                           /* call 10AE:01A6 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13CA7(cpu);                           /* call 13C5:0057 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_28FF0(cpu);                           /* call 28FF:0000 */
//     mem_write8(cpu, cpu->ds, 0x429B, (uint8_t)(0x1)); /* mov byte ds:[0x429B], 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_picture_slot(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0F033");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(bp16(cpu, ARG_SLOT)); /* mov si, word ss:[bp+0xC] */
    stack_check(cpu, SEG_0D88);
    /* load_picture(name, 0:0, keep-width 0, palette flag, index) */
    push16(cpu, bp16(cpu, ARG_INDEX)); /* push word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PALETTE_SLOT)); /* mov al, byte ds:[0x3FAF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    /* palette flag: 1 when byte ds:[0x3FAF] equals the slot argument, else 0 */
    if (cc_e(cpu)) {
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    } else {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    }
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, bp16(cpu, ARG_NAME_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF)); /* push word ss:[bp+0x6] */
#ifdef DINO_DYNAMIC_VGA
    wide_wings_set_load_slot((int)cpu->si);
#endif
    far_call(cpu, SEG_0D88, fn_0E7F5); /* push cs / call near 0xF7C2 */
#ifdef DINO_DYNAMIC_VGA
    wide_wings_set_load_slot(-1);
#endif
    pop_args(cpu, 0xE); /* add sp, 0xE */
    /* stride 640, then blit the 320x200 picture into window 2 at x = slot * 320 */
    cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_0B099); /* call 091D:1EC9 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(PIC_W)   ;             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(PIC_W)   ;             /* mov dx, 0x140 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, WORK_BUF_SEG)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, WORK_BUF_OFF)); /* push word ds:[0xA240] */
    far_call(cpu, SEG_0D88, fn_0FB30); /* call 0F0B:0A80 */
    pop_args(cpu, 0x12); /* add sp, 0x12 */
    /* back to stride 320 and show the result */
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_0B099); /* call 091D:1EC9 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    far_call(cpu, SEG_0D88, fn_0C2EF); /* call 0B29:105F */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0F033(CPU *cpu) { load_picture_slot(cpu); }
