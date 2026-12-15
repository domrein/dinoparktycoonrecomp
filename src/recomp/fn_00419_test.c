/*
 * fn_00419_test.c - fidelity test for the Miles loaders.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_00419_test \
 *          src/recomp/dino_impl.c src/recomp/fn_00419_test.c
 * No window, no game image, no SDL.
 *
 * Neither body was ever lifted. lifted_fn_00419 and lifted_fn_005E0 are the
 * 176 image bytes at linear 0x0419 and 0x05E0. The two images share one
 * control flow; the immediates that differ are the Loc fields below.
 * fn_00903, the driver entry (call far cs:[slot]), and fn_08671 are stubbed.
 *
 * fn_0881A is the only caller. It adds 4 to SP and branches on AX == 0.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG    0x1000
#define SP_IN     0x0C00
#define DS_SEG    0x3000
#define NAME_OFF  0x0200
#define NAME_SEG  SS_SEG
#define ALLOC_SEG 0x2000
#define IMG_OFF   0x0100
#define IMG_SEG   0x3000
#define RET_IP    0xFFFF
#define RET_CS    SEG_0862

enum Mode { MODE_OK, MODE_DF, MODE_LOAD_FAIL, MODE_BAD_SIG, MODE_DRIVER_FAIL };

struct Loc {
    uint16_t alloc;     /* cs word fn_00903 fills; 0x040F / 0x05D6 */
    uint16_t img_off;   /* AX from the load; 0x040B / 0x05D2 */
    uint16_t img_seg;   /* DX from the load; 0x040D / 0x05D4 */
    uint16_t ent;       /* far entry, image offset 0x0200; 0x0411 / 0x05D8 */
    uint16_t ent_seg;   /* segment half, filled with alloc-0x10; 0x0413 / 0x05DA */
    uint16_t shut_seg;  /* segment half of the shutdown vector; 0x0417 / 0x05DE */
    uint8_t sig[6];
};

static const struct Loc DIG = {
    0x040F, 0x040B, 0x040D, 0x0411, 0x0413, 0x0417,
    { 0x44, 0x49, 0x47, 0x50, 0x41, 0x4B }   /* DIGPAK */
};
static const struct Loc MID = {
    0x05D6, 0x05D2, 0x05D4, 0x05D8, 0x05DA, 0x05DE,
    { 0x4D, 0x49, 0x44, 0x50, 0x41, 0x4B }   /* MIDPAK */
};
static const uint8_t BAD_SIG[6] = { 0x58, 0x58, 0x58, 0x58, 0x58, 0x58 };

static uint8_t *m_lift, *m_host;
static const struct Loc *g_loc;
static int g_mode;
static long g_cases, g_fail, g_ax, g_dx, g_df, g_slot;
static long g_load_lift, g_driver_lift, g_free_lift;
static long g_load_host, g_driver_host, g_free_host;
static int g_load, g_driver, g_free;

static void w16(uint8_t *m, uint16_t seg, uint16_t off, uint16_t v)
{
    uint32_t a = seg_off(seg, off);
    m[a] = (uint8_t)v;
    m[a + 1] = (uint8_t)(v >> 8);
}

void int_handler(CPU *cpu, int vec)
{
    (void)cpu;
    fprintf(stderr, "unexpected int %d\n", vec);
    g_fail++;
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    fprintf(stderr, "unexpected dispatch %04x:%04x\n", seg, off);
    g_fail++;
    return 1;
}

/* Near call, but the image pushed CS first and this body ends in retf. */
void fn_00903(CPU *cpu)
{
    uint16_t name_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t name_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t z0 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t z1 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t slot_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    uint16_t slot_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 14));
    g_load++;
    if (name_off != NAME_OFF || name_seg != NAME_SEG || z0 || z1 ||
        slot_off != g_loc->alloc || slot_seg != SEG_0000) {
        fprintf(stderr, "fn_00903 args %04x:%04x zero %04x:%04x slot %04x:%04x\n",
                name_seg, name_off, z1, z0, slot_seg, slot_off);
        g_fail++;
    }
    if (g_mode == MODE_LOAD_FAIL) {
        cpu->ax = 0;
        cpu->dx = 0;
    } else {
        const uint8_t *sig = (g_mode == MODE_BAD_SIG) ? BAD_SIG : g_loc->sig;
        mem_write16(cpu, slot_seg, slot_off, ALLOC_SEG);
        for (int i = 0; i < 6; i++)
            mem_write8(cpu, ALLOC_SEG, (uint16_t)(3 + i), sig[i]);
        cpu->ax = IMG_OFF;
        cpu->dx = IMG_SEG;
    }
    (void)pop16(cpu);   /* return IP */
    (void)pop16(cpu);   /* return CS, the push cs before the call */
}

