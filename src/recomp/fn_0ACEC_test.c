/*
 * Fidelity test for load_palette_retrace (fn_0ACEC).
 * The entry stack is at 8000:F000. Scripted port 0x3DA reads give varied
 * lengths for both retrace waits. Full CPU, full memory and every ordered
 * port I/O and dispatch event are compared with the verbatim lifted body.
 * An additional log records the whole CPU at every event, including IF.
 * Exceeding a case's scripted or expected event count fails immediately.
 */
/* Replace the shared harness's generic port and dispatch recorders with
 * the scripted, bounded recorders below. */
#define port_in8        unused_harness_port_in8
#define port_out8       unused_harness_port_out8
#define recomp_dispatch unused_harness_recomp_dispatch
#include "gen/recomp_all.h"
#include "test/harness.h"
#undef port_in8
#undef port_out8
#undef recomp_dispatch

void load_palette_retrace(CPU *cpu);

enum { EVENT_MAX = 72000 };

typedef struct {
    char kind;
    uint16_t port;
    uint32_t value;
    CPU cpu;
} Event;

static Event events[2][EVENT_MAX];
static int event_count[2];
static int read_count[2], write_count[2];
static uint8_t status_script[1024];
static int status_len;
static int leave_retrace, enter_retrace;
static unsigned expected_bytes;

static int cov_wait[2][2];       /* [loop][0 = repeat, 1 = exit] */
static int cov_wait_length[2][2];/* [loop][0 = immediate exit, 1 = repeated] */
static int cov_direction[2];
static int cov_if[2];
static int cov_upload[2];        /* 0 = repeat, 1 = exit */
static int cov_return[3];        /* 0, 0xFFFF, real address */
static int cov_zero;

static void record(CPU *cpu, char kind, uint16_t port, uint32_t value)
{
    int n = event_count[fid_side];
    if (n >= EVENT_MAX)
        fid_fail("port log limit exceeded");
    Event *e = &events[fid_side][n];
    memset(e, 0, sizeof *e);
    e->kind = kind;
    e->port = port;
    e->value = value;
    e->cpu = *cpu;
    e->cpu.mem = NULL;
    event_count[fid_side]++;
    /* The shared harness also compares ordinary-sized cases. The 65536-byte
     * zero-count cases exceed its log and use the full log above. */
    if (expected_bytes <= 4096)
        fid_rec(cpu, kind, port, value);
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    int n = read_count[fid_side];
    if (port != 0x3DA)
        fid_fail("unexpected input port");
    if (write_count[fid_side] != 0)
        fid_fail("status read after DAC upload began");
    if (n >= status_len)
        fid_fail("more status reads than scripted");
    uint8_t v = status_script[n];
    read_count[fid_side]++;
    record(cpu, 'r', port, v);
    return v;
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val)
{
    if (read_count[fid_side] != status_len)
        fid_fail("DAC write before retrace waits completed");
    if ((unsigned)write_count[fid_side] >= expected_bytes + 1)
        fid_fail("more DAC writes than expected");
    if (cpu->flags & FLAG_IF)
        fid_fail("DAC write with interrupts enabled");
    write_count[fid_side]++;
    record(cpu, 'w', port, val);
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    record(cpu, 'D', (uint16_t)seg, off);
    return 1;
}

static void fn_0ACEC_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ACEC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
L_fn_0ACEC_00001D:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_00001D;  /* jne 0x001D */
L_fn_0ACEC_000022:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0ACEC_000022;   /* je 0x0022 */
    cpu->dx = (uint16_t)(0x3C8);             /* mov dx, 0x3C8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_0ACEC_000030:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000030; /* loop 0x0030 */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->bh)); /* add al, bh */
    mem_write8(cpu, cpu->ds, 0x800, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x800), cpu->al))); /* add byte ds:[0x800], al */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->cl))); /* add byte ds:[bx], cl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->al))); /* add byte ds:[bx], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cl))); /* add byte ds:[bx+si], cl */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dl))); /* add byte ds:[bx+si], dl */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->al))); /* add byte ds:[si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cl))); /* add byte ds:[bx+si], cl */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B57)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word cs:[bx+0x1B57] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5B))); /* mov cx, word cs:[bx+0x1B5B] */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = cpu->di & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5F)); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, word cs:[bx+0x1B5F] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000088;   /* je 0x0088 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
L_fn_0ACEC_000088:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000B7;  /* jne 0x00B7 */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(0x140)); /* mov word cs:[0x1C], 0x140 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0x0);               /* mov di, 0x0 */
L_fn_0ACEC_0000B7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000C8;  /* jne 0x00C8 */
    goto L_fn_0ACEC_0000D0;                  /* jmp 0x00D0 */
    /* nop */                                /* nop */
