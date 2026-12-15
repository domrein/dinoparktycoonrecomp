/*
 * blit_rect_to_window.c - cleaned body of fn_0FB30 (linear 0x0FB30).
 *
 * Far, C convention. Entry 0F0B:0000 area (linear 0x0FB30). Copies a
 * rectangle of a far bitmap ([bp+6]/[bp+8]) to a target chosen by the mode
 * byte [bp+0x16]. [bp+0xA] and [bp+0xC] (held in SI and DI) and
 * [bp+0xE]..[bp+0x14] are passed through unchanged.
 *
 * With the Mode X driver (ds:[0xA27E] != 0) it calls slot ds:[0xA2A2]
 * (blit_bitmap_to_mode_x) with a window index computed through the jump
 * table at cs:[0x0BC5] (mode 0..3): 0 -> ds:[0x4292]; 1 -> 1; 2 -> 2 with
 * set_plane_stride(0x280) before and set_plane_stride(0x140) after;
 * 3 -> (ds:[0x4292] == 0); above 3 -> 2. A table word that is not one of
 * the four known targets is dispatched as the lift does.
 *
 * Without the driver: mode 0 calls slot ds:[0xA2A2] with window 0; mode 2
 * calls slot ds:[0xA2B2] with the buffer ds:[0xA0BF]:[0xA0C1] unless the
 * source is that same buffer; any other mode calls ds:[0xA2B2] with
 * ds:[0xA0C3]:[0xA0C5].
 *
 * Body boundary: the lifted body runs on past the last retf (0x13F) into the
 * jump-table bytes at 0x0BC5 (decoded as code) and then the bodies of
 * fn_0FC7D and clear_fullscreen (fn_0FD31), which are their own dispatch
 * entries. Nothing in this function jumps there, so the tail is
 * unreachable from this entry and is not repeated (playbook section 4,
 * case b).
 *
 * The name blit_rect_to_window is inferred from behavior (no symbols or debug info).
 * fn_0FB30 is a one-line shim.
 *
 * src/recomp/fn_0FB30_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0FB30(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FB30");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FB30_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FB30_000019:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_000023;  /* jne 0x0023 */
//     goto L_fn_0FB30_0000AB;                  /* jmp 0x00AB */
// L_fn_0FB30_000023:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov al, byte ss:[bp+0x16] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_a(cpu)) goto L_fn_0FB30_000065;   /* ja 0x0065 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_0F0B, (uint16_t)(cpu->bx + 0xBC5)); /* jmp word cs:[bx+0xBC5] */
//       switch (_t) {
//         case 0x0AB6: goto L_fn_0FB30_000036;
//         case 0x0ACD: goto L_fn_0FB30_00004D;
//         case 0x0AD3: goto L_fn_0FB30_000053;
//         case 0x0ABE: goto L_fn_0FB30_00003E;
//         default: recomp_dispatch(cpu, SEG_0F0B, _t); return;
//       } }
// L_fn_0FB30_000036:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FB30_000069;                  /* jmp 0x0069 */
// L_fn_0FB30_00003E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FB30_000069;                  /* jmp 0x0069 */
// L_fn_0FB30_00004D:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x1], 0x1 */
//     goto L_fn_0FB30_000069;                  /* jmp 0x0069 */
// L_fn_0FB30_000053:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x2)); /* mov byte ss:[bp+-0x1], 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0FB30_000069;                  /* jmp 0x0069 */
// L_fn_0FB30_000065:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x2)); /* mov byte ss:[bp+-0x1], 0x2 */
// L_fn_0FB30_000069:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)), 0x2); /* cmp byte ss:[bp+0x16], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0FB30_000093;   /* je 0x0093 */
//     goto L_fn_0FB30_00013F;                  /* jmp 0x013F */
// L_fn_0FB30_000093:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_0000AB:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)), 0x0); /* cmp byte ss:[bp+0x16], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_0000D5;  /* jne 0x00D5 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_0000D5:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)), 0x2); /* cmp byte ss:[bp+0x16], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_00011C;  /* jne 0x011C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA0C1)); /* cmp ax, word ds:[0xA0C1] */
//     if (cc_ne(cpu)) goto L_fn_0FB30_0000ED;  /* jne 0x00ED */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA0BF)); /* cmp dx, word ds:[0xA0BF] */
//     if (cc_e(cpu)) goto L_fn_0FB30_00013F;   /* je 0x013F */
// L_fn_0FB30_0000ED:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA2B2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_00011C:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA2B2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
// L_fn_0FB30_00013F:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->dh = (uint8_t)(0xA);                /* mov dh, 0xA */
//     int_handler(cpu, 0x0A);                  /* int 0xA */
//     { uint16_t _v = (uint16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(_r)); } } /* ror word ss:[bp+si], cl */
//     cpu->si = (uint16_t)(0x550A);            /* mov si, 0x550A */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FB30_000166;   /* ja 0x0166 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FB30_000166:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0FB30_0001B5;   /* je 0x01B5 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_00017B;  /* jne 0x017B */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FB30_0001A0;                  /* jmp 0x01A0 */
// L_fn_0FB30_00017B:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp byte ss:[bp+0x6], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_000190;  /* jne 0x0190 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FB30_0001A0;                  /* jmp 0x01A0 */
// L_fn_0FB30_000190:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp byte ss:[bp+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_00019C;  /* jne 0x019C */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x1], 0x1 */
//     goto L_fn_0FB30_0001A0;                  /* jmp 0x01A0 */
// L_fn_0FB30_00019C:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x2)); /* mov byte ss:[bp+-0x1], 0x2 */
// L_fn_0FB30_0001A0:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_0001B5:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_0001CD;  /* jne 0x01CD */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_0001CD:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FB30_0001EA;  /* jne 0x01EA */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_0001EA:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FB30_00020C;   /* ja 0x020C */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FB30_00020C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0FB30_00024C;   /* je 0x024C */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(0x0)); /* mov byte ds:[0x4292], 0x0 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FB30_00024C:;
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA296; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA296] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov ax, word ds:[0xA0BF] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xA0C1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xA0C1] */
//     if (cc_e(cpu)) goto L_fn_0FB30_000290;   /* je 0x0290 */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA292; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA292] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0FB30_000290:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#define DG_MODEX_DRIVER 0xA27E
#define DG_WINDOW_SEL   0x4292
#define DG_SLOT_MODEX_BLIT  0xA2A2    /* blit_bitmap_to_mode_x */
#define DG_SLOT_BUFFER_BLIT 0xA2B2
#define WINDOW_TABLE    0x0BC5        /* cs: jump table, four near targets */

