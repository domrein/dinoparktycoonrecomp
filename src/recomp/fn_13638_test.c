/*
 * Fidelity test for dialog_park_loop (fn_13638).
 * Far function, no arguments; stack at 8000:F000. Callee stubs drive the
 * 32-bit tick count ds:[0x25A]:ds:[0x258]. Three quarters of the cases are
 * scripted: zero, one or several wait iterations, 16- and 32-bit tick wraps,
 * negative delays and 1..3 outer frames; the recorded calls are checked
 * against the exact expected sequence, counts and arguments. The other
 * quarter mutates every global the loop re-reads after a call, including
 * the clock and the frame delay, and is bounded to 8 wait iterations and
 * 4 frames. Full CPU, full memory image and event logs are compared against
 * a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "dgroup.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dialog_park_loop(CPU *cpu);

static int scripted;
static int frames_wanted;
static uint32_t initial_ticks;
static uint16_t initial_delay;
static int advance_before_check;    /* 0 none, 1 exact delay, 2 high-word jump */
static int plan_waits[4];           /* scripted iterations for each frame */

static struct {
    int frame;
    int inner;
} st;

static uint32_t get_ticks(CPU *cpu)
{
    return mem_read16(cpu, cpu->ds, 0x258) |
           ((uint32_t)mem_read16(cpu, cpu->ds, 0x25A) << 16);
}

static void set_ticks(CPU *cpu, uint32_t t)
{
    mem_write16(cpu, cpu->ds, 0x258, (uint16_t)t);
    mem_write16(cpu, cpu->ds, 0x25A, (uint16_t)(t >> 16));
}

static uint32_t saved_ticks(CPU *cpu)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4)) |
           ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2)) << 16);
}

static void random_mutation(CPU *cpu, uint32_t addr)
{
    uint32_t r = fid_input();
    fid_rec(cpu, 'R', addr, 0);
    r = fid_input() ^ (r >> 7) ^ addr;
    switch (r % 8) {
    case 0:
        set_ticks(cpu, get_ticks(cpu) + ((r >> 4) % 4));
        break;
    case 1: {
        static const uint16_t delays[] = { 0, 1, 2, 3, 5, 0x7FFF, 0x8000, 0xFFFF, 0xFFFE };
        mem_write16(cpu, cpu->ds, 0x3C69, delays[(r >> 4) % 9]);
        break;
    }
    case 2:
        mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)((r >> 4) & 0x81));
        break;
    case 3:
        mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)((r >> 4) & 3));
        break;
    case 4:
        mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(r >> 8));
        break;
    case 5:
        mem_write16(cpu, cpu->ds, DG_SCAN, (uint16_t)(r >> 8));
        break;
    case 6:
        /* Go backwards or jump a whole high-word boundary sometimes. */
        if ((r >> 4) & 1)
            set_ticks(cpu, saved_ticks(cpu) - 1u - ((r >> 5) % 3));
        else
            set_ticks(cpu, get_ticks(cpu) + 0x10000u);
        break;
    default:
        break;
    }
}

static void call(CPU *cpu, uint32_t addr)
{
    fid_stub(cpu, addr, 1);
    if (!scripted) {
        random_mutation(cpu, addr);
        return;
    }
    /* Scripted mode still changes globals, in ways that keep the timing
     * plan predictable. */
    if (addr == 0x0C029)
        mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(0x100 + st.frame));
    if (addr == 0x0B5A0)
        mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(0x200 + st.frame));
}

void fn_031FF(CPU *cpu)
{
    call(cpu, 0x031FF);
    if (scripted)
        set_ticks(cpu, initial_ticks);
}

void fn_1005A(CPU *cpu) { call(cpu, 0x1005A); }
void fn_0F6A4(CPU *cpu) { call(cpu, 0x0F6A4); }
void fn_07A6D(CPU *cpu) { call(cpu, 0x07A6D); }

void fn_135AA(CPU *cpu) { call(cpu, 0x135AA); }
void fn_0C029(CPU *cpu) { call(cpu, 0x0C029); }

