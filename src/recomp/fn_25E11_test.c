/*
 * Fidelity test for fn_25E11 (bank_loan_buttons).
 * Stubs fn_031FF (stack check) with a recording stub; bank_credit_offer
 * (fn_25852), format_money (fn_21D62), get_string (fn_195ED), sprintf
 * (fn_05BE8), the message box (fn_13336) and draw_bank_figures (fn_2597F)
 * are recording stubs.
 * The event is 1, 2, 3 or random; the id is 2, 0x64, 0x65 or random.
 * bank_credit_offer's scripted DX:AX is 0 in a quarter of the cases (credit
 * limit), small or random otherwise. vars[0], the loan and committed cash
 * are swept through values around each other (below, equal, above), with
 * negatives, so every min / compare branch is taken.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void bank_loan_buttons(CPU *cpu);

FID_NEAR_STUB(fn_2597F, 0x2597F)
FID_FAR_STUB(fn_21D62, 0x21D62)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_13336, 0x13336)

static int zero_offer;
/* fn_25852 bank_credit_offer: near; returns the offer in DX:AX. */
void fn_25852(CPU *cpu)
{
    fid_stub(cpu, 0x25852, 0);
    if (zero_offer) {
        cpu->ax = 0;
        cpu->dx = 0;
    } else if (cpu->ax & 1) {              /* half of the scripted results */
        cpu->dx = 0;                         /* small offer, high word 0 */
    }
}

static void fn_25E11_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25E11");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xD0)); /* sub sp, 0xD0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25E11_00001A;   /* ja 0x001A */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25E11_00001A:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    if (cc_e(cpu)) goto L_fn_25E11_000022;   /* je 0x0022 */
    goto L_fn_25E11_0001A7;                  /* jmp 0x01A7 */
L_fn_25E11_000022:;
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_25E11_00003F;   /* je 0x003F */
    flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
    if (cc_e(cpu)) goto L_fn_25E11_000048;   /* je 0x0048 */
    flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
    if (cc_ne(cpu)) goto L_fn_25E11_00003C;  /* jne 0x003C */
    goto L_fn_25E11_0000D6;                  /* jmp 0x00D6 */
L_fn_25E11_00003C:;
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
L_fn_25E11_00003F:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
L_fn_25E11_000048:;
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_25852(cpu);                           /* call 0xFA41 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_25E11_0000B2;   /* je 0x00B2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* add word ds:[0xBFBB], dx */
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* adc word ds:[0xBFBD], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_21D62(cpu);                           /* call 202C:1AA2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x83);              /* mov ax, 0x83 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* add word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* adc word ds:[0x5C3C], ax */
    goto L_fn_25E11_0000CF;                  /* jmp 0x00CF */
L_fn_25E11_0000B2:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x84);              /* mov ax, 0x84 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_25E11_0000CF:;
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2597F(cpu);                           /* call 0xFB6E */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
L_fn_25E11_0000D6:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
    if (cc_g(cpu)) goto L_fn_25E11_0000FC;   /* jg 0x00FC */
    if (cc_l(cpu)) goto L_fn_25E11_0000EF;   /* jl 0x00EF */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
    if (cc_ae(cpu)) goto L_fn_25E11_0000FC;  /* jae 0x00FC */
L_fn_25E11_0000EF:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    goto L_fn_25E11_000103;                  /* jmp 0x0103 */
L_fn_25E11_0000FC:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
L_fn_25E11_000103:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_g(cpu)) goto L_fn_25E11_000148;   /* jg 0x0148 */
    if (cc_ne(cpu)) goto L_fn_25E11_00011C;  /* jne 0x011C */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
    if (cc_a(cpu)) goto L_fn_25E11_000148;   /* ja 0x0148 */
L_fn_25E11_00011C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_25E11_000189;                  /* jmp 0x0189 */
L_fn_25E11_000148:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_21D62(cpu);                           /* call 202C:1AA2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x85);              /* mov ax, 0x85 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_25E11_000189:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* sub word ds:[0xBFBB], dx */
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* sbb word ds:[0xBFBD], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2597F(cpu);                           /* call 0xFB6E */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
L_fn_25E11_0001A7:;
    flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
    if (cc_ne(cpu)) goto L_fn_25E11_0001BE;  /* jne 0x01BE */
    flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
    if (cc_e(cpu)) goto L_fn_25E11_0001B6;   /* je 0x01B6 */
    flags_cmp16(cpu, cpu->si, 0x65);         /* cmp si, 0x65 */
    if (cc_ne(cpu)) goto L_fn_25E11_0001C9;  /* jne 0x01C9 */
L_fn_25E11_0001B6:;
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->si)); /* mov word ds:[0xBA90], si */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
    goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
L_fn_25E11_0001BE:;
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ne(cpu)) goto L_fn_25E11_0001C9;  /* jne 0x01C9 */
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
L_fn_25E11_0001C9:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static uint32_t small(void)
{
    return (uint32_t)(int32_t)((int)(fid_rand() % 9) - 2) * 2500u;
}

int main(void)
{
    fid_init(0x25E11001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t vseg = 0x3000, voff = (uint16_t)(0x0100 + (fid_rand() % 0x40));
        fid_poke16(c.ds, 0xBFC7, voff);
        fid_poke16(c.ds, 0xBFC9, vseg);
        uint32_t unit, cash, loan;
        switch (i % 4) {
        case 0: unit = 5000; cash = small(); loan = small(); break;
        case 1: unit = small(); cash = small(); loan = small(); break;
        case 2: unit = fid_rand16(); cash = ((uint32_t)fid_rand16() << 16) | fid_rand16(); loan = small(); break;
        default: unit = ((uint32_t)fid_rand16() << 16) | fid_rand16(); cash = fid_rand16(); loan = ((uint32_t)fid_rand16() << 16) | fid_rand16(); break;
        }
        if ((i % 7) == 0) loan = cash < unit ? cash : unit;      /* loan == amount */
        if ((i % 7) == 1) unit = cash;                           /* vars[0] == cash */
        poke32(vseg, voff, unit);
        poke32(c.ds, 0x5C3A, cash);
        poke32(c.ds, 0xBFBB, loan);
        zero_offer = (i % 4) == 0;
        uint16_t id, ev;
        switch (i % 5) {
        case 0: id = 2; break;
        case 1: id = 0x64; break;
        case 2: id = 0x65; break;
        case 3: id = (i & 8) ? 0x64 : 0x65; break;
        default: id = fid_rand16(); break;
        }
        switch ((i / 5) % 5) {
        case 0: case 1: ev = 3; break;
        case 2: ev = 1; break;
        case 3: ev = 2; break;
        default: ev = fid_rand16(); break;
        }
        uint16_t args[2] = { id, ev };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x234B, ret_ip);
        fid_run(fn_25E11_lifted, bank_loan_buttons, &c);
    }
    fid_done("fn_25E11");
    return 0;
}
