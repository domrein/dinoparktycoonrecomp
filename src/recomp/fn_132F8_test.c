/*
 * Fidelity test for fn_132F8 (show_message_box_callback).
 * Stubs fn_13622 (set_dialog_result) with a recording stub; the arguments cover message 3 with ids 2, 4 and others. Full CPU, memory, and event log compared.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void show_message_box_callback(CPU *cpu);
#define CLEANED show_message_box_callback

FID_FAR_STUB(fn_13622, 0x13622)

static void fn_132F8_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_132F8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_132F8_000012;   /* ja 0x0012 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_132F8_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_132F8_00001E;   /* je 0x001E */
    goto L_fn_132F8_000039;                  /* jmp 0x0039 */
    goto L_fn_132F8_000039;                  /* jmp 0x0039 */
L_fn_132F8_00001E:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_132F8_00002C;   /* je 0x002C */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_e(cpu)) goto L_fn_132F8_00002C;   /* je 0x002C */
    goto L_fn_132F8_000039;                  /* jmp 0x0039 */
L_fn_132F8_00002C:;
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_13622(cpu);                           /* call 0x032A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_132F8_000039;                  /* jmp 0x0039 */
    goto L_fn_132F8_000039;                  /* jmp 0x0039 */
L_fn_132F8_000039:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x132F8001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[2] = { fid_rand16(), fid_rand16() };
        switch (i % 6) {
        case 0: args[1] = 3; args[0] = 2; break;
        case 1: args[1] = 3; args[0] = 4; break;
        case 2: args[1] = 3; break;
        case 3: args[0] = 2; break;
        case 4: args[1] = 3; args[0] = (uint16_t)(fid_rand() % 8); break;
        default: break;
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x10AE, ret_ip);
        fid_run(fn_132F8_lifted, CLEANED, &c);
    }
    printf("fn_132F8: 4000 cases ok\n");
    return 0;
}
