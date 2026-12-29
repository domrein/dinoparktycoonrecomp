#include "recomp_all.h"

/* disaster_events (fn_2CD45), linear 0x2CD45, is in disaster_events.c. */

/* remove_escaped_pen_dinos (fn_2D269), linear 0x2D269, is in remove_escaped_pen_dinos.c. */

/* format_count_or_article (fn_2D2FC), linear 0x2D2FC, is cleaned in format_count_or_article.c. */

/* plural_suffix_for_name (fn_2D34A), linear 0x2D34A, is cleaned in plural_suffix_for_name.c. */

/* check_dino_escapes (fn_2D380), linear 0x2D380, is in check_dino_escapes.c. */

/* clear_species_pool (fn_2D760), linear 0x2D760, is cleaned in clear_species_pool.c. */

/* add_species_to_pool (fn_2D772), linear 0x2D772, is cleaned in add_species_to_pool.c. */

/* take_random_species_from_pool (fn_2D79A), linear 0x2D79A, is cleaned in take_random_species_from_pool.c. */

/* species_pool_count (fn_2D808), linear 0x2D808, is cleaned in species_pool_count.c. */

/* end_quarter (fn_2D817), linear 0x2D817, is in end_quarter.c. */

/* carnivore_eats_neighbour (fn_2DB46), linear 0x2DB46, is in carnivore_eats_neighbour.c. */

/* daily_simulation_step (fn_2DC93), linear 0x2DC93, is in daily_simulation_step.c. */

/* monthly_loan_payment (fn_2E3ED), linear 0x2E3ED, is in monthly_loan_payment.c. */

/* sell_park_value (fn_2E46F), linear 0x2E46F, is in sell_park_value.c. */

/* end_park_session (fn_2E598), linear 0x2E598, is cleaned in end_park_session.c. */

/* show_memory_error (fn_2E5C1), linear 0x2E5C1, is cleaned in show_memory_error.c. */

/* fn_2E634 (init_swap_file) moved to src/recomp/init_swap_file.c */

/* fn_2E79A (verify_product_license) moved to src/recomp/verify_product_license.c */

/* fn_2E89F (acquire_network_use_stamp) moved to src/recomp/acquire_network_use_stamp.c */

/* write_network_use_stamp, linear 0x2E927, is cleaned in write_network_use_stamp.c. */

/* default_drive_is_remote, linear 0x2EA04, is cleaned in default_drive_is_remote.c. */

/* check_network_use_stamp, linear 0x2EA5D, is cleaned in check_network_use_stamp.c. */

/* fn_2EB23 (read_product_pf) moved to src/recomp/read_product_pf.c */

/* fn_2EBB5 (write_product_pf) moved to src/recomp/write_product_pf.c */

/* fn_2EC25 (show_disk_damaged_error) moved to src/recomp/show_disk_damaged_error.c */

/* fn_2EC83 (show_bad_duplication_error) moved to src/recomp/show_bad_duplication_error.c */

/* fn_2ECCD (show_demo_expired_error) moved to src/recomp/show_demo_expired_error.c */

/* fn_2ED17 (show_network_in_use_error) moved to src/recomp/show_network_in_use_error.c */

/* press_any_key_and_exit, linear 0x2EDA3, is cleaned in press_any_key_and_exit.c. */

/* fn_2EE1A (init_memory_manager) moved to src/recomp/init_memory_manager.c */

/* fn_2EEFF (shutdown_memory_manager) moved to src/recomp/shutdown_memory_manager.c */

/* alloc_handle, linear 0x2EF2B, is cleaned in alloc_handle.c. */

/* alloc_mem, linear 0x2EFE1, is cleaned in alloc_mem.c. */

/* find_heap_paragraphs (fn_2F041), linear 0x2F041, is cleaned in find_heap_paragraphs.c. */

void fn_2F079(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F079");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->cx = _o; cpu->es = _s; } /* les cx, word ss:[bp+0xC] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_2EE1);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2EF2B(cpu);                           /* call 0xFEB2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->dx; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, dx */
    if (cc_e(cpu)) goto L_fn_2F079_00003F;   /* je 0x003F */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, cpu->si); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[si] */
