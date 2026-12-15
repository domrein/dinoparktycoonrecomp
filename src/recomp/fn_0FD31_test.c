/*
 * Fidelity test for fn_0FD31. The lifted body is renamed fn_0FD31_lifted.
 * Full CPU (except the mem pointer), full memory, the slot-call log, and
 * the retf dispatch are compared. An independent check covers the window
 * words, the rows 0 and 0xC7, the ds:[0x4292] store, and which slot is
 * called. 0xC7 was not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0FD31_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FD31");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0FD31_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0FD31_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0FD31_00004B;   /* je 0x004B */
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(0x0)); /* mov byte ds:[0x4292], 0x0 */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0FD31_00004B:;
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov ax, word ds:[0xA0BF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xA0C1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xA0C1] */
    if (cc_e(cpu)) goto L_fn_0FD31_00008F;   /* je 0x008F */
    cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
    { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0FD31_00008F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static int g_case;

static void die(const char *msg)
{
    fprintf(stderr, "case %d: %s\n", g_case, msg);
    exit(1);
}

enum { CALL_MAX = 8 };

typedef struct {
    uint16_t seg, off;
    uint16_t arg[4];
} Call;

static Call g_calls[CALL_MAX];
static int g_ncalls;
static int g_n031;
static int g_dispatches;
static uint16_t g_disp_cs, g_disp_ip;

void fn_031FF(CPU *cpu)
{
    (void)cpu;
    g_n031++;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    Call *c;
    int i;
    if (g_ncalls >= CALL_MAX)
        die("call log");
    c = &g_calls[g_ncalls++];
    c->seg = (uint16_t)seg;
    c->off = (uint16_t)off;
    for (i = 0; i < 4; i++)
        c->arg[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + i * 2));
    pop16(cpu);
    pop16(cpu);
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatches++;
    g_disp_cs = (uint16_t)seg;
    g_disp_ip = (uint16_t)off;
    return 1;
}

typedef struct {
    uint16_t mode, limit, flags;
    uint16_t bf, c1, c3, c5;
    uint16_t row_off, row_seg;
    uint16_t buf_off, buf_seg;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, ENTRY_DS = 0x2000 };

static void observe_reset(void)
{
    g_ncalls = 0;
    g_n031 = 0;
    g_dispatches = 0;
    g_disp_cs = 0;
    g_disp_ip = 0;
    memset(g_calls, 0, sizeof g_calls);
}

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x5A, MEM_SIZE);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ax = c->ax;
    cpu->bx = c->bx;
    cpu->cx = c->cx;
    cpu->dx = c->dx;
    cpu->si = c->si;
    cpu->di = c->di;
    cpu->bp = c->bp;
    cpu->ds = ENTRY_DS;
    cpu->es = c->es;
    cpu->ss = ENTRY_SS;
    cpu->sp = ENTRY_SP;
    cpu->cs = 0x2222;
    cpu->ip = 0x0C81; /* 0F0B:0C81 */
    cpu->flags = c->flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, ENTRY_DS, DG_STACK_LIM, c->limit);
    mem_write16(cpu, ENTRY_DS, 0xA27E, c->mode);
    mem_write16(cpu, ENTRY_DS, 0xA0BF, c->bf);
    mem_write16(cpu, ENTRY_DS, 0xA0C1, c->c1);
    mem_write16(cpu, ENTRY_DS, 0xA0C3, c->c3);
    mem_write16(cpu, ENTRY_DS, 0xA0C5, c->c5);
    mem_write16(cpu, ENTRY_DS, 0xA292, c->buf_off);
    mem_write16(cpu, ENTRY_DS, 0xA294, c->buf_seg);
    mem_write16(cpu, ENTRY_DS, 0xA296, c->row_off);
    mem_write16(cpu, ENTRY_DS, 0xA298, c->row_seg);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
}

static void expect_call(int i, uint16_t seg, uint16_t off,
    uint16_t a0, uint16_t a1, uint16_t a2, uint16_t a3, int n)
{
    uint16_t want[4];
    int k;
    if (i >= g_ncalls)
        die("missing slot call");
    if (g_calls[i].seg != seg || g_calls[i].off != off)
        die("slot target");
    want[0] = a0;
    want[1] = a1;
    want[2] = a2;
    want[3] = a3;
    for (k = 0; k < n; k++) {
        if (g_calls[i].arg[k] != want[k])
            die("slot arg");
    }
}

