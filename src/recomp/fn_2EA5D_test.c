/*
 * Fidelity test for check_network_use_stamp (fn_2EA5D).
 * Far function, no arguments. fn_01673 (get date), fn_01686 (get time)
 * and fn_031FF are recording stubs. fn_01673 / fn_01686 fill the date
 * (year 1980..2019, day 1..31, month 1..12) and time (hour 0..23,
 * minute 0..59) they are given a pointer to. The stamp ds:0xCD60..0xCD63
 * is built from those values: year 0 (no stamp), the same day, a
 * different year, month or day, or the same day with the stamp minute
 * up to 39 minutes before or 20..49 minutes after the current minute,
 * so every return path (year 0, date mismatch, age < 30, age >= 30)
 * occurs. ds:[0x3DE4] is 0 on a quarter of the cases. The stack is at
 * 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

/* fn_01673 / fn_01686: far; record like the stub, then fill the
 * ss:ptr argument (year word, day byte, month byte / minutes, hours). */
static uint16_t t_year, t_day, t_month, t_min, t_hour;
static void fill_ptr_args(CPU *cpu, uint16_t *seg, uint16_t *off)
{
    *off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    *seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
}
void fn_01673(CPU *cpu)
{
    uint16_t seg, off;
    fill_ptr_args(cpu, &seg, &off);
    fid_stub(cpu, 0x01673, 1);
    mem_write16(cpu, seg, off, t_year);
    mem_write8(cpu, seg, (uint16_t)(off + 2), (uint8_t)t_day);
    mem_write8(cpu, seg, (uint16_t)(off + 3), (uint8_t)t_month);
}
void fn_01686(CPU *cpu)
{
    uint16_t seg, off;
    fill_ptr_args(cpu, &seg, &off);
    fid_stub(cpu, 0x01686, 1);
    mem_write8(cpu, seg, off, (uint8_t)t_min);
    mem_write8(cpu, seg, (uint16_t)(off + 1), (uint8_t)t_hour);
}

void check_network_use_stamp(CPU *cpu);
static void fn_2EA5D_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EA5D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2EA5D_000011;   /* ja 0x0011 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2EA5D_000011:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01673(cpu);                           /* call 0000:1673 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01686(cpu);                           /* call 0000:1686 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD63)); /* mov al, byte ds:[0xCD63] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2EA5D_00003E;  /* jne 0x003E */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EA5D_00003E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD63)); /* mov al, byte ds:[0xCD63] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7BC)); /* add ax, 0x7BC */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
    if (cc_ne(cpu)) goto L_fn_2EA5D_000070;  /* jne 0x0070 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCD62)); /* mov dx, word ds:[0xCD62] */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
    { uint16_t _r = cpu->dx & 0xF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xF */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_ne(cpu)) goto L_fn_2EA5D_000070;  /* jne 0x0070 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD62)); /* mov dl, byte ds:[0xCD62] */
    { uint16_t _r = cpu->dx & 0x1F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x1F */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_e(cpu)) goto L_fn_2EA5D_000077;   /* je 0x0077 */
L_fn_2EA5D_000070:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EA5D_000077:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD61)); /* mov al, byte ds:[0xCD61] */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCD60)); /* mov dx, word ds:[0xCD60] */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
    { uint16_t _r = cpu->dx & 0x3F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x3F */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov al, byte ss:[bp+-0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov dl, byte ss:[bp+-0xB] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->bx = (uint16_t)(0x3C);              /* mov bx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* sub ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0x1E);         /* cmp ax, 0x1E */
    if (cc_b(cpu)) goto L_fn_2EA5D_0000C0;   /* jb 0x00C0 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EA5D_0000C0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2EA5D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        t_year = (uint16_t)(1980 + fid_rand() % 40);
        t_day = (uint16_t)(1 + fid_rand() % 31);
        t_month = (uint16_t)(1 + fid_rand() % 12);
        t_hour = (uint16_t)(fid_rand() % 24);
        t_min = (uint16_t)(fid_rand() % 60);
        uint16_t sy = (uint16_t)(t_year - 0x7BC), sd = t_day, sm = t_month;
        uint16_t sh = t_hour, sn = t_min;
        switch (i % 6) {
        case 0: sy = 0; break;                       /* no stamp */
        case 1: break;                               /* same day */
        case 2: sy = (uint16_t)(sy + 1); break;      /* year differs */
        case 3: sm = (uint16_t)(sm ^ 1); break;      /* month differs */
        case 4: sd = (uint16_t)(sd ^ 1); break;      /* day differs */
        default: sn = (uint16_t)((sn + 20 + fid_rand() % 30) % 60); break;
        }
        if (i % 6 == 1 || i % 6 == 5)
            sn = (uint16_t)((t_min + 60 - fid_rand() % 40) % 60);
        fid_poke16(c.ds, 0xCD62, (uint16_t)((sd & 0x1F) | ((sm & 0xF) << 5) | ((sy & 0x7F) << 9)));
        fid_poke16(c.ds, 0xCD60, (uint16_t)(((sn & 0x3F) << 5) | ((sh & 0x1F) << 11) | (fid_rand() & 0x1F)));
        fid_run(fn_2EA5D_lifted, check_network_use_stamp, &c);
    }
    fid_done("fn_2EA5D");
    return 0;
}
