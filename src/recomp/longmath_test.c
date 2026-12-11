/*
 * Logic tests for the 32-bit money helpers.
 *
 * Build: make test
 * No window, no game image. The cases are the operations the park actually
 * runs on its cash long.
 */
#include "longmath.h"
#include "cpu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_failed;

static void expect_u(const char *name, uint32_t got, uint32_t want)
{
    if (got == want) return;
    fprintf(stderr, "FAIL %s: got %u (%d) want %u (%d)\n",
            name, got, (int)got, want, (int)want);
    g_failed++;
}

/* Far call frame: IP, CS, dividend low/high, divisor low/high. */
static uint32_t call_div(void (*fn)(CPU *), uint32_t dividend, uint32_t divisor,
                         int *sp_delta)
{
    CPU cpu;
    memset(&cpu, 0, sizeof cpu);
    cpu.mem = calloc(1, MEM_SIZE);
    if (!cpu.mem) { perror("calloc"); exit(1); }
    cpu.ss = 0x2000;
    cpu.sp = 0x200;
    cpu.ax = 0xBEEF;
    cpu.dx = 0xDEAD;
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 0), 0xFFFF);
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 2), 0x0000);
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 4), (uint16_t)dividend);
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 6), (uint16_t)(dividend >> 16));
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 8), (uint16_t)divisor);
    mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 10), (uint16_t)(divisor >> 16));
    uint16_t before = cpu.sp;
    fn(&cpu);
    *sp_delta = (uint16_t)(cpu.sp - before);
    uint32_t r = ((uint32_t)cpu.dx << 16) | cpu.ax;
    free(cpu.mem);
    return r;
}

/* Register multiply. DX:AX * CX:BX -> DX:AX. ret_bytes is 4 or 2. */
static uint32_t call_mul(void (*fn)(CPU *), uint32_t a, uint32_t b, int ret_bytes,
                         uint16_t si_in, int *sp_delta, uint16_t *bx_after,
                         uint16_t *si_after, uint16_t *cx_after)
{
    CPU cpu;
    memset(&cpu, 0, sizeof cpu);
    cpu.mem = calloc(1, MEM_SIZE);
    if (!cpu.mem) { perror("calloc"); exit(1); }
    cpu.ss = 0x2000;
    cpu.sp = 0x200;
    cpu.ax = (uint16_t)a;
    cpu.dx = (uint16_t)(a >> 16);
    cpu.bx = (uint16_t)b;
    cpu.cx = (uint16_t)(b >> 16);
    cpu.si = si_in;
    mem_write16(&cpu, cpu.ss, cpu.sp, 0xFFFF);
    if (ret_bytes == 4)
        mem_write16(&cpu, cpu.ss, (uint16_t)(cpu.sp + 2), 0x1234);
    uint16_t before = cpu.sp;
    fn(&cpu);
    *sp_delta = (uint16_t)(cpu.sp - before);
    *bx_after = cpu.bx;
    *si_after = cpu.si;
    *cx_after = cpu.cx;
    uint32_t r = ((uint32_t)cpu.dx << 16) | cpu.ax;
    free(cpu.mem);
    return r;
}

/* fn_27ECA: copy the long, ×105, ÷100, ÷50, ×50. That is a 5% step.
 * Skipping both divides leaves ×105 ×50 = ×5250. */
static uint32_t five_percent(uint32_t value)
{
    value = lmul_u32(value, 0x69);
    int sp;
    value = call_div(fn_01736, value, 100, &sp);
    expect_u("5% first divide pops the frame", (uint32_t)sp, 12);
    value = call_div(fn_01736, value, 50, &sp);
    value = lmul_u32(value, 0x32);
    return value;
}

/* 8086 IDIV identity: dividend = quotient * divisor + remainder. */
static void expect_identity(int32_t dividend, int32_t divisor)
{
    int sp;
    int32_t q = (int32_t)call_div(fn_0172F, (uint32_t)dividend, (uint32_t)divisor, &sp);
    int32_t r = (int32_t)call_div(fn_0173E, (uint32_t)dividend, (uint32_t)divisor, &sp);
    int64_t back = (int64_t)q * divisor + r;
    if (back == dividend && sp == 12) return;
    fprintf(stderr, "FAIL identity %d / %d: q %d r %d back %lld sp %d\n",
            dividend, divisor, q, r, (long long)back, sp);
    g_failed++;
}

/* fn_20E95: nonzero remainder bumps the quotient by its sign.
 * A zero quotient takes the negative bump (the guest's jbe). */
static int32_t round_away(int32_t dividend, int32_t divisor)
{
    int sp;
    int32_t q = (int32_t)call_div(fn_0172F, (uint32_t)dividend, (uint32_t)divisor, &sp);
    int32_t r = (int32_t)call_div(fn_0173E, (uint32_t)dividend, (uint32_t)divisor, &sp);
    if (r == 0) return q;
    return q + (q > 0 ? 1 : -1);
}

/* fn_2DC93: add 1 only when the signed remainder is greater than zero. */
static int remainder_bump(int32_t dividend, int32_t divisor)
{
    int sp;
    int32_t r = (int32_t)call_div(fn_0173E, (uint32_t)dividend, (uint32_t)divisor, &sp);
    return r > 0 ? 1 : 0;
}