static void check(const Case *c, CPU *cpu)
{
    int stack_taken = c->limit <= ENTRY_SP;
    int second = (uint16_t)(c->bf | c->c1) != 0;
    if (g_n031 != (stack_taken ? 1 : 0))
        die("fn_031FF");
    if (cpu->cs != SEG_0F0B)
        die("cs");
    if (cpu->ds != ENTRY_DS || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->bx != c->bx || cpu->cx != c->cx || cpu->dx != c->dx ||
        cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("preserved reg");
    if (cpu->ip != 0x0C81)
        die("ip");
    if (cpu->sp != (uint16_t)(stack_taken ? ENTRY_SP : ENTRY_SP + 4))
        die("sp");
    if (mem_read16(cpu, ENTRY_DS, 0xA27E) != c->mode)
        die("mode word");
    if (mem_read16(cpu, ENTRY_DS, 0xA0BF) != c->bf ||
        mem_read16(cpu, ENTRY_DS, 0xA0C1) != c->c1 ||
        mem_read16(cpu, ENTRY_DS, 0xA0C3) != c->c3 ||
        mem_read16(cpu, ENTRY_DS, 0xA0C5) != c->c5)
        die("pointer words");
    if (mem_read16(cpu, ENTRY_DS, 0xA292) != c->buf_off ||
        mem_read16(cpu, ENTRY_DS, 0xA294) != c->buf_seg ||
        mem_read16(cpu, ENTRY_DS, 0xA296) != c->row_off ||
        mem_read16(cpu, ENTRY_DS, 0xA298) != c->row_seg)
        die("slot words");
    if (c->mode != 0) {
        if (g_ncalls != 3)
            die("mode call count");
        if (mem_read8(cpu, ENTRY_DS, 0x4292) != 0)
            die("4292");
        if (cpu->ax != 2)
            die("ax");
        expect_call(0, c->row_seg, c->row_off, 0, 0, 0xC7, 0, 3);
        expect_call(1, c->row_seg, c->row_off, 1, 0, 0xC7, 0, 3);
        expect_call(2, c->row_seg, c->row_off, 2, 0, 0xC7, 0, 3);
    } else {
        if (mem_read8(cpu, ENTRY_DS, 0x4292) != 0x5A)
            die("4292 untouched");
        if (cpu->ax != 0)
            die("ax");
        expect_call(0, c->row_seg, c->row_off, 0, 0, 0xC7, 0, 3);
        expect_call(1, c->buf_seg, c->buf_off, c->c3, c->c5, 0, 0xC7, 4);
        if (second) {
            if (g_ncalls != 3)
                die("linear call count");
            expect_call(2, c->buf_seg, c->buf_off, c->bf, c->c1, 0, 0xC7, 4);
        } else if (g_ncalls != 2) {
            die("linear call count");
        }
    }
    if (!stack_taken && c->ret_ip != 0 && c->ret_ip != 0xFFFF) {
        if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip)
            die("live retf");
    } else if (g_dispatches != 0) {
        die("unexpected dispatch");
    }
}

static int same_cpu(const CPU *a, const CPU *b)
{
    CPU ca = *a;
    CPU cb = *b;
    ca.mem = NULL;
    cb.mem = NULL;
    return memcmp(&ca, &cb, sizeof ca) == 0;
}

enum { MAX_CASES = 300 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.mode = 1;
    c.limit = 0xFFFF;
    c.flags = 0x0CD5;
    c.c3 = 0x1000;
    c.c5 = 0x2000;
    c.row_off = 0x04F6;
    c.row_seg = 0x091D;
    c.buf_off = 0x0A561;
    c.buf_seg = 0x0B29;
    c.ret_ip = 0xFFFF;
    c.ret_cs = 0x0F0B;
    c.ax = 0x1111;
    c.bx = 0x2222;
    c.cx = 0x3333;
    c.dx = 0x4444;
    c.si = 0x5555;
    c.di = 0x6666;
    c.bp = 0x7777;
    c.es = 0x8888;
    return c;
}

