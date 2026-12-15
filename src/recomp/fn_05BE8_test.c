/*
 * fn_05BE8_test.c - fidelity test for the sprintf wrapper (linear 0x05BE8).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_05BE8_test \
 *          src/recomp/dino_impl.c src/recomp/fn_05BE8_test.c
 * No window, no game image, no SDL.
 *
 * There is no lifted copy in git. lifted_fn_05BE8 is the 34 image bytes at
 * linear 0x05BE8, transcribed in the lifter's shape. fn_01DBD is stubbed:
 * it checks the six words the wrapper pushed, then `ret 0xC`.
 *
 * Callers read the destination. They add the argument bytes to SP and do
 * not read AX, DX, ES, or the flags.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG   0x1000
#define SP_IN    0x0C00
#define DS_SEG   0x3000
#define DEST_SEG 0x2000
#define DEST_OFF 0x0100
#define FMT_SEG  0x4000
#define FMT_OFF  0x0020
#define STR_SEG  0x5000
#define STR_OFF  0x0040
#define RET_CS   0x0C6A
#define DEST_N   64

static uint8_t *m_lift, *m_host;
static long g_cases, g_fail, g_text, g_es, g_core_lift, g_core_host;
static int g_core;
static uint16_t g_words[6];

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

void fn_01DBD(CPU *cpu)
{
    g_core++;
    for (int i = 0; i < 6; i++)
        g_words[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2 + i * 2));
    cpu->sp = (uint16_t)(cpu->sp + 2 + 0xC);   /* ret 0xC */
    cpu->ax = 0xFFFF;
}

/* BEGIN IMAGE 0x05BE8 */
static void lifted_fn_05BE8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05BE8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, 0);    /* mov byte es:[bx], 0 */
    cpu->ax = (uint16_t)(0x5BA8);            /* mov ax, 0x5BA8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0x6)); /* lea ax, word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xE)); /* lea ax, word ss:[bp+0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DBD(cpu);                           /* call 0x01DBD */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* END IMAGE */

struct Spec {
    const char *name;
    const char *fmt;
    const char *str;
    uint16_t arg[4];
    int narg;
    const char *expect;
};

static void plant(uint8_t *m, const char *s, uint16_t seg, uint16_t off)
{
    uint32_t a = seg_off(seg, off);
    size_t n = strlen(s);
    memcpy(m + a, s, n + 1);
}

static void fill(uint8_t *m, const struct Spec *s)
{
    memset(m, 0xA5, MEM_SIZE);
    memset(m + seg_off(DEST_SEG, DEST_OFF), 0xA5, DEST_N);
    plant(m, s->fmt, FMT_SEG, FMT_OFF);
    if (s->str)
        plant(m, s->str, STR_SEG, STR_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 0), 0xFFFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), DEST_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), DEST_SEG);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 8), FMT_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 10), FMT_SEG);
    for (int i = 0; i < 4; i++)
        w16(m, SS_SEG, (uint16_t)(SP_IN + 12 + i * 2), s->arg[i]);
}

static void prime(CPU *c, uint8_t *mem)
{
    memset(c, 0, sizeof *c);
    c->mem = mem;
    c->ss = SS_SEG;
    c->sp = SP_IN;
    c->ds = DS_SEG;
    c->ax = 0xAAAA;
    c->bx = 0xBBBB;
    c->cx = 0xCCCC;
    c->dx = 0xDDDD;
    c->si = 0x1111;
    c->di = 0x2222;
    c->bp = 0x3333;
    c->es = 0x5555;
    c->cs = 0x9999;
    c->flags = 0xF246;
}

static void bad(const char *name, const char *why)
{
    g_fail++;
    if (g_fail <= 12)
        fprintf(stderr, "%s: %s\n", name, why);
}

static int dest_eq(const uint8_t *m, const char *expect)
{
    const uint8_t *d = m + seg_off(DEST_SEG, DEST_OFF);
    size_t n = strlen(expect);
    if (memcmp(d, expect, n + 1) != 0)
        return 0;
    for (size_t i = n + 1; i < DEST_N; i++) {
        if (d[i] != 0xA5)
            return 0;
    }
    return 1;
}