int main(void)
{
    int sp = 0;
    uint16_t bx = 0, si = 0, cx = 0;

    expect_u("10000 / 100", call_div(fn_01736, 10000, 100, &sp), 100);
    expect_u("divide pops retf 8", (uint32_t)sp, 12);

    expect_u("zero divisor", call_div(fn_01736, 5000, 0, &sp), 0);
    expect_u("zero divisor still pops", (uint32_t)sp, 12);

    /* The undivided product is the figure the park used to keep. */
    expect_u("11112 * 90", lmul_u32(11112, 90), 1000080);
    expect_u("11112 * 90 / 100", call_div(fn_01736, lmul_u32(11112, 90), 100, &sp), 10000);

    expect_u("5000 becomes 5250", five_percent(5000), 5250);
    expect_u("10000 becomes 10500", five_percent(10000), 10500);
    expect_u("undivided 5% step is ×5250", lmul_u32(10000, 5250), 52500000u);

    /* The cash step calls the far multiply. The near entry is the same
     * product with a 2-byte return. BX and SI stay, including when both
     * high words are nonzero (the path that used SI as scratch). */
    expect_u("far 10000 * 105",
             call_mul(fn_0163F, 10000, 105, 4, 0xBEEF, &sp, &bx, &si, &cx),
             1050000);
    expect_u("far multiply pops retf", (uint32_t)sp, 4);
    expect_u("far multiply keeps bx", bx, 105);
    expect_u("far multiply keeps si", si, 0xBEEF);
    expect_u("far multiply keeps cx", cx, 0);
    expect_u("near 10000 * 105",
             call_mul(fn_01AE8, 10000, 105, 2, 0xBEEF, &sp, &bx, &si, &cx),
             1050000);
    expect_u("near multiply pops ret", (uint32_t)sp, 2);
    expect_u("wide product low 32 bits",
             call_mul(fn_0163F, 0x00010001u, 0x00010001u, 4, 0xABCD, &sp, &bx, &si, &cx),
             0x00020001u);
    expect_u("wide product keeps bx", bx, 0x0001);
    expect_u("wide product keeps cx", cx, 0x0001);
    expect_u("wide product keeps si", si, 0xABCD);
    expect_u("product past 32 bits keeps the low half",
             call_mul(fn_01AE8, 0xFFFFFFFFu, 0xFFFFFFFFu, 2, 1, &sp, &bx, &si, &cx),
             1u);

    /* A negative long, signed. -1000080 / 100 is -10000, not the raw product. */
    expect_u("signed -1000080 / 100",
             call_div(fn_0172F, (uint32_t)(int32_t)-1000080, 100, &sp),
             (uint32_t)(int32_t)-10000);
    expect_u("signed divide pops", (uint32_t)sp, 12);
    expect_u("signed truncates toward zero",
             call_div(fn_0172F, (uint32_t)(int32_t)-90, 100, &sp), 0);

    /* fn_0173E is the signed remainder. The clock split takes a long modulo
     * 60. The store and the budget round a quotient from this remainder.
     * The sign follows the dividend, matching 8086 IDIV. */
    expect_u("1000080 % 100",
             call_div(fn_0173E, 1000080, 100, &sp), 80);
    expect_u("remainder pops retf 8", (uint32_t)sp, 12);
    expect_u("exact multiple remainder is 0",
             call_div(fn_0173E, 10500, 100, &sp), 0);
    expect_u("125 % 60", call_div(fn_0173E, 125, 60, &sp), 5);
    expect_u("3600 % 60", call_div(fn_0173E, 3600, 60, &sp), 0);
    expect_u("signed -1000080 % 100",
             call_div(fn_0173E, (uint32_t)(int32_t)-1000080, 100, &sp),
             (uint32_t)(int32_t)-80);
    expect_u("signed -125 % 60",
             call_div(fn_0173E, (uint32_t)(int32_t)-125, 60, &sp),
             (uint32_t)(int32_t)-5);
    expect_u("positive dividend keeps a positive remainder",
             call_div(fn_0173E, 1000080, (uint32_t)(int32_t)-100, &sp), 80);
    expect_u("zero divisor remainder",
             call_div(fn_0173E, 5000, 0, &sp), 0);
    expect_u("zero divisor remainder still pops", (uint32_t)sp, 12);

    /* n = q*d + r, including a negative divisor and a 32-bit magnitude. */
    expect_identity(1000080, 100);
    expect_identity(-1000080, 100);
    expect_identity(1000080, -100);
    expect_identity(-1000080, -100);
    expect_identity(125, 60);
    expect_identity(-125, 60);
    expect_identity(10, 3);
    expect_identity(-10, 3);
    expect_identity(5, 10);
    expect_identity(0, 100);
    expect_identity(INT32_MAX, 3);
    expect_identity(INT32_MIN, 3);

    /* fn_20E95: a nonzero remainder bumps the quotient by its sign.
     * A zero quotient takes the negative bump. */
    expect_u("10/3 rounds away to 4", (uint32_t)round_away(10, 3), 4);
    expect_u("-10/3 rounds away to -4",
             (uint32_t)round_away(-10, 3), (uint32_t)(int32_t)-4);
    expect_u("exact 10/5 stays 2", (uint32_t)round_away(10, 5), 2);
    expect_u("5/10 bumps down from a zero quotient",
             (uint32_t)round_away(5, 10), (uint32_t)(int32_t)-1);

    /* fn_2DC93 adds 1 only when the signed remainder is greater than zero. */
    expect_u("positive remainder bumps", (uint32_t)remainder_bump(10, 3), 1);
    expect_u("negative remainder does not bump", (uint32_t)remainder_bump(-10, 3), 0);
    expect_u("exact remainder does not bump", (uint32_t)remainder_bump(10, 5), 0);
    expect_u("positive remainder of a negative quotient still bumps",
             (uint32_t)remainder_bump(10, -3), 1);

    if (g_failed) {
        fprintf(stderr, "%d failed\n", g_failed);
        return 1;
    }
    printf("longmath: ok\n");
    return 0;
}
