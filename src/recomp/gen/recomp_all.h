#ifndef RECOMP_ALL_H
#define RECOMP_ALL_H
#include "../cpu.h"
#include "../runtime16.h"
#include "../dgroup.h"

#define SEG_0000 0x0000
#define SEG_0693 0x0693
#define SEG_07AC 0x07AC
#define SEG_07C3 0x07C3
#define SEG_07CA 0x07CA
#define SEG_07D2 0x07D2
#define SEG_0862 0x0862
#define SEG_0907 0x0907
#define SEG_091D 0x091D
#define SEG_0B29 0x0B29
#define SEG_0C6A 0x0C6A
#define SEG_0D88 0x0D88
#define SEG_0F0B 0x0F0B
#define SEG_10AE 0x10AE
#define SEG_13C5 0x13C5
#define SEG_17E5 0x17E5
#define SEG_195E 0x195E
#define SEG_1984 0x1984
#define SEG_1A4E 0x1A4E
#define SEG_1B51 0x1B51
#define SEG_1B5D 0x1B5D
#define SEG_1D0A 0x1D0A
#define SEG_202C 0x202C
#define SEG_234B 0x234B
#define SEG_2619 0x2619
#define SEG_2742 0x2742
#define SEG_27B0 0x27B0
#define SEG_28FF 0x28FF
#define SEG_2E5C 0x2E5C
#define SEG_2E79 0x2E79
#define SEG_2EE1 0x2EE1