L_fn_2F079_000031:;
    push16(cpu, cpu->ax);                    /* push ax */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_2F079_000042;   /* je 0x0042 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000031;                  /* jmp 0x0031 */
L_fn_2F079_00003F:;
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2F079_000042:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F0CD(cpu);                           /* call 0x0054 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
L_fn_2F079_000057:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F079_000062;  /* jne 0x0062 */
    goto L_fn_2F079_00020C;                  /* jmp 0x020C */
L_fn_2F079_000062:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F079_000071;   /* je 0x0071 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000057;                  /* jmp 0x0057 */
L_fn_2F079_000071:;
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F079_00007A;  /* jne 0x007A */
    goto L_fn_2F079_00020C;                  /* jmp 0x020C */
L_fn_2F079_00007A:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp bx, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F079_00008A;  /* jne 0x008A */
    goto L_fn_2F079_00020C;                  /* jmp 0x020C */
L_fn_2F079_00008A:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, 0x8) & 0x20); /* test byte ds:[0x8], 0x20 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_e(cpu)) goto L_fn_2F079_000098;   /* je 0x0098 */
    goto L_fn_2F079_000138;                  /* jmp 0x0138 */
L_fn_2F079_000098:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov cx, word ds:[0x2] */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9E2(cpu);                           /* call 0x0969 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->si)); /* mov word es:[0x0], si */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F079_000131;   /* je 0x0131 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_e(cpu)) goto L_fn_2F079_000110;   /* je 0x0110 */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
    goto L_fn_2F079_000131;                  /* jmp 0x0131 */
    /* nop */                                /* nop */
L_fn_2F079_000110:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F079_000131;   /* je 0x0131 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->cx)); /* mov word es:[0x0], cx */
L_fn_2F079_000131:;
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000071;                  /* jmp 0x0071 */
L_fn_2F079_000138:;
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
L_fn_2F079_000140:;
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F079_00016B;   /* je 0x016B */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, 0x8)); /* mov al, byte es:[0x8] */
    { uint8_t _r = cpu->al & 0xA0; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xA0 */
    flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2F079_000140;  /* jne 0x0140 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_2F079_000140;   /* ja 0x0140 */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_2F079_000140;   /* jb 0x0140 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000140;                  /* jmp 0x0140 */
L_fn_2F079_00016B:;
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2F079_00017D;  /* jne 0x017D */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000057;                  /* jmp 0x0057 */
L_fn_2F079_00017D:;
    cpu->es = (uint16_t)(cpu->si);           /* mov es, si */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, mem_read16(cpu, cpu->es, 0x2)); /* push word es:[0x2] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 0x1)); /* sub cx, 0x1 */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9E2(cpu);                           /* call 0x0969 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(cpu->es);           /* mov si, es */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->si)); /* mov word es:[di+0x2], si */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0x0392 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_e(cpu)) goto L_fn_2F079_0001DF;   /* je 0x01DF */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_ne(cpu)) goto L_fn_2F079_0001E4;  /* jne 0x01E4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[0x2] */
L_fn_2F079_0001DF:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000057;                  /* jmp 0x0057 */
L_fn_2F079_0001E4:;
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->dx)); /* mov word es:[0x0], dx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F079_000138;                  /* jmp 0x0138 */
L_fn_2F079_00020C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->sp += 2; return;                    /* ret */
}

/* compact_heap_far (fn_2F0C3), linear 0x2F0C3, is cleaned in compact_heap_far.c. */

/* compact_heap, linear 0x2F0CD, is cleaned in compact_heap.c. */

/* free_handle, linear 0x2F28C, is cleaned in free_handle.c. */

/* free_mem, linear 0x2F30B, is cleaned in free_mem.c. */

/* alloc_heap_block, linear 0x2F33A, is cleaned in alloc_heap_block.c. */

/* fn_2F3C6 (discard_purgeable_blocks) moved to src/recomp/discard_purgeable_blocks.c */

/* free_heap_block, linear 0x2F40B, is cleaned in free_heap_block.c. */

/* clear_block_header, linear 0x2F48A, is cleaned in clear_block_header.c. */

/* lock_handle, linear 0x2F498, is cleaned in lock_handle.c. */

/* lock_resident_handle (fn_2F55B), linear 0x2F55B, is cleaned in lock_resident_handle.c. */