L_fn_0ACEC_0000C8:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_0ACEC_0000D0:;
    cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)))); /* add cx, word ss:[bp+0x10] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->cx)); /* add di, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov dx, word cs:[bx+0x1B63] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x1); /* test word ss:[bp+0x14], 0x1 */
    if (cc_ne(cpu)) goto L_fn_0ACEC_00012F;  /* jne 0x012F */
L_fn_0ACEC_0000FD:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
    if (cc_e(cpu)) goto L_fn_0ACEC_00011B;   /* je 0x011B */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
L_fn_0ACEC_00010D:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000115;   /* je 0x0115 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_0ACEC_000115:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_00010D; /* loop 0x010D */
    goto L_fn_0ACEC_00011D;                  /* jmp 0x011D */
    /* nop */                                /* nop */
L_fn_0ACEC_00011B:;
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
L_fn_0ACEC_00011D:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000FD;  /* jne 0x00FD */
    goto L_fn_0ACEC_000162;                  /* jmp 0x0162 */
    /* nop */                                /* nop */
L_fn_0ACEC_00012F:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
L_fn_0ACEC_000138:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000149;   /* je 0x0149 */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
L_fn_0ACEC_000140:;
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+0x16] */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000138; /* loop 0x0138 */
    goto L_fn_0ACEC_000153;                  /* jmp 0x0153 */
    /* nop */                                /* nop */
L_fn_0ACEC_000149:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0ACEC_000140;   /* je 0x0140 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000138; /* loop 0x0138 */
L_fn_0ACEC_000153:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_00012F;  /* jne 0x012F */
L_fn_0ACEC_000162:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


static uint8_t status_value(int retrace, int i)
{
    static const uint8_t other[] = {0x00, 0x01, 0xF7, 0x80, 0x04, 0x02, 0x77};
    int k = (i + fid_case) % 8;
    uint8_t bits = k == 7 ? (uint8_t)(fid_rand() & 0xF7) : other[k];
    return (uint8_t)(bits | (retrace ? 0x08 : 0x00));
}