/* call far cs:[entry]. The site pushed a far return; pop it. */
void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    g_driver++;
    if (off != 0x0200 || seg != (unsigned)(ALLOC_SEG - 0x10)) {
        fprintf(stderr, "driver far %04x:%04x\n", seg, off);
        g_fail++;
    }
    cpu->ax = (g_mode == MODE_DRIVER_FAIL) ? 0x0001 : 0x0000;
    cpu->sp = (uint16_t)(cpu->sp + 4);
}

/* call far 0862:0051. Drops its own far return; the caller drops the pointer. */
void fn_08671(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    g_free++;
    if (off != 0 || seg != ALLOC_SEG) {
        fprintf(stderr, "fn_08671 ptr %04x:%04x\n", seg, off);
        g_fail++;
    }
    (void)pop16(cpu);
    (void)pop16(cpu);
}

/* BEGIN IMAGE. One body; Loc is the 22 bytes that differ. */
static void lifted_miles(CPU *cpu, const struct Loc *L)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00419");
    push16(cpu, cpu->bp);                              /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);                     /* mov bp, sp */
    push16(cpu, cpu->es);                              /* push es */
    push16(cpu, cpu->ds);                              /* push ds */
    push16(cpu, cpu->si);                              /* push si */
    push16(cpu, cpu->di);                              /* push di */
    cpu->flags &= ~FLAG_DF;                            /* cld */
    push16(cpu, cpu->cs);                              /* push cs */
    cpu->ax = L->alloc;                                /* mov ax, alloc slot */
    push16(cpu, cpu->ax);                              /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                              /* push ax */
    push16(cpu, cpu->ax);                              /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
      uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2));
      cpu->dx = _o; cpu->es = _s; }                    /* les dx, [bp+6] */
    push16(cpu, cpu->es);                              /* push es */
    push16(cpu, cpu->dx);                              /* push dx */
    /* nop */
    push16(cpu, cpu->cs);                              /* push cs */
    push16(cpu, 0xFFFF);                               /* near call return */
    fn_00903(cpu);                                     /* call 0x0903 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); } /* or dx, dx */
    if (cc_e(cpu)) goto epilogue;                      /* jz epilogue (dx == 0) */
    mem_write16(cpu, SEG_0000, L->img_off, cpu->ax);   /* mov cs:[img off], ax */
    mem_write16(cpu, SEG_0000, L->img_seg, cpu->dx);   /* mov cs:[img seg], dx */
    cpu->ax = mem_read16(cpu, SEG_0000, L->alloc);     /* mov ax, cs:[alloc] */
    cpu->es = cpu->ax;                                 /* mov es, ax */
    cpu->ax = flags_sub16(cpu, cpu->ax, 0x10);         /* sub ax, 0x10 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 3), L->sig[0]);
    if (cc_ne(cpu)) goto cleanup;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 4), L->sig[1]);
    if (cc_ne(cpu)) goto cleanup;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 5), L->sig[2]);
    if (cc_ne(cpu)) goto cleanup;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 6), L->sig[3]);
    if (cc_ne(cpu)) goto cleanup;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 7), L->sig[4]);
    if (cc_ne(cpu)) goto cleanup;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 8), L->sig[5]);
    if (cc_ne(cpu)) goto cleanup;
    mem_write16(cpu, SEG_0000, L->ent_seg, cpu->ax);   /* mov cs:[ent seg], ax */
    mem_write16(cpu, SEG_0000, L->shut_seg, cpu->ax);  /* mov cs:[shut seg], ax */
    push16(cpu, SEG_0000);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu,
                 mem_read16(cpu, SEG_0000, (uint16_t)(L->ent + 2)),
                 mem_read16(cpu, SEG_0000, L->ent));   /* call far cs:[ent] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); } /* or ax, ax */
    if (cc_e(cpu)) goto success;                       /* jz: driver AX == 0 */
    /* fall through: driver rejected */