#define WORLD_STRIDE    0x280         /* 640 */
#define SCREEN_STRIDE   0x140         /* 320 */

static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)), mem_read16(cpu, cpu->ds, slot));
}

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

static void epilogue(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* Push [bp+0x14] .. [bp+0xE]. */
static void push_rect_args(CPU *cpu)
{
    push16(cpu, arg16(cpu, 0x14));
    push16(cpu, arg16(cpu, 0x12));
    push16(cpu, arg16(cpu, 0x10));
    push16(cpu, arg16(cpu, 0xE));
}

/* Mode X slot call: window in AX, then rect, DI, SI and the source. */
static void modex_blit(CPU *cpu)
{
    push16(cpu, cpu->ax);
    push_rect_args(cpu);
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    push16(cpu, arg16(cpu, 0x8));
    push16(cpu, arg16(cpu, 0x6));
    call_slot(cpu, DG_SLOT_MODEX_BLIT);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x12);
}

/* Buffer slot call with the destination buffer at ds:[off_at]:[seg_at]. */
static void buffer_blit(CPU *cpu, uint16_t off_at, uint16_t seg_at)
{
    push_rect_args(cpu);
    push16(cpu, mem_read16(cpu, cpu->ds, seg_at));
    push16(cpu, mem_read16(cpu, cpu->ds, off_at));
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    push16(cpu, arg16(cpu, 0x8));
    push16(cpu, arg16(cpu, 0x6));
    call_slot(cpu, DG_SLOT_BUFFER_BLIT);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x14);
}

void blit_rect_to_window(CPU *cpu)
{
    uint16_t mode_at, window_at, target;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("blit_rect_to_window");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 2);     /* local: window byte at [bp-1] */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg16(cpu, 0xA);
    cpu->di = arg16(cpu, 0xC);
    stack_check(cpu, SEG_0F0B);
    mode_at = (uint16_t)(cpu->bp + 0x16);
    window_at = (uint16_t)(cpu->bp - 1);
#define MODE mem_read8(cpu, cpu->ss, mode_at)

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER), 0);
    if (mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER) != 0) {
        cpu->al = MODE;
        cpu->ah = 0;
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, cpu->bx, 3);
        if (cc_a(cpu)) {
            mem_write8(cpu, cpu->ss, window_at, 2);
        } else {
            cpu->bx = shl16(cpu, cpu->bx, 1);
            target = mem_read16(cpu, SEG_0F0B, (uint16_t)(cpu->bx + WINDOW_TABLE));
            switch (target) {
            case 0x0AB6:                        /* mode 0: the selected window */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                mem_write8(cpu, cpu->ss, window_at, cpu->al);
                break;
            case 0x0ABE:                        /* mode 3: the other of windows 0/1 */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                cpu->ax = flags_sub16(cpu, 0, cpu->ax);
                cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
                cpu->ax = inc16(cpu, cpu->ax);
                mem_write8(cpu, cpu->ss, window_at, cpu->al);
                break;
            case 0x0ACD:                        /* mode 1 */
                mem_write8(cpu, cpu->ss, window_at, 1);
                break;
            case 0x0AD3:                        /* mode 2: the 640-wide world */
                mem_write8(cpu, cpu->ss, window_at, 2);
                call_set_plane_stride(cpu, WORLD_STRIDE);
                break;
            default:
                recomp_dispatch(cpu, SEG_0F0B, target);
                return;
            }
        }
        cpu->al = mem_read8(cpu, cpu->ss, window_at);
        cpu->ah = 0;
        modex_blit(cpu);
        flags_cmp8(cpu, MODE, 2);
        if (MODE == 2)
            call_set_plane_stride(cpu, SCREEN_STRIDE);
    } else {
        flags_cmp8(cpu, MODE, 0);
        if (MODE == 0) {
            cpu->ax = 0;
            flags_logic16(cpu, 0);
            modex_blit(cpu);
        } else {
            flags_cmp8(cpu, MODE, 2);
            if (MODE == 2) {
                cpu->ax = arg16(cpu, 0x8);
                cpu->dx = arg16(cpu, 0x6);
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA0C1));
                if (cpu->ax == mem_read16(cpu, cpu->ds, 0xA0C1)) {
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA0BF));
                    if (cpu->dx == mem_read16(cpu, cpu->ds, 0xA0BF)) {
                        epilogue(cpu);          /* source is the buffer itself */
                        return;
                    }
                }
                buffer_blit(cpu, 0xA0BF, 0xA0C1);
            } else {
                buffer_blit(cpu, 0xA0C3, 0xA0C5);
            }
        }
    }
#undef MODE
    epilogue(cpu);
}

void fn_0FB30(CPU *cpu) { blit_rect_to_window(cpu); }