void fn_00000(CPU *cpu);
void fn_00157(CPU *cpu);
void empty_far_proc(CPU *cpu); /* 0x0016A; name inferred from behavior, fn_0016A is its shim */
void fn_0016A(CPU *cpu);
void fn_0016B(CPU *cpu);
void fn_0017D(CPU *cpu);
void fn_001C0(CPU *cpu);
void fn_001ED(CPU *cpu);
void fn_00231(CPU *cpu);
void fn_00272(CPU *cpu);
void fn_00295(CPU *cpu);
void ail_call_0689(CPU *cpu); /* 0x002B5; name inferred from behavior, fn_002B5 is its shim */
void fn_002B5(CPU *cpu);
void fn_002BB(CPU *cpu);
void fn_002CE(CPU *cpu);
void fn_002E1(CPU *cpu);
void fn_002FA(CPU *cpu);
void fn_00328(CPU *cpu);
void ail_call_068F(CPU *cpu); /* 0x0033A; name inferred from behavior, fn_0033A is its shim */
void fn_0033A(CPU *cpu);
void fn_00340(CPU *cpu);
void fn_00365(CPU *cpu);
void fn_0037E(CPU *cpu);
void fn_0038D(CPU *cpu);
void fn_003A2(CPU *cpu);
void fn_003B5(CPU *cpu);
void fn_00419(CPU *cpu);
void fn_004C9(CPU *cpu);
void fn_004F3(CPU *cpu);
void fn_00502(CPU *cpu);
void fn_00514(CPU *cpu);
void ail_call_0705(CPU *cpu); /* 0x00530; name inferred from behavior, fn_00530 is its shim */
void fn_00530(CPU *cpu);
void fn_00536(CPU *cpu);
void fn_0054C(CPU *cpu);
void fn_0059C(CPU *cpu);
void fn_005AE(CPU *cpu);
void fn_005C0(CPU *cpu);
void fn_005E0(CPU *cpu);
void fn_00690(CPU *cpu);
void fn_006BA(CPU *cpu);
void fn_006DB(CPU *cpu);
void fn_0074F(CPU *cpu);
void fn_00767(CPU *cpu);
void fn_00779(CPU *cpu);
void fn_00798(CPU *cpu);
void fn_00802(CPU *cpu);
void fn_0086C(CPU *cpu);
void fn_00903(CPU *cpu);
void fn_009E3(CPU *cpu);
void fn_009FC(CPU *cpu);
void fn_00A1D(CPU *cpu);
void fn_00A51(CPU *cpu);
void fn_00A69(CPU *cpu);
void fn_00AA0(CPU *cpu);
void fn_00ACE(CPU *cpu);
void fn_00AEA(CPU *cpu);
void far_strlen(CPU *cpu);  /* 0x00AEA; name inferred from behavior, fn_00AEA is its shim */
void fn_00B04(CPU *cpu);
void fn_00B3C(CPU *cpu);
void fn_00B6A(CPU *cpu);
void fn_00B8E(CPU *cpu);
void fn_00C4F(CPU *cpu);
void fn_00C7E(CPU *cpu);
void fn_00C93(CPU *cpu);
void fn_00CAB(CPU *cpu);
void fn_00CE3(CPU *cpu);
void fn_00D61(CPU *cpu);
void fn_00DB7(CPU *cpu);
void fn_00E50(CPU *cpu);
void fn_00F2E(CPU *cpu);
void fn_0103B(CPU *cpu);
void fn_010DE(CPU *cpu);
void fn_01146(CPU *cpu);
void fn_01228(CPU *cpu);
void fn_01244(CPU *cpu);
void fn_0127C(CPU *cpu);
void fn_012A9(CPU *cpu);
void fn_012C1(CPU *cpu);
void fn_012F6(CPU *cpu);
void fn_0130F(CPU *cpu);
void fn_01471(CPU *cpu);
void fn_01491(CPU *cpu);
void fn_014AE(CPU *cpu);
void fn_014C0(CPU *cpu);
void fn_014D6(CPU *cpu);
void fn_015AD(CPU *cpu);
void fn_01604(CPU *cpu);
void fn_01613(CPU *cpu);
void fn_0163F(CPU *cpu);
void fn_01656(CPU *cpu);
void fn_01673(CPU *cpu);
void fn_01686(CPU *cpu);
void fn_01699(CPU *cpu);
void fn_016B3(CPU *cpu);
void fn_016D2(CPU *cpu);
void fn_016F5(CPU *cpu);
void fn_016FF(CPU *cpu);
void fn_0170C(CPU *cpu);
void fn_0171B(CPU *cpu);
void fn_0172C(CPU *cpu);
void fn_0172F(CPU *cpu);
void fn_01736(CPU *cpu);
void fn_0173B(CPU *cpu);
void fn_0173E(CPU *cpu);
void fn_017DD(CPU *cpu);
void long_shr(CPU *cpu);  /* 0x017DD; name inferred from behavior, fn_017DD is its shim */
void fn_017FE(CPU *cpu);
void fn_01883(CPU *cpu);
void fn_01886(CPU *cpu);
void fn_018E3(CPU *cpu);
void fn_0190B(CPU *cpu);
void fn_01944(CPU *cpu);
void fn_01956(CPU *cpu);
void fn_01967(CPU *cpu);
void fn_019E9(CPU *cpu);
void fn_01A09(CPU *cpu);
void fn_01A32(CPU *cpu);
void fn_01A8F(CPU *cpu);
void fn_01AE8(CPU *cpu);
void fn_01AFF(CPU *cpu);
void huge_ptr_cmp(CPU *cpu);  /* 0x01AFF; name inferred from behavior, fn_01AFF is its shim */
void fn_01B20(CPU *cpu);
void fn_01B3C(CPU *cpu);
void fn_01B4D(CPU *cpu);
void fn_01B73(CPU *cpu);
void fn_01BA2(CPU *cpu);
void fn_01BC2(CPU *cpu);
void fn_01BD7(CPU *cpu);
void fn_01BEC(CPU *cpu);
void fn_01C0F(CPU *cpu);
void fn_01CC9(CPU *cpu);
void fn_01D09(CPU *cpu);
void fn_01D61(CPU *cpu);
void fn_01D8D(CPU *cpu);
void fn_01DA5(CPU *cpu);
void fn_01DAC(CPU *cpu);
void fn_01DB5(CPU *cpu);
void fn_01DBD(CPU *cpu);
void fn_01DD7(CPU *cpu);
void near_strlen(CPU *cpu);  /* 0x01DD7; name inferred from behavior, fn_01DD7 is its shim */
void fn_01DE4(CPU *cpu);
void fn_01DED(CPU *cpu);
void fn_02280(CPU *cpu);
void fn_022A5(CPU *cpu);
void fn_0231F(CPU *cpu);
void fn_02353(CPU *cpu);
void fn_02378(CPU *cpu);
void fn_023A1(CPU *cpu);
void fn_023A7(CPU *cpu);
void fn_024F5(CPU *cpu);
void fn_02522(CPU *cpu);
void fn_02530(CPU *cpu);
void fn_025BB(CPU *cpu);
void fn_025D8(CPU *cpu);
void io_delay(CPU *cpu); /* 0x026B9; name inferred from behavior, fn_026B9 is its shim */
void fn_026B9(CPU *cpu);
void fn_026BA(CPU *cpu);
void fn_026D4(CPU *cpu);
void fn_026F5(CPU *cpu);
void fn_02756(CPU *cpu);
void fn_027A6(CPU *cpu);
void fn_027E6(CPU *cpu);
void fn_02804(CPU *cpu);
void fn_0285A(CPU *cpu);
void fn_028B0(CPU *cpu);
void fn_028C2(CPU *cpu);
void fn_028D0(CPU *cpu);
void fn_02932(CPU *cpu);
void fn_0295E(CPU *cpu);
void fn_0298A(CPU *cpu);
void fn_029A5(CPU *cpu);
void fn_02A04(CPU *cpu);
void fn_02A35(CPU *cpu);
void fn_02ACE(CPU *cpu);
void fn_02AFC(CPU *cpu);
void fn_02B5C(CPU *cpu);
void fn_02B85(CPU *cpu);
void fn_02B97(CPU *cpu);
void fn_02C34(CPU *cpu);
void jump_via_7B5A(CPU *cpu); /* 0x02C4B; name inferred from behavior, fn_02C4B is its shim */
void fn_02C4B(CPU *cpu);
void fn_02C4F(CPU *cpu);
void fn_02C87(CPU *cpu);
void fn_02CBB(CPU *cpu);
void fn_02D85(CPU *cpu);
void fn_02DC1(CPU *cpu);
void fn_02E16(CPU *cpu);
void fn_02E38(CPU *cpu);
void fn_02FA6(CPU *cpu);
void fn_03039(CPU *cpu);
void fn_030CF(CPU *cpu);
void fn_0312B(CPU *cpu);
void fn_031FF(CPU *cpu);
void fn_03211(CPU *cpu);
void fn_0338F(CPU *cpu);
void fn_033BB(CPU *cpu);
void fn_033F2(CPU *cpu);
void fn_03467(CPU *cpu);
void fn_03478(CPU *cpu);
void fn_03488(CPU *cpu);
void fn_034A5(CPU *cpu);
void fn_034CD(CPU *cpu);
void fn_034EB(CPU *cpu);
void fn_03541(CPU *cpu);
void fn_03738(CPU *cpu);
void fn_0378B(CPU *cpu);
void fn_037A4(CPU *cpu);
void fn_037DA(CPU *cpu);
void fn_03805(CPU *cpu);
void fn_0381E(CPU *cpu);
void fn_039AE(CPU *cpu);
void fn_03A0E(CPU *cpu);
void fn_03EC0(CPU *cpu);
void fn_03F37(CPU *cpu);
void fn_03FEF(CPU *cpu);
void fn_040BC(CPU *cpu);
void fn_04158(CPU *cpu);
void fn_0418B(CPU *cpu);
void fn_041B8(CPU *cpu);
void fn_041F9(CPU *cpu);
void fn_0423B(CPU *cpu);
void fn_04266(CPU *cpu);
void fn_04291(CPU *cpu);
void fn_0434D(CPU *cpu);
void fn_0441E(CPU *cpu);
void fn_04468(CPU *cpu);
void fn_0449D(CPU *cpu);
void fn_04591(CPU *cpu);
void fn_0461F(CPU *cpu);
void fn_046A1(CPU *cpu);
void fn_04721(CPU *cpu);
void fn_04801(CPU *cpu);
void is_path_separator(CPU *cpu);  /* 0x04801; name inferred from behavior, fn_04801 is its shim */
void fn_0481C(CPU *cpu);
void fn_04A5F(CPU *cpu);
void fn_04AEA(CPU *cpu);
void fn_04B28(CPU *cpu);
void fn_04BA0(CPU *cpu);
void fn_04BB8(CPU *cpu);
void fn_04CB2(CPU *cpu);
void fn_04D40(CPU *cpu);
void fn_04DDF(CPU *cpu);
void fn_04E4F(CPU *cpu);
void fn_04E7A(CPU *cpu);
void fn_04E97(CPU *cpu);
void fn_04EBF(CPU *cpu);
void fn_04F90(CPU *cpu);
void fn_04FB8(CPU *cpu);
void fn_04FDC(CPU *cpu);
void fn_05000(CPU *cpu);
void fn_0501F(CPU *cpu);
void fn_05071(CPU *cpu);
void fn_05092(CPU *cpu);
void fn_050AD(CPU *cpu);
void fn_050BF(CPU *cpu);
void fn_0522E(CPU *cpu);
void fn_0527D(CPU *cpu);
void fn_05298(CPU *cpu);
void fn_052B4(CPU *cpu);
void fn_05449(CPU *cpu);
void fn_0545D(CPU *cpu);
void fn_05660(CPU *cpu);
void fn_056B8(CPU *cpu);
void fn_05789(CPU *cpu);
void fn_0578C(CPU *cpu);
void fn_057B2(CPU *cpu);
void fn_058CF(CPU *cpu);
void fn_05928(CPU *cpu);
void fn_05988(CPU *cpu);
void fn_05B7E(CPU *cpu);
void fn_05BA8(CPU *cpu);
void fn_05BE8(CPU *cpu);
void fn_05C0A(CPU *cpu);
void fn_05C2B(CPU *cpu);
void fn_05DCD(CPU *cpu);
void fn_05E0C(CPU *cpu);
void fn_05E49(CPU *cpu);
void fn_05E79(CPU *cpu);
void fn_05EA2(CPU *cpu);
void fn_05EE3(CPU *cpu);
void far_strlen_or_zero(CPU *cpu);  /* 0x05EE3; name inferred from behavior, fn_05EE3 is its shim */
void fn_05F02(CPU *cpu);
void fn_05F65(CPU *cpu);
void fn_05F9D(CPU *cpu);
void fn_05FCE(CPU *cpu);
void fn_0601A(CPU *cpu);
void fn_0604E(CPU *cpu);
void fn_06115(CPU *cpu);
void fn_06139(CPU *cpu);
void fn_06263(CPU *cpu);
void fn_06467(CPU *cpu);
void fn_06655(CPU *cpu);
void fn_06734(CPU *cpu);
void fn_06885(CPU *cpu);
void fn_068C1(CPU *cpu);
void fn_068C4(CPU *cpu);
void fn_06901(CPU *cpu);
void save_under_cursor(CPU *cpu); /* 0x06939; name inferred from behavior, fn_06939 is its shim */
void fn_06939(CPU *cpu);
void fn_06A12(CPU *cpu);
void restore_cursor(CPU *cpu);  /* 0x06A12; name inferred from behavior, fn_06A12 is its shim */
void draw_mouse_cursor(CPU *cpu); /* 0x06A8D; name inferred from behavior, fn_06A8D is its shim */
void fn_06A8D(CPU *cpu);
void restore_cursor_flip(CPU *cpu); /* 0x06B67; name inferred from behavior, fn_06B67 is its shim */
void fn_06B67(CPU *cpu);
void update_cursor(CPU *cpu); /* 0x06C43; name inferred from behavior, fn_06C43 is its shim */
void fn_06C43(CPU *cpu);
void fn_06F48(CPU *cpu);
void fn_06FB3(CPU *cpu);
void fn_070CA(CPU *cpu);
void fn_0714D(CPU *cpu);
void fn_071BA(CPU *cpu);
void fn_071EF(CPU *cpu);
void fn_072B0(CPU *cpu);
void fn_07312(CPU *cpu);
void init_mouse(CPU *cpu); /* 0x07488; name inferred from behavior, fn_07488 is its shim */
void fn_07488(CPU *cpu);
void fn_075AA(CPU *cpu);
void fn_075D2(CPU *cpu);
void fn_0761E(CPU *cpu);
void fn_0765B(CPU *cpu);
void set_cursor_rect(CPU *cpu);  /* 0x0765B; name inferred from behavior, fn_0765B is its shim */
void fn_07683(CPU *cpu);
void fn_0772B(CPU *cpu);
void fn_07793(CPU *cpu);
void fn_079CB(CPU *cpu);
void fn_07A43(CPU *cpu);
void fn_07A6D(CPU *cpu);
void fn_07A8F(CPU *cpu);
void fn_07AC8(CPU *cpu);
void fn_07B7F(CPU *cpu);
void fn_07BA2(CPU *cpu);
void fn_07C11(CPU *cpu);
void fn_07C26(CPU *cpu);
void fn_07C38(CPU *cpu);
void fn_07C6F(CPU *cpu);
void fn_07CAC(CPU *cpu);
void fn_07CDA(CPU *cpu);
void fn_07CFC(CPU *cpu);
void fn_07D18(CPU *cpu);
void fn_07D28(CPU *cpu);
void fn_07DA6(CPU *cpu);
void fn_07E2B(CPU *cpu);
void fn_07F65(CPU *cpu);
void fn_08054(CPU *cpu);
void fn_08116(CPU *cpu);
void fn_083BA(CPU *cpu);
void fn_0862D(CPU *cpu);
void fn_08671(CPU *cpu);
void fn_0868F(CPU *cpu);
void fn_086CC(CPU *cpu);
void fn_086FD(CPU *cpu);
void fn_087F5(CPU *cpu);
void fn_0881A(CPU *cpu);
void fn_089F8(CPU *cpu);
void fn_08A72(CPU *cpu);
void fn_08AB8(CPU *cpu);
void fn_08B4A(CPU *cpu);
void fn_08B64(CPU *cpu);
void fn_08BDF(CPU *cpu);
void fn_08C17(CPU *cpu);
void fn_08C5A(CPU *cpu);
void fn_08C93(CPU *cpu);
void fn_08CCD(CPU *cpu);
void fn_08D01(CPU *cpu);
void fn_08D7A(CPU *cpu);
void fn_08DB7(CPU *cpu);
void fn_08F75(CPU *cpu);
void play_sound_effect(CPU *cpu); /* 0x08FB5; name inferred from behavior, fn_08FB5 is its shim */
void fn_08FB5(CPU *cpu);
void fn_08FF0(CPU *cpu);
void fn_09035(CPU *cpu);
void wait_sound_effect_done(CPU *cpu); /* 0x09035; name inferred from behavior, fn_09035 is its shim */
void fn_09054(CPU *cpu);
void sound_effect_playing(CPU *cpu); /* 0x09054; name inferred from behavior, fn_09054 is its shim */
void set_mode_x(CPU *cpu);  /* 0x09078; name inferred from behavior, fn_09078 is its shim */
void fn_09078(CPU *cpu);
void fn_090C9(CPU *cpu);
void init_video_mode(CPU *cpu); /* 0x090C9; name inferred from behavior, fn_090C9 is its shim */
void fn_090E4(CPU *cpu);
void set_video_mode_for_driver(CPU *cpu); /* 0x090E4; name inferred from behavior, fn_090E4 is its shim */
void fn_0912E(CPU *cpu);
void decompress_rle_or_copy(CPU *cpu); /* 0x0912E; name inferred from behavior, fn_0912E is its shim */
void copy_window_to_vga(CPU *cpu); /* 0x0920E; name inferred from behavior, fn_0920E is its shim */
void fn_0920E(CPU *cpu);
void copy_vga_to_window(CPU *cpu); /* 0x09283; name inferred from behavior, fn_09283 is its shim */
void fn_09283(CPU *cpu);
void copy_vga_rows(CPU *cpu);  /* 0x092F8; name inferred from behavior, fn_092F8 is its shim */
void fn_092F8(CPU *cpu);
void copy_rows_to_vga(CPU *cpu);  /* 0x0933A; name inferred from behavior, fn_0933A is its shim */
void fn_0933A(CPU *cpu);
void fn_0937C(CPU *cpu);
void copy_window_rect_to_buf(CPU *cpu); /* 0x0937C; name inferred from behavior, fn_0937C is its shim */
void fn_093D2(CPU *cpu);
void copy_buf_to_window_rect(CPU *cpu); /* 0x093D2; name inferred from behavior, fn_093D2 is its shim */
void fn_09429(CPU *cpu);
void set_virtual_width(CPU *cpu);  /* 0x09429; name inferred from behavior, fn_09429 is its shim */
void fn_09501(CPU *cpu);
void set_mode_x_display_start(CPU *cpu); /* 0x09501; name inferred from behavior, fn_09501 is its shim */
void fn_09570(CPU *cpu);
void draw_mode_x_hline(CPU *cpu); /* 0x09570; name inferred from behavior, fn_09570 is its shim */
void fn_09626(CPU *cpu);
void clear_mode_x_rows(CPU *cpu);  /* 0x096C6; name inferred from behavior, fn_096C6 is its shim */
void fn_096C6(CPU *cpu);
void blit_transparent_to_mode_x(CPU *cpu); /* 0x09729; name inferred from behavior, fn_09729 is its shim */
void fn_09729(CPU *cpu);
void blit_bitmap_to_mode_x(CPU *cpu); /* 0x09848; name inferred from behavior, fn_09848 is its shim */
void fn_09848(CPU *cpu);
void copy_mode_x_rect(CPU *cpu); /* 0x0995A; name inferred from behavior, fn_0995A is its shim */
void fn_0995A(CPU *cpu);
void copy_wide_to_mode_x(CPU *cpu); /* 0x09A10; name inferred from behavior, fn_09A10 is its shim */
void fn_09A10(CPU *cpu);
void draw_rle_sprite_mode_x(CPU *cpu); /* 0x09ACB; name inferred from behavior, fn_09ACB is its shim */
void fn_09ACB(CPU *cpu);
void fn_09C8E(CPU *cpu);
void draw_brush_mode_x(CPU *cpu); /* 0x09C8E; name inferred from behavior, fn_09C8E is its shim */
void fn_09DC7(CPU *cpu);
void draw_mode_x_run(CPU *cpu); /* 0x09DC7; name inferred from behavior, fn_09DC7 is its shim */
void mode_x_getpixel(CPU *cpu);  /* 0x0A172; name inferred from behavior, fn_0A172 is its shim */
void fn_0A172(CPU *cpu);
void clear_vga_rows(CPU *cpu);  /* 0x0A1C5; name inferred from behavior, fn_0A1C5 is its shim */
void fn_0A1C5(CPU *cpu);
void blit_bitmap_clipped(CPU *cpu); /* 0x0A207; name inferred from behavior, fn_0A207 is its shim */
void fn_0A207(CPU *cpu);
void linear_blit(CPU *cpu); /* 0x0A2D2; name inferred from behavior, fn_0A2D2 is its shim */
void fn_0A2D2(CPU *cpu);
void fn_0A34C(CPU *cpu);
void linear_getpixel(CPU *cpu);  /* 0x0A34C; name inferred from behavior, fn_0A34C is its shim */
void draw_hline(CPU *cpu); /* 0x0A379; name inferred from behavior, fn_0A379 is its shim */
void fn_0A379(CPU *cpu);
void xor_hline(CPU *cpu); /* 0x0A41E; name inferred from behavior, fn_0A41E is its shim */
void fn_0A41E(CPU *cpu);
void linear_vline(CPU *cpu);  /* 0x0A4C0; name inferred from behavior, fn_0A4C0 is its shim */
void fn_0A4C0(CPU *cpu);
void fn_0A561(CPU *cpu);
void clear_linear_window_rows(CPU *cpu); /* 0x0A561; name inferred from behavior, fn_0A561 is its shim */
void draw_rle_sprite(CPU *cpu); /* 0x0A648; name inferred from behavior, fn_0A648 is its shim */
void fn_0A648(CPU *cpu);
void draw_rle_sprite_unclipped(CPU *cpu); /* 0x0A905; name inferred from behavior, fn_0A905 is its shim */
void fn_0A905(CPU *cpu);
void fn_0AA8F(CPU *cpu);
void copy_linear_window_rect(CPU *cpu); /* 0x0AA8F; name inferred from behavior, fn_0AA8F is its shim */
void fn_0AB68(CPU *cpu);
void copy_window_rect_nowrap(CPU *cpu); /* 0x0AB68; name inferred from behavior, fn_0AB68 is its shim */
void fn_0ABE8(CPU *cpu);
void init_linear_window(CPU *cpu); /* 0x0ABE8; name inferred from behavior, fn_0ABE8 is its shim */
void fn_0AC38(CPU *cpu);
void copy_linear_block(CPU *cpu); /* 0x0AC38; name inferred from behavior, fn_0AC38 is its shim */
void fn_0ACC7(CPU *cpu);
void copy_far_bytes(CPU *cpu); /* 0x0ACC7; name inferred from behavior, fn_0ACC7 is its shim */
void fn_0ACEC(CPU *cpu);
void load_palette_retrace(CPU *cpu); /* 0x0ACEC; name inferred from behavior, fn_0ACEC is its shim */
void fn_0AD3B(CPU *cpu); /* 0x0AD3B; bitmap glyph, same body as draw_sheet_cell */
void draw_sheet_cell(CPU *cpu); /* 0x0AE54; name inferred from behavior, fn_0AE54 is its shim */
void fn_0AE54(CPU *cpu);
void blit_sprite_mode_x(CPU *cpu); /* 0x0AF6F; name inferred from behavior, fn_0AF6F is its shim */
void fn_0AF6F(CPU *cpu);
void fn_0B099(CPU *cpu);
void set_plane_stride(CPU *cpu);  /* 0x0B099; name inferred from behavior, fn_0B099 is its shim */
void blit_transparent_to_bitmap(CPU *cpu); /* 0x0B0C3; name inferred from behavior, fn_0B0C3 is its shim */
void fn_0B0C3(CPU *cpu);
void blit_transparent_to_bitmap_clipped(CPU *cpu); /* 0x0B198; name inferred from behavior, fn_0B198 is its shim */
void fn_0B198(CPU *cpu);
void flush_keys_reset_cursor(CPU *cpu); /* 0x0B299; name inferred from behavior, fn_0B299 is its shim */
void fn_0B299(CPU *cpu);
void fn_0B2D4(CPU *cpu);
void init_view_entry(CPU *cpu); /* 0x0B2D4; name inferred from behavior, fn_0B2D4 is its shim */
void fn_0B332(CPU *cpu);
void noop_far_return(CPU *cpu); /* 0x0B332; name inferred from behavior, fn_0B332 is its shim */
void fn_0B342(CPU *cpu);
void start_month_widget_animation(CPU *cpu); /* 0x0B342; name inferred from behavior, fn_0B342 is its shim */
void fn_0B354(CPU *cpu);
void set_month_widget(CPU *cpu); /* 0x0B354; name inferred from behavior, fn_0B354 is its shim */
void fn_0B37E(CPU *cpu);
void draw_month_widget(CPU *cpu); /* 0x0B37E; name inferred from behavior, fn_0B37E is its shim */
void fn_0B40A(CPU *cpu);
void animate_view_flyby(CPU *cpu); /* 0x0B40A; name inferred from behavior, fn_0B40A is its shim */
void fn_0B4CC(CPU *cpu);
void ctrl_key_down(CPU *cpu); /* 0x0B4CC; name inferred from behavior, fn_0B4CC is its shim */
void fn_0B4E7(CPU *cpu);
void handle_ctrl_hotkeys(CPU *cpu); /* 0x0B4E7; name inferred from behavior, fn_0B4E7 is its shim */
void fn_0B5A0(CPU *cpu);
void play_demo_record(CPU *cpu); /* 0x0B5A0; name inferred from behavior, fn_0B5A0 is its shim */
void fn_0B666(CPU *cpu);
void play_view_music(CPU *cpu); /* 0x0B666; name inferred from behavior, fn_0B666 is its shim */
void fn_0B6CD(CPU *cpu);
void redraw_view_page(CPU *cpu); /* 0x0B6CD; name inferred from behavior, fn_0B6CD is its shim */
void fn_0B73A(CPU *cpu);
void run_view_event_loop(CPU *cpu); /* 0x0B73A; name inferred from behavior, fn_0B73A is its shim */
void fn_0B977(CPU *cpu);
void add_hotspot(CPU *cpu); /* 0x0B977; name inferred from behavior, fn_0B977 is its shim */
void fn_0B9EE(CPU *cpu);
void remove_hotspot_by_id(CPU *cpu); /* 0x0B9EE; name inferred from behavior, fn_0B9EE is its shim */
void fn_0BA53(CPU *cpu);
void update_hotspot(CPU *cpu); /* 0x0BA53; name inferred from behavior, fn_0BA53 is its shim */
void fn_0BACC(CPU *cpu);
void find_object_by_id(CPU *cpu); /* 0x0BACC; name inferred from behavior, fn_0BACC is its shim */
void fn_0BB0B(CPU *cpu);
void reset_object_tables(CPU *cpu); /* 0x0BB0B; name inferred from behavior, fn_0BB0B is its shim */
void fn_0BB29(CPU *cpu);
void find_hotspot_at(CPU *cpu); /* 0x0BB29; name inferred from behavior, fn_0BB29 is its shim */
void fn_0BBB0(CPU *cpu);
void find_park_item_index(CPU *cpu); /* 0x0BBB0; name inferred from behavior, fn_0BBB0 is its shim */
void fn_0BBF0(CPU *cpu);
void add_bottom_bar_icon(CPU *cpu); /* 0x0BBF0; name inferred from behavior, fn_0BBF0 is its shim */
void layout_bottom_icon_bar(CPU *cpu); /* 0x0BCB4; name inferred from behavior, fn_0BCB4 is its shim */
void fn_0BCB4(CPU *cpu);
void draw_park_item(CPU *cpu); /* 0x0BDD6; name inferred from behavior, fn_0BDD6 is its shim */
void fn_0BDD6(CPU *cpu);
void fn_0BEB6(CPU *cpu);
void get_icon_state(CPU *cpu); /* 0x0BEB6; name inferred from behavior, fn_0BEB6 is its shim */
void fn_0BEEA(CPU *cpu);
void enable_dragged_icons(CPU *cpu); /* 0x0BEEA; name inferred from behavior, fn_0BEEA is its shim */
void fn_0BF31(CPU *cpu);
void set_icon_state(CPU *cpu); /* 0x0BF31; name inferred from behavior, fn_0BF31 is its shim */
void fn_0C029(CPU *cpu);
void scroll_bottom_icon_bar(CPU *cpu); /* 0x0C029; name inferred from behavior, fn_0C029 is its shim */
void fn_0C0D9(CPU *cpu);
void save_screen_tables(CPU *cpu); /* 0x0C0D9; name inferred from behavior, fn_0C0D9 is its shim */
void fn_0C15D(CPU *cpu);
void restore_screen_tables(CPU *cpu); /* 0x0C15D; name inferred from behavior, fn_0C15D is its shim */
void fn_0C1E1(CPU *cpu);
void invalidate_window_scrolls(CPU *cpu); /* 0x0C1E1; name inferred from behavior, fn_0C1E1 is its shim */
void refresh_back_window(CPU *cpu); /* 0x0C1F6; name inferred from behavior, fn_0C1F6 is its shim */
void fn_0C1F6(CPU *cpu);
void fn_0C2C3(CPU *cpu);
void clear_dirty_map(CPU *cpu); /* 0x0C2C3; name inferred from behavior, fn_0C2C3 is its shim */
void fn_0C2EF(CPU *cpu);
void mark_all_dirty_tiles(CPU *cpu); /* 0x0C2EF; name inferred from behavior, fn_0C2EF is its shim */
void fn_0C33E(CPU *cpu);
void mark_dirty_rect_both(CPU *cpu); /* 0x0C33E; name inferred from behavior, fn_0C33E is its shim */
void fn_0C392(CPU *cpu);
void draw_shape_and_mark_dirty(CPU *cpu); /* 0x0C392; name inferred from behavior, fn_0C392 is its shim */
void fn_0C3F6(CPU *cpu);
void mark_dirty_rect_other_map(CPU *cpu); /* 0x0C3F6; name inferred from behavior, fn_0C3F6 is its shim */
void mark_dirty_tiles(CPU *cpu);  /* 0x0C434; name inferred from behavior, fn_0C434 is its shim */
void fn_0C434(CPU *cpu);
void draw_centred_image3(CPU *cpu); /* 0x0C4EE; name inferred from behavior, fn_0C4EE is its shim */
void fn_0C4EE(CPU *cpu);
void fn_0C596(CPU *cpu);
void mark_state_changed(CPU *cpu); /* 0x0C596; name inferred from behavior, fn_0C596 is its shim */
void fn_0C5AC(CPU *cpu);
void unmark_state_changed(CPU *cpu); /* 0x0C5AC; name inferred from behavior, fn_0C5AC is its shim */
void fn_0C5D0(CPU *cpu);
void get_state_changed(CPU *cpu); /* 0x0C5D0; name inferred from behavior, fn_0C5D0 is its shim */
void fn_0C5DF(CPU *cpu);
void check_timer_expired(CPU *cpu); /* 0x0C5DF; name inferred from behavior, fn_0C5DF is its shim */
void fn_0C607(CPU *cpu);
void set_timer_deadline(CPU *cpu); /* 0x0C607; name inferred from behavior, fn_0C607 is its shim */
void fn_0C631(CPU *cpu);
void get_timer_deadline(CPU *cpu); /* 0x0C631; name inferred from behavior, fn_0C631 is its shim */
void fn_0C662(CPU *cpu);
void poll_skip_or_timeout(CPU *cpu); /* 0x0C662; name inferred from behavior, fn_0C662 is its shim */
void fn_0C6A6(CPU *cpu);
void game_startup(CPU *cpu); /* 0x0C6A6; name inferred from behavior, fn_0C6A6 is its shim */
void fn_0CC2C(CPU *cpu);
void exit_with_farewell(CPU *cpu); /* 0x0CC2C; name inferred from behavior, fn_0CC2C is its shim */
void fn_0CC83(CPU *cpu);
void get_path_buffer(CPU *cpu); /* 0x0CC83; name inferred from behavior, fn_0CC83 is its shim */
void fn_0CCD7(CPU *cpu);
void check_save_path(CPU *cpu); /* 0x0CCD7; name inferred from behavior, fn_0CCD7 is its shim */
void run_game_state_machine(CPU *cpu); /* 0x0CDDB; name inferred from behavior, fn_0CDDB is its shim */
void fn_0CDDB(CPU *cpu);
void fn_0CF75(CPU *cpu);
void read_be16(CPU *cpu); /* 0x0CF75; name inferred from behavior, fn_0CF75 is its shim */
void fn_0CF9D(CPU *cpu);
void write_be16(CPU *cpu); /* 0x0CF9D; name inferred from behavior, fn_0CF9D is its shim */
void escape_menu_callback(CPU *cpu); /* linear 0x0CFCC */
void escape_menu(CPU *cpu);          /* linear 0x0D1FE */
void fn_0D689(CPU *cpu);
void is_win30_real_or_std_mode(CPU *cpu); /* 0x0D689; name inferred from behavior, fn_0D689 is its shim */
void fn_0D6C3(CPU *cpu);
void is_windows_enhanced_mode(CPU *cpu); /* 0x0D6C3; name inferred from behavior, fn_0D6C3 is its shim */
void fn_0D6FD(CPU *cpu);
void is_dos_task_switcher(CPU *cpu); /* 0x0D6FD; name inferred from behavior, fn_0D6FD is its shim */
void fn_0D75A(CPU *cpu);
void get_windows_mode(CPU *cpu); /* 0x0D75A; name inferred from behavior, fn_0D75A is its shim */
void fn_0D794(CPU *cpu);
void get_win30_mode(CPU *cpu); /* 0x0D794; name inferred from behavior, fn_0D794 is its shim */
void fn_0D825(CPU *cpu);
void is_running_under_windows(CPU *cpu); /* 0x0D825; name inferred from behavior, fn_0D825 is its shim */
void fn_0D847(CPU *cpu);
void get_dos_version(CPU *cpu); /* 0x0D847; name inferred from behavior, fn_0D847 is its shim */
void fn_0D885(CPU *cpu);
void load_view_level(CPU *cpu); /* 0x0D885; name inferred from behavior, fn_0D885 is its shim */
void fn_0DBF1(CPU *cpu);
void select_view_level(CPU *cpu); /* 0x0DBF1; name inferred from behavior, fn_0DBF1 is its shim */
void fn_0DC3F(CPU *cpu);
void push_font(CPU *cpu); /* 0x0DC3F; name inferred from behavior, fn_0DC3F is its shim */
void fn_0DC76(CPU *cpu);
void pop_font(CPU *cpu); /* 0x0DC76; name inferred from behavior, fn_0DC76 is its shim */
void fn_0DC9E(CPU *cpu);
void reload_view_level(CPU *cpu); /* 0x0DC9E; name inferred from behavior, fn_0DC9E is its shim */
void fn_0DD23(CPU *cpu);
void load_level_entries(CPU *cpu); /* 0x0DD23; name inferred from behavior, fn_0DD23 is its shim */
void fn_0E1D5(CPU *cpu);
void create_object_from_entry(CPU *cpu); /* 0x0E1D5; name inferred from behavior, fn_0E1D5 is its shim */
void fn_0E281(CPU *cpu);
void load_sprite_from_file(CPU *cpu); /* 0x0E281; name inferred from behavior, fn_0E281 is its shim */
void fn_0E359(CPU *cpu);
void load_sprite_control(CPU *cpu); /* 0x0E359; name inferred from behavior, fn_0E359 is its shim */
void fn_0E4CB(CPU *cpu);
void fn_0E659(CPU *cpu);
void release_view_levels(CPU *cpu); /* 0x0E659; name inferred from behavior, fn_0E659 is its shim */
void fn_0E7C8(CPU *cpu);
void load_picture(CPU *cpu); /* 0x0E7F5; name inferred from behavior, fn_0E7F5 is its shim */
void fn_0E7F5(CPU *cpu);
void fn_0EA3E(CPU *cpu);
void unpack_rle_bytes(CPU *cpu); /* 0x0EA3E; name inferred from behavior, fn_0EA3E is its shim */
void fn_0EB09(CPU *cpu);
void show_fatal_error(CPU *cpu); /* 0x0EB32; name inferred from behavior, fn_0EB32 is its shim */
void fn_0EB32(CPU *cpu);
void fn_0EC2D(CPU *cpu);
void load_source_palette(CPU *cpu); /* 0x0EC2D; name inferred from behavior, fn_0EC2D is its shim */
void draw_library_picture(CPU *cpu); /* 0x0EC68; name inferred from behavior, fn_0EC68 is its shim */
void fn_0EC68(CPU *cpu);
void fn_0EEDB(CPU *cpu);
void rotate_palette_ranges(CPU *cpu); /* 0x0EEDB; name inferred from behavior, fn_0EEDB is its shim */
void fn_0F01D(CPU *cpu);
void fn_0F033(CPU *cpu);
void load_picture_slot(CPU *cpu); /* 0x0F033; name inferred from behavior, fn_0F033 is its shim */
void fn_0F0C5(CPU *cpu);
void init_graphics_driver(CPU *cpu); /* 0x0F0C5; name inferred from behavior, fn_0F0C5 is its shim */
void fn_0F4E8(CPU *cpu);
void fn_0F4FE(CPU *cpu);
void fatal_exit(CPU *cpu); /* 0x0F4FE; name inferred from behavior, fn_0F4FE is its shim */
void fn_0F57D(CPU *cpu);
void fn_0F5C8(CPU *cpu);
void fade_out_palette(CPU *cpu); /* 0x0F5C8; name inferred from behavior, fn_0F5C8 is its shim */
void fn_0F659(CPU *cpu);
void fn_0F6A4(CPU *cpu);
void fade_in_palette(CPU *cpu); /* 0x0F6A4; name inferred from behavior, fn_0F6A4 is its shim */
void fn_0F732(CPU *cpu);
void fn_0F7A8(CPU *cpu);
void fill_bitmap_rect(CPU *cpu); /* 0x0F7A8; name inferred from behavior, fn_0F7A8 is its shim */
void fill_rect_cols(CPU *cpu); /* 0x0F7E9; name inferred from behavior, fn_0F7E9 is its shim */
void fn_0F7E9(CPU *cpu);
void fill_rect_rows(CPU *cpu); /* 0x0F905; name inferred from behavior, fn_0F905 is its shim */
void fn_0F905(CPU *cpu);
void fill_rect_on_page(CPU *cpu); /* 0x0FA1E; name inferred from behavior, fn_0FA1E is its shim */
void fn_0FA1E(CPU *cpu);
void blit_rect_to_window(CPU *cpu); /* 0x0FB30; name inferred from behavior, fn_0FB30 is its shim */
void fn_0FB30(CPU *cpu);
void fn_0FC7D(CPU *cpu);
void clear_page_rows(CPU *cpu); /* 0x0FC7D; name inferred from behavior, fn_0FC7D is its shim */
void clear_fullscreen(CPU *cpu);  /* 0x0FD31; name inferred from behavior, fn_0FD31 is its shim */
void fn_0FD31(CPU *cpu);
void fn_0FDC1(CPU *cpu);
void clip_screen_rect(CPU *cpu);  /* 0x0FDC1; name inferred from behavior, fn_0FDC1 is its shim */
void fn_0FEF3(CPU *cpu);
void replace_sprite_colour(CPU *cpu); /* 0x0FEF3; name inferred from behavior, fn_0FEF3 is its shim */
void fn_0FF69(CPU *cpu);
void clip_blit_rect(CPU *cpu); /* 0x0FF69; name inferred from behavior, fn_0FF69 is its shim */
void fn_10032(CPU *cpu);
void set_clip_rect(CPU *cpu); /* 0x10032; name inferred from behavior, fn_10032 is its shim */
void present_page(CPU *cpu); /* 0x1005A; name inferred from behavior, fn_1005A is its shim */
void fn_1005A(CPU *cpu);
void copy_wide_rect_to_screen(CPU *cpu); /* 0x10176; name inferred from behavior, fn_10176 is its shim */
void fn_10176(CPU *cpu);
void fn_101F0(CPU *cpu);
void set_palette_range(CPU *cpu); /* 0x101F0; name inferred from behavior, fn_101F0 is its shim */
void draw_shape_clipped(CPU *cpu); /* 0x10224; name inferred from behavior, fn_10224 is its shim */
void fn_10224(CPU *cpu);
void draw_sprite_clipped(CPU *cpu); /* 0x10606; name inferred from behavior, fn_10606 is its shim */
void fn_10606(CPU *cpu);
void fn_10903(CPU *cpu);
void plot_pixel(CPU *cpu); /* 0x10903; name inferred from behavior, fn_10903 is its shim */
void fn_1092C(CPU *cpu);
void set_rect_fill_rows(CPU *cpu); /* 0x1092C; name inferred from behavior, fn_1092C is its shim */
void fn_10942(CPU *cpu);
void draw_line(CPU *cpu); /* 0x10942; name inferred from behavior, fn_10942 is its shim */
void load_font(CPU *cpu); /* 0x10AE8; name inferred from behavior, fn_10AE8 is its shim */
void fn_10AE8(CPU *cpu);
void init_text_system(CPU *cpu); /* 0x10C86; name inferred from behavior, fn_10C86 is its shim */
void fn_10C86(CPU *cpu);
void fn_10D19(CPU *cpu);
void set_font_colour(CPU *cpu); /* 0x10D19; name inferred from behavior, fn_10D19 is its shim */
void fn_10DBC(CPU *cpu);
void render_text_buffer(CPU *cpu); /* 0x10DBC; name inferred from behavior, fn_10DBC is its shim */
void blit_buffer_clamped_to_screen(CPU *cpu); /* 0x10E25; name inferred from behavior, fn_10E25 is its shim */
void fn_10E25(CPU *cpu);
void fn_10EEB(CPU *cpu);
void unlock_font_handles(CPU *cpu); /* 0x10EEB; name inferred from behavior, fn_10EEB is its shim */
void fn_10F17(CPU *cpu);
void select_font(CPU *cpu); /* 0x10F17; name inferred from behavior, fn_10F17 is its shim */
void fn_10F4A(CPU *cpu);
void font_height(CPU *cpu); /* 0x10F4A; name inferred from behavior, fn_10F4A is its shim */
void fn_10F5E(CPU *cpu);
void m_char_pixel_width(CPU *cpu); /* 0x10F5E; name inferred from behavior, fn_10F5E is its shim */
void fn_10F77(CPU *cpu);
void chars_pixel_width(CPU *cpu); /* 0x10F77; name inferred from behavior, fn_10F77 is its shim */
void fn_10FD9(CPU *cpu);
void string_pixel_width(CPU *cpu); /* 0x10FD9; name inferred from behavior, fn_10FD9 is its shim */
void fn_10FFA(CPU *cpu);
void char_pixel_width(CPU *cpu); /* 0x10FFA; name inferred from behavior, fn_10FFA is its shim */
void fn_1101A(CPU *cpu);
void draw_string(CPU *cpu); /* 0x1101A; name inferred from behavior, fn_1101A is its shim */
void draw_text(CPU *cpu); /* 0x11049; name inferred from behavior, fn_11049 is its shim */
void fn_11049(CPU *cpu);
void wrap_text_lines(CPU *cpu); /* 0x1127F; name inferred from behavior, fn_1127F is its shim */
void fn_1127F(CPU *cpu);
void fn_113FA(CPU *cpu);
void type0_control_handler(CPU *cpu); /* 0x113FA; name inferred from behavior, fn_113FA is its shim */
void fn_11493(CPU *cpu);
void type1_control_handler(CPU *cpu); /* 0x11493; name inferred from behavior, fn_11493 is its shim */
void checkbox(CPU *cpu);            /* linear 0x115FC */
void fn_11856(CPU *cpu);
void spinner_control_handler(CPU *cpu); /* 0x11856; name inferred from behavior, fn_11856 is its shim */
void fn_11C1D(CPU *cpu);
void list_control_handler(CPU *cpu); /* 0x11C1D; name inferred from behavior, fn_11C1D is its shim */
void fn_122E6(CPU *cpu);
void frame_control_handler(CPU *cpu); /* 0x122E6; name inferred from behavior, fn_122E6 is its shim */
void fn_1231F(CPU *cpu);
void type6_control_handler(CPU *cpu); /* 0x1231F; name inferred from behavior, fn_1231F is its shim */
void fn_123D6(CPU *cpu);
void draw_text_control(CPU *cpu); /* 0x123D6; name inferred from behavior, fn_123D6 is its shim */
void fn_125DA(CPU *cpu);
void text_control_handler(CPU *cpu); /* 0x125DA; name inferred from behavior, fn_125DA is its shim */
void find_dialog_control_index(CPU *cpu); /* 0x1273E; name inferred from behavior, fn_1273E is its shim */
void fn_1273E(CPU *cpu);
void find_dialog_control(CPU *cpu); /* 0x1277C; name inferred from behavior, fn_1277C is its shim */
void fn_1277C(CPU *cpu);
void dispatch_dialog_callback(CPU *cpu); /* 0x127BB; name inferred from behavior, fn_127BB is its shim */
void fn_127BB(CPU *cpu);
void dialog_enter_noop(CPU *cpu); /* 0x127EA; name inferred from behavior, fn_127EA is its shim */
void fn_127EA(CPU *cpu);
void fn_127F8(CPU *cpu);
void set_dialog_pending_control(CPU *cpu); /* 0x127F8; name inferred from behavior, fn_127F8 is its shim */
void fn_1280E(CPU *cpu);
void dialog_event_handler(CPU *cpu); /* 0x1280E; name inferred from behavior, fn_1280E is its shim */
void run_dialog(CPU *cpu);          /* linear 0x129CD */
void fn_12D38(CPU *cpu);
void draw_bevel_panel_page0(CPU *cpu); /* 0x12D38; name inferred from behavior, fn_12D38 is its shim */
void draw_bevel_panel(CPU *cpu); /* 0x12D5F; name inferred from behavior, fn_12D5F is its shim */
void fn_12D5F(CPU *cpu);
void fn_12E9A(CPU *cpu);
void draw_control_frame(CPU *cpu); /* 0x12E9A; name inferred from behavior, fn_12E9A is its shim */
void fn_12F32(CPU *cpu);
void draw_dialog_frame(CPU *cpu); /* 0x12F32; name inferred from behavior, fn_12F32 is its shim */
void fn_1303B(CPU *cpu);
void message_box_callback(CPU *cpu); /* 0x1303B; name inferred from behavior, fn_1303B is its shim */
void message_box(CPU *cpu); /* 0x130A0; name inferred from behavior, fn_130A0 is its shim */
void fn_130A0(CPU *cpu);
void fn_132F8(CPU *cpu);
void show_message_box_callback(CPU *cpu); /* 0x132F8; name inferred from behavior, fn_132F8 is its shim */
void show_message_box(CPU *cpu); /* 0x13336; name inferred from behavior, fn_13336 is its shim */
void fn_13336(CPU *cpu);
void fn_135AA(CPU *cpu);
void dialog_leave_noop(CPU *cpu); /* 0x135AA; name inferred from behavior, fn_135AA is its shim */
void fn_135BA(CPU *cpu);
void send_control_message(CPU *cpu); /* 0x135BA; name inferred from behavior, fn_135BA is its shim */
void set_dialog_result(CPU *cpu); /* 0x13622; name inferred from behavior, fn_13622 is its shim */
void fn_13622(CPU *cpu);
void fn_13638(CPU *cpu);
void dialog_park_loop(CPU *cpu); /* 0x13638; name inferred from behavior, fn_13638 is its shim */
void set_control(CPU *cpu);         /* linear 0x13712 */
void fn_13780(CPU *cpu);
void dim_dialog_palette(CPU *cpu); /* 0x13780; name inferred from behavior, fn_13780 is its shim */
void fn_13898(CPU *cpu);
void restore_dialog_palette(CPU *cpu); /* 0x13898; name inferred from behavior, fn_13898 is its shim */
void fn_138F1(CPU *cpu);
void read_key_extended(CPU *cpu); /* 0x138F1; name inferred from behavior, fn_138F1 is its shim */
void fn_13916(CPU *cpu);
void wait_key_blink_cursor(CPU *cpu); /* 0x13916; name inferred from behavior, fn_13916 is its shim */
void text_edit(CPU *cpu); /* linear 0x139AC */
void fn_13C59(CPU *cpu);
void advance_pen_field_a(CPU *cpu); /* 0x13C59; name inferred from behavior, fn_13C59 is its shim */
void fn_13CA7(CPU *cpu);
void build_pen_ground_tables(CPU *cpu); /* 0x13CA7; name inferred from behavior, fn_13CA7 is its shim */
void fn_13E1C(CPU *cpu);
void free_pen_ground_tables(CPU *cpu); /* 0x13E1C; name inferred from behavior, fn_13E1C is its shim */
void fn_13E5D(CPU *cpu);
void place_dino_hotspot(CPU *cpu); /* 0x13E5D; name inferred from behavior, fn_13E5D is its shim */
void fn_13F21(CPU *cpu);
void clear_dino_slots(CPU *cpu); /* 0x13F21; name inferred from behavior, fn_13F21 is its shim */
void fn_13F47(CPU *cpu);
void create_dino_instance(CPU *cpu); /* 0x13F47; name inferred from behavior, fn_13F47 is its shim */
void fn_140D1(CPU *cpu);
void draw_pen_overlays(CPU *cpu); /* 0x140D1; name inferred from behavior, fn_140D1 is its shim */
void fn_14177(CPU *cpu);
void animate_pen_records(CPU *cpu); /* 0x14177; name inferred from behavior, fn_14177 is its shim */
void fn_141ED(CPU *cpu);
void clear_draw_list(CPU *cpu); /* 0x141ED; name inferred from behavior, fn_141ED is its shim */
void fn_14211(CPU *cpu);
void draw_draw_list(CPU *cpu); /* 0x14211; name inferred from behavior, fn_14211 is its shim */
void fn_1426B(CPU *cpu);
void add_draw_list_entry(CPU *cpu); /* 0x1426B; name inferred from behavior, fn_1426B is its shim */
void fn_142D0(CPU *cpu);
void remove_park_actor(CPU *cpu); /* 0x142D0; name inferred from behavior, fn_142D0 is its shim */
void fn_14326(CPU *cpu);
void update_actor_slots(CPU *cpu); /* 0x14326; name inferred from behavior, fn_14326 is its shim */
void fn_1446A(CPU *cpu);
void update_pen_dinos(CPU *cpu); /* 0x1446A; name inferred from behavior, fn_1446A is its shim */
void fn_14AB3(CPU *cpu);
void plan_actor_path(CPU *cpu); /* 0x14AB3; name inferred from behavior, fn_14AB3 is its shim */
void fn_14CAB(CPU *cpu);
void commit_actor_location(CPU *cpu); /* 0x14CAB; name inferred from behavior, fn_14CAB is its shim */
void fn_14CFC(CPU *cpu);
void update_park_actor(CPU *cpu); /* 0x14CFC; name inferred from behavior, fn_14CFC is its shim */
void fn_1518F(CPU *cpu);
void spawn_park_actor(CPU *cpu); /* 0x1518F; name inferred from behavior, fn_1518F is its shim */
void fn_15437(CPU *cpu);
void step_park_actor(CPU *cpu); /* 0x15437; name inferred from behavior, fn_15437 is its shim */
void fn_1555C(CPU *cpu);
void init_park_actors(CPU *cpu); /* 0x1555C; name inferred from behavior, fn_1555C is its shim */
void fn_15615(CPU *cpu);
void update_park_actor_sprites(CPU *cpu); /* 0x15615; name inferred from behavior, fn_15615 is its shim */
void fn_15723(CPU *cpu);
void set_actor_sprite_size(CPU *cpu); /* 0x15723; name inferred from behavior, fn_15723 is its shim */
void fn_15764(CPU *cpu);
void step_dino_ai_4a3a(CPU *cpu); /* 0x15764; name inferred from behavior, fn_15764 is its shim */
void fn_1590A(CPU *cpu);
void fn_16FF2(CPU *cpu);
void fn_16DD5(CPU *cpu);
void step_dino_ai_4ab2(CPU *cpu); /* 0x1590A; name inferred from behavior, fn_1590A is its shim; now in the dispatch table */
void fn_15ABA(CPU *cpu);
void step_dino_ai_4bd0(CPU *cpu); /* 0x15ABA; name inferred from behavior, fn_15ABA is its shim */
void fn_15BE6(CPU *cpu);
void step_dino_ai_4ca2(CPU *cpu); /* 0x15BE6; name inferred from behavior, fn_15BE6 is its shim */
void fn_15CBF(CPU *cpu);
void step_dino_ai_4cde(CPU *cpu); /* 0x15CBF; name inferred from behavior, fn_15CBF is its shim */
void fn_15E16(CPU *cpu);
void step_dino_ai_4d56(CPU *cpu); /* 0x15E16; name inferred from behavior, fn_15E16 is its shim; now in the dispatch table */
void fn_15F9E(CPU *cpu);
void step_dino_ai_4ea0(CPU *cpu); /* 0x160F9; name inferred from behavior, fn_160F9 is its shim; now in the dispatch table */
void step_dino_ai_4e0a(CPU *cpu); /* 0x15F9E; name inferred from behavior, fn_15F9E is its shim */
void fn_161C8(CPU *cpu);
void step_dino_ai_4f72(CPU *cpu); /* 0x163B8; name inferred from behavior, fn_163B8 is its shim; now in the dispatch table */
void step_dino_ai_4edc(CPU *cpu); /* 0x161C8; name inferred from behavior, fn_161C8 is its shim */
void fn_16527(CPU *cpu);
void step_dino_ai_5008(CPU *cpu); /* 0x16527; name inferred from behavior, fn_16527 is its shim */
void fn_16692(CPU *cpu);
void step_dino_ai_5116(CPU *cpu); /* 0x16897; name inferred from behavior, fn_16897 is its shim; now in the dispatch table */
void step_dino_ai_5062(CPU *cpu); /* 0x16692; name inferred from behavior, fn_16692 is its shim */
void fn_169B3(CPU *cpu);
void step_dino_ai_529c(CPU *cpu); /* 0x16A9A; name inferred from behavior, fn_16A9A is its shim; now in the dispatch table */
void step_dino_ai_51e8(CPU *cpu); /* 0x169B3; name inferred from behavior, fn_169B3 is its shim */
void fn_16B49(CPU *cpu);
void step_dino_ai_52ba(CPU *cpu); /* 0x16B49; name inferred from behavior, fn_16B49 is its shim */
void fn_16C7B(CPU *cpu);
void fn_170D0(CPU *cpu);
void set_dino_pen_field8(CPU *cpu); /* 0x170D0; name inferred from behavior, fn_170D0 is its shim */
void fn_17118(CPU *cpu);
void load_pens_picture(CPU *cpu); /* 0x17118; name inferred from behavior, fn_17118 is its shim */
void fn_17167(CPU *cpu);
void randomize_pen_frame_offsets(CPU *cpu); /* 0x17167; name inferred from behavior, fn_17167 is its shim */
void fn_17198(CPU *cpu);
void release_pen_sprite(CPU *cpu); /* 0x17198; name inferred from behavior, fn_17198 is its shim */
void fn_17257(CPU *cpu);
void draw_pens_screen(CPU *cpu); /* 0x17257; name inferred from behavior, fn_17257 is its shim */
void fn_176EC(CPU *cpu);
void mark_table_records_for_id(CPU *cpu); /* 0x176EC; name inferred from behavior, fn_176EC is its shim */
void fn_17751(CPU *cpu);
void clear_pen_record_marks(CPU *cpu); /* 0x17751; name inferred from behavior, fn_17751 is its shim */
void setup_park_screen(CPU *cpu); /* 0x17777; name inferred from behavior, fn_17777 is its shim */
void fn_17777(CPU *cpu);
void fn_17874(CPU *cpu);
void load_pen_dino_sprites(CPU *cpu); /* 0x17874; name inferred from behavior, fn_17874 is its shim */
void fn_17951(CPU *cpu);
void fn_17A17(CPU *cpu);
void handle_scroll_view_event(CPU *cpu); /* 0x17AA6; name inferred from behavior, fn_17AA6 is its shim */
void fn_17AA6(CPU *cpu);
void enter_park_view(CPU *cpu); /* 0x17B50; name inferred from behavior, fn_17B50 is its shim */
void fn_17B50(CPU *cpu);
void update_scroll_arrows_and_target(CPU *cpu); /* 0x17C46; name inferred from behavior, fn_17C46 is its shim */
void fn_17C46(CPU *cpu);
void redraw_dirty_tile(CPU *cpu); /* 0x17D62; name inferred from behavior, fn_17D62 is its shim */
void fn_17D62(CPU *cpu);
void fn_17E0D(CPU *cpu);
void article_for_noun(CPU *cpu); /* 0x17E0D; name inferred from behavior, fn_17E0D is its shim */
void fn_17E58(CPU *cpu);
void play_mecc_card(CPU *cpu); /* 0x17E58; name inferred from behavior, fn_17E58 is its shim */
void fn_180AF(CPU *cpu);
void play_manley_card(CPU *cpu); /* 0x180AF; name inferred from behavior, fn_180AF is its shim */
void fn_18186(CPU *cpu);
void fn_181AB(CPU *cpu);
void save_top_ten(CPU *cpu); /* 0x181AB; name inferred from behavior, fn_181AB is its shim */
void fn_18228(CPU *cpu);
void fn_1834F(CPU *cpu);
void top_ten_insert(CPU *cpu); /* 0x1834F; name inferred from behavior, fn_1834F is its shim */
void fn_184C6(CPU *cpu);
void draw_top_ten(CPU *cpu); /* 0x184C6; name inferred from behavior, fn_184C6 is its shim */
void fn_1863E(CPU *cpu);
void title_intro_click_handler(CPU *cpu); /* 0x1863E; name inferred from behavior, fn_1863E is its shim */
void fn_18662(CPU *cpu);
void cycle_rainbow_palette(CPU *cpu); /* 0x18662; name inferred from behavior, fn_18662 is its shim */
void update_title_intro_frame(CPU *cpu); /* 0x1872E; name inferred from behavior, fn_1872E is its shim */
void fn_1872E(CPU *cpu);
void start_park_screen(CPU *cpu); /* 0x18824; name inferred from behavior, fn_18824 is its shim */
void fn_18824(CPU *cpu);
void place_title_logo(CPU *cpu);  /* 0x18952; name inferred from behavior, fn_18952 is its shim */
void fn_18952(CPU *cpu);
void fn_1898A(CPU *cpu);
void screen_mode_2_click_handler(CPU *cpu); /* 0x1898A; name inferred from behavior, fn_1898A is its shim */
void step_centered_shape_sequence(CPU *cpu); /* 0x189BD; name inferred from behavior, fn_189BD is its shim */
void fn_189BD(CPU *cpu);
void enter_screen_mode_2(CPU *cpu); /* 0x18B26; name inferred from behavior, fn_18B26 is its shim */
void fn_18B26(CPU *cpu);
void place_title_logo_slide(CPU *cpu);  /* 0x18C2B; name inferred from behavior, fn_18C2B is its shim */
void fn_18C2B(CPU *cpu);
void fn_18C63(CPU *cpu);
void park_view_intro_click_handler(CPU *cpu); /* 0x18C63; name inferred from behavior, fn_18C63 is its shim */
void animate_image_drop(CPU *cpu); /* 0x18C96; name inferred from behavior, fn_18C96 is its shim */
void fn_18C96(CPU *cpu);
void start_park_view(CPU *cpu); /* 0x18D26; name inferred from behavior, fn_18D26 is its shim */
void fn_18D26(CPU *cpu);
void place_centered_text(CPU *cpu);  /* 0x18E2B; name inferred from behavior, fn_18E2B is its shim */
void fn_18E2B(CPU *cpu);
void fn_18E69(CPU *cpu);
void title_button_handler(CPU *cpu); /* 0x18E69; name inferred from behavior, fn_18E69 is its shim */
void fn_19158(CPU *cpu);
void step_title_screen(CPU *cpu); /* 0x19158; name inferred from behavior, fn_19158 is its shim */
void fn_19224(CPU *cpu);
void start_title_screen(CPU *cpu); /* 0x19224; name inferred from behavior, fn_19224 is its shim */
void fn_193A8(CPU *cpu);
void enter_credits_screen(CPU *cpu); /* 0x193A8; name inferred from behavior, fn_193A8 is its shim */
void fn_193CE(CPU *cpu);
void credits_click_handler(CPU *cpu); /* 0x193CE; name inferred from behavior, fn_193CE is its shim */
void fn_193F2(CPU *cpu);
void fade_credits_palette(CPU *cpu); /* 0x193F2; name inferred from behavior, fn_193F2 is its shim */
void fn_1941C(CPU *cpu);
void step_credits_slide(CPU *cpu); /* 0x1941C; name inferred from behavior, fn_1941C is its shim */
void fn_19509(CPU *cpu);
void run_exit_sequence(CPU *cpu); /* 0x19509; name inferred from behavior, fn_19509 is its shim */
void fn_195ED(CPU *cpu);
void get_string(CPU *cpu); /* 0x195ED; name inferred from behavior, fn_195ED is its shim */
void fn_196CF(CPU *cpu);
void open_file(CPU *cpu); /* 0x196CF; name inferred from behavior, fn_196CF is its shim */
void fn_1972E(CPU *cpu);
void close_file(CPU *cpu); /* 0x1972E; name inferred from behavior, fn_1972E is its shim */
void fn_19767(CPU *cpu);
void read_file(CPU *cpu); /* 0x19767; name inferred from behavior, fn_19767 is its shim */
void fn_197AD(CPU *cpu);
void write_file(CPU *cpu); /* 0x197AD; name inferred from behavior, fn_197AD is its shim */
void fn_197E0(CPU *cpu);
void get_file_length(CPU *cpu); /* 0x197E0; name inferred from behavior, fn_197E0 is its shim */
void fn_19801(CPU *cpu);
void seek_file(CPU *cpu); /* 0x19801; name inferred from behavior, fn_19801 is its shim */
void fn_19840(CPU *cpu);
void reset_all_object_records(CPU *cpu); /* 0x19840; name inferred from behavior, fn_19840 is its shim */
void fn_19878(CPU *cpu);
void reset_object_record(CPU *cpu); /* 0x19878; name inferred from behavior, fn_19878 is its shim */
void fn_19962(CPU *cpu);
void animate_level_actors(CPU *cpu); /* 0x19962; name inferred from behavior, fn_19962 is its shim */
void fn_19D34(CPU *cpu);
void step_act_objects(CPU *cpu); /* 0x19D34; name inferred from behavior, fn_19D34 is its shim */
void fn_1A39A(CPU *cpu);
void step_level_object_scripts(CPU *cpu); /* 0x1A39A; name inferred from behavior, fn_1A39A is its shim */
void fn_1A4A6(CPU *cpu);
void set_item_records_byte(CPU *cpu); /* 0x1A4A6; name inferred from behavior, fn_1A4A6 is its shim */
void fn_1A4EA(CPU *cpu);
void step_object_script(CPU *cpu); /* 0x1A4EA; name inferred from behavior, fn_1A4EA is its shim */
void fn_1A566(CPU *cpu);
void is_script_action_cmd(CPU *cpu); /* 0x1A566; name inferred from behavior, fn_1A566 is its shim */
void fn_1A5DA(CPU *cpu);
void is_script_cond_cmd(CPU *cpu); /* 0x1A5DA; name inferred from behavior, fn_1A5DA is its shim */
void fn_1A649(CPU *cpu);
void run_object_script_command(CPU *cpu); /* 0x1A649; name inferred from behavior, fn_1A649 is its shim */
void fn_1A965(CPU *cpu);
void set_script_flag(CPU *cpu); /* 0x1A965; name inferred from behavior, fn_1A965 is its shim */
void fn_1A986(CPU *cpu);
void add_act_flag(CPU *cpu); /* 0x1A986; name inferred from behavior, fn_1A986 is its shim */
void fn_1A9A7(CPU *cpu);
void clear_act_flag(CPU *cpu); /* 0x1A9A7; name inferred from behavior, fn_1A9A7 is its shim */
void fn_1A9E4(CPU *cpu);
void set_act_wait_timer(CPU *cpu); /* 0x1A9E4; name inferred from behavior, fn_1A9E4 is its shim */
void fn_1AA17(CPU *cpu);
void set_act_custom_anim(CPU *cpu); /* 0x1AA17; name inferred from behavior, fn_1AA17 is its shim */
void fn_1AAAE(CPU *cpu);
void set_act_anim_mode(CPU *cpu); /* 0x1AAAE; name inferred from behavior, fn_1AAAE is its shim */
void fn_1AB88(CPU *cpu);
void set_act_object_x(CPU *cpu); /* 0x1AB88; name inferred from behavior, fn_1AB88 is its shim */
void fn_1ABAC(CPU *cpu);
void set_act_object_y(CPU *cpu); /* 0x1ABAC; name inferred from behavior, fn_1ABAC is its shim */
void fn_1ABD0(CPU *cpu);
void set_act_object_priority(CPU *cpu); /* 0x1ABD0; name inferred from behavior, fn_1ABD0 is its shim */
void fn_1ABF4(CPU *cpu);
void set_act_anim_delay(CPU *cpu); /* 0x1ABF4; name inferred from behavior, fn_1ABF4 is its shim */
void fn_1AC18(CPU *cpu);
void set_act_frame(CPU *cpu); /* 0x1AC18; name inferred from behavior, fn_1AC18 is its shim */
void fn_1AC58(CPU *cpu);
void set_act_shape(CPU *cpu); /* 0x1AC58; name inferred from behavior, fn_1AC58 is its shim */
void fn_1AD18(CPU *cpu);
void set_act_frame_count(CPU *cpu); /* 0x1AD18; name inferred from behavior, fn_1AD18 is its shim */
void fn_1AD4C(CPU *cpu);
void set_act_move_delay(CPU *cpu); /* 0x1AD4C; name inferred from behavior, fn_1AD4C is its shim */
void fn_1AD70(CPU *cpu);
void set_act_visible(CPU *cpu); /* 0x1AD70; name inferred from behavior, fn_1AD70 is its shim */
void fn_1ADA7(CPU *cpu);
void set_act_mirror(CPU *cpu); /* 0x1ADA7; name inferred from behavior, fn_1ADA7 is its shim */
void fn_1ADCB(CPU *cpu);
void set_act_field_ce(CPU *cpu); /* 0x1ADCB; name inferred from behavior, fn_1ADCB is its shim */
void fn_1ADEF(CPU *cpu);
void set_act_velocity_x(CPU *cpu); /* 0x1ADEF; name inferred from behavior, fn_1ADEF is its shim */
void fn_1AE13(CPU *cpu);
void set_act_velocity_y(CPU *cpu); /* 0x1AE13; name inferred from behavior, fn_1AE13 is its shim */
void fn_1AE37(CPU *cpu);
void set_act_target_x(CPU *cpu); /* 0x1AE37; name inferred from behavior, fn_1AE37 is its shim */
void fn_1AE5B(CPU *cpu);
void set_act_target_y(CPU *cpu); /* 0x1AE5B; name inferred from behavior, fn_1AE5B is its shim */
void fn_1AE7F(CPU *cpu);
void set_act_wait_condition(CPU *cpu); /* 0x1AE7F; name inferred from behavior, fn_1AE7F is its shim */
void fn_1AEC5(CPU *cpu);
void set_act_object_id(CPU *cpu); /* 0x1AEC5; name inferred from behavior, fn_1AEC5 is its shim */
void fn_1AEE6(CPU *cpu);
void eval_act_script_condition(CPU *cpu); /* 0x1AEE6; name inferred from behavior, fn_1AEE6 is its shim */
void fn_1B1C4(CPU *cpu);
void fn_1B2AC(CPU *cpu);
void fn_1B51C(CPU *cpu);
void detect_tandy_bios(CPU *cpu); /* 0x1B51C; name inferred from behavior, fn_1B51C is its shim */
void fn_1B55B(CPU *cpu);
void detect_video_adapter(CPU *cpu); /* 0x1B55B; name inferred from behavior, fn_1B55B is its shim */
void fn_1B5D1(CPU *cpu);
void fn_1B677(CPU *cpu);
void show_next_ticker_message(CPU *cpu); /* 0x1B677; name inferred from behavior, fn_1B677 is its shim */
void fn_1B793(CPU *cpu);
void run_mall_scene(CPU *cpu); /* 0x1B793; name inferred from behavior, fn_1B793 is its shim */
void start_day_report(CPU *cpu); /* 0x1BA8F; name inferred from behavior, fn_1BA8F is its shim */
void fn_1BA8F(CPU *cpu);
void fn_1BDA2(CPU *cpu);
void fn_1C161(CPU *cpu);
void tick_script_flag_timer(CPU *cpu); /* 0x1C161; name inferred from behavior, fn_1C161 is its shim */
void redraw_dirty_tile_world(CPU *cpu); /* 0x1C1DC; name inferred from behavior, fn_1C1DC is its shim */
void fn_1C1DC(CPU *cpu);
void fn_1C27D(CPU *cpu);
void reset_click_state(CPU *cpu); /* 0x1C27D; name inferred from behavior, fn_1C27D is its shim */
void park_frame(CPU *cpu); /* linear 0x1C2A6 */
void park_tick_and_click(CPU *cpu); /* 0x1C6F8; name inferred from behavior, fn_1C6F8 is its shim */
void fn_1C6F8(CPU *cpu);
void draw_objects_to_wide_buffer(CPU *cpu); /* 0x1CA93; name inferred from behavior, fn_1CA93 is its shim */
void fn_1CA93(CPU *cpu);
void fn_1CB77(CPU *cpu);
void advance_day_night_palette(CPU *cpu); /* 0x1CB77; name inferred from behavior, fn_1CB77 is its shim */
void fn_1CD27(CPU *cpu);
void update_mall_sound(CPU *cpu); /* 0x1CD27; name inferred from behavior, fn_1CD27 is its shim */
void fn_1CE0B(CPU *cpu);
void animate_mall_object(CPU *cpu); /* 0x1CE0B; name inferred from behavior, fn_1CE0B is its shim */
void save_period_snapshot(CPU *cpu); /* 0x1D0A0; name inferred from behavior, fn_1D0A0 is its shim */
void fn_1D0A0(CPU *cpu);
void fn_1D11F(CPU *cpu);
void draw_right_cash_caption(CPU *cpu); /* 0x1D11F; name inferred from behavior, fn_1D11F is its shim */
void fn_1D14B(CPU *cpu);
void draw_bottom_cash_caption(CPU *cpu); /* 0x1D14B; name inferred from behavior, fn_1D14B is its shim */
void fn_1D1A4(CPU *cpu);
void fn_1D253(CPU *cpu);
void fn_1D591(CPU *cpu);
void draw_all_land_slots(CPU *cpu); /* 0x1D591; name inferred from behavior, fn_1D591 is its shim */
void fn_1D5B1(CPU *cpu);
void warn_cart_overspent(CPU *cpu); /* 0x1D5B1; name inferred from behavior, fn_1D5B1 is its shim */
void fn_1D600(CPU *cpu);
void confirm_cancel_purchases(CPU *cpu); /* 0x1D600; name inferred from behavior, fn_1D600 is its shim */
void fn_1D656(CPU *cpu);
void fn_1D746(CPU *cpu);
void reset_land_sprites(CPU *cpu); /* 0x1D746; name inferred from behavior, fn_1D746 is its shim */
void fn_1D786(CPU *cpu);
void fn_1D8F3(CPU *cpu);
void step_land_sprite_1(CPU *cpu); /* 0x1D8F3; name inferred from behavior, fn_1D8F3 is its shim */
void fn_1DAC2(CPU *cpu);
void step_land_sprite_2(CPU *cpu); /* 0x1DAC2; name inferred from behavior, fn_1DAC2 is its shim */
void fn_1DBE5(CPU *cpu);
void tally_table_changes(CPU *cpu); /* 0x1DD42; name inferred from behavior, fn_1DD42 is its shim */
void fn_1DD42(CPU *cpu);
void setup_view_hotspots(CPU *cpu); /* 0x1DE25; name inferred from behavior, fn_1DE25 is its shim */
void fn_1DE25(CPU *cpu);
void fn_1DFF3(CPU *cpu);
void start_period_view(CPU *cpu); /* 0x1E2C1; name inferred from behavior, fn_1E2C1 is its shim */
void fn_1E2C1(CPU *cpu);
void fn_1E440(CPU *cpu);
void draw_left_cash_caption(CPU *cpu); /* 0x1E440; name inferred from behavior, fn_1E440 is its shim */
void draw_centered_caption(CPU *cpu); /* 0x1E47D; name inferred from behavior, fn_1E47D is its shim */
void fn_1E47D(CPU *cpu);
void fn_1E556(CPU *cpu);
void fn_1E5D8(CPU *cpu);
void draw_staff_tab(CPU *cpu); /* 0x1E5D8; name inferred from behavior, fn_1E5D8 is its shim */
void fn_1E6DB(CPU *cpu);
void fn_1E74D(CPU *cpu);
void draw_staff_hire_summary(CPU *cpu); /* 0x1E74D; name inferred from behavior, fn_1E74D is its shim */
void fn_1E948(CPU *cpu);
void show_control_help(CPU *cpu); /* 0x1E948; name inferred from behavior, fn_1E948 is its shim */
void update_object_animations(CPU *cpu); /* 0x1EA48; name inferred from behavior, fn_1EA48 is its shim */
void fn_1EA48(CPU *cpu);
void shift_objects_d_e_by_viewport(CPU *cpu); /* 0x1EC32; name inferred from behavior, fn_1EC32 is its shim */
void fn_1EC32(CPU *cpu);
void handle_object_panel_control(CPU *cpu); /* 0x1ECE4; name inferred from behavior, fn_1ECE4 is its shim */
void fn_1ECE4(CPU *cpu);
void fn_1EFD9(CPU *cpu);
void setup_staff_screen(CPU *cpu); /* 0x1EFD9; name inferred from behavior, fn_1EFD9 is its shim */
void fn_1F1E2(CPU *cpu);
void draw_staff_payroll(CPU *cpu); /* 0x1F1E2; name inferred from behavior, fn_1F1E2 is its shim */
void start_view3(CPU *cpu); /* 0x1F360; name inferred from behavior, fn_1F360 is its shim */
void fn_1F360(CPU *cpu);
void refresh_selection_panel(CPU *cpu); /* 0x1F47F; name inferred from behavior, fn_1F47F is its shim */
void fn_1F47F(CPU *cpu);
void fn_1F5FF(CPU *cpu);
void fn_1F6A5(CPU *cpu);
void food_purchase_affordability(CPU *cpu); /* 0x1F6A5; name inferred from behavior, fn_1F6A5 is its shim */
void fn_1F773(CPU *cpu);
void food_shop_handler(CPU *cpu); /* 0x1F773; name inferred from behavior, fn_1F773 is its shim */
void fn_1FB8B(CPU *cpu);
void fn_1FCA3(CPU *cpu);
void setup_critter_screen(CPU *cpu); /* 0x1FCA3; name inferred from behavior, fn_1FCA3 is its shim */
void fn_1FE28(CPU *cpu);
void fn_1FF1C(CPU *cpu);
void update_flyby_sound(CPU *cpu); /* 0x1FF1C; name inferred from behavior, fn_1FF1C is its shim */
void update_flyby_critter(CPU *cpu); /* 0x1FFA3; name inferred from behavior, fn_1FFA3 is its shim */
void fn_1FFA3(CPU *cpu);
void fn_201E8(CPU *cpu);
void fn_202CA(CPU *cpu);
void fn_20319(CPU *cpu);
void fn_20345(CPU *cpu);
void draw_park_status_summary(CPU *cpu); /* 0x20345; name inferred from behavior, fn_20345 is its shim */
void fn_205B0(CPU *cpu);
void update_coin_counter(CPU *cpu); /* 0x205B0; name inferred from behavior, fn_205B0 is its shim */
void fn_2078E(CPU *cpu);
void fn_20817(CPU *cpu);
void enter_picture_view(CPU *cpu); /* 0x208E6; name inferred from behavior, fn_208E6 is its shim */
void fn_208E6(CPU *cpu);
void add_hotspot_list(CPU *cpu); /* 0x20A2A; name inferred from behavior, fn_20A2A is its shim */
void fn_20A2A(CPU *cpu);
void setup_screen_hotspots(CPU *cpu); /* 0x20A85; name inferred from behavior, fn_20A85 is its shim */
void fn_20A85(CPU *cpu);
void fn_20ADE(CPU *cpu);
void draw_report_year_button(CPU *cpu); /* 0x20ADE; name inferred from behavior, fn_20ADE is its shim */
void fn_20BF0(CPU *cpu);
void fn_20C80(CPU *cpu);
void compute_month_ledger_totals(CPU *cpu); /* 0x20C80; name inferred from behavior, fn_20C80 is its shim */
void fn_20E28(CPU *cpu);
void fn_20E95(CPU *cpu);
void fn_2197A(CPU *cpu);
void draw_admission_prices(CPU *cpu); /* 0x2197A; name inferred from behavior, fn_2197A is its shim */
void fn_21A8F(CPU *cpu);
void fn_21CAC(CPU *cpu);
void fn_21D62(CPU *cpu);
void format_money(CPU *cpu); /* 0x21D62; name inferred from behavior, fn_21D62 is its shim */
void fn_21E45(CPU *cpu);
void sum_year_ledger(CPU *cpu); /* 0x21E45; name inferred from behavior, fn_21E45 is its shim */
void fn_21EB6(CPU *cpu);
void draw_money_value(CPU *cpu); /* 0x21EB6; name inferred from behavior, fn_21EB6 is its shim */
void fn_21F3B(CPU *cpu);
void fn_2220C(CPU *cpu);
void office_screen_handler(CPU *cpu); /* 0x2220C; name inferred from behavior, fn_2220C is its shim */
void fn_228FB(CPU *cpu);
void fn_22964(CPU *cpu);
void fn_229E8(CPU *cpu);
void fn_22A4B(CPU *cpu);
void fn_22A6D(CPU *cpu);
void office_report_handler(CPU *cpu); /* 0x22A6D; name inferred from behavior, fn_22A6D is its shim */
void enter_snapshot_screen(CPU *cpu); /* 0x23373; name inferred from behavior, fn_23373 is its shim */
void fn_23373(CPU *cpu);
void fn_234B8(CPU *cpu);
void update_buy_icon_state(CPU *cpu); /* 0x234B8; name inferred from behavior, fn_234B8 is its shim */
void fn_23514(CPU *cpu);
void fn_235BF(CPU *cpu);
void draw_store_building_counts(CPU *cpu); /* 0x235BF; name inferred from behavior, fn_235BF is its shim */
void fn_2366D(CPU *cpu);
void refresh_store_ad_flags(CPU *cpu); /* 0x2366D; name inferred from behavior, fn_2366D is its shim */
void refresh_store_tab(CPU *cpu); /* 0x236F5; name inferred from behavior, fn_236F5 is its shim */
void fn_236F5(CPU *cpu);
void fn_23936(CPU *cpu);
void show_store_tab(CPU *cpu); /* 0x23936; name inferred from behavior, fn_23936 is its shim */
void fn_23AAE(CPU *cpu);
void fn_23B05(CPU *cpu);
void store_screen_handler(CPU *cpu); /* 0x23B05; name inferred from behavior, fn_23B05 is its shim */
void fn_243AE(CPU *cpu);
void blink_store_selection(CPU *cpu); /* 0x243AE; name inferred from behavior, fn_243AE is its shim */
void fn_24532(CPU *cpu);
void fn_24626(CPU *cpu);
void open_item_screen(CPU *cpu); /* 0x24646; name inferred from behavior, fn_24646 is its shim */
void fn_24646(CPU *cpu);
void fn_24781(CPU *cpu);
void show_dinomart_refund_icon(CPU *cpu); /* 0x24781; name inferred from behavior, fn_24781 is its shim */
void fn_247FA(CPU *cpu);
void fn_24896(CPU *cpu);
void fn_248B2(CPU *cpu);
void fn_24D83(CPU *cpu);
void tick_clear_message_panel(CPU *cpu); /* 0x24D83; name inferred from behavior, fn_24D83 is its shim */
void draw_page2_message_panel(CPU *cpu); /* 0x24DF9; name inferred from behavior, fn_24DF9 is its shim */
void fn_24DF9(CPU *cpu);
void assign_slot_item(CPU *cpu); /* 0x24ECF; name inferred from behavior, fn_24ECF is its shim */
void fn_24ECF(CPU *cpu);
void fn_25019(CPU *cpu);
void fn_2508C(CPU *cpu);
void setup_dinomart_screen(CPU *cpu); /* 0x2508C; name inferred from behavior, fn_2508C is its shim */
void fn_251CE(CPU *cpu);
void refund_vegasaurus_selection(CPU *cpu); /* 0x251CE; name inferred from behavior, fn_251CE is its shim */
void fn_25216(CPU *cpu);
void return_to_park_screen(CPU *cpu); /* 0x256B5; name inferred from behavior, fn_256B5 is its shim */
void fn_256B5(CPU *cpu);
void fn_25852(CPU *cpu);
void bank_credit_offer(CPU *cpu); /* 0x25852; name inferred from behavior, fn_25852 is its shim */
void fn_258BB(CPU *cpu);
void fn_2597F(CPU *cpu);
void draw_bank_figures(CPU *cpu); /* 0x2597F; name inferred from behavior, fn_2597F is its shim */
void init_side_walker(CPU *cpu); /* 0x25AAD; name inferred from behavior, fn_25AAD is its shim */
void fn_25AAD(CPU *cpu);
void fn_25B79(CPU *cpu);
void setup_bank_screen(CPU *cpu); /* 0x25B79; name inferred from behavior, fn_25B79 is its shim */
void tick_walkers(CPU *cpu); /* 0x25C25; name inferred from behavior, fn_25C25 is its shim */
void fn_25C25(CPU *cpu);
void fn_25E11(CPU *cpu);
void bank_loan_buttons(CPU *cpu); /* 0x25E11; name inferred from behavior, fn_25E11 is its shim */
void fn_25FE2(CPU *cpu);
void fn_26197(CPU *cpu);
void fn_261C0(CPU *cpu);
void fn_26290(CPU *cpu);
void fn_262A0(CPU *cpu);
void fn_262B0(CPU *cpu);
void redraw_picture_block(CPU *cpu); /* 0x262B0; name inferred from behavior, fn_262B0 is its shim */
void fn_26319(CPU *cpu);
void start_picture_screen(CPU *cpu); /* 0x26398; name inferred from behavior, fn_26398 is its shim */
void fn_26398(CPU *cpu);
void enter_text_screen(CPU *cpu); /* 0x26544; name inferred from behavior, fn_26544 is its shim */
void fn_26544(CPU *cpu);
void fn_266F3(CPU *cpu);
void fn_26707(CPU *cpu);
void step_palette_toward(CPU *cpu); /* 0x26707; name inferred from behavior, fn_26707 is its shim */
void fn_267E8(CPU *cpu);
void fade_palette_fully(CPU *cpu); /* 0x267E8; name inferred from behavior, fn_267E8 is its shim */
void fn_26876(CPU *cpu);
void fn_26C68(CPU *cpu);
void draw_text_lines_panel(CPU *cpu); /* 0x26C68; name inferred from behavior, fn_26C68 is its shim */
void fn_26E05(CPU *cpu);
void enter_theories_screen(CPU *cpu); /* 0x26E05; name inferred from behavior, fn_26E05 is its shim */
void sync_park_scroll(CPU *cpu);  /* 0x27075; name inferred from behavior, fn_27075 is its shim */
void fn_27075(CPU *cpu);
void fn_2709F(CPU *cpu);
void fn_2710D(CPU *cpu);
void run_picker_screen(CPU *cpu); /* 0x271F1; name inferred from behavior, fn_271F1 is its shim */
void fn_271F1(CPU *cpu);
void fn_2742F(CPU *cpu);
void fn_2744B(CPU *cpu);
void scroll_park_view(CPU *cpu); /* 0x2745B; name inferred from behavior, fn_2745B is its shim */
void fn_2745B(CPU *cpu);
void fn_274F1(CPU *cpu);
void fn_275D2(CPU *cpu);
void show_picture_page(CPU *cpu); /* 0x275D2; name inferred from behavior, fn_275D2 is its shim */
void fn_2763E(CPU *cpu);
void fn_2768D(CPU *cpu);
void fn_2769D(CPU *cpu);
void fn_27764(CPU *cpu);
void fn_2782A(CPU *cpu);
void fn_27879(CPU *cpu);
void fn_27925(CPU *cpu);
void draw_types_page(CPU *cpu); /* 0x27925; name inferred from behavior, fn_27925 is its shim */
void fn_2796E(CPU *cpu);
void fn_279A7(CPU *cpu);
void fn_27A52(CPU *cpu);
void fn_27B0F(CPU *cpu);
void fn_27B39(CPU *cpu);
void set_text_wrap_width(CPU *cpu); /* 0x27B39; name inferred from behavior, fn_27B39 is its shim */
void fn_27B4F(CPU *cpu);
void fn_27B6F(CPU *cpu);
void auction_removed_proceeds(CPU *cpu); /* 0x27B6F; name inferred from behavior, fn_27B6F is its shim */
void fn_27C6A(CPU *cpu);
void fn_27C84(CPU *cpu);
void wrap_text_into_lines(CPU *cpu); /* 0x27C84; name inferred from behavior, fn_27C84 is its shim */
void fn_27D79(CPU *cpu);
void fn_27E31(CPU *cpu);
void pick_random_bidder_string(CPU *cpu); /* 0x27E31; name inferred from behavior, fn_27E31 is its shim */
void fn_27E7E(CPU *cpu);
void fn_27ECA(CPU *cpu);
void auction_bid_step(CPU *cpu); /* 0x27ECA; name inferred from behavior, fn_27ECA is its shim */
void fn_28025(CPU *cpu);
void fn_28063(CPU *cpu);
void animate_auction_scene(CPU *cpu); /* 0x28063; name inferred from behavior, fn_28063 is its shim */
void fn_2873B(CPU *cpu);
void setup_auction_scene(CPU *cpu); /* 0x2873B; name inferred from behavior, fn_2873B is its shim */
void fn_28A6E(CPU *cpu);
void setup_auction_hotspots(CPU *cpu); /* 0x28A6E; name inferred from behavior, fn_28A6E is its shim */
void state10_hotspot_handler(CPU *cpu); /* 0x28C00; name inferred from behavior, fn_28C00 is its shim */
void fn_28C00(CPU *cpu);
void fn_28DF1(CPU *cpu);
void run_auction_scene(CPU *cpu); /* 0x28DF1; name inferred from behavior, fn_28DF1 is its shim */
void draw_land_slot(CPU *cpu); /* 0x1D253; name inferred from behavior, fn_1D253 is its shim */
void animate_land_screen(CPU *cpu); /* 0x1DBE5; name inferred from behavior, fn_1DBE5 is its shim */
void land_screen_handler(CPU *cpu); /* 0x1DFF3; name inferred from behavior, fn_1DFF3 is its shim */
void animate_dinomart_scene(CPU *cpu); /* 0x248B2; name inferred from behavior, fn_248B2 is its shim */
void dinomart_screen_handler(CPU *cpu); /* 0x25216; name inferred from behavior, fn_25216 is its shim */
void fn_28FF0(CPU *cpu);
void load_vars_dat(CPU *cpu); /* 0x28FF0; name inferred from behavior, fn_28FF0 is its shim */
void reset_park_session_state(CPU *cpu); /* 0x290BC; name inferred from behavior, fn_290BC is its shim */
void fn_290BC(CPU *cpu);
void fn_29462(CPU *cpu);
void is_valid_save_file(CPU *cpu); /* 0x29462; name inferred from behavior, fn_29462 is its shim */
void fn_294F3(CPU *cpu);
void save_name_is_unique(CPU *cpu); /* 0x294F3; name inferred from behavior, fn_294F3 is its shim */
void fn_2954F(CPU *cpu);
void fn_2994D(CPU *cpu);
void fn_29A05(CPU *cpu);
void run_save_load_dialog(CPU *cpu); /* 0x29A05; name inferred from behavior, fn_29A05 is its shim */
void fn_29FEE(CPU *cpu);
void write_save_game(CPU *cpu); /* 0x29FEE; name inferred from behavior, fn_29FEE is its shim */
void fn_2A6EC(CPU *cpu);
void save_game_to_slot(CPU *cpu); /* 0x2A6EC; name inferred from behavior, fn_2A6EC is its shim */
void fn_2A79F(CPU *cpu);
void read_save_game(CPU *cpu); /* 0x2A79F; name inferred from behavior, fn_2A79F is its shim */
void fn_2B038(CPU *cpu);
void load_game_from_slot(CPU *cpu); /* 0x2B038; name inferred from behavior, fn_2B038 is its shim */
void fn_2B10F(CPU *cpu);
void update_attendance_and_admission(CPU *cpu); /* 0x2B10F; name inferred from behavior, fn_2B10F is its shim */
void fn_2B864(CPU *cpu);
void payroll(CPU *cpu); /* 0x2B864; name inferred from behavior, fn_2B864 is its shim */
void fn_2BA4A(CPU *cpu);
void allocate_concession_staff(CPU *cpu); /* 0x2BA4A; name inferred from behavior, fn_2BA4A is its shim */
void fn_2BAE7(CPU *cpu);
void concession_staff_share(CPU *cpu); /* 0x2BAE7; name inferred from behavior, fn_2BAE7 is its shim */
void fn_2BB56(CPU *cpu);
void concession_sales(CPU *cpu); /* 0x2BB56; name inferred from behavior, fn_2BB56 is its shim */
void fn_2C1BE(CPU *cpu);
void concession_stock_decay(CPU *cpu); /* 0x2C1BE; name inferred from behavior, fn_2C1BE is its shim */
void fn_2C335(CPU *cpu);
void feed_dinos(CPU *cpu); /* 0x2C335; name inferred from behavior, fn_2C335 is its shim */
void fn_2C621(CPU *cpu);
void dino_births(CPU *cpu); /* 0x2C621; name inferred from behavior, fn_2C621 is its shim */
void fn_2C75E(CPU *cpu);
void remove_pen_dino(CPU *cpu); /* 0x2C75E; name inferred from behavior, fn_2C75E is its shim */
void fn_2C7E2(CPU *cpu);
void fn_2C849(CPU *cpu);
void year_end_tax_and_ledger_shift(CPU *cpu); /* 0x2C849; name inferred from behavior, fn_2C849 is its shim */
void fn_2CA18(CPU *cpu);
void quarter_end_blocked_in_view(CPU *cpu); /* 0x2CA18; name inferred from behavior, fn_2CA18 is its shim */
void fn_2CA76(CPU *cpu);
void daily_random_events(CPU *cpu); /* 0x2CA76; name inferred from behavior, fn_2CA76 is its shim */
void fn_2CD14(CPU *cpu);
void redraw_current_park_view(CPU *cpu); /* 0x2CD14; name inferred from behavior, fn_2CD14 is its shim */
void fn_2CD45(CPU *cpu);
void disaster_events(CPU *cpu); /* 0x2CD45; name inferred from behavior, fn_2CD45 is its shim */
void fn_2D269(CPU *cpu);
void remove_escaped_pen_dinos(CPU *cpu); /* 0x2D269; name inferred from behavior, fn_2D269 is its shim */
void fn_2D2FC(CPU *cpu);
void fn_2D34A(CPU *cpu);
void fn_2D380(CPU *cpu);
void check_dino_escapes(CPU *cpu); /* 0x2D380; name inferred from behavior, fn_2D380 is its shim */
void fn_2D760(CPU *cpu);
void fn_2D772(CPU *cpu);
void fn_2D79A(CPU *cpu);
void fn_2D808(CPU *cpu);
void fn_2D817(CPU *cpu);
void end_quarter(CPU *cpu); /* 0x2D817; name inferred from behavior, fn_2D817 is its shim */
void fn_2DB46(CPU *cpu);
void carnivore_eats_neighbour(CPU *cpu); /* 0x2DB46; name inferred from behavior, fn_2DB46 is its shim */
void fn_2DC93(CPU *cpu);
void daily_simulation_step(CPU *cpu); /* 0x2DC93; name inferred from behavior, fn_2DC93 is its shim */
void fn_2E3ED(CPU *cpu);
void monthly_loan_payment(CPU *cpu); /* 0x2E3ED; name inferred from behavior, fn_2E3ED is its shim */
void fn_2E46F(CPU *cpu);
void sell_park_value(CPU *cpu); /* 0x2E46F; name inferred from behavior, fn_2E46F is its shim */
void fn_2E598(CPU *cpu);
void fn_2E5C1(CPU *cpu);
void fn_2E634(CPU *cpu);
void init_swap_file(CPU *cpu); /* 0x2E634; name inferred from behavior, fn_2E634 is its shim */
void fn_2E79A(CPU *cpu);
void verify_product_license(CPU *cpu); /* 0x2E79A; name inferred from behavior, fn_2E79A is its shim */
void fn_2E89F(CPU *cpu);
void acquire_network_use_stamp(CPU *cpu); /* 0x2E89F; name inferred from behavior, fn_2E89F is its shim */
void fn_2E927(CPU *cpu);
void write_network_use_stamp(CPU *cpu); /* 0x2E927; name inferred from behavior, fn_2E927 is its shim */
void fn_2EA04(CPU *cpu);
void default_drive_is_remote(CPU *cpu); /* 0x2EA04; name inferred from behavior, fn_2EA04 is its shim */
void fn_2EA5D(CPU *cpu);
void check_network_use_stamp(CPU *cpu); /* 0x2EA5D; name inferred from behavior, fn_2EA5D is its shim */
void fn_2EB23(CPU *cpu);
void read_product_pf(CPU *cpu); /* 0x2EB23; name inferred from behavior, fn_2EB23 is its shim */
void fn_2EBB5(CPU *cpu);
void write_product_pf(CPU *cpu); /* 0x2EBB5; name inferred from behavior, fn_2EBB5 is its shim */
void fn_2EC25(CPU *cpu);
void show_disk_damaged_error(CPU *cpu); /* 0x2EC25; name inferred from behavior, fn_2EC25 is its shim */
void fn_2EC83(CPU *cpu);
void show_bad_duplication_error(CPU *cpu); /* 0x2EC83; name inferred from behavior, fn_2EC83 is its shim */
void fn_2ECCD(CPU *cpu);
void show_demo_expired_error(CPU *cpu); /* 0x2ECCD; name inferred from behavior, fn_2ECCD is its shim */
void fn_2ED17(CPU *cpu);
void show_network_in_use_error(CPU *cpu); /* 0x2ED17; name inferred from behavior, fn_2ED17 is its shim */
void fn_2EDA3(CPU *cpu);
void press_any_key_and_exit(CPU *cpu); /* 0x2EDA3; name inferred from behavior, fn_2EDA3 is its shim */
void fn_2EE1A(CPU *cpu);
void init_memory_manager(CPU *cpu); /* 0x2EE1A; name inferred from behavior, fn_2EE1A is its shim */
void fn_2EEFF(CPU *cpu);
void shutdown_memory_manager(CPU *cpu); /* 0x2EEFF; name inferred from behavior, fn_2EEFF is its shim */
void fn_2EF2B(CPU *cpu);
void alloc_handle(CPU *cpu); /* 0x2EF2B; name inferred from behavior, fn_2EF2B is its shim */
void fn_2EFE1(CPU *cpu);
void alloc_mem(CPU *cpu); /* 0x2EFE1; name inferred from behavior, fn_2EFE1 is its shim */
void fn_2F041(CPU *cpu);
void fn_2F079(CPU *cpu);
void fn_2F0C3(CPU *cpu);
void fn_2F0CD(CPU *cpu);
void compact_heap(CPU *cpu); /* 0x2F0CD; name inferred from behavior, fn_2F0CD is its shim */
void fn_2F28C(CPU *cpu);
void free_handle(CPU *cpu); /* 0x2F28C; name inferred from behavior, fn_2F28C is its shim */
void fn_2F30B(CPU *cpu);
void free_mem(CPU *cpu); /* 0x2F30B; name inferred from behavior, fn_2F30B is its shim */
void fn_2F33A(CPU *cpu);
void alloc_heap_block(CPU *cpu); /* 0x2F33A; name inferred from behavior, fn_2F33A is its shim */
void fn_2F3C6(CPU *cpu);
void discard_purgeable_blocks(CPU *cpu); /* 0x2F3C6; name inferred from behavior, fn_2F3C6 is its shim */
void fn_2F40B(CPU *cpu);
void free_heap_block(CPU *cpu); /* 0x2F40B; name inferred from behavior, fn_2F40B is its shim */
void fn_2F48A(CPU *cpu);
void clear_block_header(CPU *cpu); /* 0x2F48A; name inferred from behavior, fn_2F48A is its shim */
void fn_2F498(CPU *cpu);
void lock_handle(CPU *cpu); /* 0x2F498; name inferred from behavior, fn_2F498 is its shim */
void fn_2F55B(CPU *cpu);
void fn_2F576(CPU *cpu);
void fn_2F5A7(CPU *cpu);
void unlock_handle(CPU *cpu); /* 0x2F5A7; name inferred from behavior, fn_2F5A7 is its shim */
void fn_2F603(CPU *cpu);
void get_heap_stats(CPU *cpu); /* 0x2F603; name inferred from behavior, fn_2F603 is its shim */
void fn_2F6A1(CPU *cpu);
void resize_handle_block(CPU *cpu); /* 0x2F6A1; name inferred from behavior, fn_2F6A1 is its shim */
void fn_2F831(CPU *cpu);
void realloc_mem(CPU *cpu); /* 0x2F831; name inferred from behavior, fn_2F831 is its shim */
void fn_2F87F(CPU *cpu);
void swap_out_heap_blocks(CPU *cpu); /* 0x2F87F; name inferred from behavior, fn_2F87F is its shim */
void fn_2F984(CPU *cpu);
void init_block_table(CPU *cpu); /* 0x2F984; name inferred from behavior, fn_2F984 is its shim */
void fn_2F9A6(CPU *cpu);
void fn_2F9C0(CPU *cpu);
void find_free_table_slot(CPU *cpu); /* 0x2F9C0; name inferred from behavior, fn_2F9C0 is its shim */
void fn_2F9E2(CPU *cpu);
void copy_huge_words(CPU *cpu); /* 0x2F9E2; name inferred from behavior, fn_2F9E2 is its shim */
void fn_2FA1A(CPU *cpu);
void fn_2FA52(CPU *cpu);
void fn_2FA5B(CPU *cpu);
void fn_2FAC1(CPU *cpu);
void fn_2FB1A(CPU *cpu);
void map_ems_block(CPU *cpu); /* 0x2FB1A; name inferred from behavior, fn_2FB1A is its shim */
void fn_2FB3E(CPU *cpu);
void probe_ems_driver(CPU *cpu); /* 0x2FB3E; name inferred from behavior, fn_2FB3E is its shim */
void fn_2FB80(CPU *cpu);
void init_swap_file_loader(CPU *cpu); /* 0x2FB80; name inferred from behavior, fn_2FB80 is its shim */
void fn_2FB90(CPU *cpu);
void close_swap_file(CPU *cpu); /* 0x2FB90; name inferred from behavior, fn_2FB90 is its shim */
void fn_2FB9B(CPU *cpu);
void store_block_in_swap_file(CPU *cpu); /* 0x2FB9B; name inferred from behavior, fn_2FB9B is its shim */
void fn_2FC0D(CPU *cpu);
void load_block_from_swap_file(CPU *cpu); /* 0x2FC0D; name inferred from behavior, fn_2FC0D is its shim */
void fn_2FC6C(CPU *cpu);
void seek_swap_block(CPU *cpu); /* 0x2FC6C; name inferred from behavior, fn_2FC6C is its shim */
void fn_2FC9C(CPU *cpu);
void open_swap_file(CPU *cpu); /* 0x2FC9C; name inferred from behavior, fn_2FC9C is its shim */
void fn_2FCAB(CPU *cpu);
void misaligned_init_xms_loader(CPU *cpu); /* 0x2FCAB; name inferred from behavior, fn_2FCAB is its shim */
void fn_2FCF9(CPU *cpu);
void free_xms_block(CPU *cpu); /* 0x2FCF9; name inferred from behavior, fn_2FCF9 is its shim */
void fn_2FD04(CPU *cpu);
void store_block_in_xms(CPU *cpu); /* 0x2FD04; name inferred from behavior, fn_2FD04 is its shim */
void fn_2FDAF(CPU *cpu);
void load_block_from_xms(CPU *cpu); /* 0x2FDAF; name inferred from behavior, fn_2FDAF is its shim */
void fn_2FE4B(CPU *cpu);
void probe_xms_driver(CPU *cpu); /* 0x2FE4B; name inferred from behavior, fn_2FE4B is its shim */
void fn_2FE69(CPU *cpu);
void misaligned_init_extmem_loader(CPU *cpu); /* 0x2FE69; name inferred from behavior, fn_2FE69 is its shim */
void fn_2FF5F(CPU *cpu);
void fn_2FF76(CPU *cpu);
void fn_2FFE7(CPU *cpu);
void fn_3007A(CPU *cpu);
void fn_30100(CPU *cpu);
void store_extmem_block_addr(CPU *cpu); /* 0x30100; name inferred from behavior, fn_30100 is its shim */
void fn_30132(CPU *cpu);
void fn_301F5(CPU *cpu);

