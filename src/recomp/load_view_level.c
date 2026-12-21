/*
 * load_view_level.c - cleaned body of fn_0D885 (linear 0x0D885).
 *
 * Far, entry 0D88:0005. Argument: far pointer to a file name,
 * ss:[bp+6]:[bp+8]. BP, SI, DI saved; 0x86 bytes of locals: message
 * buffer [bp-0x86], 4-byte tag [bp-0xA], [bp-0xE], byte [bp-6], file
 * handle [bp-4]:[bp-2]. Stack check. 13 callers (run_game_state_machine,
 * start_period_view, start_park_screen, ...); the result is a level index.
 *
 * Loads a view level (font / shape entries and object records) from the
 * file and makes it current:
 *   - if the level count ds:[0x3F60] == 0xE: fatal_exit(ds:0x3FB0) ("Act
 *     overload");
 *   - fn_2F0C3(); if count != 0 and previous state ds:[0x3C5A] != 0:
 *     draw_centred_image3 (fn_0C4EE);
 *   - handle = open_file(name, ds:0x3FBD); NULL -> format message, fatal;
 *   - read 4 tag bytes into [bp-0xA]; short -> fatal;
 *   - [bp-6] = 0; read 1 word into ds:0xA222[count];
 *   - if fn_05E49([bp-0xA], ds:0x400F) == 0: read 4 bytes into [bp-0xE];
 *   - read 1 word into ds:0xA1E6[count]; read 1 word into ds:0xA1C8[count];
 *   - ds:0xA204[count] = ds:[0xA16C]; if ds:[0xA0E2] == 0xFFFF:
 *     ds:[0xA0E2] = that; ds:[0xA0E0] = ds:[0xA0E2] + ds:0xA222[count] - 1;
 *     ds:[0xA16C] = max(ds:[0xA0E0] + 1, ds:[0xA16C]); ds:0xA16E[count] = 0;
 *   - tag == ds:0x4072 or tag == ds:0x4077 (fn_05E49 == 0): fn_0DD23(handle,
 *     name); else fn_05F65([bp-0xA], ds:0x407C, 3) == 0: fn_0E4CB(handle);
 *     else fatal;
 *   - close_file(handle);
 *   - for SI = ds:0xA1AA[count] .. ds:0xA18C[count] (signed):
 *     reset_object_record(SI);
 *   - count++; select_view_level(count - 1) (near); ds:[0xA0E2] = 0xFFFF.
 * Returns AX = count - 1.
 *
 * The name load_view_level is inferred from behavior. fn_0D885 is a
 * one-line shim.
 *
 * src/recomp/fn_0D885_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_NAME_OFF   0x6
#define ARG_NAME_SEG   0x8
#define LOCAL_MSG      (-0x86)
#define LOCAL_TAG      (-0xA)
#define LOCAL_EXTRA    (-0xE)
#define LOCAL_FLAG     (-0x6)
#define LOCAL_FH_OFF   (-0x4)
#define LOCAL_FH_SEG   (-0x2)
#define LEVEL_COUNT    0x3F60
#define PREV_STATE     0x3C5A
#define ENTRY_COUNT    0xA16C
#define SAVED_ENTRY    0xA0E2
#define ENTRY_LAST     0xA0E0
#define LVL_A222       0xA222
#define LVL_A1E6       0xA1E6
#define LVL_A1C8       0xA1C8
#define LVL_A204       0xA204   /* written as [bx-0x5DFC] */
#define LVL_A16E       0xA16E   /* written as [bx-0x5E92] */
#define LVL_A1AA       0xA1AA   /* read as [bx-0x5E56] */
#define LVL_A18C       0xA18C   /* read as [bx-0x5E74] */
#define MAX_LEVELS     0xE
#define MSG_OVERLOAD   0x3FB0
#define MODE_OPEN      0x3FBD
#define MSG_OPEN       0x3FC0
#define MSG_TAG        0x3FD5
#define MSG_EXTRA      0x4014
#define MSG_A222       0x3FEF
#define MSG_A1E6       0x4033
#define MSG_A1C8       0x4053
#define TAG_A          0x400F
#define TAG_B          0x4072
#define TAG_C          0x4077
#define TAG_D          0x407C
#define MSG_BAD_TAG    0x4080

