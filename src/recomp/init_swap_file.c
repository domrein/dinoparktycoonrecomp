/*
 * init_swap_file.c - cleaned body of fn_2E634 (linear 0x2E634).
 *
 * Far (retf), entry 2E5C:0074. No arguments. BP and SI saved; 6 bytes of
 * locals:
 *   [bp-2] bytes written when seeding the swap file
 *   [bp-4] swap seed seek offset high word (0)
 *   [bp-6] swap seed seek offset low word (1)
 * Stack check.
 *
 * Sets up the swap file ("dinoswap.000") and initializes the virtual
 * memory / swap manager (fn_2EE1A):
 *   - Copies "dinoswap.000" (ds:0x70DF) into ds:0xCD00 (fn_05E79),
 *     calls check_save_path(2) (fn_0CCD7), and checks existence with
 *     fn_033BB(ds:0xCD00, 0).
 *   - If missing (ax != 0): prints "Creating swap file. Please wait..."
 *     (ds:0x70EC), creates ds:0xCD00 with fn_050BF(ds:0xCD00, 0x104, 0x180);
 *     if handle < 0, prints "Error creating swap file" (ds:0x7110), calls
 *     check_save_path(0) and fn_01604(0xFFFF) (exit). Seeks to offset 1
 *     (fn_01A09), writes strlen(ds:0xCD00) bytes from ds:0xCD00 (fn_05EE3,
 *     fn_068C1), closes handle (fn_034A5), prints "done." (ds:0x712B). If
 *     0 bytes were written, prints "You need %ld bytes of disk space..."
 *     (ds:0x7132), unlinks ds:0xCD00 (fn_01D8D), calls check_save_path(0)
 *     and fn_01604(0).
 *   - Calls check_save_path(1), stores far pointer ds:0xCD00 into
 *     ds:[0x747E..0x7480], calls fn_2EE1A(0x24E, 0x40, 2, 0, 1, 0xFFFF),
 *     and records ds:[0x7436] = 0x2E5C, ds:[0x7434] = 1.
 *
 * The name init_swap_file is inferred from behavior. fn_2E634 is a
 * one-line shim.
 *
 * src/recomp/fn_2E634_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_BYTES_WRITTEN    (-0x2)
#define LOCAL_SWAP_OFFSET_HI   (-0x4)
#define LOCAL_SWAP_OFFSET_LO   (-0x6)

#define STR_DINOSWAP_FILENAME  0x70DF  /* "dinoswap.000" */
#define STR_CREATING_SWAP      0x70EC  /* "Creating swap file. Please wait..." */
#define STR_SWAP_CREATE_ERR    0x7110  /* "Error creating swap file" */
#define STR_DONE               0x712B  /* "done." */
#define STR_NEED_DISK_SPACE    0x7132  /* "You need %ld bytes of disk space..." */

#define DGROUP_SWAP_INIT_FLAG  0x7434
#define DGROUP_SWAP_INIT_SEG   0x7436
#define DGROUP_SWAP_PATH_OFF   0x747E
#define DGROUP_SWAP_PATH_SEG   0x7480
#define DGROUP_SWAP_PATH_BUF   0xCD00