/* handle_block_size (fn_2F576), linear 0x2F576, is cleaned in handle_block_size.c. */

/* unlock_handle, linear 0x2F5A7, is cleaned in unlock_handle.c. */

/* fn_2F603 (get_heap_stats) moved to src/recomp/get_heap_stats.c */

/* fn_2F6A1 (resize_handle_block) moved to src/recomp/resize_handle_block.c */

/* fn_2F831 (realloc_mem) moved to src/recomp/realloc_mem.c */

/* fn_2F87F (swap_out_heap_blocks) moved to src/recomp/swap_out_heap_blocks.c */

/* init_block_table, linear 0x2F984, is cleaned in init_block_table.c. */

void fn_2F9A6(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F9A6");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE))); /* mov ax, word ds:[si+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_2F9A6_000005:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0xFFFF)); /* mov word es:[bx], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[si+0xC] */
    flags_cmp16(cpu, cpu->ax, 0xFFFE);       /* cmp ax, 0xFFFE */
    if (cc_e(cpu)) goto L_fn_2F9A6_000019;   /* je 0x0019 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F9A6_000005;                  /* jmp 0x0005 */
L_fn_2F9A6_000019:;
    cpu->sp += 2; return;                    /* ret */
}

/* find_free_table_slot, linear 0x2F9C0, is cleaned in find_free_table_slot.c. */

/* copy_huge_words, linear 0x2F9E2, is cleaned in copy_huge_words.c. */

void fn_2FA1A(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FA1A");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_l(cpu)) goto L_fn_2FA1A_000032;   /* jl 0x0032 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_b(cpu)) goto L_fn_2FA1A_000018;   /* jb 0x0018 */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
L_fn_2FA1A_000018:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
    cpu->ah = (uint8_t)(0x43);               /* mov ah, 0x43 */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    mem_write16(cpu, cpu->ds, 0x7467, (uint16_t)(cpu->dx)); /* mov word ds:[0x7467], dx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    goto L_fn_2FA1A_000033;                  /* jmp 0x0033 */
    /* nop */                                /* nop */
L_fn_2FA1A_000032:;
    cpu->flags |= FLAG_CF;                   /* stc */
L_fn_2FA1A_000033:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FA52(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FA52");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7467)); /* mov dx, word ds:[0x7467] */
    cpu->ah = (uint8_t)(0x45);               /* mov ah, 0x45 */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FA5B(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FA5B");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x746B, (uint16_t)(cpu->dx)); /* mov word ds:[0x746B], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FA5B_000014:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xFF65 */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FA5B_000029;   /* je 0x0029 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    goto L_fn_2FA5B_00002B;                  /* jmp 0x002B */
    /* nop */                                /* nop */
L_fn_2FA5B_000029:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FA5B_00002B:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x746B)); /* cmp cx, word ds:[0x746B] */
    if (cc_b(cpu)) goto L_fn_2FA5B_000038;   /* jb 0x0038 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x746B)); /* mov cx, word ds:[0x746B] */
L_fn_2FA5B_000038:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FB1A(cpu);                           /* call 0x00BF */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->ds, 0x746B, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x746B), cpu->cx))); /* sub word ds:[0x746B], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FA5B_000014;  /* jne 0x0014 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FAC1(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FAC1");
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x746B, (uint16_t)(cpu->dx)); /* mov word ds:[0x746B], dx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->es);                    /* push es */
L_fn_2FAC1_00000F:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x746B)); /* cmp cx, word ds:[0x746B] */
    if (cc_b(cpu)) goto L_fn_2FAC1_00001C;   /* jb 0x001C */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x746B)); /* mov cx, word ds:[0x746B] */
L_fn_2FAC1_00001C:;
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FB1A(cpu);                           /* call 0x0059 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    push16(cpu, cpu->ax);                    /* push ax */
    mem_write16(cpu, cpu->ds, 0x746B, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x746B), cpu->cx))); /* sub word ds:[0x746B], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov cx, word es:[si] */
    mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(0xFFFF)); /* mov word es:[si], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FAC1_00000F;  /* jne 0x000F */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

/* map_ems_block, linear 0x2FB1A, is cleaned in map_ems_block.c. */
