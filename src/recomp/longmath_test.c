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

int main(void)
{
    int sp = 0;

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

    /* A negative long, signed. -1000080 / 100 is -10000, not the raw product. */
    expect_u("signed -1000080 / 100",
             call_div(fn_0172F, (uint32_t)(int32_t)-1000080, 100, &sp),
             (uint32_t)(int32_t)-10000);
    expect_u("signed divide pops", (uint32_t)sp, 12);
    expect_u("signed truncates toward zero",
             call_div(fn_0172F, (uint32_t)(int32_t)-90, 100, &sp), 0);

    if (g_failed) {
        fprintf(stderr, "%d failed\n", g_failed);
        return 1;
    }
    printf("longmath: ok\n");
    return 0;
}
