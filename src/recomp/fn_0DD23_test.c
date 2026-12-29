/*
 * Fidelity test for load_level_entries (fn_0DD23).
 * Far function (reached by near calls), arguments file handle and file
 * name. Entry range ds:[0xA0E2]..ds:[0xA0E0] spans 0..4 entries (start
 * 0..3), level count ds:[0x3F60] is 0..3, object count ds:[0x580C] 0..6.
 * The offscreen buffer is 3000:1000. The buffered reader stub
 * (fn_083BA) returns a remaining count in DX:AX: 0, below 0x10, 0x10,
 * a value around the data size, or a large value, so every refill
 * decision is taken both ways, including the high-word paths. The copy
 * stub (fn_04FB8) copies the requested bytes (bounded) from source to
 * destination; the move stub (fn_05071) does the same. The header at
 * ds:0xA15C gets small lengths ds:[0xA168], ds:[0xA16A] (0..0x30).
 * alloc_handle returns a handle; lock_handle returns 4000:0100 plus a
 * small offset, and fills the block with length-prefixed records for
 * the object-record loop. unlock_handle is recorded. fn_05BE8 is
 * recorded. Stubs sometimes change ds:[0xA0E0], ds:[0xA168], the level
 * words and ds:[0x580C], which are re-read after the calls. Byte
 * ds:[0x3C4A] is 2 on a third of the cases. The level's object byte
 * count ds:0xA1C8[count] is 0 on a quarter of the cases. The record
 * count ds:0xA1E6[count] is 0..3. ds:[0x3DE4] is 0xFFFF or above SP.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void load_level_entries(CPU *cpu);

static void copy_bytes(CPU *cpu, uint16_t doff, uint16_t dseg, uint16_t soff, uint16_t sseg, uint16_t n)
{
    if (n > 0x200) n = 0x200;
    for (uint16_t k = 0; k < n; k++)
        mem_write8(cpu, dseg, (uint16_t)(doff + k), mem_read8(cpu, sseg, (uint16_t)(soff + k)));
}

/* args: dst off, dst seg, src off, src seg, count */
void fn_04FB8(CPU *cpu)
{
    uint16_t a[5];
    for (int k = 0; k < 5; k++)
        a[k] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k));
    fid_stub(cpu, 0x04FB8, 1);
    copy_bytes(cpu, a[0], a[1], a[2], a[3], a[4]);
}

void fn_05071(CPU *cpu)
{
    uint16_t a[5];
    for (int k = 0; k < 5; k++)
        a[k] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k));
    fid_stub(cpu, 0x05071, 1);
    copy_bytes(cpu, a[0], a[1], a[2], a[3], a[4]);
}

void fn_05BE8(CPU *cpu) { fid_stub(cpu, 0x05BE8, 1); }

void fn_083BA(CPU *cpu)
{
    fid_stub(cpu, 0x083BA, 1);
    uint32_t r = fid_input();
    static const uint16_t rem[] = { 0x0000, 0x0005, 0x000F, 0x0010, 0x0011, 0x0020, 0x0040, 0x0100 };
    uint16_t lo = rem[r % 8];
    uint16_t hi = (r % 16 == 1) ? 0x0001 : 0x0000;
    if (r % 32 == 3) hi = 0xFFFF;
    cpu->ax = lo;
    cpu->dx = hi;
    if (r % 7 == 0)
        mem_write16(cpu, cpu->ds, 0xA0E0, (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2) + (r >> 8) % 3));
}

void fn_2EF2B(CPU *cpu)
{
    fid_stub(cpu, 0x2EF2B, 1);
    uint32_t r = fid_input();
    cpu->ax = (uint16_t)(0x0200 + (r % 8) * 4);
    cpu->dx = 0x5000;
    if (r % 6 == 0)
        mem_write16(cpu, cpu->ds, 0xA168, (uint16_t)(r >> 8) % 0x20);
}