static void check(const struct Spec *s)
{
    g_cases++;
    fill(m_lift, s);
    memcpy(m_host, m_lift, MEM_SIZE);
    CPU lift, host;
    prime(&lift, m_lift);
    prime(&host, m_host);

    g_core = 0;
    memset(g_words, 0, sizeof g_words);
    lifted_fn_05BE8(&lift);
    int cores = g_core;
    uint16_t words[6];
    memcpy(words, g_words, sizeof words);
    g_core_lift += cores;

    g_core = 0;
    fn_05BE8(&host);
    g_core_host += g_core;

    if (cores != 1)
        bad(s->name, "wrapper did not call fn_01DBD once");
    if (g_core != 0)
        bad(s->name, "host called fn_01DBD");
    uint16_t varargs = (uint16_t)(SP_IN + 12);
    uint16_t destptr = (uint16_t)(SP_IN + 4);
    if (words[0] != varargs || words[1] != FMT_OFF || words[2] != FMT_SEG ||
        words[3] != destptr || words[4] != SS_SEG || words[5] != 0x5BA8)
        bad(s->name, "wrapper stack");

    if (lift.sp != (uint16_t)(SP_IN + 4) || host.sp != lift.sp)
        bad(s->name, "SP");
    if (host.si != 0x1111 || host.di != 0x2222 || host.bp != 0x3333 ||
        host.ds != DS_SEG || host.ss != SS_SEG ||
        lift.si != host.si || lift.di != host.di || lift.bp != host.bp ||
        lift.ds != host.ds || lift.ss != host.ss)
        bad(s->name, "preserved registers");
    if ((uint16_t)host.ax != (uint16_t)strlen(s->expect))
        bad(s->name, "AX length");
    if (!dest_eq(m_host, s->expect)) {
        bad(s->name, "destination");
        if (g_fail <= 4) {
            fprintf(stderr, "  got \"");
            const uint8_t *d = m_host + seg_off(DEST_SEG, DEST_OFF);
            for (int i = 0; i < 24 && d[i]; i++)
                fputc(d[i] >= 32 && d[i] < 127 ? d[i] : '.', stderr);
            fprintf(stderr, "\" want \"%s\"\n", s->expect);
        }
    }
    const uint8_t *ld = m_lift + seg_off(DEST_SEG, DEST_OFF);
    if (ld[0] != 0)
        bad(s->name, "wrapper NUL");
    if (memcmp(ld, m_host + seg_off(DEST_SEG, DEST_OFF), DEST_N) != 0)
        g_text++;
    if (lift.es != host.es)
        g_es++;
    if (memcmp(m_lift + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)),
               m_host + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)), 16) != 0)
        bad(s->name, "argument words");
}

static struct Spec spec(const char *name, const char *fmt, const char *expect)
{
    struct Spec s;
    memset(&s, 0, sizeof s);
    s.name = name;
    s.fmt = fmt;
    s.expect = expect;
    return s;
}

int main(void)
{
    m_lift = calloc(1, MEM_SIZE);
    m_host = calloc(1, MEM_SIZE);
    if (!m_lift || !m_host) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    struct Spec s;
    s = spec("literal", "hello", "hello");
    check(&s);
    s = spec("empty", "", "");
    check(&s);
    s = spec("percent", "100%%", "100%");
    check(&s);
    s = spec("dec", "n=%d", "n=42");
    s.arg[0] = 42;
    s.narg = 1;
    check(&s);
    s = spec("neg", "%d", "-2");
    s.arg[0] = 0xFFFE;
    check(&s);
    s = spec("zero", "%d", "0");
    s.arg[0] = 0;
    check(&s);
    s = spec("unsigned", "%u", "65535");
    s.arg[0] = 0xFFFF;
    check(&s);
    s = spec("hex", "%04x", "002a");
    s.arg[0] = 0x2A;
    check(&s);
    s = spec("HEX", "%04X", "002A");
    s.arg[0] = 0x2A;
    check(&s);
    s = spec("char", "[%c]", "[A]");
    s.arg[0] = 'A';
    check(&s);
    s = spec("width", "%4d", "   7");
    s.arg[0] = 7;
    check(&s);
    s = spec("pad", "%04d", "0007");
    s.arg[0] = 7;
    check(&s);
    s = spec("long", "%ld", "131071");
    s.arg[0] = 0xFFFF;
    s.arg[1] = 0x0001;
    check(&s);
    s = spec("longneg", "%ld", "-1");
    s.arg[0] = 0xFFFF;
    s.arg[1] = 0xFFFF;
    check(&s);
    s = spec("ulong", "%lu", "4294967295");
    s.arg[0] = 0xFFFF;
    s.arg[1] = 0xFFFF;
    check(&s);
    s = spec("string", "%s: file not Found", "SAVE.GAM: file not Found");
    s.str = "SAVE.GAM";
    s.arg[0] = STR_OFF;
    s.arg[1] = STR_SEG;
    check(&s);
    s = spec("two", "%d %s", "3 pens");
    s.str = "pens";
    s.arg[0] = 3;
    s.arg[1] = STR_OFF;
    s.arg[2] = STR_SEG;
    check(&s);
    s = spec("unknown", "a%qb", "a%qb");
    check(&s);

    free(m_lift);
    free(m_host);
    if (g_text == 0 || g_es == 0 || g_core_lift == 0 || g_core_host != 0) {
        fprintf(stderr, "a documented deviation did not show up (text %ld es %ld core %ld/%ld)\n",
                g_text, g_es, g_core_lift, g_core_host);
        return 1;
    }
    if (g_fail) {
        fprintf(stderr, "fn_05BE8 fidelity: %ld cases, %ld failures\n", g_cases, g_fail);
        return 1;
    }
    printf("fn_05BE8 fidelity: %ld cases, text-diff %ld, es-diff %ld, core-calls %ld, failures 0\n",
           g_cases, g_text, g_es, g_core_lift);
    return 0;
}
