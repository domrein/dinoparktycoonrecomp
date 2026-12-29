/*
 * Fidelity test for fn_27D79 (draw_centered_text_lines).
 * DS = 0x2000. Frame with two word arguments x ss:[bp+6], y ss:[bp+8];
 * half the cases use the (CS, 0xFFFF) frame of its near callers.
 * ds:[0x6C40] (line count) is -1, 0, 1, 2, 3 or 4 (bounded); ds:[0xBE5E]
 * (wrap width) is random, sometimes smaller than the line widths. The line
 * pointers ds:0xBE70 point into DS.
 * fill_rect_on_page, select_font, font_height, string_pixel_width,
 * draw_string and the stack check fn_031FF are recording stubs. font_height
 * and string_pixel_width return small values (sometimes with bit 15 set, for
 * the signed halving). On odd cases the callees rewrite ds:[0x6C40] (kept
 * <= 4), ds:[0xBE5E] and the line pointers sometimes (re-read in the loop).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

static void maybe_rewrite(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1)) {
        switch (fid_input() % 3) {
        case 0: mem_write16(cpu, 0x2000, 0x6C40, (uint16_t)(fid_input() % 5)); break;
        case 1: mem_write16(cpu, 0x2000, 0xBE5E, (uint16_t)fid_input()); break;
        default: {
            uint16_t k = (uint16_t)(fid_input() % 4);
            mem_write16(cpu, 0x2000, (uint16_t)(0xBE70 + 4 * k), (uint16_t)fid_input());
            break;
        }
        }
    }
}

void fn_0FA1E(CPU *cpu) { fid_stub(cpu, 0x0FA1E, 1); maybe_rewrite(cpu); }
void fn_10F17(CPU *cpu) { fid_stub(cpu, 0x10F17, 1); maybe_rewrite(cpu); }
void fn_1101A(CPU *cpu) { fid_stub(cpu, 0x1101A, 1); maybe_rewrite(cpu); }

static void small_ax(CPU *cpu)
{
    uint32_t r = fid_input();
    cpu->ax = (uint16_t)((r % 0x60) | ((r & 0x10000) ? 0x8000 : 0));
}

void fn_10F4A(CPU *cpu) { fid_stub(cpu, 0x10F4A, 1); small_ax(cpu); maybe_rewrite(cpu); }
void fn_10FD9(CPU *cpu) { fid_stub(cpu, 0x10FD9, 1); small_ax(cpu); maybe_rewrite(cpu); }

void draw_centered_text_lines(CPU *cpu);

static void fn_27D79_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27D79");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27D79_000016;   /* ja 0x0016 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27D79_000016:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE5E)); /* push word ds:[0xBE5E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0x6C40); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0x6C40] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_27D79_0000AC;                  /* jmp 0x00AC */
L_fn_27D79_000058:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE5E)); /* mov ax, word ds:[0xBE5E] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_27D79_0000AC:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x6C40)); /* cmp si, word ds:[0x6C40] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_27D79_000058;   /* jl 0x0058 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (call fn_031FF) or high (no stack check call). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x27D790001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = i & 1;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0x6C40, (uint16_t)((i % 6) - 1));
        fid_poke16(c.ds, 0xBE5E, (i % 3) == 0 ? (uint16_t)(fid_rand16() % 0x40) : fid_rand16());
        for (uint16_t k = 0; k < 4; k++) {
            fid_poke16(c.ds, (uint16_t)(0xBE70 + 4 * k), (uint16_t)(0x3000 + 0x40 * k));
            fid_poke16(c.ds, (uint16_t)(0xBE72 + 4 * k), 0x2000);
        }
        uint16_t args[2];
        args[0] = (i % 4) == 0 ? 0xFFF0 : (uint16_t)(fid_rand16() % 320);
        args[1] = (i % 4) == 1 ? 0x8001 : (uint16_t)(fid_rand16() % 200);
        if (i & 1)
            fid_far_frame(&c, args, 2, 0x27B0, 0xFFFF);
        else
            fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_27D79_lifted, draw_centered_text_lines, &c);
    }
    fid_done("fn_27D79");
    return 0;
}