void fn_2F498(CPU *cpu)
{
    fid_stub(cpu, 0x2F498, 1);
    uint32_t r = fid_input();
    cpu->ax = (uint16_t)(0x0100 + (r % 4) * 0x40);
    cpu->dx = 0x4000;
    /* length-prefixed records for the object loop */
    for (int k = 0; k < 8; k++) {
        uint16_t p = (uint16_t)(cpu->ax + k * 6);
        mem_write8(cpu, cpu->dx, p, 4);
        mem_write8(cpu, cpu->dx, (uint16_t)(p + 1), 0);
    }
    if (r % 9 == 0)
        mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)((r >> 8) % 6));
}

void fn_2F5A7(CPU *cpu) { fid_stub(cpu, 0x2F5A7, 1); }

static void fn_0DD23_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DD23");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x62)); /* sub sp, 0x62 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0DD23_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0DD23_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_083BA(cpu);                           /* call 07D2:069A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov di, word ds:[0xA0E2] */
    goto L_fn_0DD23_0002F4;                  /* jmp 0x02F4 */
L_fn_0DD23_000051:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_a(cpu)) goto L_fn_0DD23_0000B4;   /* ja 0x00B4 */
    if (cc_b(cpu)) goto L_fn_0DD23_00005F;   /* jb 0x005F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x10); /* cmp word ss:[bp+-0x8], 0x10 */
    if (cc_ae(cpu)) goto L_fn_0DD23_0000B4;  /* jae 0x00B4 */
L_fn_0DD23_00005F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_083BA(cpu);                           /* call 07D2:069A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_0DD23_0000B4:;
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA15C);            /* mov ax, 0xA15C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10))); /* add word ss:[bp+-0x4], 0x10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x10))); /* sub word ss:[bp+-0x8], 0x10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0, 16))); /* sbb word ss:[bp+-0x6], 0x0 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA15C)); /* mov dx, word ds:[0xA15C] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x57C], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA15E)); /* mov dl, byte ds:[0xA15E] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57E), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x57E], dl */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA160)); /* mov dx, word ds:[0xA160] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x57F], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA162)); /* mov dx, word ds:[0xA162] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x581), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x581], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA164)); /* mov dl, byte ds:[0xA164] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x583), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x583], dl */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA166)); /* mov dl, byte ds:[0xA166] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x584), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x584], dl */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov dx, word ds:[0xA168] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58D), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58D], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov dx, word ds:[0xA16A] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58F], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
    if (cc_b(cpu)) goto L_fn_0DD23_0001CD;   /* jb 0x01CD */
    if (cc_a(cpu)) goto L_fn_0DD23_000180;   /* ja 0x0180 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
    if (cc_be(cpu)) goto L_fn_0DD23_0001CD;  /* jbe 0x01CD */
L_fn_0DD23_000180:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add ax, word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_083BA(cpu);                           /* call 07D2:069A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
L_fn_0DD23_0001CD:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x40AA);            /* mov ax, 0x40AA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x62)); /* lea ax, word ss:[bp+-0x62] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x593], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x591], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593))); /* push word ds:[bx+0x593] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* push word ds:[bx+0x591] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x58B], ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x589], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x587), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x587], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x585], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589)), cpu->ax))); /* add word ds:[bx+0x589], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x587))); /* push word ds:[bx+0x587] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585))); /* push word ds:[bx+0x585] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA16A)); /* push word ds:[0xA16A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58B))); /* push word ds:[bx+0x58B] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589))); /* push word ds:[bx+0x589] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov ax, word ds:[0xA16A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0DD23_0002DA;  /* jne 0x02DA */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58F], dx */
L_fn_0DD23_0002DA:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593))); /* push word ds:[bx+0x593] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* push word ds:[bx+0x591] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_0DD23_0002F4:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xA0E0)); /* cmp di, word ds:[0xA0E0] */
    if (cc_g(cpu)) goto L_fn_0DD23_0002FD;   /* jg 0x02FD */
    RECOMP_TICK(cpu);
    goto L_fn_0DD23_000051;                  /* jmp 0x0051 */
