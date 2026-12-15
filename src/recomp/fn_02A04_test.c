/*
 * fn_02A04_test.c - fidelity test for the host int86 / int86x in dino_impl.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_02A04_test \
 *          src/recomp/dino_impl.c src/recomp/fn_02A04_test.c
 * No window, no game image, no SDL.
 *
 * lifted_fn_02A35 follows the image at linear 0x2A35. The five-byte stub it
 * writes on the stack (`push bp / int nn / pop bp / retf`) is executed here,
 * and the int calls int_handler. int 25h/26h writes the longer stub, and the
 * handler then pushes the flags word DOS leaves behind. lifted_fn_02A04 is
 * the image at 0x2A04: it fills a local SREGS through fn_01BA2 and calls
 * int86x. fn_0190B and fn_01BA2 are the lifted bodies.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_ints, g_carry, g_cf, g_stub_n, g_bad_op;
static int g_vec;
static uint16_t g_seen_ax, g_seen_es, g_seen_ds;
static uint8_t g_stub[10];

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    fprintf(stderr, "unexpected dispatch %04x:%04x\n", seg, off);
    g_bad_op++;
    return 1;
}

void int_handler(CPU *cpu, int vec)
{
    g_ints++;
    g_vec = vec;
    g_seen_ax = cpu->ax;
    g_seen_es = cpu->es;
    g_seen_ds = cpu->ds;
    cpu->ax = g_cf ? 0x0005 : (uint16_t)(0xA000 | (vec & 0xFF));
    cpu->bx = 0xB001;
    cpu->cx = 0xC002;
    cpu->dx = 0xD003;
    cpu->si = 0x5151;
    cpu->di = 0xD1D1;
    cpu->es = 0x4444;
    cpu->ds = 0x5555;
    cpu->bp = 0xBEEF;                          /* a real int may trash BP */
    cpu->flags = g_cf ? FLAG_CF : 0;
}

/* Carry helper, verbatim from recomp_001.c. ret 2. */
void fn_0190B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0190B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_l(cpu)) goto L_fn_0190B_000020;   /* jl 0x0020 */
    flags_cmp16(cpu, cpu->si, 0x58);         /* cmp si, 0x58 */
    if (cc_le(cpu)) goto L_fn_0190B_000013;  /* jle 0x0013 */
L_fn_0190B_000010:;
    cpu->si = (uint16_t)(0x57);              /* mov si, 0x57 */
L_fn_0190B_000013:;
    mem_write16(cpu, cpu->ds, 0x77EE, (uint16_t)(cpu->si)); /* mov word ds:[0x77EE], si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x77F0))); /* mov al, byte ds:[si+0x77F0] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_0190B_00002D;                  /* jmp 0x002D */
L_fn_0190B_000020:;
    cpu->si = (uint16_t)(flags_sub16(cpu, 0, cpu->si)); /* neg si */
    flags_cmp16(cpu, cpu->si, 0x30);         /* cmp si, 0x30 */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_0190B_000010;   /* jg 0x0010 */
    mem_write16(cpu, cpu->ds, 0x77EE, (uint16_t)(0xFFFF)); /* mov word ds:[0x77EE], 0xFFFF */
L_fn_0190B_00002D:;
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(cpu->si)); /* mov word ds:[0x7F], si */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x4; return;                  /* ret 0x2 */
}

/* segread into the local SREGS. Far, via push cs / near call. */
void fn_01BA2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01BA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(cpu->bx)); /* mov word es:[si], bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[si+0x2], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->si + 0x4), (uint16_t)(cpu->ss)); /* mov word es:[si+0x4], ss */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->si + 0x6), (uint16_t)(cpu->ds)); /* mov word es:[si+0x6], ds */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Execute the stub the image just wrote. int 25h/26h leaves a flags word. */
static void run_stub(CPU *cpu)
{
    uint16_t ip = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2));
    g_stub_n = 10;
    for (int i = 0; i < 10; i++) g_stub[i] = mem_read8(cpu, seg, (uint16_t)(ip + i));
    push16(cpu, cpu->cs);
    push16(cpu, 0x2A94);
    for (int n = 0; n < 16; n++) {
        uint8_t op = mem_read8(cpu, seg, ip);
        if (op == 0x36) { ip++; continue; }             /* ss: */
        if (op == 0x55) { push16(cpu, cpu->bp); ip++; continue; }
        if (op == 0x5D) { cpu->bp = pop16(cpu); ip++; continue; }
        if (op == 0xCD) {
            uint8_t vec = mem_read8(cpu, seg, (uint16_t)(ip + 1));
            ip = (uint16_t)(ip + 2);
            int_handler(cpu, vec);
            if (vec == 0x25 || vec == 0x26) push16(cpu, 0x0202); /* DOS leaves flags */
            continue;
        }
        if (op == 0xCB) { (void)pop16(cpu); (void)pop16(cpu); return; }
        if (op == 0x8F) {
            uint16_t disp = mem_read16(cpu, seg, (uint16_t)(ip + 2));
            mem_write16(cpu, cpu->ss, disp, pop16(cpu));
            ip = (uint16_t)(ip + 4);
            continue;
        }
        fprintf(stderr, "stub op %02x at %04x\n", op, ip);
        g_bad_op++;
        return;
    }
    g_bad_op++;
}