int main(void)
{
    static const int waits[] = {0, 1, 2, 3, 5, 8, 13, 31, 64, 127, 255, 500};
    static const uint16_t counts[] = {
        1, 2, 3, 4, 8, 16, 64, 128, 255, 256,
        201, 1365, 21846, 43691, 2729, 2731
    };
    static const uint16_t indexes[] = {0, 1, 15, 16, 127, 255, 0xAB20, 0xFFFF};
    static const uint16_t offsets[] = {0x1000, 0xFFFF, 0xFFFE, 0, 1, 0x8000};
    static const uint16_t returns[] = {0, 0xFFFF, 0x1234, 1, 0xFFFE, 0x8000};

    fid_init(0x0ACEC0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ip = 0x1B1C;

        int direction = (i >> 0) & 1;
        int interrupts = (i >> 1) & 1;
        if (direction) c.flags |= FLAG_DF; else c.flags = (uint16_t)(c.flags & ~FLAG_DF);
        if (interrupts) c.flags |= FLAG_IF; else c.flags = (uint16_t)(c.flags & ~FLAG_IF);
        c.dir = direction;

        if (i < 144) {
            leave_retrace = waits[i / 12];
            enter_retrace = waits[i % 12];
        } else {
            leave_retrace = (int)(fid_rand() % 12);
            enter_retrace = (int)(fid_rand() % 12);
        }
        status_len = 0;
        for (int k = 0; k < leave_retrace; k++)
            status_script[status_len++] = status_value(1, k);
        status_script[status_len++] = status_value(0, leave_retrace);
        for (int k = 0; k < enter_retrace; k++)
            status_script[status_len++] = status_value(0, k + 1);
        status_script[status_len++] = status_value(1, enter_retrace + 1);

        uint16_t count;
        if (i < 16) {
            count = counts[i];
        } else if (i == 16 || i == 17) {
            count = 0;       /* loop runs 65536 times */
        } else if (i == 18 || i == 19) {
            count = 21846;   /* times 3 wraps to 2 */
        } else if (i % 20 == 0) {
            count = (uint16_t)(1 + fid_rand() % 2200);
        } else {
            count = (uint16_t)(1 + fid_rand() % 256);
        }
        if (i == 20 || i == 21) count = 21845; /* times 3 = 65535 bytes */
        expected_bytes = (uint16_t)(count * 3u);
        if (expected_bytes == 0)
            expected_bytes = 65536;

        uint16_t index = i < 2000 ? indexes[i % 8] : fid_rand16();
        uint16_t offset = i % 3 == 0 ? offsets[(i / 3) % 6] : fid_rand16();
        uint16_t segment = 0x6000;
        if (i % 11 == 0) segment = 0x8000; /* read back from the stack area */
        if (i % 11 == 0) offset = 0xEFF0;
        uint16_t ret_ip = returns[(i / 4) % 6];
        uint16_t ret_cs = i % 2 ? 0x0F0B : fid_rand16();

        fid_poke16(c.ss, c.sp, ret_ip);
        fid_poke16(c.ss, (uint16_t)(c.sp + 2), ret_cs);
        fid_poke16(c.ss, (uint16_t)(c.sp + 4), index);
        fid_poke16(c.ss, (uint16_t)(c.sp + 6), count);
        fid_poke16(c.ss, (uint16_t)(c.sp + 8), offset);
        fid_poke16(c.ss, (uint16_t)(c.sp + 10), segment);

        memset(event_count, 0, sizeof event_count);
        memset(read_count, 0, sizeof read_count);
        memset(write_count, 0, sizeof write_count);

        fid_run(fn_0ACEC_lifted, (i & 1) ? fn_0ACEC : load_palette_retrace, &c);

        if (event_count[0] != event_count[1])
            fid_fail("full event count differs");
        for (int k = 0; k < event_count[0]; k++) {
            const Event *a = &events[0][k];
            const Event *b = &events[1][k];
            if (a->kind != b->kind || a->port != b->port || a->value != b->value ||
                memcmp(&a->cpu, &b->cpu, sizeof a->cpu) != 0) {
                fprintf(stderr, "case %d: full event %d differs\n", fid_case - 1, k);
                fid_report_cpu(&a->cpu, &b->cpu);
                return 1;
            }
        }

        /* Independent check of the expected sequence, for both sides. */
        for (int s = 0; s < 2; s++) {
            int dispatch = ret_ip != 0 && ret_ip != 0xFFFF;
            int total = status_len + 1 + (int)expected_bytes + dispatch;
            if (event_count[s] != total)
                fid_fail("unexpected event count");
            for (int k = 0; k < status_len; k++) {
                const Event *e = &events[s][k];
                if (e->kind != 'r' || e->port != 0x3DA || e->value != status_script[k])
                    fid_fail("retrace read sequence");
            }
            const Event *idx = &events[s][status_len];
            if (idx->kind != 'w' || idx->port != 0x3C8 || idx->value != (index & 0xFF))
                fid_fail("DAC index write");
            for (unsigned k = 0; k < expected_bytes; k++) {
                const Event *e = &events[s][status_len + 1 + (int)k];
                uint16_t off = (uint16_t)(direction ? offset - k : offset + k);
                uint8_t want = fid_mem[s][SEG_OFF(segment, off)];
                if (e->kind != 'w' || e->port != 0x3C9 || e->value != want)
                    fid_fail("DAC data write");
            }
            if (dispatch) {
                const Event *e = &events[s][total - 1];
                if (e->kind != 'D' || e->port != ret_cs || e->value != ret_ip ||
                    !(e->cpu.flags & FLAG_IF))
                    fid_fail("return dispatch");
            }
        }

        cov_wait_length[0][leave_retrace != 0]++;
        cov_wait_length[1][enter_retrace != 0]++;
        cov_wait[0][1]++;
        cov_wait[1][1]++;
        if (leave_retrace) cov_wait[0][0]++;
        if (enter_retrace) cov_wait[1][0]++;
        cov_direction[direction]++;
        cov_if[interrupts]++;
        if (expected_bytes > 1) cov_upload[0]++;
        cov_upload[1]++;
        cov_return[ret_ip == 0 ? 0 : ret_ip == 0xFFFF ? 1 : 2]++;
        if (expected_bytes == 65536) cov_zero++;
    }

    if (!cov_zero)
        fid_fail("missing zero-count coverage");
    for (int k = 0; k < 2; k++) {
        if (!cov_direction[k] || !cov_if[k] || !cov_upload[k])
            fid_fail("missing direction, interrupt or upload coverage");
        for (int j = 0; j < 2; j++)
            if (!cov_wait[k][j] || !cov_wait_length[k][j])
                fid_fail("missing retrace coverage");
    }
    for (int k = 0; k < 3; k++)
        if (!cov_return[k])
            fid_fail("missing return coverage");

    printf("retraces: leave immediate/repeated %d/%d, enter immediate/repeated %d/%d; "
           "DF clear/set %d/%d; IF clear/set %d/%d; returns 0/FFFF/real %d/%d/%d; "
           "65536-byte uploads %d\n",
           cov_wait_length[0][0], cov_wait_length[0][1],
           cov_wait_length[1][0], cov_wait_length[1][1],
           cov_direction[0], cov_direction[1], cov_if[0], cov_if[1],
           cov_return[0], cov_return[1], cov_return[2], cov_zero);
    fid_done("fn_0ACEC");
    return 0;
}