#define OPEN_FLAGS_CREATE_SWAP 0x0104
#define OPEN_PERM_RW           0x0180

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E634(CPU *cpu)
// {
//     cpu->cs = SEG_2E5C;
//     RECOMP_ENTER("fn_2E634");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E634_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E634_000012:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x70DF);            /* mov ax, 0x70DF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E634_000047;  /* jne 0x0047 */
//     goto L_fn_2E634_000120;                  /* jmp 0x0120 */
// L_fn_2E634_000047:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x70EC);            /* mov ax, 0x70EC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x180);             /* mov ax, 0x180 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x104);             /* mov ax, 0x104 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_2E634_000093;  /* jge 0x0093 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7110);            /* mov ax, 0x7110 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2E634_000093:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01A09(cpu);                           /* call 0000:1A09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_068C1(cpu);                           /* call 0000:68C1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x712B);            /* mov ax, 0x712B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2E634_000120;  /* jne 0x0120 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7132);            /* mov ax, 0x7132 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD00);            /* mov ax, 0xCD00 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D8D(cpu);                           /* call 0000:1D8D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2E634_000120:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x7480, (uint16_t)(cpu->ds)); /* mov word ds:[0x7480], ds */
//     mem_write16(cpu, cpu->ds, 0x747E, (uint16_t)(0xCD00)); /* mov word ds:[0x747E], 0xCD00 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x24E);             /* mov ax, 0x24E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E5C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EE1A(cpu);                           /* call 2EE1:000A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ds, 0x7436, (uint16_t)(0x2E5C)); /* mov word ds:[0x7436], 0x2E5C */
//     mem_write16(cpu, cpu->ds, 0x7434, (uint16_t)(0x1)); /* mov word ds:[0x7434], 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void init_swap_file(CPU *cpu)
{
    cpu->cs = SEG_2E5C;
    RECOMP_ENTER("fn_2E634");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2E5C);

    /* Copy swap filename into ds:0xCD00 and test if it exists. */
    push16(cpu, cpu->ds);
    cpu->ax = STR_DINOSWAP_FILENAME;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SWAP_PATH_BUF;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E5C, fn_05E79);
    pop_args(cpu, 0x8);

    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E5C, fn_0CCD7); /* check_save_path(2) */
    pop_args(cpu, 0x2);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SWAP_PATH_BUF;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E5C, fn_033BB); /* access(ds:0xCD00, 0) */
    pop_args(cpu, 0x6);

    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (!cc_e(cpu)) {
        /* Swap file does not exist yet: create and seed it. */
        push16(cpu, cpu->ds);
        cpu->ax = STR_CREATING_SWAP;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E5C, fn_0527D);
        pop_args(cpu, 0x4);

        cpu->ax = OPEN_PERM_RW;
        push16(cpu, cpu->ax);
        cpu->ax = OPEN_FLAGS_CREATE_SWAP;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = DGROUP_SWAP_PATH_BUF;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E5C, fn_050BF);
        pop_args(cpu, 0x8);

        cpu->si = cpu->ax;
        cpu->si = logic16(cpu, cpu->si | cpu->si);
        if (!cc_ge(cpu)) {
            push16(cpu, cpu->ds);
            cpu->ax = STR_SWAP_CREATE_ERR;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_0527D);
            pop_args(cpu, 0x4);

            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_0CCD7); /* check_save_path(0) */
            pop_args(cpu, 0x2);

            cpu->ax = 0xFFFF;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_01604); /* exit(-1) */
            pop_args(cpu, 0x2);
        }

        set_bp16(cpu, LOCAL_SWAP_OFFSET_HI, 0x0);
        set_bp16(cpu, LOCAL_SWAP_OFFSET_LO, 0x1);

        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, LOCAL_SWAP_OFFSET_HI));
        push16(cpu, bp16(cpu, LOCAL_SWAP_OFFSET_LO));
        push16(cpu, cpu->si);
        far_call(cpu, SEG_2E5C, fn_01A09); /* lseek(handle, 1L, SEEK_SET) */
        pop_args(cpu, 0x8);

        push16(cpu, cpu->ds);
        cpu->ax = DGROUP_SWAP_PATH_BUF;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E5C, fn_05EE3); /* far_strlen_or_zero */
        pop_args(cpu, 0x4);

        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = DGROUP_SWAP_PATH_BUF;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->si);
        far_call(cpu, SEG_2E5C, fn_068C1); /* write */
        pop_args(cpu, 0x8);
        set_bp16(cpu, LOCAL_BYTES_WRITTEN, cpu->ax);

        push16(cpu, cpu->si);
        far_call(cpu, SEG_2E5C, fn_034A5); /* close */
        pop_args(cpu, 0x2);

        push16(cpu, cpu->ds);
        cpu->ax = STR_DONE;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E5C, fn_0527D);
        pop_args(cpu, 0x4);

        flags_cmp16(cpu, bp16(cpu, LOCAL_BYTES_WRITTEN), 0x0);
        if (cc_e(cpu)) {
            push16(cpu, bp16(cpu, LOCAL_SWAP_OFFSET_HI));
            push16(cpu, bp16(cpu, LOCAL_SWAP_OFFSET_LO));
            push16(cpu, cpu->ds);
            cpu->ax = STR_NEED_DISK_SPACE;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_0527D);
            pop_args(cpu, 0x8);

            push16(cpu, cpu->ds);
            cpu->ax = DGROUP_SWAP_PATH_BUF;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_01D8D); /* unlink */
            pop_args(cpu, 0x4);

            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_0CCD7); /* check_save_path(0) */
            pop_args(cpu, 0x2);

            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2E5C, fn_01604); /* exit(0) */
            pop_args(cpu, 0x2);
        }
    }

    /* Register swap path and initialize swap heap manager. */
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E5C, fn_0CCD7); /* check_save_path(1) */
    pop_args(cpu, 0x2);

    mem_write16(cpu, cpu->ds, DGROUP_SWAP_PATH_SEG, cpu->ds);
    mem_write16(cpu, cpu->ds, DGROUP_SWAP_PATH_OFF, DGROUP_SWAP_PATH_BUF);

    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = 0x40;
    push16(cpu, cpu->ax);
    cpu->ax = 0x24E;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E5C, fn_2EE1A);
    pop_args(cpu, 0xC);

    mem_write16(cpu, cpu->ds, DGROUP_SWAP_INIT_SEG, SEG_2E5C);
    mem_write16(cpu, cpu->ds, DGROUP_SWAP_INIT_FLAG, 0x1);

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_2E634(CPU *cpu) { init_swap_file(cpu); }