static void lds_si(CPU *cpu, uint16_t at)
{
    uint16_t o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + at));
    uint16_t s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + at + 2));
    cpu->si = o;
    cpu->ds = s;
}

static void lifted_fn_02A35(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02A35");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = (uint16_t)(cpu->sp - 0xE);     /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx = (uint16_t)(cpu->bp - 0xE);     /* lea cx, [bp-0xE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->cx); /* mov [bp-4], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ss); /* mov [bp-2], ss */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), 0x55); /* push bp */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xD), 0xCD); /* int */
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)); /* mov ax, [bp+6] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), cpu->al); /* mov [bp-0xC], al */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), 0xCB5D); /* pop bp / retf */
    flags_cmp8(cpu, cpu->al, 0x25);          /* cmp al, 0x25 */
    if (!cc_b(cpu)) {
        flags_cmp8(cpu, cpu->al, 0x26);      /* cmp al, 0x26 */
        if (!cc_a(cpu)) {
            mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), 0x36);
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), 0x068F);
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 8), cpu->cx);
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6), 0xCB5D);
        }
    }
    lds_si(cpu, 0x10);                       /* lds si, [bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->si)); /* push es */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 6))); /* push ds */
    lds_si(cpu, 8);                          /* lds si, [bp+8] */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si);
    cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2));
    cpu->cx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 4));
    cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 6));
    cpu->di = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 10));
    cpu->si = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 8));
    cpu->ds = pop16(cpu);                    /* pop ds */
    cpu->es = pop16(cpu);                    /* pop es */
    run_stub(cpu);                           /* call far [bp-4] */
    push16(cpu, cpu->flags);                 /* pushf */
    push16(cpu, cpu->flags);                 /* pushf */
    push16(cpu, cpu->si);
    push16(cpu, cpu->ds);
    push16(cpu, cpu->es);
    lds_si(cpu, 0x10);
    mem_write16(cpu, cpu->ds, cpu->si, pop16(cpu)); /* sregs.es */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 6), pop16(cpu)); /* sregs.ds */
    lds_si(cpu, 0xC);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 8), pop16(cpu)); /* out.si */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 14), pop16(cpu)); /* out.flags */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 12), pop16(cpu)); /* out.cflag */
    {
        uint16_t cur = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 12));
        uint16_t r = (uint16_t)(cur & 1);
        flags_logic16(cpu, r);               /* and word [si+12], 1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 12), r);
    }
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 10), cpu->di);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 6), cpu->dx);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 4), cpu->cx);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 2), cpu->bx);
    mem_write16(cpu, cpu->ds, cpu->si, cpu->ax);
    cpu->ds = pop16(cpu);                    /* pop ds */
    if (!cc_e(cpu)) {
        g_carry++;
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, 0xFFFF);                 /* near call return addr */
        fn_0190B(cpu);                       /* call 0x190B */
        cpu->ax = pop16(cpu);                /* pop ax */
    }
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    (void)pop16(cpu);                        /* retf */
    (void)pop16(cpu);
}

static void lifted_fn_02A04(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02A04");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 8);
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, (uint16_t)(cpu->bp - 8));    /* lea ax, [bp-8]; push ax */
    push16(cpu, cpu->cs);                    /* push cs */
    push16(cpu, 0xFFFF);
    fn_01BA2(cpu);                           /* call 0x1BA2 */
    (void)pop16(cpu);                        /* pop cx */
    (void)pop16(cpu);                        /* pop cx */
    push16(cpu, cpu->ss);
    push16(cpu, (uint16_t)(cpu->bp - 8));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)));
    push16(cpu, cpu->cs);
    push16(cpu, 0xFFFF);
    lifted_fn_02A35(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 0xE);     /* add sp, 0xE */
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    (void)pop16(cpu);                        /* retf */
    (void)pop16(cpu);
}