cleanup:
    push16(cpu, mem_read16(cpu, SEG_0000, L->alloc));  /* push cs:[alloc] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                              /* push ax */
    push16(cpu, SEG_0000);
    push16(cpu, 0xFFFF);
    fn_08671(cpu);                                     /* call far 0862:0051 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, SEG_0000, L->alloc, cpu->ax);     /* mov cs:[alloc], ax */
    goto epilogue;
success:
    cpu->ax = 0x0001;                                  /* mov ax, 1 */
epilogue:
    cpu->di = (uint16_t)(pop16(cpu));                  /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));                  /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));                  /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));                  /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);                     /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));                  /* pop bp */
    { uint16_t _ip = pop16(cpu); uint16_t _cs = pop16(cpu);
      if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu, _cs, _ip); } /* retf */
}

static void lifted_fn_00419(CPU *cpu) { lifted_miles(cpu, &DIG); }
static void lifted_fn_005E0(CPU *cpu) { lifted_miles(cpu, &MID); }
/* END IMAGE */

static void plant_slots(uint8_t *m)
{
    memset(m + 0x040B, 0, 14);
    memset(m + 0x05D2, 0, 14);
    w16(m, 0, 0x0411, 0x0200);
    w16(m, 0, 0x0415, 0x0203);
    w16(m, 0, 0x05D8, 0x0200);
    w16(m, 0, 0x05DC, 0x0203);
}

static void prep(CPU *cpu, uint8_t *m, int df)
{
    memset(m, 0xA5, MEM_SIZE);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = m;
    cpu->ss = SS_SEG;
    cpu->ds = DS_SEG;
    cpu->es = 0x8888;
    cpu->cs = RET_CS;
    cpu->sp = SP_IN;
    cpu->bp = 0x7777;
    cpu->si = 0x5555;
    cpu->di = 0x6666;
    cpu->ax = 0x1111;
    cpu->bx = 0x2222;
    cpu->cx = 0x3333;
    cpu->dx = 0x4444;
    cpu->flags = df ? FLAG_DF : 0;
    plant_slots(m);
    memcpy(m + seg_off(NAME_SEG, NAME_OFF), "SBPRO.COM", 10);
    w16(m, SS_SEG, SP_IN, RET_IP);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), NAME_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), NAME_SEG);
}

static int slots_differ(void)
{
    return memcmp(m_lift + 0x040B, m_host + 0x040B, 14) != 0 ||
           memcmp(m_lift + 0x05D2, m_host + 0x05D2, 14) != 0;
}

static void check_regs(const char *who, CPU *cpu)
{
    if (cpu->sp != (uint16_t)(SP_IN + 4)) {
        fprintf(stderr, "%s sp %04x\n", who, cpu->sp);
        g_fail++;
    }
    if (cpu->si != 0x5555 || cpu->di != 0x6666 || cpu->bp != 0x7777 ||
        cpu->ds != DS_SEG || cpu->ss != SS_SEG || cpu->es != 0x8888) {
        fprintf(stderr, "%s regs si %04x di %04x bp %04x ds %04x es %04x\n",
                who, cpu->si, cpu->di, cpu->bp, cpu->ds, cpu->es);
        g_fail++;
    }
    if (mem_read16(cpu, SS_SEG, (uint16_t)(SP_IN + 4)) != NAME_OFF ||
        mem_read16(cpu, SS_SEG, (uint16_t)(SP_IN + 6)) != NAME_SEG) {
        fprintf(stderr, "%s arg clobber\n", who);
        g_fail++;
    }
}