void fn_06939(CPU *cpu)
{
    call(cpu, 0x06939);
    st.inner = 0;
    if (scripted) {
        uint32_t s = saved_ticks(cpu);
        if (plan_waits[st.frame] == 0) {
            if (advance_before_check != 2 && initial_delay != 0 && initial_delay < 0x8000)
                set_ticks(cpu, s + initial_delay);
            else if (advance_before_check == 2)
                set_ticks(cpu, s + 0x10000u);
            else
                set_ticks(cpu, s);
        } else {
            set_ticks(cpu, s);
        }
    }
}

void fn_06C43(CPU *cpu) { call(cpu, 0x06C43); }

void fn_072B0(CPU *cpu)
{
    call(cpu, 0x072B0);
    st.inner++;
    if (scripted) {
        int n = plan_waits[st.frame];
        uint32_t s = saved_ticks(cpu);
        if (st.inner < n) {
            /* Still short of the delay: spread the elapsed ticks out. */
            uint32_t partial = (uint32_t)st.inner * (initial_delay - 1u) / (uint32_t)n;
            set_ticks(cpu, s + partial);
        } else {
            /* Sometimes land exactly on the delay, sometimes overshoot. */
            uint32_t extra = (uint32_t)((fid_case + st.frame) % 3 == 0);
            set_ticks(cpu, s + initial_delay + extra);
        }
    } else if (st.inner >= 8) {
        set_ticks(cpu, saved_ticks(cpu));
        mem_write16(cpu, cpu->ds, 0x3C69, 0);
    }
    if (st.inner > 100)
        fid_fail("wait did not end");
}

void fn_0B5A0(CPU *cpu) { call(cpu, 0x0B5A0); }

void park_frame(CPU *cpu)
{
    call(cpu, 0x1C2A6);
    if (scripted) {
        mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)((fid_case + st.frame) % 2));
        /* Time spent in the park frame: the next wait measures from the
         * clock saved just before this frame. */
        set_ticks(cpu, get_ticks(cpu) + 1u);
    }
}

void fn_0B4E7(CPU *cpu)
{
    call(cpu, 0x0B4E7);
    st.frame++;
    int done;
    if (scripted)
        done = st.frame >= frames_wanted;
    else
        done = st.frame >= frames_wanted || (fid_input() % 5 == 0);
    mem_write16(cpu, cpu->ds, DG_RESULT, done ? (uint16_t)(0x10 + st.frame) : 0);
}

void fn_07C26(CPU *cpu)
{
    call(cpu, 0x07C26);
    /* The return value is read again after this call. */
    mem_write16(cpu, cpu->ds, DG_SCAN, 0x55);
    mem_write16(cpu, cpu->ds, DG_RESULT,
                (uint16_t)(mem_read16(cpu, cpu->ds, DG_RESULT) + 1));
}