#define DS_SEG   0x3020
#define SS_SEG   0x5000
#define SP_IN    0x8000
#define ENTRY_SI 0x1111
#define ENTRY_DI 0x2222
#define ENTRY_ES 0x3333
#define ENTRY_BP 0x7777
#define IN_OFF   0x400
#define OUT_OFF  0x420
#define SEG_OFFS 0x440

enum { X_OK, X_CF, X_25, I_OK, I_CF, N_MODES };

static long g_cases, g_fail;
static long g_stub_dev, g_es_dev, g_si_dev, g_di_dev, g_bp_dev, g_fl_dev, g_err_dev;
static const char *mode_name[] = { "int86x", "int86x-cf", "int25", "int86", "int86-cf" };

static int mode_vec[] = { 0x21, 0x21, 0x25, 0x33, 0x2F };
static int mode_cf[] = { 0, 1, 0, 0, 1 };
static int mode_x[] = { 1, 1, 1, 0, 0 };

static void put_regs(CPU *c, uint16_t off)
{
    mem_write16(c, DS_SEG, off, 0x0100);
    mem_write16(c, DS_SEG, (uint16_t)(off + 2), 0x0200);
    mem_write16(c, DS_SEG, (uint16_t)(off + 4), 0x0300);
    mem_write16(c, DS_SEG, (uint16_t)(off + 6), 0x0400);
    mem_write16(c, DS_SEG, (uint16_t)(off + 8), 0x0500);
    mem_write16(c, DS_SEG, (uint16_t)(off + 10), 0x0600);
}

static void setup(CPU *c, uint8_t *mem, int mode)
{
    memset(mem, 0, MEM_SIZE);
    memset(c, 0, sizeof *c);
    c->mem = mem;
    c->ds = DS_SEG;
    c->ss = SS_SEG;
    c->es = ENTRY_ES;
    c->cs = SEG_0000;
    c->si = ENTRY_SI;
    c->di = ENTRY_DI;
    c->bp = ENTRY_BP;
    c->sp = SP_IN;
    c->ax = 0x1111;
    int x = mode_x[mode];
    uint16_t in = IN_OFF;
    uint16_t out = (mode == X_OK) ? IN_OFF : OUT_OFF;
    mem_write16(c, SS_SEG, SP_IN, 0x1000);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 2), 0x0693);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 4), (uint16_t)mode_vec[mode]);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 6), in);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 8), DS_SEG);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 10), out);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 12), DS_SEG);
    if (x) {
        mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 14), SEG_OFFS);
        mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 16), DS_SEG);
        mem_write16(c, DS_SEG, SEG_OFFS, 0x6666);          /* es the int should see */
        mem_write16(c, DS_SEG, (uint16_t)(SEG_OFFS + 2), 0x1111);
        mem_write16(c, DS_SEG, (uint16_t)(SEG_OFFS + 4), 0x2222);
        mem_write16(c, DS_SEG, (uint16_t)(SEG_OFFS + 6), 0x7777); /* ds */
    }
    put_regs(c, in);
    if (out != in) {
        for (int i = 0; i < 16; i++) mem_write8(c, DS_SEG, (uint16_t)(out + i), 0xFF);
    }
    mem_write8(c, DS_SEG, 0x77F5, 0x12);     /* errno map for DOS error 5 */
    (void)x;
}

static int words_eq(CPU *a, CPU *b, uint16_t off, int n)
{
    for (int i = 0; i < n; i++) {
        uint16_t o = (uint16_t)(off + i * 2);
        if (mem_read16(a, DS_SEG, o) != mem_read16(b, DS_SEG, o)) return 0;
    }
    return 1;
}