/* Unresolved call targets. Bodies in recomp_dispatch.c keep the stack balanced. */
void res_0076EF(CPU *cpu);
void far_4B5B_295A(CPU *cpu);

#endif
void draw_cash_caption(CPU *cpu); /* 0x20319; name inferred from behavior, fn_20319 is its shim */
void picture_view_click_handler(CPU *cpu); /* 0x2078E; name inferred from behavior, fn_2078E is its shim */
void enter_picture_view_screen(CPU *cpu); /* 0x20817; name inferred from behavior, fn_20817 is its shim */
void draw_report_year_buttons(CPU *cpu); /* 0x20BF0; name inferred from behavior, fn_20BF0 is its shim */
void draw_triple_line(CPU *cpu); /* 0x20E28; name inferred from behavior, fn_20E28 is its shim */
void draw_quarterly_admission_columns(CPU *cpu); /* 0x21A8F; name inferred from behavior, fn_21A8F is its shim */
void draw_pen_selection_marker(CPU *cpu); /* 0x21CAC; name inferred from behavior, fn_21CAC is its shim */
void enter_office_screen(CPU *cpu); /* 0x228FB; name inferred from behavior, fn_228FB is its shim */
void office_help_key_handler(CPU *cpu); /* 0x22964; name inferred from behavior, fn_22964 is its shim */
void office_screen_draw_hook(CPU *cpu); /* 0x229E8; name inferred from behavior, fn_229E8 is its shim */
void plural_suffix(CPU *cpu); /* 0x22A4B; name inferred from behavior, fn_22A4B is its shim */
void store_help_key_handler(CPU *cpu); /* 0x23514; name inferred from behavior, fn_23514 is its shim */
void enter_store_screen(CPU *cpu); /* 0x23AAE; name inferred from behavior, fn_23AAE is its shim */
void setup_store_screen(CPU *cpu); /* 0x24532; name inferred from behavior, fn_24532 is its shim */
void reload_blueprint_picture(CPU *cpu); /* 0x24626; name inferred from behavior, fn_24626 is its shim */
void draw_dinomart_species_picture(CPU *cpu); /* 0x247FA; name inferred from behavior, fn_247FA is its shim */
void position_dinocity_banner(CPU *cpu); /* 0x24896; name inferred from behavior, fn_24896 is its shim */
void species_has_pen_space(CPU *cpu); /* 0x25019; name inferred from behavior, fn_25019 is its shim */
void draw_centered_money_box(CPU *cpu); /* 0x258BB; name inferred from behavior, fn_258BB is its shim */
void enter_picture_text_screen(CPU *cpu); /* 0x26197; name inferred from behavior, fn_26197 is its shim */
void picture_screen_click_handler(CPU *cpu); /* 0x261C0; name inferred from behavior, fn_261C0 is its shim */
void picture_text_draw_hook_noop(CPU *cpu); /* 0x26290; name inferred from behavior, fn_26290 is its shim */
void unreferenced_noop_hook(CPU *cpu); /* 0x262A0; name inferred from behavior, fn_262A0 is its shim */
void picture_text_help_key_handler(CPU *cpu); /* 0x26319; name inferred from behavior, fn_26319 is its shim */
void theories_screen_enter_hook(CPU *cpu); /* 0x266F3; name inferred from behavior, fn_266F3 is its shim */
void picker_screen_draw_hook(CPU *cpu); /* 0x2709F; name inferred from behavior, fn_2709F is its shim */
void picker_screen_event_handler(CPU *cpu); /* 0x2710D; name inferred from behavior, fn_2710D is its shim */
void evol_screen_enter_hook(CPU *cpu); /* 0x2742F; name inferred from behavior, fn_2742F is its shim */
void evol_screen_draw_noop(CPU *cpu); /* 0x2744B; name inferred from behavior, fn_2744B is its shim */
void enter_evol_screen(CPU *cpu); /* 0x274F1; name inferred from behavior, fn_274F1 is its shim */
void enter_ages_picture_screen(CPU *cpu); /* 0x2763E; name inferred from behavior, fn_2763E is its shim */
void ages_types_draw_noop(CPU *cpu); /* 0x2768D; name inferred from behavior, fn_2768D is its shim */
void enter_types_picture_screen(CPU *cpu); /* 0x2782A; name inferred from behavior, fn_2782A is its shim */
void enter_types_screen(CPU *cpu); /* 0x27879; name inferred from behavior, fn_27879 is its shim */
void enter_whatare_picture_screen(CPU *cpu); /* 0x2796E; name inferred from behavior, fn_2796E is its shim */
void reset_auction_state(CPU *cpu); /* 0x27B0F; name inferred from behavior, fn_27B0F is its shim */
void clear_auction_removed_flags(CPU *cpu); /* 0x27B4F; name inferred from behavior, fn_27B4F is its shim */
void enter_ages_screen(CPU *cpu); /* 0x27764; name inferred from behavior, fn_27764 is its shim */
void whatare_screen_click_handler(CPU *cpu); /* 0x279A7; name inferred from behavior, fn_279A7 is its shim */
void enter_whatare_screen(CPU *cpu); /* 0x27A52; name inferred from behavior, fn_27A52 is its shim */
void mark_auction_species_removed(CPU *cpu); /* 0x27C6A; name inferred from behavior, fn_27C6A is its shim */
void draw_centered_text_lines(CPU *cpu); /* 0x27D79; name inferred from behavior, fn_27D79 is its shim */
void auction_bidding_continues(CPU *cpu); /* 0x27E7E; name inferred from behavior, fn_27E7E is its shim */
void disable_auction_icons(CPU *cpu); /* 0x28025; name inferred from behavior, fn_28025 is its shim */
void read_save_slot_name(CPU *cpu); /* 0x2994D; name inferred from behavior, fn_2994D is its shim */
void shift_ledger_entries(CPU *cpu); /* 0x2C7E2; name inferred from behavior, fn_2C7E2 is its shim */