static void fn_13638_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13638");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13638_000011;   /* ja 0x0011 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13638_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    mem_write16(cpu, cpu->ds, 0x42A6, (uint16_t)(0x0)); /* mov word ds:[0x42A6], 0x0 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1005A(cpu);                           /* call 0F0B:0FAA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (cc_e(cpu)) goto L_fn_13638_000041;   /* je 0x0041 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
L_fn_13638_000041:;
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A6D(cpu);                           /* call 0693:113D */
L_fn_13638_00004C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_135AA(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C029(cpu);                           /* call 0B29:0D99 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    goto L_fn_13638_00007A;                  /* jmp 0x007A */
L_fn_13638_00006A:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_072B0(cpu);                           /* call 0693:0980 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_13638_00007A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C69)); /* mov ax, word ds:[0x3C69] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub cx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 16)); /* sbb bx, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->dx, cpu->bx);      /* cmp dx, bx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_13638_00006A;   /* jg 0x006A */
    if (cc_ne(cpu)) goto L_fn_13638_000096;  /* jne 0x0096 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_13638_00006A;   /* ja 0x006A */
L_fn_13638_000096:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B5A0(cpu);                           /* call 0B29:0310 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    park_frame(cpu);                        /* call 1B5D:0CD6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B4E7(cpu);                           /* call 0B29:0257 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A6), 0x0); /* cmp word ds:[0x42A6], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_13638_00004C;   /* je 0x004C */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C26(cpu);                           /* call 07AC:0166 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A6)); /* mov ax, word ds:[0x42A6] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


static void run_lifted(CPU *cpu)
{
    memset(&st, 0, sizeof st);
    fn_13638_lifted(cpu);
}

static void run_cleaned(CPU *cpu)
{
    memset(&st, 0, sizeof st);
    if (fid_case % 2)
        fn_13638(cpu);
    else
        dialog_park_loop(cpu);
}

static int seen_waits[3];   /* 0, 1, several */
static int seen_wrap16, seen_wrap32;
static int seen_frames[5];

typedef struct {
    uint32_t addr;
    int nargs;
    uint16_t arg0, arg1;
} Expect;

static Expect expected[256];
static int nexpected;

static void expect(uint32_t addr)
{
    expected[nexpected++] = (Expect){ addr, 0, 0, 0 };
}

static void expect1(uint32_t addr, uint16_t a)
{
    expected[nexpected++] = (Expect){ addr, 1, a, 0 };
}

static void check_scripted(int side, int stack_hit, int fade, uint8_t page)
{
    const FidEv *ev;
    int n = fid_events(side, &ev);
    nexpected = 0;
    if (stack_hit) expect(0x031FF);
    expect1(0x1005A, (uint16_t)((initial_ticks >> 16) & 0xFF00));
    if (fade) expect(0x0F6A4);
    expect(0x07A6D);
    for (int f = 0; f < frames_wanted; f++) {
        uint8_t p = f == 0 ? page : (uint8_t)((fid_case - 1 + f - 1) % 2);   /* fid_run advanced fid_case */
        expect1(0x135AA, p == 0 ? 1 : 0);
        expect(0x0C029);
        expect(0x06939);
        for (int w = 0; w < plan_waits[f]; w++) {
            expect(0x06C43);
            expect1(0x072B0, 0);
        }
        expect(0x06C43);
        expect(0x0B5A0);
        expected[nexpected++] = (Expect){ 0x1C2A6, 2, (uint16_t)(0x200 + f), 0 };
        expect(0x0B4E7);
    }
    expect(0x07C26);

    int k = 0;
    for (int j = 0; j < n; j++) {
        if (ev[j].kind != 'C')
            continue;
        if (k >= nexpected || ev[j].a != expected[k].addr) {
            fprintf(stderr, "call %d: got %x, expected %x\n", k, ev[j].a,
                    k < nexpected ? expected[k].addr : 0);
            fid_fail("unexpected call sequence");
        }
        for (int a = 0; a < expected[k].nargs; a++) {
            uint16_t want = a == 0 ? expected[k].arg0 : expected[k].arg1;
            if (j + 1 + a >= n || ev[j + 1 + a].kind != 'a' || ev[j + 1 + a].b != want)
                fid_fail("unexpected call argument");
        }
        k++;
    }
    if (k != nexpected)
        fid_fail("missing calls");
}

int main(void)
{
    fid_init(0x13638001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        scripted = (i % 4) != 3;
        int scenario = (i - i / 4) % 10;
        frames_wanted = scripted ? 1 + (i % 3) : 1 + (int)(fid_rand() % 4);
        initial_ticks = fid_rand() & 0x00FFFFFFu;
        if (fid_rand() % 2)
            initial_ticks |= (uint32_t)(fid_rand() & 0xFF) << 24;
        initial_delay = (uint16_t)(2 + fid_rand() % 7);
        advance_before_check = 0;

        memset(plan_waits, 0, sizeof plan_waits);
        if (scripted) {
            for (int f = 0; f < frames_wanted; f++) {
                switch (scenario) {
                case 0: plan_waits[f] = 0; initial_delay = 0; break;
                case 1: plan_waits[f] = 0; initial_delay = (i & 1) ? 0x8000 : 0xFFFF; break;
                case 2: plan_waits[f] = 1; if (i & 1) initial_delay = 1; break;
                case 3: plan_waits[f] = 2 + (int)(fid_rand() % 5); break;
                case 4: plan_waits[f] = 2 + (int)(fid_rand() % 4); break;
                case 5: plan_waits[f] = 1 + (int)(fid_rand() % 4); break;
                case 6: plan_waits[f] = 0; advance_before_check = 1; break;
                case 7: plan_waits[f] = 0; advance_before_check = 2; break;
                case 8: plan_waits[f] = 1; initial_delay = 0x7FFF; break;
                default: plan_waits[f] = f % 3; break;
                }
            }
            if (scenario == 4)
                initial_ticks = 0x0001FFFFu - 1u;
            if (scenario == 5 || scenario == 8)
                initial_ticks = 0xFFFFFFFFu - (uint32_t)(i % 2);
            if (scenario == 6 && (i & 1))
                initial_ticks = 0xFFFFFFFFu;   /* pre-check advance across 32-bit wrap */
        } else {
            static const uint32_t starts[] = { 0, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x0000FFFFu, 0x7FFFFFFFu, 0x80000000u };
            static const uint16_t delays[] = { 0, 1, 2, 3, 4, 0x7FFF, 0x8000, 0xFFFF };
            if (fid_rand() % 2)
                initial_ticks = starts[fid_rand() % 6];
            initial_delay = delays[fid_rand() % 8];
        }

        fid_poke16(c.ds, 0x258, (uint16_t)initial_ticks);
        fid_poke16(c.ds, 0x25A, (uint16_t)(initial_ticks >> 16));
        fid_poke16(c.ds, 0x3C69, initial_delay);
        int stack_hit = (i % 5) == 0;
        fid_poke16(c.ds, DG_STACK_LIM, stack_hit ? 0x0100 : 0xFFFF);
        uint8_t fade = (uint8_t)((i / 2) % 2 ? (i & 1 ? 0x80 : 1) : 0);
        uint8_t page = (uint8_t)((i / 3) % 3);
        fid_poke8(c.ds, 0x3DF2, fade);
        fid_poke8(c.ds, 0x4292, page);
        fid_poke16(c.ds, DG_SCROLL, fid_rand16());
        fid_poke16(c.ds, DG_SCAN, 0x1234);
        fid_poke16(c.ds, DG_RESULT, 0x5678);
        fid_poke16(c.ds, 0x4295, 0x9ABC);
        if (stack_hit && scripted) {
            /* The stack-check stub restores the initial clock. */
            fid_poke16(c.ds, 0x258, (uint16_t)(initial_ticks ^ 0x55));
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x10AE, ret_ip);
        fid_run(run_lifted, run_cleaned, &c);

        for (int s = 0; s < 2; s++) {
            CPU view = c;
            view.mem = fid_mem[s];
            if (scripted)
                check_scripted(s, stack_hit, fade, page);
            if (mem_read16(&view, c.ds, DG_RESULT) != (uint16_t)(0x10 + st.frame + 1))
                fid_fail("wrong dialog result");
        }

        /* Count wait iterations of each frame from the cleaned call log. */
        const FidEv *ev;
        int n = fid_events(1, &ev);
        int w = 0;
        for (int j = 0; j < n; j++) {
            if (ev[j].kind != 'C')
                continue;
            if (ev[j].a == 0x072B0)
                w++;
            else if (ev[j].a == 0x0B5A0) {
                seen_waits[w == 0 ? 0 : w == 1 ? 1 : 2]++;
                w = 0;
            }
        }
        if (st.frame >= 1 && st.frame <= 4)
            seen_frames[st.frame]++;
        else
            fid_fail("frame count out of range");

        CPU view = c;
        view.mem = fid_mem[1];
        view.bp = (uint16_t)(c.sp - 2);   /* the frame left behind */
        uint32_t end = saved_ticks(&view);
        if ((end >> 16) != (initial_ticks >> 16))
            seen_wrap16++;
        if (end < initial_ticks)
            seen_wrap32++;
    }
    printf("waits: zero %d, one %d, several %d; low-word carries %d, 32-bit wraps %d\n",
           seen_waits[0], seen_waits[1], seen_waits[2], seen_wrap16, seen_wrap32);
    for (int k = 0; k < 3; k++)
        if (!seen_waits[k])
            fid_fail("missing wait coverage");
    if (!seen_wrap16 || !seen_wrap32)
        fid_fail("missing wrap coverage");
    for (int k = 1; k <= 4; k++)
        if (!seen_frames[k])
            fid_fail("missing frame coverage");
    fid_done("fn_13638");
    return 0;
}