static void add(Case c)
{
    if (g_ncases >= MAX_CASES)
        die("too many cases");
    g_cases[g_ncases++] = c;
}

int main(void)
{
    static const uint16_t modes[] = {0, 1, 0xFFFF};
    static const uint16_t limits[] = {0xFFFF, 0x4001, 0x4000, 0};
    static const uint16_t flagw[] = {0x0000, 0x0CD5};
    static const uint16_t offs[] = {0x04F6, 0x096C6};
    static const uint16_t segs[] = {0x091D, 0x1234};
    static const uint16_t ptrs[][4] = {
        {0, 0, 0x1000, 0x2000},
        {1, 0, 0x1000, 0x2000},
        {0, 1, 0x3000, 0x4000},
        {0x8000, 0xFFFF, 0xABCD, 0xEF01},
        {0, 0, 0, 0},
    };
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b;
    int mi, li, fi, si, pi, n;
    Case live;

    if (!mem_a || !mem_b)
        die("alloc");

    for (mi = 0; mi < 3; mi++) {
        for (li = 0; li < 4; li++) {
            for (fi = 0; fi < 2; fi++) {
                for (si = 0; si < 2; si++) {
                    for (pi = 0; pi < 5; pi++) {
                        Case c = base();
                        c.mode = modes[mi];
                        c.limit = limits[li];
                        c.flags = flagw[fi];
                        c.row_off = offs[si];
                        c.row_seg = segs[si];
                        c.buf_off = offs[1 - si];
                        c.buf_seg = segs[1 - si];
                        c.bf = ptrs[pi][0];
                        c.c1 = ptrs[pi][1];
                        c.c3 = ptrs[pi][2];
                        c.c5 = ptrs[pi][3];
                        add(c);
                    }
                }
            }
        }
    }

    live = base();
    live.mode = 1;
    live.limit = 0xFFFF;
    live.ret_ip = 0x1234;
    live.ret_cs = 0x5678;
    add(live);

    live = base();
    live.mode = 0;
    live.bf = 0;
    live.c1 = 0;
    live.limit = 0xFFFF;
    live.ret_ip = 0x1234;
    live.ret_cs = 0x5678;
    add(live);

    live = base();
    live.mode = 0;
    live.bf = 1;
    live.c1 = 0;
    live.limit = 0xFFFF;
    live.ret_ip = 0x1234;
    live.ret_cs = 0x5678;
    add(live);

    live = base();
    live.mode = 1;
    live.limit = 0;
    live.ret_ip = 0x1234;
    live.ret_cs = 0x5678;
    add(live);

    live = base();
    live.mode = 1;
    live.limit = 0xFFFF;
    live.ret_ip = 0;
    live.ret_cs = 0x5678;
    add(live);

    for (n = 0; n < g_ncases; n++) {
        const Case *c = &g_cases[n];
        Call first[CALL_MAX];
        int first_n, first_031, first_d;
        uint16_t first_cs, first_ip;
        size_t i;

        g_case = n;
        plant(&cpu_a, mem_a, c);
        observe_reset();
        fn_0FD31_lifted(&cpu_a);
        check(c, &cpu_a);
        memcpy(first, g_calls, sizeof first);
        first_n = g_ncalls;
        first_031 = g_n031;
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_0FD31(&cpu_b);
        check(c, &cpu_b);
        if (g_ncalls != first_n || g_n031 != first_031 ||
            g_dispatches != first_d || g_disp_cs != first_cs ||
            g_disp_ip != first_ip ||
            memcmp(first, g_calls, sizeof g_calls) != 0)
            die("log mismatch");
        if (!same_cpu(&cpu_a, &cpu_b))
            die("cpu mismatch");
        if (memcmp(mem_a, mem_b, MEM_SIZE) != 0) {
            for (i = 0; i < MEM_SIZE; i++) {
                if (mem_a[i] != mem_b[i]) {
                    fprintf(stderr, "case %d: mem 0x%zx %02x vs %02x\n",
                        g_case, i, mem_a[i], mem_b[i]);
                    exit(1);
                }
            }
        }
    }

    printf("%d cases\n", g_ncases);
    free(mem_a);
    free(mem_b);
    return 0;
}