static void expect_out(CPU *c, int mode, const char *who)
{
    uint16_t out = (mode == X_OK) ? IN_OFF : OUT_OFF;
    uint16_t ax = mode_cf[mode] ? 0x0005 : (uint16_t)(0xA000 | mode_vec[mode]);
    uint16_t fl = mode_cf[mode] ? FLAG_CF : 0;
    uint16_t got[8];
    for (int i = 0; i < 8; i++) got[i] = mem_read16(c, DS_SEG, (uint16_t)(out + i * 2));
    if (got[0] != ax || got[1] != 0xB001 || got[2] != 0xC002 || got[3] != 0xD003 ||
        got[4] != 0x5151 || got[5] != 0xD1D1 || got[6] != (fl & 1) || got[7] != fl) {
        fprintf(stderr, "%s %s out %04x %04x %04x %04x %04x %04x %04x %04x\n",
                mode_name[mode], who, got[0], got[1], got[2], got[3], got[4], got[5], got[6], got[7]);
        g_fail++;
    }
}

static void run(int mode)
{
    uint8_t *mi = calloc(1, MEM_SIZE);
    uint8_t *mh = calloc(1, MEM_SIZE);
    CPU li, ho;
    if (!mi || !mh) { fprintf(stderr, "oom\n"); exit(1); }
    setup(&li, mi, mode);
    setup(&ho, mh, mode);
    g_cf = mode_cf[mode];
    g_ints = 0; g_carry = 0; g_stub_n = 0; g_bad_op = 0; g_vec = -1;
    if (mode_x[mode]) lifted_fn_02A35(&li);
    else lifted_fn_02A04(&li);
    int img_ints = g_ints, img_carry = g_carry, img_vec = g_vec, img_bad = g_bad_op;
    uint16_t img_in_ax = g_seen_ax, img_in_es = g_seen_es, img_in_ds = g_seen_ds;
    uint8_t stub[10];
    int stub_n = g_stub_n;
    memcpy(stub, g_stub, 10);

    g_ints = 0; g_carry = 0; g_stub_n = 0; g_bad_op = 0; g_vec = -1;
    if (mode_x[mode]) fn_02A35(&ho);
    else fn_02A04(&ho);
    int host_ints = g_ints, host_carry = g_carry, host_vec = g_vec;

    g_cases++;
    uint16_t want_es = mode_x[mode] ? 0x6666 : ENTRY_ES;
    uint16_t want_ds = mode_x[mode] ? 0x7777 : DS_SEG;
    if (img_bad || img_ints != 1 || img_vec != mode_vec[mode] ||
        img_in_ax != 0x0100 || img_in_es != want_es || img_in_ds != want_ds) {
        fprintf(stderr, "%s: image int %d vec %d ax %04x es %04x ds %04x bad %d\n",
                mode_name[mode], img_ints, img_vec, img_in_ax, img_in_es, img_in_ds, img_bad);
        g_fail++;
    }
    if (host_ints != 1 || host_vec != mode_vec[mode] || host_carry != 0 ||
        g_seen_ax != 0x0100 || g_seen_es != want_es || g_seen_ds != want_ds) {
        fprintf(stderr, "%s: host int %d vec %d carry %d ax %04x es %04x ds %04x\n",
                mode_name[mode], host_ints, host_vec, host_carry, g_seen_ax, g_seen_es, g_seen_ds);
        g_fail++;
    }
    expect_out(&li, mode, "image");
    expect_out(&ho, mode, "host");
    uint16_t out = (mode == X_OK) ? IN_OFF : OUT_OFF;
    if (!words_eq(&li, &ho, out, 8)) {
        fprintf(stderr, "%s: outregs differ\n", mode_name[mode]);
        g_fail++;
    }
    if (mode_x[mode]) {
        if (mem_read16(&li, DS_SEG, SEG_OFFS) != 0x4444 ||
            mem_read16(&li, DS_SEG, (uint16_t)(SEG_OFFS + 6)) != 0x5555 ||
            mem_read16(&ho, DS_SEG, SEG_OFFS) != 0x4444 ||
            mem_read16(&ho, DS_SEG, (uint16_t)(SEG_OFFS + 6)) != 0x5555 ||
            mem_read16(&li, DS_SEG, (uint16_t)(SEG_OFFS + 2)) != 0x1111 ||
            mem_read16(&ho, DS_SEG, (uint16_t)(SEG_OFFS + 2)) != 0x1111) {
            fprintf(stderr, "%s: sregs es/ds/cs\n", mode_name[mode]);
            g_fail++;
        }
    }
    if (li.ax != ho.ax || li.ds != DS_SEG || ho.ds != DS_SEG ||
        li.sp != (uint16_t)(SP_IN + 4) || ho.sp != (uint16_t)(SP_IN + 4)) {
        fprintf(stderr, "%s: ax %04x/%04x ds %04x/%04x sp %04x/%04x\n",
                mode_name[mode], li.ax, ho.ax, li.ds, ho.ds, li.sp, ho.sp);
        g_fail++;
    }
    if (li.si != ENTRY_SI || li.di != ENTRY_DI || li.bp != ENTRY_BP || li.es != 0x4444) {
        fprintf(stderr, "%s: image si %04x di %04x bp %04x es %04x\n",
                mode_name[mode], li.si, li.di, li.bp, li.es);
        g_fail++;
    }
    if (mode == X_25) {
        uint16_t disp = (uint16_t)(stub[6] | (stub[7] << 8));
        /* disp is the stub's own offset, below the entry SP and above the carved locals. */
        if (stub_n != 10 || stub[0] != 0x55 || stub[1] != 0xCD || stub[2] != 0x25 ||
            stub[3] != 0x36 || stub[4] != 0x8F || stub[5] != 0x06 ||
            stub[8] != 0x5D || stub[9] != 0xCB ||
            disp < (uint16_t)(SP_IN - 0x40) || disp >= SP_IN) {
            fprintf(stderr, "%s: long stub %d %02x %02x %02x %02x %02x %02x disp %04x\n",
                    mode_name[mode], stub_n, stub[0], stub[1], stub[2], stub[3], stub[4], stub[5], disp);
            g_fail++;
        }
    } else if (stub_n != 10 || stub[0] != 0x55 || stub[1] != 0xCD ||
               stub[2] != (uint8_t)mode_vec[mode] || stub[3] != 0x5D || stub[4] != 0xCB) {
        fprintf(stderr, "%s: stub %d %02x %02x %02x %02x %02x\n",
                mode_name[mode], stub_n, stub[0], stub[1], stub[2], stub[3], stub[4]);
        g_fail++;
    }
    if (mode_cf[mode]) {
        if (img_carry != 1 || mem_read16(&li, DS_SEG, 0x77EE) != 5 ||
            mem_read16(&li, DS_SEG, 0x7F) != 0x12) {
            fprintf(stderr, "%s: image errno carry %d dos %04x err %04x\n", mode_name[mode],
                    img_carry, mem_read16(&li, DS_SEG, 0x77EE), mem_read16(&li, DS_SEG, 0x7F));
            g_fail++;
        }
        if (mem_read16(&ho, DS_SEG, 0x77EE) != 0 || mem_read16(&ho, DS_SEG, 0x7F) != 0) {
            fprintf(stderr, "%s: host wrote errno\n", mode_name[mode]);
            g_fail++;
        }
    } else if (mem_read16(&li, DS_SEG, 0x77EE) != 0 || img_carry != 0) {
        fprintf(stderr, "%s: image errno on success\n", mode_name[mode]);
        g_fail++;
    }

    if (stub_n != g_stub_n) g_stub_dev++;
    if (li.es != ho.es) g_es_dev++;
    if (li.si != ho.si) g_si_dev++;
    if (li.di != ho.di) g_di_dev++;
    if (li.bp != ho.bp) g_bp_dev++;
    if (li.flags != ho.flags) g_fl_dev++;
    if (mem_read16(&li, DS_SEG, 0x77EE) != mem_read16(&ho, DS_SEG, 0x77EE) ||
        mem_read16(&li, DS_SEG, 0x7F) != mem_read16(&ho, DS_SEG, 0x7F)) g_err_dev++;
    free(mi);
    free(mh);
}

int main(void)
{
    for (int m = 0; m < N_MODES; m++) run(m);
    printf("fn_02A04_test: %ld cases, stub-dev %ld, es-dev %ld, si-dev %ld, di-dev %ld, bp-dev %ld, flags-dev %ld, errno-dev %ld, failures %ld\n",
           g_cases, g_stub_dev, g_es_dev, g_si_dev, g_di_dev, g_bp_dev, g_fl_dev, g_err_dev, g_fail);
    if (g_fail) return 1;
    if (g_stub_dev == 0 || g_es_dev == 0 || g_si_dev == 0 || g_di_dev == 0 ||
        g_bp_dev == 0 || g_fl_dev == 0 || g_err_dev == 0) {
        fprintf(stderr, "a deviation the host keeps was not observed\n");
        return 1;
    }
    return 0;
}