/* lea ax, [bp+off] */
#define LEA_LOCAL(off) (cpu->ax = (uint16_t)(cpu->bp + (off)))
/* BX = level count * 2 */
#define LEVEL_BX() do { \
    cpu->bx = mem_read16(cpu, cpu->ds, LEVEL_COUNT); \
    cpu->bx = shl16(cpu, cpu->bx, 0x1); \
} while (0)

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0D885(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0D885");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x86)); /* sub sp, 0x86 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D885_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D885_000014:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 0xE); /* cmp word ds:[0x3F60], 0xE */
//     if (cc_ne(cpu)) goto L_fn_0D885_000028;  /* jne 0x0028 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FB0);            /* mov ax, 0x3FB0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_000028:;
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F0C3(cpu);                           /* call 2EE1:02B3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 0x0); /* cmp word ds:[0x3F60], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0D885_000040;   /* je 0x0040 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0D885_000040;   /* je 0x0040 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C4EE(cpu);                           /* call 0B29:125E */
// L_fn_0D885_000040:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FBD);            /* mov ax, 0x3FBD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_0D885_000085;  /* jne 0x0085 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FC0);            /* mov ax, 0x3FC0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_000085:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0x4);          /* cmp di, 0x4 */
//     if (cc_ae(cpu)) goto L_fn_0D885_0000CE;  /* jae 0x00CE */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FD5);            /* mov ax, 0x3FD5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_0000CE:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x6], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA222)); /* add ax, 0xA222 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ae(cpu)) goto L_fn_0D885_000120;  /* jae 0x0120 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FEF);            /* mov ax, 0x3FEF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_000120:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x400F);            /* mov ax, 0x400F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D885_00017F;  /* jne 0x017F */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0x4);          /* cmp di, 0x4 */
//     if (cc_ae(cpu)) goto L_fn_0D885_00017F;  /* jae 0x017F */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4014);            /* mov ax, 0x4014 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_00017F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA1E6)); /* add ax, 0xA1E6 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ae(cpu)) goto L_fn_0D885_0001CD;  /* jae 0x01CD */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4033);            /* mov ax, 0x4033 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_0001CD:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA1C8)); /* add ax, 0xA1C8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ae(cpu)) goto L_fn_0D885_00021B;  /* jae 0x021B */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4053);            /* mov ax, 0x4053 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_00021B:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5DFC], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA0E2), 0xFFFF); /* cmp word ds:[0xA0E2], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0D885_00023C;  /* jne 0x023C */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
//     mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
// L_fn_0D885_00023C:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov ax, word ds:[0xA0E2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DDE)))); /* add ax, word ds:[bx+-0x5DDE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xA0E0, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E0], ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16C)); /* cmp ax, word ds:[0xA16C] */
//     if (cc_ge(cpu)) goto L_fn_0D885_000259;  /* jge 0x0259 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
//     goto L_fn_0D885_00025D;                  /* jmp 0x025D */
// L_fn_0D885_000259:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E0)); /* mov ax, word ds:[0xA0E0] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
// L_fn_0D885_00025D:;
//     mem_write16(cpu, cpu->ds, 0xA16C, (uint16_t)(cpu->ax)); /* mov word ds:[0xA16C], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E92], 0x0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4072);            /* mov ax, 0x4072 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D885_000299;  /* jne 0x0299 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DD23(cpu);                           /* call 0x049E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_0D885_00031B;                  /* jmp 0x031B */
// L_fn_0D885_000299:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4077);            /* mov ax, 0x4077 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D885_0002C5;  /* jne 0x02C5 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DD23(cpu);                           /* call 0x049E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_0D885_00031B;                  /* jmp 0x031B */
// L_fn_0D885_0002C5:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x407C);            /* mov ax, 0x407C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05F65(cpu);                           /* call 0000:5F65 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D885_0002EF;  /* jne 0x02EF */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E4CB(cpu);                           /* call 0x0C46 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_0D885_00031B;                  /* jmp 0x031B */
// L_fn_0D885_0002EF:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4080);            /* mov ax, 0x4080 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0D885_00031B:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov si, word ds:[bx+-0x5E56] */
//     goto L_fn_0D885_00033F;                  /* jmp 0x033F */
// L_fn_0D885_000335:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19878(cpu);                           /* call 1984:0038 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0D885_00033F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74)), cpu->si); /* cmp word ds:[bx+-0x5E74], si */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_0D885_000335;  /* jge 0x0335 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3F60] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DBF1(cpu);                           /* call 0x036C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(0xFFFF)); /* mov word ds:[0xA0E2], 0xFFFF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
/* sprintf-like fn_05BE8(ss:[bp-0x86], ds:msg, name) then fatal_exit. */
static void fatal_name(CPU *cpu, uint16_t msg)
{
    push16(cpu, bp16(cpu, ARG_NAME_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));    /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = msg;                           /* mov ax, msg */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    LEA_LOCAL(LOCAL_MSG);                    /* lea ax, [bp-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_05BE8);       /* call 0000:5BE8 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    LEA_LOCAL(LOCAL_MSG);                    /* lea ax, [bp-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_0F4FE);       /* call fatal_exit */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
}

/* read_file(dest, size, 1, handle) */
static void read_level_field(CPU *cpu, uint16_t dest_seg, uint16_t dest_off, uint16_t size)
{
    push16(cpu, bp16(cpu, LOCAL_FH_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FH_OFF));    /* push word ss:[bp-0x4] */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = size;                          /* mov ax, size */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, dest_seg);                   /* push dest seg */
    push16(cpu, dest_off);                   /* push dest off */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    cpu->di = cpu->ax;                       /* mov di, ax */
}