L_fn_0DD23_0002FD:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* mov ax, word ds:[bx+-0x5E38] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
    if (cc_b(cpu)) goto L_fn_0DD23_00035C;   /* jb 0x035C */
    if (cc_a(cpu)) goto L_fn_0DD23_000314;   /* ja 0x0314 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
    if (cc_be(cpu)) goto L_fn_0DD23_00035C;  /* jbe 0x035C */
L_fn_0DD23_000314:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_083BA(cpu);                           /* call 07D2:069A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
L_fn_0DD23_00035C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38)), 0x0); /* cmp word ds:[bx+-0x5E38], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0DD23_00036C;  /* jne 0x036C */
    goto L_fn_0DD23_0004AC;                  /* jmp 0x04AC */
L_fn_0DD23_00036C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5E56], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* mov ax, word ds:[bx+-0x5E38] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1A), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5F1A], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1C), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5F1C], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1A))); /* push word ds:[bx+-0x5F1A] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1C))); /* push word ds:[bx+-0x5F1C] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5EDE], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5EE0], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* push word ds:[bx+-0x5E38] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* push word ds:[bx+-0x5EDE] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* push word ds:[bx+-0x5EE0] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* mov ax, word ds:[bx+-0x5EDE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* mov dx, word ds:[bx+-0x5EE0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
    goto L_fn_0DD23_00048C;                  /* jmp 0x048C */
L_fn_0DD23_000417:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), cpu->ax))); /* add word ss:[bp+-0x12], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5706), (uint16_t)(cpu->dx)); /* mov word ds:[si+-0x5706], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5708), (uint16_t)(cpu->bx)); /* mov word ds:[si+-0x5708], bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov dx, word ds:[0x3F60] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566B), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x566B], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x580C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x580C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x5E92] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
L_fn_0DD23_00048C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E1A))); /* mov ax, word ds:[bx+-0x5E1A] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_le(cpu)) goto L_fn_0DD23_00049E;  /* jle 0x049E */
    RECOMP_TICK(cpu);
    goto L_fn_0DD23_000417;                  /* jmp 0x0417 */
L_fn_0DD23_00049E:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5E74], ax */
L_fn_0DD23_0004AC:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0DD23001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[4] = { 0x0300, 0x2000, 0x0320, 0x2000 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t count = (uint16_t)(fid_rand() % 4);
        uint16_t first = (uint16_t)(fid_rand() % 4);
        uint16_t n = (uint16_t)(fid_rand() % 5);
        fid_poke16(c.ds, 0x3F60, count);
        fid_poke16(c.ds, 0xA0E2, first);
        fid_poke16(c.ds, 0xA0E0, (uint16_t)(first + n - 1));
        if (i % 13 == 0) fid_poke16(c.ds, 0xA0E0, (uint16_t)(first - 1)); /* empty range */
        fid_poke16(c.ds, 0xA240, 0x1000);
        fid_poke16(c.ds, 0xA242, 0x3000);
        fid_poke16(c.ds, 0x580C, (uint16_t)(fid_rand() % 7));
        fid_poke16(c.ds, (uint16_t)(0xA1C8 + 2 * count), (i % 4 == 0) ? 0 : (uint16_t)(0x08 + fid_rand() % 0x40));
        fid_poke16(c.ds, (uint16_t)(0xA1E6 + 2 * count), (uint16_t)(fid_rand() % 4));
        fid_poke16(c.ds, 0xA168, (uint16_t)(fid_rand() % 0x30));
        fid_poke16(c.ds, 0xA16A, (uint16_t)(fid_rand() % 0x30));
        fid_poke8(c.ds, 0x3C4A, (i % 3 == 0) ? 2 : (uint8_t)(fid_rand() % 5));
        for (int k = 0; k < 0x400; k++)
            fid_poke8(0x3000, (uint16_t)(0x1000 + k), (uint8_t)fid_rand());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x0D88, ret_ip);
        fid_run(fn_0DD23_lifted, load_level_entries, &c);
    }
    fid_done("fn_0DD23");
    return 0;
}
