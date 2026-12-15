/*
 * set_mode_x.c - cleaned body of fn_09078 (linear 0x09078).
 *
 * Far, no arguments, no pushes. Sets BIOS mode 13h, then reads and masks the
 * sequencer, graphics controller, and CRTC so the planes are unchained, and
 * clears the 64K at A000:0. CS is SEG_0862 on entry and stays there: retf
 * pops the far return and does not write cpu->cs.
 *
 * The masks are the image's. mov dx,0x3C4 / mov ah,0x0F / mov al,2 sit in
 * front of mov ax,0xA000 and never reach a port, so there is no map-mask
 * write. INC and DEC restore the carry they found, matching the lift.
 *
 * The image has one copy, 81 bytes at file offset 0xD878. The lifter pasted
 * those same bytes after fn_08FB5's retf; that unreachable tail is deleted
 * with this slice. fn_090C9's call sits in its own unreachable tail (a paste
 * of fn_090E4) and is left as a call to fn_09078.
 *
 * src/recomp/fn_09078_test.c runs a verbatim lifted copy beside this body.
 *
 * The name set_mode_x is inferred from behavior (mode 13h, then the unchain
 * port sequence, then the A000 clear). fn_09078 stays as a one-line shim;
 * the dispatch entry for 0x09078 points at set_mode_x.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09078(CPU *cpu)
// {
//     cpu->cs = SEG_0862;
//     RECOMP_ENTER("fn_09078");
//     cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
//     bios_int10(cpu);                         /* int 0x10 */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x4);                /* mov al, 0x4 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xF7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF7 */
//     { uint8_t _r = cpu->al | 0x4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x4 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFD; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFD */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->di)); /* sub di, di */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
//     cpu->flags &= ~FLAG_DF;                  /* cld */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
//     cpu->al = (uint8_t)(0x14);               /* mov al, 0x14 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al | 0x40; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x40 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* INC/DEC write the arithmetic flags, then put the previous carry back. */
static void inc_dx(CPU *cpu)
{
    int carry = cf(cpu);
    cpu->dx = flags_add16(cpu, cpu->dx, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void dec_dx(CPU *cpu)
{
    int carry = cf(cpu);
    cpu->dx = flags_sub16(cpu, cpu->dx, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void set_al_logic(CPU *cpu, uint8_t result)
{
    flags_logic8(cpu, result);
    cpu->al = result;
}

/* retf pops IP then CS and does not store either into the CPU. IP 0 or
 * 0xFFFF does not dispatch. */
static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void set_mode_x(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("set_mode_x");

    /* mov ax, 0x13; int 10h. */
    cpu->ax = 0x13;
    bios_int10(cpu);

    /* Sequencer index 4, then data: clear bit 3, set bit 2. */
    cpu->dx = 0x3C4;
    cpu->al = 0x04;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_dx(cpu);
    cpu->al = port_in8(cpu, cpu->dx);
    set_al_logic(cpu, (uint8_t)(cpu->al & 0xF7));
    set_al_logic(cpu, (uint8_t)(cpu->al | 0x04));
    port_out8(cpu, cpu->dx, cpu->al);

    /* Graphics index 5, data with bit 4 cleared. */
    cpu->dx = 0x3CE;
    cpu->al = 0x05;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_dx(cpu);
    cpu->al = port_in8(cpu, cpu->dx);
    set_al_logic(cpu, (uint8_t)(cpu->al & 0xEF));
    port_out8(cpu, cpu->dx, cpu->al);

    /* Back to the index, then index 6, data with bit 1 cleared. */
    dec_dx(cpu);
    cpu->al = 0x06;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_dx(cpu);
    cpu->al = port_in8(cpu, cpu->dx);
    set_al_logic(cpu, (uint8_t)(cpu->al & 0xFD));
    port_out8(cpu, cpu->dx, cpu->al);

    /* Index 2 / data 0x0F would be the map mask. These moves are overwritten
     * by mov ax, 0xA000 before any port uses them. */
    cpu->dx = 0x3C4;
    cpu->ah = 0x0F;
    cpu->al = 0x02;
    cpu->ax = 0xA000;
    cpu->es = cpu->ax;

    /* sub di, di; mov ax, di; mov cx, 0x8000; cld; rep stosw. */
    cpu->di = flags_sub16(cpu, cpu->di, cpu->di);
    cpu->ax = cpu->di;
    cpu->cx = 0x8000;
    cpu->flags &= ~FLAG_DF;
    while (cpu->cx != 0) {
        cpu->cx--;
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
        cpu->di += df(cpu) ? -2 : 2;
    }

    /* CRTC index 0x14, data with bit 6 cleared. */
    cpu->dx = 0x3D4;
    cpu->al = 0x14;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_dx(cpu);
    cpu->al = port_in8(cpu, cpu->dx);
    set_al_logic(cpu, (uint8_t)(cpu->al & 0xBF));
    port_out8(cpu, cpu->dx, cpu->al);

    /* Index 0x17, data with bit 6 set. Exit DX is the data port. */
    dec_dx(cpu);
    cpu->al = 0x17;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_dx(cpu);
    cpu->al = port_in8(cpu, cpu->dx);
    set_al_logic(cpu, (uint8_t)(cpu->al | 0x40));
    port_out8(cpu, cpu->dx, cpu->al);

    retf_no_cs(cpu);
}

/* 0x09078: the address symbol, a one-line shim for the existing call sites. */
void fn_09078(CPU *cpu) { set_mode_x(cpu); }