/* fn_05E49(ss:[bp-0xA], ds:tag): compare the tag. */
static void compare_tag(CPU *cpu, uint16_t tag)
{
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = tag;                           /* mov ax, tag */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    LEA_LOCAL(LOCAL_TAG);                    /* lea ax, [bp-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_05E49);       /* call 0000:5E49 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    flags_logic16(cpu, cpu->ax);             /* or ax, ax */
}

/* fn_0DD23(handle, name) (near call with CS pushed) */
static void load_level_data(CPU *cpu)
{
    push16(cpu, bp16(cpu, ARG_NAME_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));    /* push word ss:[bp+0x6] */
    push16(cpu, bp16(cpu, LOCAL_FH_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FH_OFF));    /* push word ss:[bp-0x4] */
    push16(cpu, SEG_0D88);                   /* push cs */
    near_call(cpu, fn_0DD23);                /* call 0x049E */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
}

void load_view_level(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0D885");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x86); /* sub sp, 0x86 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0D88);

    /* At most 0xE levels */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LEVEL_COUNT), MAX_LEVELS); /* cmp word ds:[0x3F60], 0xE */
    if (cc_e(cpu)) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = MSG_OVERLOAD;              /* mov ax, 0x3FB0 */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_0F4FE);   /* call fatal_exit */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
    }
    far_call(cpu, SEG_0D88, fn_2F0C3);       /* call 2EE1:02B3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LEVEL_COUNT), 0x0); /* cmp word ds:[0x3F60], 0x0 */
    if (cc_ne(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PREV_STATE), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
        if (cc_ne(cpu))
            far_call(cpu, SEG_0D88, fn_0C4EE); /* call draw_centred_image3 */
    }

    /* Open the level file */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MODE_OPEN;                     /* mov ax, 0x3FBD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, ARG_NAME_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));    /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_0D88, fn_196CF);       /* call open_file */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    set_bp16(cpu, LOCAL_FH_SEG, cpu->dx);    /* mov [bp-0x2], dx */
    set_bp16(cpu, LOCAL_FH_OFF, cpu->ax);    /* mov [bp-0x4], ax */
    cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, LOCAL_FH_SEG)); /* or ax, [bp-0x2] */
    if (cc_e(cpu))
        fatal_name(cpu, MSG_OPEN);

    /* Read the 4-byte tag */
    push16(cpu, bp16(cpu, LOCAL_FH_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FH_OFF));    /* push word ss:[bp-0x4] */
    cpu->ax = 0x4;                           /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    LEA_LOCAL(LOCAL_TAG);                    /* lea ax, [bp-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    cpu->di = cpu->ax;                       /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x4);          /* cmp di, 0x4 */
    if (!cc_ae(cpu))
        fatal_name(cpu, MSG_TAG);
    set_bp8(cpu, LOCAL_FLAG, 0x0);           /* mov byte [bp-0x6], 0x0 */

    /* One word into ds:0xA222[count] */
    LEVEL_BX();
    read_level_field(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A222), 0x2);
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (!cc_ae(cpu))
        fatal_name(cpu, MSG_A222);

    /* Unless the tag is ds:0x400F, read 4 more bytes into [bp-0xE] */
    compare_tag(cpu, TAG_A);
    if (cc_e(cpu)) {
        push16(cpu, bp16(cpu, LOCAL_FH_SEG)); /* push word ss:[bp-0x2] */
        push16(cpu, bp16(cpu, LOCAL_FH_OFF)); /* push word ss:[bp-0x4] */
        cpu->ax = 0x1;                       /* mov ax, 0x1 */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->ax = 0x4;                       /* mov ax, 0x4 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        LEA_LOCAL(LOCAL_EXTRA);              /* lea ax, [bp-0xE] */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_19767);   /* call read_file */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */
        cpu->di = cpu->ax;                   /* mov di, ax */
        flags_cmp16(cpu, cpu->di, 0x4);      /* cmp di, 0x4 */
        if (!cc_ae(cpu))
            fatal_name(cpu, MSG_EXTRA);
    }

    /* One word into ds:0xA1E6[count] and ds:0xA1C8[count] */
    LEVEL_BX();
    read_level_field(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A1E6), 0x2);
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (!cc_ae(cpu))
        fatal_name(cpu, MSG_A1E6);
    LEVEL_BX();
    read_level_field(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A1C8), 0x2);
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (!cc_ae(cpu))
        fatal_name(cpu, MSG_A1C8);

    /* Entry range of this level */
    LEVEL_BX();
    cpu->ax = mem_read16(cpu, cpu->ds, ENTRY_COUNT); /* mov ax, word ds:[0xA16C] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A204), cpu->ax); /* mov [bx-0x5DFC], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SAVED_ENTRY), 0xFFFF); /* cmp word ds:[0xA0E2], 0xFFFF */
    if (cc_e(cpu)) {
        LEVEL_BX();
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A204)); /* mov ax, [bx-0x5DFC] */
        mem_write16(cpu, cpu->ds, SAVED_ENTRY, cpu->ax); /* mov ds:[0xA0E2], ax */
    }
    LEVEL_BX();
    cpu->ax = mem_read16(cpu, cpu->ds, SAVED_ENTRY); /* mov ax, word ds:[0xA0E2] */
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A222))); /* add ax, [bx-0x5DDE] */
    cpu->ax = dec16(cpu, cpu->ax);            /* dec ax */
    mem_write16(cpu, cpu->ds, ENTRY_LAST, cpu->ax); /* mov ds:[0xA0E0], ax */
    cpu->ax = inc16(cpu, cpu->ax);            /* inc ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ENTRY_COUNT)); /* cmp ax, word ds:[0xA16C] */
    if (cc_l(cpu))
        cpu->ax = mem_read16(cpu, cpu->ds, ENTRY_COUNT); /* mov ax, word ds:[0xA16C] */
    else
        cpu->ax = inc16(cpu, mem_read16(cpu, cpu->ds, ENTRY_LAST)); /* mov ax, ds:[0xA0E0]; inc ax */
    mem_write16(cpu, cpu->ds, ENTRY_COUNT, cpu->ax); /* mov ds:[0xA16C], ax */
    LEVEL_BX();
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A16E), 0x0); /* mov word [bx-0x5E92], 0x0 */

    /* Load the level data according to the tag */
    compare_tag(cpu, TAG_B);
    if (cc_e(cpu)) {
        load_level_data(cpu);
    } else {
        compare_tag(cpu, TAG_C);
        if (cc_e(cpu)) {
            load_level_data(cpu);
        } else {
            cpu->ax = 0x3;                   /* mov ax, 0x3 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = TAG_D;                 /* mov ax, 0x407C */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ss);            /* push ss */
            LEA_LOCAL(LOCAL_TAG);            /* lea ax, [bp-0xA] */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_0D88, fn_05F65); /* call 0000:5F65 */
            pop_args(cpu, 0xA);              /* add sp, 0xA */
            flags_logic16(cpu, cpu->ax);     /* or ax, ax */
            if (cc_e(cpu)) {
                push16(cpu, bp16(cpu, LOCAL_FH_SEG)); /* push word ss:[bp-0x2] */
                push16(cpu, bp16(cpu, LOCAL_FH_OFF)); /* push word ss:[bp-0x4] */
                push16(cpu, SEG_0D88);       /* push cs */
                near_call(cpu, fn_0E4CB);    /* call 0x0C46 */
                pop_args(cpu, 0x4);          /* add sp, 0x4 */
            } else {
                push16(cpu, bp16(cpu, ARG_NAME_SEG)); /* push word ss:[bp+0x8] */
                push16(cpu, bp16(cpu, ARG_NAME_OFF)); /* push word ss:[bp+0x6] */
                push16(cpu, cpu->ss);        /* push ss */
                LEA_LOCAL(LOCAL_TAG);        /* lea ax, [bp-0xA] */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ds);        /* push ds */
                cpu->ax = MSG_BAD_TAG;       /* mov ax, 0x4080 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ss);        /* push ss */
                LEA_LOCAL(LOCAL_MSG);        /* lea ax, [bp-0x86] */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_0D88, fn_05BE8); /* call 0000:5BE8 */
                pop_args(cpu, 0x10);         /* add sp, 0x10 */
                push16(cpu, cpu->ss);        /* push ss */
                LEA_LOCAL(LOCAL_MSG);        /* lea ax, [bp-0x86] */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_0D88, fn_0F4FE); /* call fatal_exit */
                pop_args(cpu, 0x4);          /* add sp, 0x4 */
            }
        }
    }

    /* Close the file and reset the level's object records */
    push16(cpu, bp16(cpu, LOCAL_FH_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FH_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_1972E);       /* call close_file */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    LEVEL_BX();
    cpu->si = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A1AA)); /* mov si, [bx-0x5E56] */
    for (;;) {
        LEVEL_BX();
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_A18C)), cpu->si); /* cmp [bx-0x5E74], si */
        RECOMP_TICK(cpu);
        if (!cc_ge(cpu))
            break;
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_0D88, fn_19878);   /* call reset_object_record */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
    mem_write16(cpu, cpu->ds, LEVEL_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, LEVEL_COUNT))); /* inc word ds:[0x3F60] */
    cpu->ax = mem_read16(cpu, cpu->ds, LEVEL_COUNT); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax);            /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88);                   /* push cs */
    near_call(cpu, fn_0DBF1);                /* call select_view_level */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, SAVED_ENTRY, 0xFFFF); /* mov word ds:[0xA0E2], 0xFFFF */
    cpu->ax = mem_read16(cpu, cpu->ds, LEVEL_COUNT); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax);            /* dec ax */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0D885(CPU *cpu) { load_view_level(cpu); }