static void run_case(const char *name, const struct Loc *loc, int mode,
                     void (*lifted)(CPU *), void (*host)(CPU *))
{
    CPU a, b;
    int ok = (mode == MODE_OK || mode == MODE_DF);
    int want_load = 1;
    int want_driver = (mode == MODE_OK || mode == MODE_DF || mode == MODE_DRIVER_FAIL);
    int want_free = (mode == MODE_BAD_SIG || mode == MODE_DRIVER_FAIL);
    g_cases++;
    g_loc = loc;
    g_mode = mode;

    prep(&a, m_lift, mode == MODE_DF);
    prep(&b, m_host, mode == MODE_DF);

    g_load = g_driver = g_free = 0;
    lifted(&a);
    if (g_load != want_load || g_driver != want_driver || g_free != want_free) {
        fprintf(stderr, "%s lift calls load %d driver %d free %d\n",
                name, g_load, g_driver, g_free);
        g_fail++;
    }
    g_load_lift += g_load;
    g_driver_lift += g_driver;
    g_free_lift += g_free;

    g_load = g_driver = g_free = 0;
    host(&b);
    if (g_load || g_driver || g_free) {
        fprintf(stderr, "%s host called out\n", name);
        g_fail++;
    }
    g_load_host += g_load;
    g_driver_host += g_driver;
    g_free_host += g_free;

    check_regs(name, &a);
    check_regs(name, &b);

    if (ok) {
        if (a.ax != 1 || b.ax != 1) {
            fprintf(stderr, "%s success ax lift %04x host %04x\n", name, a.ax, b.ax);
            g_fail++;
        }
        if (mem_read16(&a, SEG_0000, loc->alloc) != ALLOC_SEG ||
            mem_read16(&b, SEG_0000, loc->alloc) != 0) {
            fprintf(stderr, "%s alloc slot lift %04x host %04x\n", name,
                    mem_read16(&a, SEG_0000, loc->alloc),
                    mem_read16(&b, SEG_0000, loc->alloc));
            g_fail++;
        }
    } else {
        if (a.ax != 0 || b.ax != 1) {
            fprintf(stderr, "%s fail ax lift %04x host %04x\n", name, a.ax, b.ax);
            g_fail++;
        }
        g_ax++;
    }
    if (a.dx != b.dx) g_dx++;
    if ((a.flags & FLAG_DF) != (b.flags & FLAG_DF)) g_df++;
    if (slots_differ()) g_slot++;
}

int main(void)
{
    struct {
        const char *name;
        const struct Loc *loc;
        int mode;
        void (*lifted)(CPU *);
        void (*host)(CPU *);
    } cases[] = {
        { "dig ok", &DIG, MODE_OK, lifted_fn_00419, fn_00419 },
        { "dig df", &DIG, MODE_DF, lifted_fn_00419, fn_00419 },
        { "dig load-fail", &DIG, MODE_LOAD_FAIL, lifted_fn_00419, fn_00419 },
        { "dig bad-sig", &DIG, MODE_BAD_SIG, lifted_fn_00419, fn_00419 },
        { "dig driver-fail", &DIG, MODE_DRIVER_FAIL, lifted_fn_00419, fn_00419 },
        { "mid ok", &MID, MODE_OK, lifted_fn_005E0, fn_005E0 },
        { "mid df", &MID, MODE_DF, lifted_fn_005E0, fn_005E0 },
        { "mid load-fail", &MID, MODE_LOAD_FAIL, lifted_fn_005E0, fn_005E0 },
        { "mid bad-sig", &MID, MODE_BAD_SIG, lifted_fn_005E0, fn_005E0 },
        { "mid driver-fail", &MID, MODE_DRIVER_FAIL, lifted_fn_005E0, fn_005E0 },
    };
    m_lift = malloc(MEM_SIZE);
    m_host = malloc(MEM_SIZE);
    if (!m_lift || !m_host) {
        fprintf(stderr, "malloc\n");
        return 1;
    }
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; i++)
        run_case(cases[i].name, cases[i].loc, cases[i].mode,
                 cases[i].lifted, cases[i].host);

    printf("fn_00419_test: %ld cases, ax-dev %ld, dx-dev %ld, df-dev %ld, "
           "slot-dev %ld, load %ld/%ld, driver %ld/%ld, free %ld/%ld, failures %ld\n",
           g_cases, g_ax, g_dx, g_df, g_slot,
           g_load_lift, g_load_host, g_driver_lift, g_driver_host,
           g_free_lift, g_free_host, g_fail);
    if (g_fail || g_ax == 0 || g_dx == 0 || g_df == 0 || g_slot == 0 ||
        g_load_lift == 0 || g_driver_lift == 0 || g_free_lift == 0 ||
        g_load_host || g_driver_host || g_free_host)
        return 1;
    return 0;
}
