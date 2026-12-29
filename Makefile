# macOS and Linux build. The lifted C is the game; SDL2 is the window.
# Run from this directory so original/ and work/ resolve.
# Each translation unit is its own object, so a host edit does not rebuild
# the generated game.

UNAME_S := $(shell uname -s)

CC      := clang
CFLAGS  := -std=c17 -O1 -w -DRECOMP_MEM_HOOK -DDINO_DYNAMIC_VGA -DSDL_MAIN_HANDLED \
           -Isrc -Isrc/recomp $(shell pkg-config --cflags sdl2) -pthread
LDFLAGS := $(filter-out -lSDL2main,$(shell pkg-config --libs sdl2)) -pthread

# Music on the Mac goes out of the system General MIDI synth, so only the Mac
# links AudioToolbox. Linux has no synth built in: music.c compiles a silent
# backend there. glibc hides usleep under -std=c17 unless asked for it.
ifeq ($(UNAME_S),Darwin)
LDFLAGS += -framework AudioToolbox
endif
ifeq ($(UNAME_S),Linux)
CFLAGS  += -D_DEFAULT_SOURCE
endif

SRC := src/boot.c \
       src/recomp/cpu.c \
       src/recomp/runtime16.c \
       src/recomp/dino_impl.c \
       src/recomp/video.c \
       src/recomp/wide_wings.c \
       src/recomp/music.c \
       src/recomp/ems.c \
       src/recomp/digi.c \
       src/recomp/settings.c \
       src/recomp/multi_dino.c \
       src/recomp/economy.c \
       src/recomp/tutorial.c \
       src/recomp/longmath.c \
       src/recomp/vline.c \
       src/recomp/dialog.c \
       src/recomp/find_dialog_control_index.c \
       src/recomp/find_dialog_control.c \
       src/recomp/dispatch_dialog_callback.c \
       src/recomp/dialog_enter_noop.c \
       src/recomp/set_dialog_result.c \
       src/recomp/set_dialog_pending_control.c \
       src/recomp/draw_bevel_panel_page0.c \
       src/recomp/message_box_callback.c \
       src/recomp/show_message_box_callback.c \
       src/recomp/dialog_leave_noop.c \
       src/recomp/send_control_message.c \
       src/recomp/frame_control_handler.c \
       src/recomp/type6_control_handler.c \
       src/recomp/text_control_handler.c \
       src/recomp/type1_control_handler.c \
       src/recomp/type0_control_handler.c \
       src/recomp/draw_text_control.c \
       src/recomp/dialog_event_handler.c \
       src/recomp/draw_control_frame.c \
       src/recomp/spinner_control_handler.c \
       src/recomp/list_control_handler.c \
       src/recomp/warn_cart_overspent.c \
       src/recomp/confirm_cancel_purchases.c \
       src/recomp/refund_vegasaurus_selection.c \
       src/recomp/bank_credit_offer.c \
       src/recomp/monthly_loan_payment.c \
       src/recomp/concession_staff_share.c \
       src/recomp/food_purchase_affordability.c \
       src/recomp/refresh_store_ad_flags.c \
       src/recomp/draw_bank_figures.c \
       src/recomp/setup_bank_screen.c \
       src/recomp/sell_park_value.c \
       src/recomp/auction_removed_proceeds.c \
       src/recomp/remove_escaped_pen_dinos.c \
       src/recomp/concession_stock_decay.c \
       src/recomp/draw_admission_prices.c \
       src/recomp/dino_births.c \
       src/recomp/carnivore_eats_neighbour.c \
       src/recomp/auction_bid_step.c \
       src/recomp/bank_loan_buttons.c \
       src/recomp/payroll.c \
       src/recomp/top_ten_insert.c \
       src/recomp/draw_top_ten.c \
       src/recomp/draw_staff_tab.c \
       src/recomp/draw_staff_payroll.c \
       src/recomp/create_dino_instance.c \
       src/recomp/draw_mode_x_hline.c \
       src/recomp/load_picture_slot.c \
       src/recomp/init_graphics_driver.c \
       src/recomp/step_credits_slide.c \
       src/recomp/draw_text_lines_panel.c \
       src/recomp/enter_theories_screen.c \
       src/recomp/show_control_help.c \
       src/recomp/draw_staff_hire_summary.c \
       src/recomp/setup_staff_screen.c \
       src/recomp/draw_park_status_summary.c \
       src/recomp/setup_dinomart_screen.c \
       src/recomp/load_vars_dat.c \
       src/recomp/feed_dinos.c \
       src/recomp/daily_random_events.c \
       src/recomp/disaster_events.c \
       src/recomp/check_dino_escapes.c \
       src/recomp/end_quarter.c \
       src/recomp/blink_store_selection.c \
       src/recomp/setup_auction_hotspots.c \
       src/recomp/run_auction_scene.c \
       src/recomp/run_mall_scene.c \
       src/recomp/animate_mall_object.c \
       src/recomp/update_coin_counter.c \
       src/recomp/draw_land_slot.c \
       src/recomp/animate_land_screen.c \
       src/recomp/land_screen_handler.c \
       src/recomp/animate_dinomart_scene.c \
       src/recomp/dinomart_screen_handler.c \
       src/recomp/setup_auction_scene.c \
       src/recomp/food_shop_handler.c \
       src/recomp/year_end_tax_and_ledger_shift.c \
       src/recomp/animate_auction_scene.c \
       src/recomp/update_attendance_and_admission.c \
       src/recomp/concession_sales.c \
       src/recomp/office_screen_handler.c \
       src/recomp/daily_simulation_step.c \
       src/recomp/office_report_handler.c \
       src/recomp/store_screen_handler.c \
       src/recomp/long_shr.c \
       src/recomp/huge_ptr_cmp.c \
       src/recomp/far_strlen_or_zero.c \
       src/recomp/far_strlen.c \
       src/recomp/near_strlen.c \
       src/recomp/is_path_separator.c \
       src/recomp/set_plane_stride.c \
       src/recomp/set_virtual_width.c \
       src/recomp/set_cursor_rect.c \
       src/recomp/clip_screen_rect.c \
       src/recomp/linear_getpixel.c \
       src/recomp/restore_cursor.c \
       src/recomp/set_mode_x.c \
       src/recomp/linear_vline.c \
       src/recomp/mark_dirty_tiles.c \
       src/recomp/sync_park_scroll.c \
       src/recomp/place_title_logo.c \
       src/recomp/place_title_logo_slide.c \
       src/recomp/place_centered_text.c \
       src/recomp/clear_vga_rows.c \
       src/recomp/copy_vga_rows.c \
       src/recomp/copy_rows_to_vga.c \
       src/recomp/mode_x_getpixel.c \
       src/recomp/clear_mode_x_rows.c \
       src/recomp/clear_fullscreen.c \
       src/recomp/copy_window_to_vga.c \
       src/recomp/copy_vga_to_window.c \
       src/recomp/linear_blit.c \
       src/recomp/xor_hline.c \
       src/recomp/draw_hline.c \
       src/recomp/copy_mode_x_rect.c \
       src/recomp/copy_wide_to_mode_x.c \
       src/recomp/blit_bitmap_clipped.c \
       src/recomp/empty_far_proc.c \
       src/recomp/io_delay.c \
       src/recomp/jump_via_7B5A.c \
       src/recomp/ail_call_0689.c \
       src/recomp/ail_call_068F.c \
       src/recomp/ail_call_0705.c \
       src/recomp/blit_bitmap_to_mode_x.c \
       src/recomp/blit_transparent_to_bitmap.c \
       src/recomp/draw_rle_sprite.c \
       src/recomp/blit_sprite_mode_x.c \
       src/recomp/draw_rle_sprite_unclipped.c \
       src/recomp/blit_rect_to_window.c \
       src/recomp/shift_objects_d_e_by_viewport.c \
       src/recomp/fill_rect_rows.c \
       src/recomp/save_period_snapshot.c \
       src/recomp/blit_transparent_to_mode_x.c \
       src/recomp/copy_wide_rect_to_screen.c \
       src/recomp/init_mouse.c \
       src/recomp/draw_sheet_cell.c \
       src/recomp/draw_rle_sprite_mode_x.c \
       src/recomp/restore_cursor_flip.c \
       src/recomp/flush_keys_reset_cursor.c \
       src/recomp/fill_rect_cols.c \
       src/recomp/redraw_dirty_tile.c \
       src/recomp/fill_rect_on_page.c \
       src/recomp/redraw_dirty_tile_world.c \
       src/recomp/refresh_back_window.c \
       src/recomp/tally_table_changes.c \
       src/recomp/layout_bottom_icon_bar.c \
       src/recomp/wrap_text_lines.c \
       src/recomp/draw_bevel_panel.c \
       src/recomp/reset_park_session_state.c \
       src/recomp/show_message_box.c \
       src/recomp/play_sound_effect.c \
       src/recomp/draw_sprite_clipped.c \
       src/recomp/draw_centred_image3.c \
       src/recomp/blit_transparent_to_bitmap_clipped.c \
       src/recomp/update_flyby_critter.c \
       src/recomp/message_box.c \
       src/recomp/draw_page2_message_panel.c \
       src/recomp/blit_buffer_clamped_to_screen.c \
       src/recomp/save_under_cursor.c \
       src/recomp/draw_text.c \
       src/recomp/present_page.c \
       src/recomp/draw_shape_clipped.c \
       src/recomp/draw_mouse_cursor.c \
       src/recomp/update_cursor.c \
       src/recomp/load_font.c \
       src/recomp/draw_objects_to_wide_buffer.c \
       src/recomp/draw_park_item.c \
       src/recomp/update_scroll_arrows_and_target.c \
       src/recomp/init_text_system.c \
       src/recomp/setup_park_screen.c \
       src/recomp/update_object_animations.c \
       src/recomp/start_park_view.c \
       src/recomp/start_period_view.c \
       src/recomp/load_picture.c \
       src/recomp/draw_centered_caption.c \
       src/recomp/start_view3.c \
       src/recomp/run_game_state_machine.c \
       src/recomp/assign_slot_item.c \
       src/recomp/start_day_report.c \
       src/recomp/open_item_screen.c \
       src/recomp/return_to_park_screen.c \
       src/recomp/run_picker_screen.c \
       src/recomp/setup_screen_hotspots.c \
       src/recomp/show_fatal_error.c \
       src/recomp/animate_image_drop.c \
       src/recomp/state10_hotspot_handler.c \
       src/recomp/park_tick_and_click.c \
       src/recomp/update_title_intro_frame.c \
       src/recomp/setup_view_hotspots.c \
       src/recomp/init_side_walker.c \
       src/recomp/enter_park_view.c \
       src/recomp/handle_scroll_view_event.c \
       src/recomp/start_park_screen.c \
       src/recomp/enter_picture_view.c \
       src/recomp/add_hotspot_list.c \
       src/recomp/draw_library_picture.c \
       src/recomp/refresh_selection_panel.c \
       src/recomp/refresh_store_tab.c \
       src/recomp/enter_screen_mode_2.c \
       src/recomp/start_picture_screen.c \
       src/recomp/enter_snapshot_screen.c \
       src/recomp/step_centered_shape_sequence.c \
       src/recomp/scroll_park_view.c \
       src/recomp/enter_text_screen.c \
       src/recomp/tick_walkers.c \
       src/recomp/handle_object_panel_control.c \
       src/recomp/set_act_anim_delay.c \
       src/recomp/set_act_frame.c \
       src/recomp/set_act_shape.c \
       src/recomp/set_act_frame_count.c \
       src/recomp/set_act_move_delay.c \
       src/recomp/set_act_visible.c \
       src/recomp/set_act_mirror.c \
       src/recomp/set_act_field_ce.c \
       src/recomp/set_act_velocity_x.c \
       src/recomp/set_act_velocity_y.c \
       src/recomp/advance_day_night_palette.c \
       src/recomp/update_mall_sound.c \
       src/recomp/draw_bottom_cash_caption.c \
       src/recomp/reset_land_sprites.c \
       src/recomp/step_land_sprite_1.c \
       src/recomp/step_land_sprite_2.c \
       src/recomp/draw_left_cash_caption.c \
       src/recomp/update_flyby_sound.c \
       src/recomp/fade_palette_fully.c \
       src/recomp/set_text_wrap_width.c \
       src/recomp/wrap_text_into_lines.c \
       src/recomp/pick_random_bidder_string.c \
       src/recomp/is_valid_save_file.c \
       src/recomp/save_name_is_unique.c \
       src/recomp/save_game_to_slot.c \
       src/recomp/load_game_from_slot.c \
       src/recomp/tick_clear_message_panel.c \
       src/recomp/allocate_concession_staff.c \
       src/recomp/quarter_end_blocked_in_view.c \
       src/recomp/redraw_current_park_view.c \
       src/recomp/init_video_mode.c \
       src/recomp/decompress_rle_or_copy.c \
       src/recomp/copy_window_rect_to_buf.c \
       src/recomp/copy_buf_to_window_rect.c \
       src/recomp/set_mode_x_display_start.c \
       src/recomp/clear_linear_window_rows.c \
       src/recomp/copy_linear_window_rect.c \
       src/recomp/copy_window_rect_nowrap.c \
       src/recomp/init_linear_window.c \
       src/recomp/copy_linear_block.c \
       src/recomp/copy_far_bytes.c \
       src/recomp/load_palette_retrace.c \
       src/recomp/init_view_entry.c \
       src/recomp/noop_far_return.c \
       src/recomp/start_month_widget_animation.c \
       src/recomp/show_network_in_use_error.c \
       src/recomp/init_memory_manager.c \
       src/recomp/shutdown_memory_manager.c \
       src/recomp/discard_purgeable_blocks.c \
       src/recomp/get_heap_stats.c \
       src/recomp/resize_handle_block.c \
       src/recomp/realloc_mem.c \
       src/recomp/swap_out_heap_blocks.c \
       src/recomp/animate_view_flyby.c \
       src/recomp/redraw_view_page.c \
       src/recomp/remove_hotspot_by_id.c \
       src/recomp/add_bottom_bar_icon.c \
       src/recomp/get_icon_state.c \
       src/recomp/enable_dragged_icons.c \
       src/recomp/save_screen_tables.c \
       src/recomp/restore_screen_tables.c \
       src/recomp/clear_page_rows.c \
       src/recomp/replace_sprite_colour.c \
       src/recomp/clip_blit_rect.c \
       src/recomp/set_clip_rect.c \
       src/recomp/plot_pixel.c \
       src/recomp/set_font_colour.c \
       src/recomp/render_text_buffer.c \
       src/recomp/unlock_font_handles.c \
       src/recomp/draw_dialog_frame.c \
       $(wildcard src/recomp/gen/recomp_*.c) \
       src/recomp/run_view_event_loop.c \
       src/recomp/check_save_path.c \
       src/recomp/play_mecc_card.c \
       src/recomp/title_button_handler.c \
       src/recomp/write_save_game.c \
       src/recomp/read_save_game.c \
       src/recomp/draw_brush_mode_x.c \
       src/recomp/escape_menu.c \
       src/recomp/update_pen_dinos.c \
       src/recomp/draw_pens_screen.c \
       src/recomp/park_frame.c \
       src/recomp/setup_critter_screen.c \
       src/recomp/run_save_load_dialog.c \
       src/recomp/reset_object_tables.c \
       src/recomp/string_pixel_width.c \
       src/recomp/close_file.c \
       src/recomp/alloc_handle.c \
       src/recomp/lock_handle.c \
       src/recomp/get_string.c \
       src/recomp/fade_out_palette.c \
       src/recomp/set_icon_state.c \
       src/recomp/draw_string.c \
       src/recomp/read_file.c \
       src/recomp/select_font.c \
       src/recomp/open_file.c \
       src/recomp/find_object_by_id.c \
       src/recomp/fatal_exit.c \
       src/recomp/draw_shape_and_mark_dirty.c \
       src/recomp/mark_all_dirty_tiles.c \
       src/recomp/mark_dirty_rect_both.c \
       src/recomp/free_handle.c \
       src/recomp/set_actor_sprite_size.c \
       src/recomp/add_hotspot.c \
       src/recomp/release_view_levels.c \
       src/recomp/unlock_handle.c \
       src/recomp/update_hotspot.c \
       src/recomp/clear_dirty_map.c \
       src/recomp/font_height.c \
       src/recomp/set_dino_pen_field8.c \
       src/recomp/alloc_mem.c \
       src/recomp/push_font.c \
       src/recomp/pop_font.c \
       src/recomp/mark_state_changed.c \
       src/recomp/draw_all_land_slots.c \
       src/recomp/free_heap_block.c \
       src/recomp/clear_block_header.c \
       src/recomp/sound_effect_playing.c \
       src/recomp/press_any_key_and_exit.c \
       src/recomp/find_free_table_slot.c \
       src/recomp/set_palette_range.c \
       src/recomp/select_view_level.c \
       src/recomp/article_for_noun.c \
       src/recomp/exit_with_farewell.c \
       src/recomp/show_picture_page.c \
       src/recomp/format_money.c \
       src/recomp/clear_draw_list.c \
       src/recomp/draw_right_cash_caption.c \
       src/recomp/get_windows_mode.c \
       src/recomp/seek_file.c \
       src/recomp/fill_bitmap_rect.c \
       src/recomp/copy_huge_words.c \
       src/recomp/free_mem.c \
       src/recomp/draw_types_page.c \
       src/recomp/reset_object_record.c \
       src/recomp/step_palette_toward.c \
       src/recomp/invalidate_window_scrolls.c \
       src/recomp/ctrl_key_down.c \
       src/recomp/reset_click_state.c \
       src/recomp/unmark_state_changed.c \
       src/recomp/rotate_palette_ranges.c \
       src/recomp/m_char_pixel_width.c \
       src/recomp/wait_sound_effect_done.c \
       src/recomp/check_timer_expired.c \
       src/recomp/char_pixel_width.c \
       src/recomp/read_key_extended.c \
       src/recomp/init_block_table.c \
       src/recomp/map_ems_block.c \
       src/recomp/store_extmem_block_addr.c \
       src/recomp/commit_actor_location.c \
       src/recomp/seek_swap_block.c \
       src/recomp/probe_ems_driver.c \
       src/recomp/init_swap_file_loader.c \
       src/recomp/close_swap_file.c \
       src/recomp/store_block_in_swap_file.c \
       src/recomp/load_block_from_swap_file.c \
       src/recomp/open_swap_file.c \
       src/recomp/misaligned_init_xms_loader.c \
       src/recomp/free_xms_block.c \
       src/recomp/store_block_in_xms.c \
       src/recomp/load_block_from_xms.c \
       src/recomp/probe_xms_driver.c \
       src/recomp/misaligned_init_extmem_loader.c \
       src/recomp/remove_park_actor.c \
       src/recomp/set_item_records_byte.c \
       src/recomp/redraw_picture_block.c \
       src/recomp/detect_tandy_bios.c \
       src/recomp/default_drive_is_remote.c \
       src/recomp/load_view_level.c \
       src/recomp/set_month_widget.c \
       src/recomp/draw_line.c \
       src/recomp/animate_level_actors.c \
       src/recomp/compact_heap.c \
       src/recomp/draw_mode_x_run.c \
       src/recomp/handle_ctrl_hotkeys.c \
       src/recomp/load_sprite_control.c \
       src/recomp/step_level_object_scripts.c \
       src/recomp/step_object_script.c \
       src/recomp/remove_pen_dino.c \
       src/recomp/write_network_use_stamp.c \
       src/recomp/check_network_use_stamp.c \
       src/recomp/alloc_heap_block.c \
       src/recomp/set_video_mode_for_driver.c \
       src/recomp/draw_month_widget.c \
       src/recomp/fade_in_palette.c \
       src/recomp/chars_pixel_width.c \
       src/recomp/add_draw_list_entry.c \
       src/recomp/update_park_actor.c \
       src/recomp/spawn_park_actor.c \
       src/recomp/mark_table_records_for_id.c \
       src/recomp/play_manley_card.c \
       src/recomp/step_act_objects.c \
       src/recomp/play_demo_record.c \
       src/recomp/play_view_music.c \
       src/recomp/find_hotspot_at.c \
       src/recomp/find_park_item_index.c \
       src/recomp/scroll_bottom_icon_bar.c \
       src/recomp/get_state_changed.c \
       src/recomp/game_startup.c \
       src/recomp/get_path_buffer.c \
       src/recomp/read_be16.c \
       src/recomp/mark_dirty_rect_other_map.c \
       src/recomp/set_timer_deadline.c \
       src/recomp/get_timer_deadline.c \
       src/recomp/poll_skip_or_timeout.c \
       src/recomp/write_be16.c \
       src/recomp/get_dos_version.c \
       src/recomp/reload_view_level.c \
       src/recomp/load_level_entries.c \
       src/recomp/create_object_from_entry.c \
       src/recomp/dim_dialog_palette.c \
       src/recomp/restore_dialog_palette.c \
       src/recomp/advance_pen_field_a.c \
       src/recomp/build_pen_ground_tables.c \
       src/recomp/free_pen_ground_tables.c \
       src/recomp/place_dino_hotspot.c \
       src/recomp/draw_pen_overlays.c \
       src/recomp/animate_pen_records.c \
       src/recomp/dialog_park_loop.c \
       src/recomp/title_intro_click_handler.c \
       src/recomp/screen_mode_2_click_handler.c \
       src/recomp/park_view_intro_click_handler.c \
       src/recomp/step_title_screen.c \
       src/recomp/start_title_screen.c \
       src/recomp/enter_credits_screen.c \
       src/recomp/credits_click_handler.c \
       src/recomp/fade_credits_palette.c \
       src/recomp/run_exit_sequence.c \
       src/recomp/reset_all_object_records.c \
       src/recomp/run_object_script_command.c \
       src/recomp/draw_draw_list.c \
       src/recomp/update_actor_slots.c \
       src/recomp/plan_actor_path.c \
       src/recomp/init_park_actors.c \
       src/recomp/update_park_actor_sprites.c \
       src/recomp/step_dino_ai_4a3a.c \
       src/recomp/step_dino_ai_4ab2.c \
       src/recomp/step_dino_ai_4ca2.c \
       src/recomp/step_dino_ai_4cde.c \
       src/recomp/step_dino_ai_4d56.c \
       src/recomp/step_dino_ai_4e0a.c \
       src/recomp/step_dino_ai_4ea0.c \
       src/recomp/step_dino_ai_4edc.c \
       src/recomp/step_dino_ai_4f72.c \
       src/recomp/step_dino_ai_5062.c \
       src/recomp/step_dino_ai_5116.c \
       src/recomp/step_dino_ai_51e8.c \
       src/recomp/step_dino_ai_529c.c \
       src/recomp/step_dino_ai_5440.c \
       src/recomp/step_dino_ai_538c.c \
       src/recomp/step_dino_ai_52ba.c \
       src/recomp/load_pens_picture.c \
       src/recomp/randomize_pen_frame_offsets.c \
       src/recomp/clear_pen_record_marks.c \
       src/recomp/draw_cash_caption.c \
       src/recomp/picture_view_click_handler.c \
       src/recomp/enter_picture_view_screen.c \
       src/recomp/draw_report_year_buttons.c \
       src/recomp/draw_triple_line.c \
       src/recomp/draw_quarterly_admission_columns.c \
       src/recomp/draw_pen_selection_marker.c \
       src/recomp/enter_office_screen.c \
       src/recomp/office_help_key_handler.c \
       src/recomp/office_screen_draw_hook.c \
       src/recomp/plural_suffix.c \
       src/recomp/store_help_key_handler.c \
       src/recomp/enter_store_screen.c \
       src/recomp/setup_store_screen.c \
       src/recomp/reload_blueprint_picture.c \
       src/recomp/draw_dinomart_species_picture.c \
       src/recomp/position_dinocity_banner.c \
       src/recomp/species_has_pen_space.c \
       src/recomp/draw_centered_money_box.c \
       src/recomp/enter_picture_text_screen.c \
       src/recomp/picture_screen_click_handler.c \
       src/recomp/picture_text_draw_hook_noop.c \
       src/recomp/unreferenced_noop_hook.c \
       src/recomp/picture_text_help_key_handler.c \
       src/recomp/theories_screen_enter_hook.c \
       src/recomp/picker_screen_draw_hook.c \
       src/recomp/picker_screen_event_handler.c \
       src/recomp/evol_screen_enter_hook.c \
       src/recomp/evol_screen_draw_noop.c \
       src/recomp/enter_evol_screen.c \
       src/recomp/enter_ages_picture_screen.c \
       src/recomp/ages_types_draw_noop.c \
       src/recomp/enter_types_picture_screen.c \
       src/recomp/enter_types_screen.c \
       src/recomp/enter_whatare_picture_screen.c \
       src/recomp/reset_auction_state.c \
       src/recomp/clear_auction_removed_flags.c \
       src/recomp/enter_ages_screen.c \
       src/recomp/whatare_screen_click_handler.c \
       src/recomp/enter_whatare_screen.c \
       src/recomp/mark_auction_species_removed.c \
       src/recomp/draw_centered_text_lines.c \
       src/recomp/auction_bidding_continues.c \
       src/recomp/disable_auction_icons.c \
       src/recomp/read_save_slot_name.c \
       src/recomp/shift_ledger_entries.c \
       src/recomp/is_win30_real_or_std_mode.c \
       src/recomp/is_windows_enhanced_mode.c \
       src/recomp/is_dos_task_switcher.c \
       src/recomp/get_win30_mode.c \
       src/recomp/is_running_under_windows.c \
       src/recomp/load_sprite_from_file.c \
       src/recomp/unpack_rle_bytes.c \
       src/recomp/load_source_palette.c \
       src/recomp/set_rect_fill_rows.c \
       src/recomp/wait_key_blink_cursor.c \
       src/recomp/clear_dino_slots.c \
       src/recomp/step_park_actor.c \
       src/recomp/step_dino_ai_4bd0.c \
       src/recomp/step_dino_ai_5008.c \
       src/recomp/release_pen_sprite.c \
       src/recomp/load_pen_dino_sprites.c \
       src/recomp/save_top_ten.c \
       src/recomp/cycle_rainbow_palette.c \
       src/recomp/write_file.c \
       src/recomp/get_file_length.c \
       src/recomp/is_script_action_cmd.c \
       src/recomp/is_script_cond_cmd.c \
       src/recomp/set_script_flag.c \
        src/recomp/add_act_flag.c \
        src/recomp/clear_act_flag.c \
        src/recomp/set_act_wait_timer.c \
        src/recomp/set_act_custom_anim.c \
        src/recomp/set_act_anim_mode.c \
        src/recomp/set_act_object_x.c \
        src/recomp/set_act_object_y.c \
        src/recomp/set_act_object_priority.c \
        src/recomp/set_act_target_x.c \
        src/recomp/set_act_target_y.c \
        src/recomp/set_act_wait_condition.c \
        src/recomp/set_act_object_id.c \
        src/recomp/eval_act_script_condition.c \
        src/recomp/detect_video_adapter.c \
        src/recomp/show_next_ticker_message.c \
        src/recomp/tick_script_flag_timer.c \
        src/recomp/draw_report_year_button.c \
        src/recomp/compute_month_ledger_totals.c \
        src/recomp/sum_year_ledger.c \
        src/recomp/draw_money_value.c \
        src/recomp/update_buy_icon_state.c \
        src/recomp/draw_store_building_counts.c \
        src/recomp/show_store_tab.c \
        src/recomp/show_dinomart_refund_icon.c \
        src/recomp/init_swap_file.c \
        src/recomp/verify_product_license.c \
        src/recomp/acquire_network_use_stamp.c \
        src/recomp/read_product_pf.c \
        src/recomp/write_product_pf.c \
        src/recomp/show_disk_damaged_error.c \
        src/recomp/show_bad_duplication_error.c \
        src/recomp/show_demo_expired_error.c \
       src/recomp/mirror_object_frame_rows.c \
       src/recomp/decode_object_script_command.c \
       src/recomp/show_key_help_message.c \
       src/recomp/draw_land_slot_border.c \
       src/recomp/show_land_screen_help.c \
       src/recomp/step_land_sprite_0.c \
       src/recomp/load_panel_object_view.c \
       src/recomp/update_staff_hire_icons.c \
       src/recomp/format_count_or_article.c \
       src/recomp/plural_suffix_for_name.c \
       src/recomp/clear_species_pool.c \
       src/recomp/add_species_to_pool.c \
       src/recomp/take_random_species_from_pool.c \
       src/recomp/species_pool_count.c \
       src/recomp/end_park_session.c \
       src/recomp/show_memory_error.c \
       src/recomp/find_heap_paragraphs.c \
       src/recomp/compact_heap_far.c \
       src/recomp/lock_resident_handle.c \
       src/recomp/handle_block_size.c \
       src/recomp/food_shop_help_key_handler.c \
       src/recomp/draw_food_stock_counts.c \
       src/recomp/place_flyby_critter.c \
       src/recomp/start_food_shop_screen.c \
       src/recomp/show_buy_screen_help.c \
       src/recomp/update_mall_scene.c \

OBJ := $(patsubst src/%.c,bin/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

.PHONY: all run clean test ledger
all: bin/dinopark

bin/dinopark: $(OBJ)
	mkdir -p bin
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

bin/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEP)

run: bin/dinopark
	./bin/dinopark

# Logic tests. No SDL and no game image.
bin/longmath_test: src/recomp/longmath.c src/recomp/longmath_test.c src/recomp/longmath.h src/recomp/cpu.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/longmath.c src/recomp/longmath_test.c

bin/longmath_fidelity_test: src/recomp/longmath.c src/recomp/longmath_fidelity_test.c src/recomp/longmath.h src/recomp/cpu.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/longmath.c src/recomp/longmath_fidelity_test.c

bin/vline_test: src/recomp/vline_test.c src/recomp/vline.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/vline_test.c

bin/fn_09626_test: src/recomp/vline.c src/recomp/fn_09626_test.c src/recomp/vline.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/vline.c src/recomp/fn_09626_test.c
bin/set_control_test: src/recomp/dialog.c src/recomp/set_control_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog.c src/recomp/set_control_test.c
bin/checkbox_test: src/recomp/dialog.c src/recomp/checkbox_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog.c src/recomp/checkbox_test.c
bin/run_dialog_test: src/recomp/dialog.c src/recomp/run_dialog_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog.c src/recomp/run_dialog_test.c
bin/fn_05BE8_test: src/recomp/dino_impl.c src/recomp/fn_05BE8_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dino_impl.c src/recomp/fn_05BE8_test.c
bin/fn_00419_test: src/recomp/dino_impl.c src/recomp/fn_00419_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dino_impl.c src/recomp/fn_00419_test.c
bin/fn_02FA6_test: src/recomp/dino_impl.c src/recomp/fn_02FA6_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dino_impl.c src/recomp/fn_02FA6_test.c
bin/fn_02A04_test: src/recomp/dino_impl.c src/recomp/fn_02A04_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dino_impl.c src/recomp/fn_02A04_test.c

bin/fn_04801_test: src/recomp/fn_04801_test.c src/recomp/is_path_separator.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_path_separator.c src/recomp/fn_04801_test.c

bin/is_path_separator_test: src/recomp/is_path_separator_test.c src/recomp/examples/fn_04801_readable.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/examples/fn_04801_readable.c src/recomp/is_path_separator_test.c

bin/near_strlen_plain_test: src/recomp/examples/fn_01DD7_readable.c src/recomp/near_strlen_plain_test.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/examples/fn_01DD7_readable.c src/recomp/near_strlen_plain_test.c

bin/fn_01DD7_test: src/recomp/near_strlen.c src/recomp/fn_01DD7_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/near_strlen.c src/recomp/fn_01DD7_test.c

bin/far_strlen_plain_test: src/recomp/examples/fn_00AEA_readable.c src/recomp/far_strlen_plain_test.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/examples/fn_00AEA_readable.c src/recomp/far_strlen_plain_test.c

bin/fn_00AEA_test: src/recomp/far_strlen.c src/recomp/fn_00AEA_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/far_strlen.c src/recomp/fn_00AEA_test.c

bin/far_strlen_or_zero_plain_test: src/recomp/examples/fn_05EE3_readable.c src/recomp/far_strlen_or_zero_plain_test.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/examples/fn_05EE3_readable.c src/recomp/far_strlen_or_zero_plain_test.c

bin/fn_05EE3_test: src/recomp/far_strlen_or_zero.c src/recomp/fn_05EE3_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/far_strlen_or_zero.c src/recomp/fn_05EE3_test.c

bin/fn_01AFF_test: src/recomp/huge_ptr_cmp.c src/recomp/fn_01AFF_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/huge_ptr_cmp.c src/recomp/fn_01AFF_test.c

bin/long_shr_plain_test: src/recomp/examples/fn_017DD_readable.c src/recomp/long_shr_plain_test.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/examples/fn_017DD_readable.c src/recomp/long_shr_plain_test.c

bin/fn_017DD_test: src/recomp/long_shr.c src/recomp/fn_017DD_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/long_shr.c src/recomp/fn_017DD_test.c

bin/fn_0B099_test: src/recomp/set_plane_stride.c src/recomp/fn_0B099_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_plane_stride.c src/recomp/fn_0B099_test.c

bin/fn_09429_test: src/recomp/set_virtual_width.c src/recomp/fn_09429_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_virtual_width.c src/recomp/fn_09429_test.c

bin/fn_0765B_test: src/recomp/set_cursor_rect.c src/recomp/fn_0765B_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_cursor_rect.c src/recomp/fn_0765B_test.c

bin/fn_0FDC1_test: src/recomp/clip_screen_rect.c src/recomp/fn_0FDC1_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clip_screen_rect.c src/recomp/fn_0FDC1_test.c

bin/fn_0A34C_test: src/recomp/linear_getpixel.c src/recomp/fn_0A34C_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/linear_getpixel.c src/recomp/fn_0A34C_test.c

bin/fn_06A12_test: src/recomp/restore_cursor.c src/recomp/fn_06A12_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/restore_cursor.c src/recomp/fn_06A12_test.c

bin/fn_09078_test: src/recomp/set_mode_x.c src/recomp/fn_09078_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_mode_x.c src/recomp/fn_09078_test.c

bin/fn_0A4C0_test: src/recomp/linear_vline.c src/recomp/fn_0A4C0_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/linear_vline.c src/recomp/fn_0A4C0_test.c

bin/fn_0C434_test: src/recomp/mark_dirty_tiles.c src/recomp/fn_0C434_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_dirty_tiles.c src/recomp/fn_0C434_test.c

bin/fn_27075_test: src/recomp/sync_park_scroll.c src/recomp/fn_27075_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/sync_park_scroll.c src/recomp/fn_27075_test.c

bin/fn_18952_test: src/recomp/place_title_logo.c src/recomp/fn_18952_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/place_title_logo.c src/recomp/fn_18952_test.c

bin/fn_18C2B_test: src/recomp/place_title_logo_slide.c src/recomp/fn_18C2B_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/place_title_logo_slide.c src/recomp/fn_18C2B_test.c

bin/fn_18E2B_test: src/recomp/place_centered_text.c src/recomp/fn_18E2B_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/place_centered_text.c src/recomp/fn_18E2B_test.c

bin/fn_0A1C5_test: src/recomp/clear_vga_rows.c src/recomp/fn_0A1C5_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_vga_rows.c src/recomp/fn_0A1C5_test.c

bin/fn_092F8_test: src/recomp/copy_vga_rows.c src/recomp/fn_092F8_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_vga_rows.c src/recomp/fn_092F8_test.c

bin/fn_0933A_test: src/recomp/copy_rows_to_vga.c src/recomp/fn_0933A_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_rows_to_vga.c src/recomp/fn_0933A_test.c

bin/fn_0A172_test: src/recomp/mode_x_getpixel.c src/recomp/fn_0A172_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mode_x_getpixel.c src/recomp/fn_0A172_test.c

bin/fn_096C6_test: src/recomp/clear_mode_x_rows.c src/recomp/fn_096C6_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_mode_x_rows.c src/recomp/fn_096C6_test.c

bin/fn_0FD31_test: src/recomp/clear_fullscreen.c src/recomp/fn_0FD31_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_fullscreen.c src/recomp/fn_0FD31_test.c

bin/fn_0920E_test: src/recomp/copy_window_to_vga.c src/recomp/fn_0920E_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_window_to_vga.c src/recomp/fn_0920E_test.c

bin/fn_09283_test: src/recomp/copy_vga_to_window.c src/recomp/fn_09283_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_vga_to_window.c src/recomp/fn_09283_test.c

bin/fn_0A2D2_test: src/recomp/linear_blit.c src/recomp/fn_0A2D2_test.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/linear_blit.c src/recomp/fn_0A2D2_test.c

bin/fn_0A41E_test: src/recomp/fn_0A41E_test.c src/recomp/xor_hline.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/xor_hline.c src/recomp/fn_0A41E_test.c

bin/fn_0A379_test: src/recomp/fn_0A379_test.c src/recomp/draw_hline.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_hline.c src/recomp/fn_0A379_test.c

bin/fn_0995A_test: src/recomp/fn_0995A_test.c src/recomp/copy_mode_x_rect.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_mode_x_rect.c src/recomp/fn_0995A_test.c

bin/fn_09A10_test: src/recomp/fn_09A10_test.c src/recomp/copy_wide_to_mode_x.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_wide_to_mode_x.c src/recomp/fn_09A10_test.c

bin/fn_0A207_test: src/recomp/fn_0A207_test.c src/recomp/blit_bitmap_clipped.c src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_bitmap_clipped.c src/recomp/fn_0A207_test.c

bin/fn_0016A_test: src/recomp/fn_0016A_test.c src/recomp/empty_far_proc.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/empty_far_proc.c src/recomp/fn_0016A_test.c

bin/fn_026B9_test: src/recomp/fn_026B9_test.c src/recomp/io_delay.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/io_delay.c src/recomp/fn_026B9_test.c

bin/fn_02C4B_test: src/recomp/fn_02C4B_test.c src/recomp/jump_via_7B5A.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/jump_via_7B5A.c src/recomp/fn_02C4B_test.c

bin/fn_002B5_test: src/recomp/fn_002B5_test.c src/recomp/ail_call_0689.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/ail_call_0689.c src/recomp/fn_002B5_test.c

bin/fn_0033A_test: src/recomp/fn_0033A_test.c src/recomp/ail_call_068F.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/ail_call_068F.c src/recomp/fn_0033A_test.c

bin/fn_00530_test: src/recomp/fn_00530_test.c src/recomp/ail_call_0705.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/ail_call_0705.c src/recomp/fn_00530_test.c

bin/fn_0A648_test: src/recomp/fn_0A648_test.c src/recomp/draw_rle_sprite.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_rle_sprite.c src/recomp/fn_0A648_test.c

bin/fn_0F905_test: src/recomp/fn_0F905_test.c src/recomp/fill_rect_rows.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fill_rect_rows.c src/recomp/fn_0F905_test.c

bin/fn_0FB30_test: src/recomp/fn_0FB30_test.c src/recomp/blit_rect_to_window.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_rect_to_window.c src/recomp/fn_0FB30_test.c

bin/fn_06B67_test: src/recomp/fn_06B67_test.c src/recomp/restore_cursor_flip.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/restore_cursor_flip.c src/recomp/fn_06B67_test.c

bin/fn_0F7E9_test: src/recomp/fn_0F7E9_test.c src/recomp/fill_rect_cols.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fill_rect_cols.c src/recomp/fn_0F7E9_test.c

bin/fn_0C1F6_test: src/recomp/fn_0C1F6_test.c src/recomp/refresh_back_window.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/refresh_back_window.c src/recomp/fn_0C1F6_test.c

bin/fn_11049_test: src/recomp/fn_11049_test.c src/recomp/draw_text.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_text.c src/recomp/fn_11049_test.c

bin/fn_10224_test: src/recomp/fn_10224_test.c src/recomp/draw_shape_clipped.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_shape_clipped.c src/recomp/fn_10224_test.c

bin/fn_1E47D_test: src/recomp/fn_1E47D_test.c src/recomp/draw_centered_caption.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_centered_caption.c src/recomp/fn_1E47D_test.c

bin/fn_0E7F5_test: src/recomp/fn_0E7F5_test.c src/recomp/load_picture.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_picture.c src/recomp/fn_0E7F5_test.c

bin/fn_1BA8F_test: src/recomp/fn_1BA8F_test.c src/recomp/start_day_report.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_day_report.c src/recomp/fn_1BA8F_test.c

bin/fn_208E6_test: src/recomp/fn_208E6_test.c src/recomp/enter_picture_view.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_picture_view.c src/recomp/fn_208E6_test.c

bin/fn_20A2A_test: src/recomp/fn_20A2A_test.c src/recomp/add_hotspot_list.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_hotspot_list.c src/recomp/fn_20A2A_test.c

bin/fn_26398_test: src/recomp/fn_26398_test.c src/recomp/start_picture_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_picture_screen.c src/recomp/fn_26398_test.c

bin/fn_189BD_test: src/recomp/fn_189BD_test.c src/recomp/step_centered_shape_sequence.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_centered_shape_sequence.c src/recomp/fn_189BD_test.c

# Every logic test binary. `make test` builds and runs exactly this list, and
# then fails unless the number of tests that ran equals the number listed here.
# Add a new test by adding its binary here (and its build rule above).
bin/fn_09848_test: src/recomp/fn_09848_test.c src/recomp/blit_bitmap_to_mode_x.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_bitmap_to_mode_x.c src/recomp/fn_09848_test.c

bin/fn_0B0C3_test: src/recomp/fn_0B0C3_test.c src/recomp/blit_transparent_to_bitmap.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_transparent_to_bitmap.c src/recomp/fn_0B0C3_test.c

bin/fn_0B299_test: src/recomp/fn_0B299_test.c src/recomp/flush_keys_reset_cursor.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/flush_keys_reset_cursor.c src/recomp/fn_0B299_test.c

bin/fn_24646_test: src/recomp/fn_24646_test.c src/recomp/open_item_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/open_item_screen.c src/recomp/fn_24646_test.c

bin/fn_271F1_test: src/recomp/fn_271F1_test.c src/recomp/run_picker_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_picker_screen.c src/recomp/fn_271F1_test.c

bin/fn_20A85_test: src/recomp/fn_20A85_test.c src/recomp/setup_screen_hotspots.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_screen_hotspots.c src/recomp/fn_20A85_test.c

bin/fn_10AE8_test: src/recomp/fn_10AE8_test.c src/recomp/load_font.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_font.c src/recomp/fn_10AE8_test.c

bin/fn_1C6F8_test: src/recomp/fn_1C6F8_test.c src/recomp/park_tick_and_click.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/park_tick_and_click.c src/recomp/fn_1C6F8_test.c

bin/fn_1F360_test: src/recomp/fn_1F360_test.c src/recomp/start_view3.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_view3.c src/recomp/fn_1F360_test.c

bin/fn_256B5_test: src/recomp/fn_256B5_test.c src/recomp/return_to_park_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/return_to_park_screen.c src/recomp/fn_256B5_test.c

bin/fn_18C96_test: src/recomp/fn_18C96_test.c src/recomp/animate_image_drop.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_image_drop.c src/recomp/fn_18C96_test.c

bin/fn_28C00_test: src/recomp/fn_28C00_test.c src/recomp/state10_hotspot_handler.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/state10_hotspot_handler.c src/recomp/fn_28C00_test.c

bin/fn_0CDDB_test: src/recomp/fn_0CDDB_test.c src/recomp/run_game_state_machine.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_game_state_machine.c src/recomp/fn_0CDDB_test.c

bin/fn_1FFA3_test: src/recomp/fn_1FFA3_test.c src/recomp/update_flyby_critter.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_flyby_critter.c src/recomp/fn_1FFA3_test.c

bin/fn_10E25_test: src/recomp/fn_10E25_test.c src/recomp/blit_buffer_clamped_to_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_buffer_clamped_to_screen.c src/recomp/fn_10E25_test.c

bin/fn_06939_test: src/recomp/fn_06939_test.c src/recomp/save_under_cursor.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_under_cursor.c src/recomp/fn_06939_test.c

bin/fn_24DF9_test: src/recomp/fn_24DF9_test.c src/recomp/draw_page2_message_panel.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_page2_message_panel.c src/recomp/fn_24DF9_test.c

bin/fn_1005A_test: src/recomp/fn_1005A_test.c src/recomp/present_page.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/present_page.c src/recomp/fn_1005A_test.c

bin/fn_06A8D_test: src/recomp/fn_06A8D_test.c src/recomp/draw_mouse_cursor.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_mouse_cursor.c src/recomp/fn_06A8D_test.c

bin/fn_06C43_test: src/recomp/fn_06C43_test.c src/recomp/update_cursor.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_cursor.c src/recomp/fn_06C43_test.c

bin/fn_17C46_test: src/recomp/fn_17C46_test.c src/recomp/update_scroll_arrows_and_target.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_scroll_arrows_and_target.c src/recomp/fn_17C46_test.c

bin/fn_10C86_test: src/recomp/fn_10C86_test.c src/recomp/init_text_system.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_text_system.c src/recomp/fn_10C86_test.c

bin/fn_17777_test: src/recomp/fn_17777_test.c src/recomp/setup_park_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_park_screen.c src/recomp/fn_17777_test.c

bin/fn_1EA48_test: src/recomp/fn_1EA48_test.c src/recomp/update_object_animations.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_object_animations.c src/recomp/fn_1EA48_test.c
bin/fn_18D26_test: src/recomp/fn_18D26_test.c src/recomp/start_park_view.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_park_view.c src/recomp/fn_18D26_test.c
bin/fn_1E2C1_test: src/recomp/fn_1E2C1_test.c src/recomp/start_period_view.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_period_view.c src/recomp/fn_1E2C1_test.c
bin/fn_24ECF_test: src/recomp/fn_24ECF_test.c src/recomp/assign_slot_item.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/assign_slot_item.c src/recomp/fn_24ECF_test.c

bin/fn_1872E_test: src/recomp/fn_1872E_test.c src/recomp/update_title_intro_frame.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_title_intro_frame.c src/recomp/fn_1872E_test.c

bin/fn_17B50_test: src/recomp/fn_17B50_test.c src/recomp/enter_park_view.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_park_view.c src/recomp/fn_17B50_test.c

bin/fn_1DE25_test: src/recomp/fn_1DE25_test.c src/recomp/setup_view_hotspots.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_view_hotspots.c src/recomp/fn_1DE25_test.c

TESTS := bin/species_dispatch_test bin/longmath_test bin/longmath_fidelity_test bin/vline_test bin/fn_04801_test bin/is_path_separator_test bin/near_strlen_plain_test bin/fn_01DD7_test bin/far_strlen_plain_test bin/fn_00AEA_test bin/far_strlen_or_zero_plain_test bin/fn_05EE3_test bin/fn_01AFF_test bin/long_shr_plain_test bin/fn_017DD_test bin/fn_09626_test bin/set_control_test bin/checkbox_test bin/run_dialog_test bin/fn_05BE8_test bin/fn_00419_test bin/fn_02FA6_test bin/fn_02A04_test bin/fn_0B099_test bin/fn_09429_test bin/fn_0765B_test bin/fn_0FDC1_test bin/fn_0A34C_test bin/fn_06A12_test bin/fn_09078_test bin/fn_0A4C0_test bin/fn_0C434_test bin/fn_27075_test bin/fn_18952_test bin/fn_18C2B_test bin/fn_18E2B_test bin/fn_0A1C5_test bin/fn_092F8_test bin/fn_0933A_test bin/fn_0A172_test bin/fn_096C6_test bin/fn_0FD31_test bin/fn_0920E_test bin/fn_09283_test bin/fn_0A2D2_test bin/fn_0A41E_test bin/fn_0A379_test bin/fn_0995A_test bin/fn_09A10_test bin/fn_0016A_test bin/fn_026B9_test bin/fn_02C4B_test bin/fn_002B5_test bin/fn_0033A_test bin/fn_00530_test bin/fn_09848_test bin/fn_0B0C3_test bin/fn_0A648_test bin/fn_0F905_test bin/fn_0AF6F_test bin/fn_0A905_test bin/fn_0FB30_test bin/fn_1D0A0_test bin/fn_09729_test bin/fn_1EC32_test bin/fn_06B67_test bin/fn_07488_test bin/fn_10176_test bin/fn_0B299_test bin/fn_0F7E9_test bin/fn_0AE54_test bin/fn_09ACB_test bin/fn_0FA1E_test bin/fn_17D62_test bin/fn_0C1F6_test bin/fn_1C1DC_test bin/fn_1127F_test bin/fn_0BCB4_test bin/fn_12D5F_test bin/fn_290BC_test bin/fn_13336_test bin/fn_0A207_test bin/fn_08FB5_test bin/fn_10606_test bin/fn_1DD42_test bin/fn_0C4EE_test bin/fn_11049_test bin/fn_1FFA3_test bin/fn_0B198_test bin/fn_06939_test bin/fn_10224_test bin/fn_24DF9_test bin/fn_1005A_test bin/fn_10E25_test bin/fn_06C43_test bin/fn_06A8D_test bin/fn_1E47D_test bin/fn_1CA93_test bin/fn_10C86_test bin/fn_17C46_test bin/fn_18D26_test bin/fn_1E2C1_test bin/fn_0E7F5_test bin/fn_1F360_test bin/fn_1EA48_test bin/fn_24ECF_test bin/fn_24646_test bin/fn_271F1_test bin/fn_20A85_test bin/fn_0CDDB_test bin/fn_256B5_test bin/fn_18C96_test bin/fn_28C00_test bin/fn_17777_test bin/fn_1BA8F_test bin/fn_1DE25_test bin/fn_0EB32_test bin/fn_0BDD6_test bin/fn_130A0_test bin/fn_10AE8_test bin/fn_1872E_test bin/fn_17B50_test bin/fn_17AA6_test bin/fn_1C6F8_test bin/fn_18824_test bin/fn_208E6_test bin/fn_25AAD_test bin/fn_0EC68_test bin/fn_1F47F_test bin/fn_236F5_test bin/fn_20A2A_test bin/fn_18B26_test bin/fn_26398_test bin/fn_23373_test bin/fn_189BD_test bin/fn_2745B_test bin/fn_26544_test bin/fn_25C25_test bin/fn_1ECE4_test bin/economy_test bin/fn_1273E_test bin/fn_1277C_test bin/fn_127BB_test bin/fn_127EA_test bin/fn_13622_test bin/fn_127F8_test bin/fn_12D38_test bin/fn_1303B_test bin/fn_132F8_test bin/fn_135AA_test bin/fn_135BA_test bin/fn_122E6_test bin/fn_1231F_test bin/fn_125DA_test bin/fn_11493_test bin/fn_113FA_test bin/fn_123D6_test bin/fn_1280E_test bin/fn_12E9A_test bin/fn_11856_test bin/fn_11C1D_test bin/fn_1D5B1_test bin/fn_1D600_test bin/fn_251CE_test bin/fn_25852_test bin/fn_2E3ED_test bin/fn_2BAE7_test bin/fn_1F6A5_test bin/fn_2366D_test bin/fn_2597F_test bin/fn_25B79_test bin/fn_2E46F_test bin/fn_27B6F_test bin/fn_2D269_test bin/fn_2C1BE_test bin/fn_2197A_test bin/fn_2C621_test bin/fn_2DB46_test bin/fn_27ECA_test bin/fn_25E11_test bin/fn_2B864_test bin/fn_1834F_test bin/fn_184C6_test bin/fn_1E5D8_test bin/fn_1F1E2_test bin/fn_13F47_test bin/fn_1E948_test bin/fn_1E74D_test bin/fn_1EFD9_test bin/fn_20345_test bin/fn_2508C_test bin/fn_28FF0_test bin/fn_2C335_test bin/fn_2CA76_test bin/fn_2CD45_test bin/fn_2D380_test bin/fn_2D817_test bin/fn_09570_test bin/fn_0F033_test bin/fn_0F0C5_test bin/fn_1941C_test bin/fn_26C68_test bin/fn_26E05_test bin/fn_243AE_test bin/fn_28A6E_test bin/fn_28DF1_test bin/fn_1B793_test bin/fn_1CE0B_test bin/fn_205B0_test bin/fn_0B73A_test bin/fn_0CCD7_test bin/fn_17E58_test bin/fn_18E69_test bin/fn_29FEE_test bin/fn_2A79F_test bin/fn_1D253_test bin/fn_1DBE5_test bin/fn_1DFF3_test bin/fn_248B2_test bin/fn_25216_test bin/fn_2873B_test bin/fn_1F773_test bin/fn_2C849_test bin/fn_28063_test bin/fn_2B10F_test bin/fn_09C8E_test bin/fn_0D1FE_test bin/fn_1446A_test bin/fn_17257_test bin/fn_1C2A6_test bin/fn_1FCA3_test bin/fn_29A05_test bin/fn_0BB0B_test bin/fn_10FD9_test bin/fn_1972E_test bin/fn_2EF2B_test bin/fn_2F498_test bin/fn_195ED_test bin/fn_0F5C8_test bin/fn_0BF31_test bin/fn_2BB56_test bin/fn_2220C_test bin/fn_2DC93_test bin/fn_22A6D_test bin/fn_23B05_test bin/fn_1101A_test bin/fn_19767_test bin/fn_10F17_test bin/fn_196CF_test bin/fn_0BACC_test bin/fn_0F4FE_test bin/fn_0C392_test bin/fn_0C2EF_test bin/fn_0C33E_test bin/fn_2F28C_test bin/fn_15723_test bin/fn_0B977_test bin/fn_0E659_test bin/fn_2F5A7_test bin/fn_0BA53_test bin/fn_0C2C3_test bin/fn_10F4A_test bin/fn_170D0_test bin/fn_2EFE1_test bin/fn_0DC3F_test bin/fn_0DC76_test bin/fn_0C596_test bin/fn_1D591_test bin/fn_2F40B_test bin/fn_2F48A_test bin/fn_09054_test bin/fn_2EDA3_test bin/fn_2F9C0_test bin/fn_101F0_test bin/fn_0DBF1_test bin/fn_17E0D_test bin/fn_0CC2C_test bin/fn_275D2_test bin/fn_21D62_test bin/fn_141ED_test bin/fn_1D11F_test bin/fn_0D75A_test bin/fn_19801_test bin/fn_0F7A8_test bin/fn_2F9E2_test bin/fn_2F30B_test bin/fn_27925_test bin/fn_19878_test bin/fn_26707_test bin/fn_0C1E1_test bin/fn_0B4CC_test bin/fn_1C27D_test bin/fn_0C5AC_test bin/fn_0EEDB_test bin/fn_10F5E_test bin/fn_09035_test bin/fn_0C5DF_test bin/fn_10FFA_test bin/fn_138F1_test bin/fn_2F984_test bin/fn_2FB1A_test bin/fn_30100_test bin/fn_14CAB_test bin/fn_2FC6C_test bin/fn_142D0_test bin/fn_1A4A6_test bin/fn_262B0_test bin/fn_1B51C_test bin/fn_2EA04_test bin/fn_0D885_test bin/fn_0B354_test bin/fn_10942_test bin/fn_19962_test bin/fn_2F0CD_test bin/fn_09DC7_test bin/fn_0B4E7_test bin/fn_0E359_test bin/fn_1A39A_test bin/fn_1A4EA_test bin/fn_2C75E_test bin/fn_2E927_test bin/fn_2EA5D_test bin/fn_2F33A_test bin/fn_090E4_test bin/fn_0B37E_test bin/fn_0F6A4_test bin/fn_10F77_test bin/fn_1426B_test bin/fn_14CFC_test bin/fn_1518F_test bin/fn_176EC_test bin/fn_180AF_test bin/fn_19D34_test bin/fn_0B5A0_test bin/fn_0B666_test bin/fn_0BB29_test bin/fn_0BBB0_test bin/fn_0C029_test bin/fn_0C5D0_test bin/fn_0C6A6_test bin/fn_0CC83_test bin/fn_0CF75_test bin/fn_0D689_test bin/fn_0D6C3_test bin/fn_0D6FD_test bin/fn_0D794_test bin/fn_0D825_test bin/fn_0E281_test bin/fn_0EA3E_test bin/fn_0EC2D_test bin/fn_1092C_test bin/fn_13916_test bin/fn_13F21_test bin/fn_15437_test bin/fn_15ABA_test bin/fn_16527_test bin/fn_17198_test bin/fn_17874_test bin/fn_181AB_test bin/fn_18662_test bin/fn_197AD_test bin/fn_197E0_test bin/fn_1A566_test bin/fn_1A5DA_test bin/fn_1A965_test bin/fn_1A986_test bin/fn_1A9A7_test bin/fn_1A9E4_test bin/fn_1AA17_test bin/fn_1AAAE_test bin/fn_1AB88_test bin/fn_1ABAC_test bin/fn_1ABD0_test bin/fn_1ABF4_test bin/fn_1AC18_test bin/fn_1AC58_test bin/fn_1AD18_test bin/fn_1AD4C_test bin/fn_1AD70_test bin/fn_1ADA7_test bin/fn_1ADCB_test bin/fn_1ADEF_test bin/fn_1AE13_test bin/fn_1AE37_test bin/fn_1AE5B_test bin/fn_1AE7F_test bin/fn_1AEC5_test bin/fn_1AEE6_test bin/fn_1B55B_test bin/fn_1B677_test bin/fn_1C161_test bin/fn_1CB77_test bin/fn_1CD27_test bin/fn_1D14B_test bin/fn_1D746_test bin/fn_1D8F3_test bin/fn_1DAC2_test bin/fn_1E440_test bin/fn_1FF1C_test bin/fn_20ADE_test bin/fn_20C80_test bin/fn_21E45_test bin/fn_21EB6_test bin/fn_234B8_test bin/fn_235BF_test bin/fn_23936_test bin/fn_24781_test bin/fn_267E8_test bin/fn_27B39_test bin/fn_27C84_test bin/fn_27E31_test bin/fn_29462_test bin/fn_294F3_test bin/fn_2A6EC_test bin/fn_2B038_test bin/fn_2E634_test bin/fn_2E79A_test bin/fn_2E89F_test bin/fn_2EB23_test bin/fn_2EBB5_test bin/fn_2EC25_test bin/fn_2EC83_test bin/fn_2ECCD_test bin/fn_24D83_test bin/fn_2BA4A_test bin/fn_2CA18_test bin/fn_2CD14_test bin/fn_090C9_test bin/fn_0912E_test bin/fn_0937C_test bin/fn_093D2_test bin/fn_09501_test bin/fn_0A561_test bin/fn_0AA8F_test bin/fn_0AB68_test bin/fn_0ABE8_test bin/fn_0AC38_test bin/fn_0ACC7_test bin/fn_0B2D4_test bin/fn_0B332_test bin/fn_0B342_test bin/fn_2ED17_test bin/fn_2EE1A_test bin/fn_2EEFF_test bin/fn_2F3C6_test bin/fn_2F603_test bin/fn_2F6A1_test bin/fn_2F831_test bin/fn_2F87F_test bin/fn_0B40A_test bin/fn_0B6CD_test bin/fn_0B9EE_test bin/fn_0BBF0_test bin/fn_0BEB6_test bin/fn_0BEEA_test bin/fn_0C0D9_test bin/fn_0C15D_test bin/fn_0C3F6_test bin/fn_0C607_test bin/fn_0C631_test bin/fn_0C662_test bin/fn_0CF9D_test bin/fn_0D847_test bin/fn_0DC9E_test bin/fn_0DD23_test bin/fn_0E1D5_test bin/fn_0ACEC_test bin/fn_0FC7D_test bin/fn_0FEF3_test bin/fn_0FF69_test bin/fn_10032_test bin/fn_10903_test bin/fn_10D19_test bin/fn_10DBC_test bin/fn_10EEB_test bin/fn_12F32_test bin/fn_13780_test bin/fn_13898_test bin/fn_13C59_test bin/fn_13CA7_test bin/fn_13E1C_test bin/fn_13E5D_test bin/fn_140D1_test bin/fn_14177_test bin/fn_13638_test bin/fn_1863E_test bin/fn_1898A_test bin/fn_18C63_test bin/fn_19158_test bin/fn_19224_test bin/fn_193A8_test bin/fn_193CE_test bin/fn_193F2_test bin/fn_19509_test bin/fn_19840_test bin/fn_1A649_test bin/tutorial_test bin/fn_14211_test bin/fn_14326_test bin/fn_14AB3_test bin/fn_1555C_test bin/fn_15615_test bin/fn_15764_test bin/fn_1590A_test bin/fn_15BE6_test bin/fn_15CBF_test bin/fn_15E16_test bin/fn_20319_test bin/fn_2078E_test bin/fn_20817_test bin/fn_20BF0_test bin/fn_20E28_test bin/fn_21A8F_test bin/fn_21CAC_test bin/fn_228FB_test bin/fn_22964_test bin/fn_229E8_test bin/fn_22A4B_test bin/fn_1B1C4_test bin/fn_1B2AC_test bin/fn_1B5D1_test bin/fn_1D1A4_test bin/fn_1D656_test bin/fn_1D786_test bin/fn_1E556_test bin/fn_1E6DB_test bin/fn_23514_test bin/fn_23AAE_test bin/fn_24532_test bin/fn_24626_test bin/fn_247FA_test bin/fn_24896_test bin/fn_25019_test bin/fn_258BB_test bin/fn_26197_test bin/fn_261C0_test bin/fn_26290_test bin/fn_262A0_test bin/fn_26319_test bin/fn_2D2FC_test bin/fn_2D34A_test bin/fn_2D760_test bin/fn_2D772_test bin/fn_2D79A_test bin/fn_2D808_test bin/fn_2E598_test bin/fn_2E5C1_test bin/fn_2F041_test bin/fn_2F0C3_test bin/fn_2F55B_test bin/fn_2F576_test bin/fn_266F3_test bin/fn_2709F_test bin/fn_2710D_test bin/fn_2742F_test bin/fn_2744B_test bin/fn_274F1_test bin/fn_2763E_test bin/fn_2768D_test bin/fn_2782A_test bin/fn_27879_test bin/fn_2796E_test bin/fn_27B0F_test bin/fn_27B4F_test bin/fn_15F9E_test bin/fn_160F9_test bin/fn_161C8_test bin/fn_163B8_test bin/fn_16692_test bin/fn_16897_test bin/fn_169B3_test bin/fn_16A9A_test bin/fn_16B49_test bin/fn_17118_test bin/fn_17167_test bin/fn_17751_test bin/dos_open_mode_test bin/fn_2FB3E_test bin/fn_2FB80_test bin/fn_2FB90_test bin/fn_2FB9B_test bin/fn_2FC0D_test bin/fn_2FC9C_test bin/fn_2FCAB_test bin/fn_2FCF9_test bin/fn_2FD04_test bin/fn_2FDAF_test bin/fn_2FE4B_test bin/fn_2FE69_test bin/fn_27764_test bin/fn_279A7_test bin/fn_27A52_test bin/fn_27C6A_test bin/fn_27D79_test bin/fn_27E7E_test bin/fn_28025_test bin/fn_2994D_test bin/fn_2C7E2_test bin/fn_1F5FF_test bin/fn_1FB8B_test bin/fn_1FE28_test bin/fn_201E8_test bin/fn_202CA_test bin/fn_1BDA2_test

bin/fn_266F3_test: src/recomp/fn_266F3_test.c src/recomp/theories_screen_enter_hook.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/theories_screen_enter_hook.c src/recomp/fn_266F3_test.c

bin/fn_2709F_test: src/recomp/fn_2709F_test.c src/recomp/picker_screen_draw_hook.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picker_screen_draw_hook.c src/recomp/fn_2709F_test.c

bin/fn_2710D_test: src/recomp/fn_2710D_test.c src/recomp/picker_screen_event_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picker_screen_event_handler.c src/recomp/fn_2710D_test.c

bin/fn_2742F_test: src/recomp/fn_2742F_test.c src/recomp/evol_screen_enter_hook.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/evol_screen_enter_hook.c src/recomp/fn_2742F_test.c

bin/fn_2744B_test: src/recomp/fn_2744B_test.c src/recomp/evol_screen_draw_noop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/evol_screen_draw_noop.c src/recomp/fn_2744B_test.c

bin/fn_274F1_test: src/recomp/fn_274F1_test.c src/recomp/enter_evol_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_evol_screen.c src/recomp/fn_274F1_test.c

bin/fn_2763E_test: src/recomp/fn_2763E_test.c src/recomp/enter_ages_picture_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_ages_picture_screen.c src/recomp/fn_2763E_test.c

bin/fn_2768D_test: src/recomp/fn_2768D_test.c src/recomp/ages_types_draw_noop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/ages_types_draw_noop.c src/recomp/fn_2768D_test.c

bin/fn_2782A_test: src/recomp/fn_2782A_test.c src/recomp/enter_types_picture_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_types_picture_screen.c src/recomp/fn_2782A_test.c

bin/fn_27879_test: src/recomp/fn_27879_test.c src/recomp/enter_types_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_types_screen.c src/recomp/fn_27879_test.c

bin/fn_2796E_test: src/recomp/fn_2796E_test.c src/recomp/enter_whatare_picture_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_whatare_picture_screen.c src/recomp/fn_2796E_test.c

bin/fn_27B0F_test: src/recomp/fn_27B0F_test.c src/recomp/reset_auction_state.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_auction_state.c src/recomp/fn_27B0F_test.c

bin/fn_27B4F_test: src/recomp/fn_27B4F_test.c src/recomp/clear_auction_removed_flags.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_auction_removed_flags.c src/recomp/fn_27B4F_test.c

bin/fn_27764_test: src/recomp/fn_27764_test.c src/recomp/enter_ages_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_ages_screen.c src/recomp/fn_27764_test.c

bin/fn_279A7_test: src/recomp/fn_279A7_test.c src/recomp/whatare_screen_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/whatare_screen_click_handler.c src/recomp/fn_279A7_test.c

bin/fn_27A52_test: src/recomp/fn_27A52_test.c src/recomp/enter_whatare_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_whatare_screen.c src/recomp/fn_27A52_test.c

bin/fn_27C6A_test: src/recomp/fn_27C6A_test.c src/recomp/mark_auction_species_removed.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_auction_species_removed.c src/recomp/fn_27C6A_test.c

bin/fn_27D79_test: src/recomp/fn_27D79_test.c src/recomp/draw_centered_text_lines.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_centered_text_lines.c src/recomp/fn_27D79_test.c

bin/fn_27E7E_test: src/recomp/fn_27E7E_test.c src/recomp/auction_bidding_continues.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/auction_bidding_continues.c src/recomp/fn_27E7E_test.c

bin/fn_28025_test: src/recomp/fn_28025_test.c src/recomp/disable_auction_icons.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/disable_auction_icons.c src/recomp/fn_28025_test.c

bin/fn_2994D_test: src/recomp/fn_2994D_test.c src/recomp/read_save_slot_name.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_save_slot_name.c src/recomp/fn_2994D_test.c

bin/fn_2C7E2_test: src/recomp/fn_2C7E2_test.c src/recomp/shift_ledger_entries.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/shift_ledger_entries.c src/recomp/fn_2C7E2_test.c

bin/fn_17AA6_test: src/recomp/fn_17AA6_test.c src/recomp/handle_scroll_view_event.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/handle_scroll_view_event.c src/recomp/fn_17AA6_test.c

bin/fn_18824_test: src/recomp/fn_18824_test.c src/recomp/start_park_screen.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_park_screen.c src/recomp/fn_18824_test.c

bin/fn_07488_test: src/recomp/fn_07488_test.c src/recomp/init_mouse.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_mouse.c src/recomp/fn_07488_test.c

bin/fn_09ACB_test: src/recomp/fn_09ACB_test.c src/recomp/draw_rle_sprite_mode_x.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_rle_sprite_mode_x.c src/recomp/fn_09ACB_test.c

bin/fn_17D62_test: src/recomp/fn_17D62_test.c src/recomp/redraw_dirty_tile.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/redraw_dirty_tile.c src/recomp/fn_17D62_test.c

bin/fn_0FA1E_test: src/recomp/fn_0FA1E_test.c src/recomp/fill_rect_on_page.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fill_rect_on_page.c src/recomp/fn_0FA1E_test.c

bin/fn_0BCB4_test: src/recomp/fn_0BCB4_test.c src/recomp/layout_bottom_icon_bar.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/layout_bottom_icon_bar.c src/recomp/fn_0BCB4_test.c

bin/fn_1127F_test: src/recomp/fn_1127F_test.c src/recomp/wrap_text_lines.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/wrap_text_lines.c src/recomp/fn_1127F_test.c

bin/fn_12D5F_test: src/recomp/fn_12D5F_test.c src/recomp/draw_bevel_panel.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_bevel_panel.c src/recomp/fn_12D5F_test.c

bin/fn_290BC_test: src/recomp/fn_290BC_test.c src/recomp/reset_park_session_state.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_park_session_state.c src/recomp/fn_290BC_test.c

bin/fn_13336_test: src/recomp/fn_13336_test.c src/recomp/show_message_box.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_message_box.c src/recomp/fn_13336_test.c

bin/fn_08FB5_test: src/recomp/fn_08FB5_test.c src/recomp/play_sound_effect.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/play_sound_effect.c src/recomp/fn_08FB5_test.c

bin/fn_10606_test: src/recomp/fn_10606_test.c src/recomp/draw_sprite_clipped.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_sprite_clipped.c src/recomp/fn_10606_test.c

bin/fn_0C4EE_test: src/recomp/fn_0C4EE_test.c src/recomp/draw_centred_image3.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_centred_image3.c src/recomp/fn_0C4EE_test.c

bin/fn_1D0A0_test: src/recomp/fn_1D0A0_test.c src/recomp/save_period_snapshot.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_period_snapshot.c src/recomp/fn_1D0A0_test.c

bin/fn_0AF6F_test: src/recomp/fn_0AF6F_test.c src/recomp/blit_sprite_mode_x.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_sprite_mode_x.c src/recomp/fn_0AF6F_test.c

bin/fn_0A905_test: src/recomp/fn_0A905_test.c src/recomp/draw_rle_sprite_unclipped.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_rle_sprite_unclipped.c src/recomp/fn_0A905_test.c

bin/fn_1EC32_test: src/recomp/fn_1EC32_test.c src/recomp/shift_objects_d_e_by_viewport.c src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/shift_objects_d_e_by_viewport.c src/recomp/fn_1EC32_test.c

bin/fn_09729_test: src/recomp/fn_09729_test.c src/recomp/blit_transparent_to_mode_x.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_transparent_to_mode_x.c src/recomp/fn_09729_test.c


bin/fn_10176_test: src/recomp/fn_10176_test.c src/recomp/copy_wide_rect_to_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_wide_rect_to_screen.c src/recomp/fn_10176_test.c

bin/fn_0AE54_test: src/recomp/fn_0AE54_test.c src/recomp/draw_sheet_cell.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_sheet_cell.c src/recomp/fn_0AE54_test.c

bin/fn_1C1DC_test: src/recomp/fn_1C1DC_test.c src/recomp/redraw_dirty_tile_world.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/redraw_dirty_tile_world.c src/recomp/fn_1C1DC_test.c

bin/fn_1DD42_test: src/recomp/fn_1DD42_test.c src/recomp/tally_table_changes.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/tally_table_changes.c src/recomp/fn_1DD42_test.c

bin/fn_0B198_test: src/recomp/fn_0B198_test.c src/recomp/blit_transparent_to_bitmap_clipped.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blit_transparent_to_bitmap_clipped.c src/recomp/fn_0B198_test.c

bin/fn_130A0_test: src/recomp/fn_130A0_test.c src/recomp/message_box.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/message_box.c src/recomp/fn_130A0_test.c

bin/fn_1CA93_test: src/recomp/fn_1CA93_test.c src/recomp/draw_objects_to_wide_buffer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_objects_to_wide_buffer.c src/recomp/fn_1CA93_test.c

bin/fn_0BDD6_test: src/recomp/fn_0BDD6_test.c src/recomp/draw_park_item.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_park_item.c src/recomp/fn_0BDD6_test.c

bin/fn_0EB32_test: src/recomp/fn_0EB32_test.c src/recomp/show_fatal_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_fatal_error.c src/recomp/fn_0EB32_test.c

bin/fn_0EC68_test: src/recomp/fn_0EC68_test.c src/recomp/draw_library_picture.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_library_picture.c src/recomp/fn_0EC68_test.c

bin/fn_1F47F_test: src/recomp/fn_1F47F_test.c src/recomp/refresh_selection_panel.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/refresh_selection_panel.c src/recomp/fn_1F47F_test.c

bin/fn_236F5_test: src/recomp/fn_236F5_test.c src/recomp/refresh_store_tab.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/refresh_store_tab.c src/recomp/fn_236F5_test.c

bin/fn_18B26_test: src/recomp/fn_18B26_test.c src/recomp/enter_screen_mode_2.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_screen_mode_2.c src/recomp/fn_18B26_test.c

bin/fn_23373_test: src/recomp/fn_23373_test.c src/recomp/enter_snapshot_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_snapshot_screen.c src/recomp/fn_23373_test.c

bin/fn_2745B_test: src/recomp/fn_2745B_test.c src/recomp/scroll_park_view.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/scroll_park_view.c src/recomp/fn_2745B_test.c

bin/fn_26544_test: src/recomp/fn_26544_test.c src/recomp/enter_text_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_text_screen.c src/recomp/fn_26544_test.c

bin/fn_25C25_test: src/recomp/fn_25C25_test.c src/recomp/tick_walkers.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/tick_walkers.c src/recomp/fn_25C25_test.c

bin/fn_1ECE4_test: src/recomp/fn_1ECE4_test.c src/recomp/handle_object_panel_control.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/handle_object_panel_control.c src/recomp/fn_1ECE4_test.c


bin/economy_test: src/recomp/economy_test.c src/recomp/economy.c src/recomp/economy.h src/recomp/cpu.h src/recomp/settings.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/economy.c src/recomp/economy_test.c

bin/tutorial_test: src/recomp/tutorial_test.c src/recomp/tutorial.c src/recomp/tutorial.h src/recomp/cpu.h src/recomp/settings.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/tutorial.c src/recomp/tutorial_test.c

bin/fn_1273E_test: src/recomp/fn_1273E_test.c src/recomp/find_dialog_control_index.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_dialog_control_index.c src/recomp/fn_1273E_test.c

bin/fn_1277C_test: src/recomp/fn_1277C_test.c src/recomp/find_dialog_control.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_dialog_control.c src/recomp/fn_1277C_test.c

bin/fn_127BB_test: src/recomp/fn_127BB_test.c src/recomp/dispatch_dialog_callback.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dispatch_dialog_callback.c src/recomp/fn_127BB_test.c

bin/fn_127EA_test: src/recomp/fn_127EA_test.c src/recomp/dialog_enter_noop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog_enter_noop.c src/recomp/fn_127EA_test.c

bin/fn_13622_test: src/recomp/fn_13622_test.c src/recomp/set_dialog_result.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_dialog_result.c src/recomp/fn_13622_test.c

bin/fn_127F8_test: src/recomp/fn_127F8_test.c src/recomp/set_dialog_pending_control.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_dialog_pending_control.c src/recomp/fn_127F8_test.c

bin/fn_12D38_test: src/recomp/fn_12D38_test.c src/recomp/draw_bevel_panel_page0.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_bevel_panel_page0.c src/recomp/fn_12D38_test.c

bin/fn_1303B_test: src/recomp/fn_1303B_test.c src/recomp/message_box_callback.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/message_box_callback.c src/recomp/fn_1303B_test.c

bin/fn_132F8_test: src/recomp/fn_132F8_test.c src/recomp/show_message_box_callback.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_message_box_callback.c src/recomp/fn_132F8_test.c

bin/fn_135AA_test: src/recomp/fn_135AA_test.c src/recomp/dialog_leave_noop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog_leave_noop.c src/recomp/fn_135AA_test.c

bin/fn_135BA_test: src/recomp/fn_135BA_test.c src/recomp/send_control_message.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/send_control_message.c src/recomp/fn_135BA_test.c

bin/fn_122E6_test: src/recomp/fn_122E6_test.c src/recomp/frame_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/frame_control_handler.c src/recomp/fn_122E6_test.c

bin/fn_1231F_test: src/recomp/fn_1231F_test.c src/recomp/type6_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/type6_control_handler.c src/recomp/fn_1231F_test.c

bin/fn_125DA_test: src/recomp/fn_125DA_test.c src/recomp/text_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/text_control_handler.c src/recomp/fn_125DA_test.c

bin/fn_11493_test: src/recomp/fn_11493_test.c src/recomp/type1_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/type1_control_handler.c src/recomp/fn_11493_test.c

bin/fn_113FA_test: src/recomp/fn_113FA_test.c src/recomp/type0_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/type0_control_handler.c src/recomp/fn_113FA_test.c

bin/fn_123D6_test: src/recomp/fn_123D6_test.c src/recomp/draw_text_control.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_text_control.c src/recomp/fn_123D6_test.c

bin/fn_1280E_test: src/recomp/fn_1280E_test.c src/recomp/dialog_event_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog_event_handler.c src/recomp/fn_1280E_test.c

bin/fn_12E9A_test: src/recomp/fn_12E9A_test.c src/recomp/draw_control_frame.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_control_frame.c src/recomp/fn_12E9A_test.c

bin/fn_11856_test: src/recomp/fn_11856_test.c src/recomp/spinner_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/spinner_control_handler.c src/recomp/fn_11856_test.c

bin/fn_11C1D_test: src/recomp/fn_11C1D_test.c src/recomp/list_control_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/list_control_handler.c src/recomp/fn_11C1D_test.c

bin/fn_1D5B1_test: src/recomp/fn_1D5B1_test.c src/recomp/warn_cart_overspent.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/warn_cart_overspent.c src/recomp/fn_1D5B1_test.c

bin/fn_1D600_test: src/recomp/fn_1D600_test.c src/recomp/confirm_cancel_purchases.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/confirm_cancel_purchases.c src/recomp/fn_1D600_test.c

bin/fn_251CE_test: src/recomp/fn_251CE_test.c src/recomp/refund_vegasaurus_selection.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/refund_vegasaurus_selection.c src/recomp/fn_251CE_test.c

bin/fn_25852_test: src/recomp/fn_25852_test.c src/recomp/bank_credit_offer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/bank_credit_offer.c src/recomp/fn_25852_test.c

bin/fn_2E3ED_test: src/recomp/fn_2E3ED_test.c src/recomp/monthly_loan_payment.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/monthly_loan_payment.c src/recomp/fn_2E3ED_test.c

bin/fn_2BAE7_test: src/recomp/fn_2BAE7_test.c src/recomp/concession_staff_share.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/concession_staff_share.c src/recomp/fn_2BAE7_test.c

bin/fn_1F6A5_test: src/recomp/fn_1F6A5_test.c src/recomp/food_purchase_affordability.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/food_purchase_affordability.c src/recomp/fn_1F6A5_test.c

bin/fn_2366D_test: src/recomp/fn_2366D_test.c src/recomp/refresh_store_ad_flags.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/refresh_store_ad_flags.c src/recomp/fn_2366D_test.c

bin/fn_2597F_test: src/recomp/fn_2597F_test.c src/recomp/draw_bank_figures.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_bank_figures.c src/recomp/fn_2597F_test.c

bin/fn_25B79_test: src/recomp/fn_25B79_test.c src/recomp/setup_bank_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_bank_screen.c src/recomp/fn_25B79_test.c

bin/fn_2E46F_test: src/recomp/fn_2E46F_test.c src/recomp/sell_park_value.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/sell_park_value.c src/recomp/fn_2E46F_test.c

bin/fn_27B6F_test: src/recomp/fn_27B6F_test.c src/recomp/auction_removed_proceeds.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/auction_removed_proceeds.c src/recomp/fn_27B6F_test.c

bin/fn_1ABF4_test: src/recomp/fn_1ABF4_test.c src/recomp/set_act_anim_delay.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_anim_delay.c src/recomp/fn_1ABF4_test.c

bin/fn_1AC18_test: src/recomp/fn_1AC18_test.c src/recomp/set_act_frame.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_frame.c src/recomp/fn_1AC18_test.c

bin/fn_1AC58_test: src/recomp/fn_1AC58_test.c src/recomp/set_act_shape.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_shape.c src/recomp/fn_1AC58_test.c

bin/fn_1AD18_test: src/recomp/fn_1AD18_test.c src/recomp/set_act_frame_count.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_frame_count.c src/recomp/fn_1AD18_test.c

bin/fn_1AD4C_test: src/recomp/fn_1AD4C_test.c src/recomp/set_act_move_delay.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_move_delay.c src/recomp/fn_1AD4C_test.c

bin/fn_1AD70_test: src/recomp/fn_1AD70_test.c src/recomp/set_act_visible.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_visible.c src/recomp/fn_1AD70_test.c

bin/fn_1ADA7_test: src/recomp/fn_1ADA7_test.c src/recomp/set_act_mirror.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_mirror.c src/recomp/fn_1ADA7_test.c

bin/fn_1ADCB_test: src/recomp/fn_1ADCB_test.c src/recomp/set_act_field_ce.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_field_ce.c src/recomp/fn_1ADCB_test.c

bin/fn_1ADEF_test: src/recomp/fn_1ADEF_test.c src/recomp/set_act_velocity_x.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/wide_wings.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_velocity_x.c src/recomp/fn_1ADEF_test.c

bin/fn_1AE13_test: src/recomp/fn_1AE13_test.c src/recomp/set_act_velocity_y.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_velocity_y.c src/recomp/fn_1AE13_test.c


bin/fn_1CB77_test: src/recomp/fn_1CB77_test.c src/recomp/advance_day_night_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/advance_day_night_palette.c src/recomp/fn_1CB77_test.c

bin/fn_1CD27_test: src/recomp/fn_1CD27_test.c src/recomp/update_mall_sound.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_mall_sound.c src/recomp/fn_1CD27_test.c

bin/fn_1D14B_test: src/recomp/fn_1D14B_test.c src/recomp/draw_bottom_cash_caption.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_bottom_cash_caption.c src/recomp/fn_1D14B_test.c

bin/fn_1D746_test: src/recomp/fn_1D746_test.c src/recomp/reset_land_sprites.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_land_sprites.c src/recomp/fn_1D746_test.c

bin/fn_1D8F3_test: src/recomp/fn_1D8F3_test.c src/recomp/step_land_sprite_1.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_land_sprite_1.c src/recomp/fn_1D8F3_test.c

bin/fn_1DAC2_test: src/recomp/fn_1DAC2_test.c src/recomp/step_land_sprite_2.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_land_sprite_2.c src/recomp/fn_1DAC2_test.c

bin/fn_1E440_test: src/recomp/fn_1E440_test.c src/recomp/draw_left_cash_caption.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/screen.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_left_cash_caption.c src/recomp/fn_1E440_test.c

bin/fn_1FF1C_test: src/recomp/fn_1FF1C_test.c src/recomp/update_flyby_sound.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_flyby_sound.c src/recomp/fn_1FF1C_test.c

bin/fn_20ADE_test: src/recomp/fn_20ADE_test.c src/recomp/draw_report_year_button.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_report_year_button.c src/recomp/fn_20ADE_test.c

bin/fn_20C80_test: src/recomp/fn_20C80_test.c src/recomp/compute_month_ledger_totals.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/compute_month_ledger_totals.c src/recomp/fn_20C80_test.c

bin/fn_21E45_test: src/recomp/fn_21E45_test.c src/recomp/sum_year_ledger.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/sum_year_ledger.c src/recomp/fn_21E45_test.c

bin/fn_21EB6_test: src/recomp/fn_21EB6_test.c src/recomp/draw_money_value.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_money_value.c src/recomp/fn_21EB6_test.c

bin/fn_234B8_test: src/recomp/fn_234B8_test.c src/recomp/update_buy_icon_state.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_buy_icon_state.c src/recomp/fn_234B8_test.c

bin/fn_235BF_test: src/recomp/fn_235BF_test.c src/recomp/draw_store_building_counts.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_store_building_counts.c src/recomp/fn_235BF_test.c

bin/fn_23936_test: src/recomp/fn_23936_test.c src/recomp/show_store_tab.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_store_tab.c src/recomp/fn_23936_test.c

bin/fn_24781_test: src/recomp/fn_24781_test.c src/recomp/show_dinomart_refund_icon.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_dinomart_refund_icon.c src/recomp/fn_24781_test.c

bin/fn_267E8_test: src/recomp/fn_267E8_test.c src/recomp/fade_palette_fully.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fade_palette_fully.c src/recomp/fn_267E8_test.c

bin/fn_27B39_test: src/recomp/fn_27B39_test.c src/recomp/set_text_wrap_width.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_text_wrap_width.c src/recomp/fn_27B39_test.c

bin/fn_27C84_test: src/recomp/fn_27C84_test.c src/recomp/wrap_text_into_lines.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/wrap_text_into_lines.c src/recomp/fn_27C84_test.c

bin/fn_27E31_test: src/recomp/fn_27E31_test.c src/recomp/pick_random_bidder_string.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/pick_random_bidder_string.c src/recomp/fn_27E31_test.c

bin/fn_29462_test: src/recomp/fn_29462_test.c src/recomp/is_valid_save_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_valid_save_file.c src/recomp/fn_29462_test.c

bin/fn_294F3_test: src/recomp/fn_294F3_test.c src/recomp/save_name_is_unique.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_name_is_unique.c src/recomp/fn_294F3_test.c

bin/fn_2A6EC_test: src/recomp/fn_2A6EC_test.c src/recomp/save_game_to_slot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_game_to_slot.c src/recomp/fn_2A6EC_test.c

bin/fn_2B038_test: src/recomp/fn_2B038_test.c src/recomp/load_game_from_slot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_game_from_slot.c src/recomp/fn_2B038_test.c
bin/fn_2ED17_test: src/recomp/fn_2ED17_test.c src/recomp/show_network_in_use_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_network_in_use_error.c src/recomp/fn_2ED17_test.c

bin/fn_2EE1A_test: src/recomp/fn_2EE1A_test.c src/recomp/init_memory_manager.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_memory_manager.c src/recomp/fn_2EE1A_test.c

bin/fn_2EEFF_test: src/recomp/fn_2EEFF_test.c src/recomp/shutdown_memory_manager.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/shutdown_memory_manager.c src/recomp/fn_2EEFF_test.c

bin/fn_2F3C6_test: src/recomp/fn_2F3C6_test.c src/recomp/discard_purgeable_blocks.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/discard_purgeable_blocks.c src/recomp/fn_2F3C6_test.c

bin/fn_2F603_test: src/recomp/fn_2F603_test.c src/recomp/get_heap_stats.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_heap_stats.c src/recomp/fn_2F603_test.c

bin/fn_2F6A1_test: src/recomp/fn_2F6A1_test.c src/recomp/resize_handle_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/resize_handle_block.c src/recomp/fn_2F6A1_test.c

bin/fn_2F831_test: src/recomp/fn_2F831_test.c src/recomp/realloc_mem.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/realloc_mem.c src/recomp/fn_2F831_test.c

bin/fn_2F87F_test: src/recomp/fn_2F87F_test.c src/recomp/swap_out_heap_blocks.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/swap_out_heap_blocks.c src/recomp/fn_2F87F_test.c


test: $(TESTS)
	@rm -rf bin/test-ran && mkdir -p bin/test-ran
	@rc=0; for t in $(TESTS); do echo "./$$t"; touch "bin/test-ran/$$(basename $$t)"; if ./$$t; then :; else echo "make test: $$t FAILED"; rc=1; fi; done; \
	ran=$$(find bin/test-ran -type f | wc -l | tr -d " "); listed=$$(echo $(TESTS) | wc -w | tr -d " "); \
	echo "make test: $$ran/$$listed tests ran"; \
	if [ "$$listed" -eq 0 ] || [ "$$ran" -ne "$$listed" ]; then echo "make test: count mismatch: $$ran of $$listed listed tests ran"; rc=1; fi; \
	exit $$rc

# Regenerate docs/ledger.csv and docs/LEDGER.md (see docs/DECOMP_PLAYBOOK.md).
ledger:
	python3 tools/ledger/gen_ledger.py

clean:
	rm -rf bin

bin/fn_25AAD_test: src/recomp/fn_25AAD_test.c src/recomp/init_side_walker.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_side_walker.c src/recomp/fn_25AAD_test.c

bin/fn_2D269_test: src/recomp/fn_2D269_test.c src/recomp/remove_escaped_pen_dinos.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/remove_escaped_pen_dinos.c src/recomp/fn_2D269_test.c

bin/fn_2C1BE_test: src/recomp/fn_2C1BE_test.c src/recomp/concession_stock_decay.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/concession_stock_decay.c src/recomp/fn_2C1BE_test.c

bin/fn_2197A_test: src/recomp/fn_2197A_test.c src/recomp/draw_admission_prices.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_admission_prices.c src/recomp/fn_2197A_test.c

bin/fn_2C621_test: src/recomp/fn_2C621_test.c src/recomp/dino_births.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dino_births.c src/recomp/fn_2C621_test.c

bin/fn_2DB46_test: src/recomp/fn_2DB46_test.c src/recomp/carnivore_eats_neighbour.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/carnivore_eats_neighbour.c src/recomp/fn_2DB46_test.c

bin/fn_27ECA_test: src/recomp/fn_27ECA_test.c src/recomp/auction_bid_step.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/auction_bid_step.c src/recomp/fn_27ECA_test.c

bin/fn_25E11_test: src/recomp/fn_25E11_test.c src/recomp/bank_loan_buttons.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/bank_loan_buttons.c src/recomp/fn_25E11_test.c

bin/fn_2B864_test: src/recomp/fn_2B864_test.c src/recomp/payroll.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/payroll.c src/recomp/fn_2B864_test.c

bin/fn_1834F_test: src/recomp/fn_1834F_test.c src/recomp/top_ten_insert.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/top_ten_insert.c src/recomp/fn_1834F_test.c

bin/fn_184C6_test: src/recomp/fn_184C6_test.c src/recomp/draw_top_ten.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_top_ten.c src/recomp/fn_184C6_test.c

bin/fn_1E5D8_test: src/recomp/fn_1E5D8_test.c src/recomp/draw_staff_tab.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_staff_tab.c src/recomp/fn_1E5D8_test.c

bin/fn_1F1E2_test: src/recomp/fn_1F1E2_test.c src/recomp/draw_staff_payroll.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_staff_payroll.c src/recomp/fn_1F1E2_test.c

bin/fn_13F47_test: src/recomp/fn_13F47_test.c src/recomp/create_dino_instance.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/create_dino_instance.c src/recomp/fn_13F47_test.c

bin/fn_1E948_test: src/recomp/fn_1E948_test.c src/recomp/show_control_help.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_control_help.c src/recomp/fn_1E948_test.c

bin/fn_1E74D_test: src/recomp/fn_1E74D_test.c src/recomp/draw_staff_hire_summary.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_staff_hire_summary.c src/recomp/fn_1E74D_test.c

bin/fn_1EFD9_test: src/recomp/fn_1EFD9_test.c src/recomp/setup_staff_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_staff_screen.c src/recomp/fn_1EFD9_test.c

bin/fn_20345_test: src/recomp/fn_20345_test.c src/recomp/draw_park_status_summary.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_park_status_summary.c src/recomp/fn_20345_test.c

bin/fn_2508C_test: src/recomp/fn_2508C_test.c src/recomp/setup_dinomart_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_dinomart_screen.c src/recomp/fn_2508C_test.c

bin/fn_28FF0_test: src/recomp/fn_28FF0_test.c src/recomp/load_vars_dat.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_vars_dat.c src/recomp/fn_28FF0_test.c

bin/fn_2C335_test: src/recomp/fn_2C335_test.c src/recomp/feed_dinos.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/feed_dinos.c src/recomp/fn_2C335_test.c

bin/fn_2CA76_test: src/recomp/fn_2CA76_test.c src/recomp/daily_random_events.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/daily_random_events.c src/recomp/fn_2CA76_test.c

bin/fn_2CD45_test: src/recomp/fn_2CD45_test.c src/recomp/disaster_events.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/disaster_events.c src/recomp/fn_2CD45_test.c

bin/fn_2D380_test: src/recomp/fn_2D380_test.c src/recomp/check_dino_escapes.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/check_dino_escapes.c src/recomp/fn_2D380_test.c

bin/fn_2D817_test: src/recomp/fn_2D817_test.c src/recomp/end_quarter.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/end_quarter.c src/recomp/fn_2D817_test.c

bin/fn_243AE_test: src/recomp/fn_243AE_test.c src/recomp/blink_store_selection.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/blink_store_selection.c src/recomp/fn_243AE_test.c

bin/fn_28A6E_test: src/recomp/fn_28A6E_test.c src/recomp/setup_auction_hotspots.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_auction_hotspots.c src/recomp/fn_28A6E_test.c

bin/fn_28DF1_test: src/recomp/fn_28DF1_test.c src/recomp/run_auction_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_auction_scene.c src/recomp/fn_28DF1_test.c

bin/fn_1B793_test: src/recomp/fn_1B793_test.c src/recomp/run_mall_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/screen.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_mall_scene.c src/recomp/fn_1B793_test.c

bin/fn_1CE0B_test: src/recomp/fn_1CE0B_test.c src/recomp/animate_mall_object.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_mall_object.c src/recomp/fn_1CE0B_test.c

bin/fn_205B0_test: src/recomp/fn_205B0_test.c src/recomp/update_coin_counter.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_coin_counter.c src/recomp/fn_205B0_test.c
bin/fn_09570_test: src/recomp/fn_09570_test.c src/recomp/draw_mode_x_hline.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_mode_x_hline.c src/recomp/fn_09570_test.c

bin/fn_0F033_test: src/recomp/fn_0F033_test.c src/recomp/load_picture_slot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_picture_slot.c src/recomp/fn_0F033_test.c

bin/fn_0F0C5_test: src/recomp/fn_0F0C5_test.c src/recomp/init_graphics_driver.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_graphics_driver.c src/recomp/fn_0F0C5_test.c

bin/fn_1941C_test: src/recomp/fn_1941C_test.c src/recomp/step_credits_slide.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_credits_slide.c src/recomp/fn_1941C_test.c

bin/fn_26C68_test: src/recomp/fn_26C68_test.c src/recomp/draw_text_lines_panel.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_text_lines_panel.c src/recomp/fn_26C68_test.c

bin/fn_26E05_test: src/recomp/fn_26E05_test.c src/recomp/enter_theories_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_theories_screen.c src/recomp/fn_26E05_test.c

bin/fn_0B73A_test: src/recomp/fn_0B73A_test.c src/recomp/run_view_event_loop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_view_event_loop.c src/recomp/fn_0B73A_test.c

bin/fn_0CCD7_test: src/recomp/fn_0CCD7_test.c src/recomp/check_save_path.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/check_save_path.c src/recomp/fn_0CCD7_test.c

bin/fn_17E58_test: src/recomp/fn_17E58_test.c src/recomp/play_mecc_card.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/play_mecc_card.c src/recomp/fn_17E58_test.c

bin/fn_18E69_test: src/recomp/fn_18E69_test.c src/recomp/title_button_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/title_button_handler.c src/recomp/fn_18E69_test.c

bin/fn_29FEE_test: src/recomp/fn_29FEE_test.c src/recomp/write_save_game.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/write_save_game.c src/recomp/fn_29FEE_test.c

bin/fn_2A79F_test: src/recomp/fn_2A79F_test.c src/recomp/read_save_game.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_save_game.c src/recomp/fn_2A79F_test.c

bin/fn_1D253_test: src/recomp/fn_1D253_test.c src/recomp/draw_land_slot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_land_slot.c src/recomp/fn_1D253_test.c

bin/fn_1DBE5_test: src/recomp/fn_1DBE5_test.c src/recomp/animate_land_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_land_screen.c src/recomp/fn_1DBE5_test.c

bin/fn_1DFF3_test: src/recomp/fn_1DFF3_test.c src/recomp/land_screen_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/land_screen_handler.c src/recomp/fn_1DFF3_test.c

bin/fn_248B2_test: src/recomp/fn_248B2_test.c src/recomp/animate_dinomart_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_dinomart_scene.c src/recomp/fn_248B2_test.c

bin/fn_25216_test: src/recomp/fn_25216_test.c src/recomp/dinomart_screen_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dinomart_screen_handler.c src/recomp/fn_25216_test.c

bin/fn_2873B_test: src/recomp/fn_2873B_test.c src/recomp/setup_auction_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_auction_scene.c src/recomp/fn_2873B_test.c

bin/fn_1F773_test: src/recomp/fn_1F773_test.c src/recomp/food_shop_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/food_shop_handler.c src/recomp/fn_1F773_test.c

bin/fn_2C849_test: src/recomp/fn_2C849_test.c src/recomp/year_end_tax_and_ledger_shift.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/year_end_tax_and_ledger_shift.c src/recomp/fn_2C849_test.c

bin/fn_28063_test: src/recomp/fn_28063_test.c src/recomp/animate_auction_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_auction_scene.c src/recomp/fn_28063_test.c

bin/fn_2B10F_test: src/recomp/fn_2B10F_test.c src/recomp/update_attendance_and_admission.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_attendance_and_admission.c src/recomp/fn_2B10F_test.c

bin/fn_09C8E_test: src/recomp/fn_09C8E_test.c src/recomp/draw_brush_mode_x.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_brush_mode_x.c src/recomp/fn_09C8E_test.c

bin/fn_0D1FE_test: src/recomp/fn_0D1FE_test.c src/recomp/escape_menu.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/escape_menu.c src/recomp/fn_0D1FE_test.c

bin/fn_1446A_test: src/recomp/fn_1446A_test.c src/recomp/update_pen_dinos.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_pen_dinos.c src/recomp/fn_1446A_test.c

bin/fn_17257_test: src/recomp/fn_17257_test.c src/recomp/draw_pens_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_pens_screen.c src/recomp/fn_17257_test.c

bin/fn_1C2A6_test: src/recomp/fn_1C2A6_test.c src/recomp/park_frame.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/park_frame.c src/recomp/fn_1C2A6_test.c

bin/fn_1FCA3_test: src/recomp/fn_1FCA3_test.c src/recomp/setup_critter_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_critter_screen.c src/recomp/fn_1FCA3_test.c

bin/fn_29A05_test: src/recomp/fn_29A05_test.c src/recomp/run_save_load_dialog.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_save_load_dialog.c src/recomp/fn_29A05_test.c

bin/fn_0BB0B_test: src/recomp/fn_0BB0B_test.c src/recomp/reset_object_tables.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_object_tables.c src/recomp/fn_0BB0B_test.c

bin/fn_10FD9_test: src/recomp/fn_10FD9_test.c src/recomp/string_pixel_width.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/string_pixel_width.c src/recomp/fn_10FD9_test.c

bin/fn_1972E_test: src/recomp/fn_1972E_test.c src/recomp/close_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/close_file.c src/recomp/fn_1972E_test.c

bin/fn_2EF2B_test: src/recomp/fn_2EF2B_test.c src/recomp/alloc_handle.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/alloc_handle.c src/recomp/fn_2EF2B_test.c

bin/fn_2F498_test: src/recomp/fn_2F498_test.c src/recomp/lock_handle.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/lock_handle.c src/recomp/fn_2F498_test.c

bin/fn_195ED_test: src/recomp/fn_195ED_test.c src/recomp/get_string.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_string.c src/recomp/fn_195ED_test.c

bin/fn_0F5C8_test: src/recomp/fn_0F5C8_test.c src/recomp/fade_out_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fade_out_palette.c src/recomp/fn_0F5C8_test.c

bin/fn_0BF31_test: src/recomp/fn_0BF31_test.c src/recomp/set_icon_state.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_icon_state.c src/recomp/fn_0BF31_test.c
bin/fn_2BB56_test: src/recomp/fn_2BB56_test.c src/recomp/concession_sales.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/concession_sales.c src/recomp/fn_2BB56_test.c

bin/fn_2220C_test: src/recomp/fn_2220C_test.c src/recomp/office_screen_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/screen.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/office_screen_handler.c src/recomp/fn_2220C_test.c

bin/fn_2DC93_test: src/recomp/fn_2DC93_test.c src/recomp/daily_simulation_step.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/daily_simulation_step.c src/recomp/fn_2DC93_test.c

bin/fn_22A6D_test: src/recomp/fn_22A6D_test.c src/recomp/office_report_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/screen.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/office_report_handler.c src/recomp/fn_22A6D_test.c

bin/fn_23B05_test: src/recomp/fn_23B05_test.c src/recomp/store_screen_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/screen.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/store_screen_handler.c src/recomp/fn_23B05_test.c

bin/fn_1101A_test: src/recomp/fn_1101A_test.c src/recomp/draw_string.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_string.c src/recomp/fn_1101A_test.c

bin/fn_19767_test: src/recomp/fn_19767_test.c src/recomp/read_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_file.c src/recomp/fn_19767_test.c

bin/fn_10F17_test: src/recomp/fn_10F17_test.c src/recomp/select_font.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/select_font.c src/recomp/fn_10F17_test.c

bin/fn_196CF_test: src/recomp/fn_196CF_test.c src/recomp/open_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/open_file.c src/recomp/fn_196CF_test.c

bin/fn_0BACC_test: src/recomp/fn_0BACC_test.c src/recomp/find_object_by_id.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_object_by_id.c src/recomp/fn_0BACC_test.c

bin/fn_0F4FE_test: src/recomp/fn_0F4FE_test.c src/recomp/fatal_exit.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fatal_exit.c src/recomp/fn_0F4FE_test.c

bin/fn_0C392_test: src/recomp/fn_0C392_test.c src/recomp/draw_shape_and_mark_dirty.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_shape_and_mark_dirty.c src/recomp/fn_0C392_test.c

bin/fn_0C2EF_test: src/recomp/fn_0C2EF_test.c src/recomp/mark_all_dirty_tiles.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_all_dirty_tiles.c src/recomp/fn_0C2EF_test.c
bin/fn_0C33E_test: src/recomp/fn_0C33E_test.c src/recomp/mark_dirty_rect_both.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_dirty_rect_both.c src/recomp/fn_0C33E_test.c

bin/fn_2F28C_test: src/recomp/fn_2F28C_test.c src/recomp/free_handle.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/free_handle.c src/recomp/fn_2F28C_test.c

bin/fn_15723_test: src/recomp/fn_15723_test.c src/recomp/set_actor_sprite_size.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_actor_sprite_size.c src/recomp/fn_15723_test.c

bin/fn_0B977_test: src/recomp/fn_0B977_test.c src/recomp/add_hotspot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_hotspot.c src/recomp/fn_0B977_test.c

bin/fn_0E659_test: src/recomp/fn_0E659_test.c src/recomp/release_view_levels.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/release_view_levels.c src/recomp/fn_0E659_test.c

bin/fn_2F5A7_test: src/recomp/fn_2F5A7_test.c src/recomp/unlock_handle.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/unlock_handle.c src/recomp/fn_2F5A7_test.c

bin/fn_0BA53_test: src/recomp/fn_0BA53_test.c src/recomp/update_hotspot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_hotspot.c src/recomp/fn_0BA53_test.c

bin/fn_0C2C3_test: src/recomp/fn_0C2C3_test.c src/recomp/clear_dirty_map.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_dirty_map.c src/recomp/fn_0C2C3_test.c

bin/fn_10F4A_test: src/recomp/fn_10F4A_test.c src/recomp/font_height.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/font_height.c src/recomp/fn_10F4A_test.c

bin/fn_170D0_test: src/recomp/fn_170D0_test.c src/recomp/set_dino_pen_field8.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_dino_pen_field8.c src/recomp/fn_170D0_test.c

bin/fn_2EFE1_test: src/recomp/fn_2EFE1_test.c src/recomp/alloc_mem.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/alloc_mem.c src/recomp/fn_2EFE1_test.c

bin/fn_0DC3F_test: src/recomp/fn_0DC3F_test.c src/recomp/push_font.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/push_font.c src/recomp/fn_0DC3F_test.c

bin/fn_0DC76_test: src/recomp/fn_0DC76_test.c src/recomp/pop_font.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/pop_font.c src/recomp/fn_0DC76_test.c

bin/fn_0C596_test: src/recomp/fn_0C596_test.c src/recomp/mark_state_changed.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_state_changed.c src/recomp/fn_0C596_test.c

bin/fn_1D591_test: src/recomp/fn_1D591_test.c src/recomp/draw_all_land_slots.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_all_land_slots.c src/recomp/fn_1D591_test.c

bin/fn_2F40B_test: src/recomp/fn_2F40B_test.c src/recomp/free_heap_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/free_heap_block.c src/recomp/fn_2F40B_test.c
bin/fn_2F48A_test: src/recomp/fn_2F48A_test.c src/recomp/clear_block_header.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_block_header.c src/recomp/fn_2F48A_test.c

bin/fn_09054_test: src/recomp/fn_09054_test.c src/recomp/sound_effect_playing.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/sound_effect_playing.c src/recomp/fn_09054_test.c

bin/fn_2EDA3_test: src/recomp/fn_2EDA3_test.c src/recomp/press_any_key_and_exit.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/press_any_key_and_exit.c src/recomp/fn_2EDA3_test.c

bin/fn_2F9C0_test: src/recomp/fn_2F9C0_test.c src/recomp/find_free_table_slot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_free_table_slot.c src/recomp/fn_2F9C0_test.c

bin/fn_101F0_test: src/recomp/fn_101F0_test.c src/recomp/set_palette_range.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_palette_range.c src/recomp/fn_101F0_test.c

bin/fn_0DBF1_test: src/recomp/fn_0DBF1_test.c src/recomp/select_view_level.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/select_view_level.c src/recomp/fn_0DBF1_test.c

bin/fn_17E0D_test: src/recomp/fn_17E0D_test.c src/recomp/article_for_noun.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/article_for_noun.c src/recomp/fn_17E0D_test.c

bin/fn_0CC2C_test: src/recomp/fn_0CC2C_test.c src/recomp/exit_with_farewell.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/exit_with_farewell.c src/recomp/fn_0CC2C_test.c

bin/fn_275D2_test: src/recomp/fn_275D2_test.c src/recomp/show_picture_page.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_picture_page.c src/recomp/fn_275D2_test.c

bin/fn_21D62_test: src/recomp/fn_21D62_test.c src/recomp/format_money.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/format_money.c src/recomp/fn_21D62_test.c

bin/fn_141ED_test: src/recomp/fn_141ED_test.c src/recomp/clear_draw_list.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_draw_list.c src/recomp/fn_141ED_test.c

bin/fn_1D11F_test: src/recomp/fn_1D11F_test.c src/recomp/draw_right_cash_caption.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_right_cash_caption.c src/recomp/fn_1D11F_test.c

bin/fn_0D75A_test: src/recomp/fn_0D75A_test.c src/recomp/get_windows_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_windows_mode.c src/recomp/fn_0D75A_test.c

bin/fn_19801_test: src/recomp/fn_19801_test.c src/recomp/seek_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/seek_file.c src/recomp/fn_19801_test.c

bin/fn_0F7A8_test: src/recomp/fn_0F7A8_test.c src/recomp/fill_bitmap_rect.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fill_bitmap_rect.c src/recomp/fn_0F7A8_test.c

bin/fn_2F9E2_test: src/recomp/fn_2F9E2_test.c src/recomp/copy_huge_words.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_huge_words.c src/recomp/fn_2F9E2_test.c
bin/fn_2F30B_test: src/recomp/fn_2F30B_test.c src/recomp/free_mem.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/free_mem.c src/recomp/fn_2F30B_test.c

bin/fn_27925_test: src/recomp/fn_27925_test.c src/recomp/draw_types_page.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_types_page.c src/recomp/fn_27925_test.c

bin/fn_19878_test: src/recomp/fn_19878_test.c src/recomp/reset_object_record.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_object_record.c src/recomp/fn_19878_test.c

bin/fn_26707_test: src/recomp/fn_26707_test.c src/recomp/step_palette_toward.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_palette_toward.c src/recomp/fn_26707_test.c

bin/fn_0C1E1_test: src/recomp/fn_0C1E1_test.c src/recomp/invalidate_window_scrolls.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/invalidate_window_scrolls.c src/recomp/fn_0C1E1_test.c

bin/fn_0B4CC_test: src/recomp/fn_0B4CC_test.c src/recomp/ctrl_key_down.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/ctrl_key_down.c src/recomp/fn_0B4CC_test.c

bin/fn_1C27D_test: src/recomp/fn_1C27D_test.c src/recomp/reset_click_state.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_click_state.c src/recomp/fn_1C27D_test.c

bin/fn_0C5AC_test: src/recomp/fn_0C5AC_test.c src/recomp/unmark_state_changed.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/unmark_state_changed.c src/recomp/fn_0C5AC_test.c

bin/fn_0EEDB_test: src/recomp/fn_0EEDB_test.c src/recomp/rotate_palette_ranges.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/rotate_palette_ranges.c src/recomp/fn_0EEDB_test.c

bin/fn_10F5E_test: src/recomp/fn_10F5E_test.c src/recomp/m_char_pixel_width.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/m_char_pixel_width.c src/recomp/fn_10F5E_test.c

bin/fn_09035_test: src/recomp/fn_09035_test.c src/recomp/wait_sound_effect_done.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/wait_sound_effect_done.c src/recomp/fn_09035_test.c

bin/fn_0C5DF_test: src/recomp/fn_0C5DF_test.c src/recomp/check_timer_expired.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/check_timer_expired.c src/recomp/fn_0C5DF_test.c

bin/fn_10FFA_test: src/recomp/fn_10FFA_test.c src/recomp/char_pixel_width.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/char_pixel_width.c src/recomp/fn_10FFA_test.c

bin/fn_138F1_test: src/recomp/fn_138F1_test.c src/recomp/read_key_extended.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_key_extended.c src/recomp/fn_138F1_test.c

bin/fn_2F984_test: src/recomp/fn_2F984_test.c src/recomp/init_block_table.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_block_table.c src/recomp/fn_2F984_test.c

bin/fn_2FB1A_test: src/recomp/fn_2FB1A_test.c src/recomp/map_ems_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/map_ems_block.c src/recomp/fn_2FB1A_test.c
bin/fn_30100_test: src/recomp/fn_30100_test.c src/recomp/store_extmem_block_addr.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/store_extmem_block_addr.c src/recomp/fn_30100_test.c

bin/fn_14CAB_test: src/recomp/fn_14CAB_test.c src/recomp/commit_actor_location.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/commit_actor_location.c src/recomp/fn_14CAB_test.c

bin/fn_2FC6C_test: src/recomp/fn_2FC6C_test.c src/recomp/seek_swap_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/seek_swap_block.c src/recomp/fn_2FC6C_test.c

bin/fn_142D0_test: src/recomp/fn_142D0_test.c src/recomp/remove_park_actor.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/remove_park_actor.c src/recomp/fn_142D0_test.c

bin/fn_1A4A6_test: src/recomp/fn_1A4A6_test.c src/recomp/set_item_records_byte.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_item_records_byte.c src/recomp/fn_1A4A6_test.c

bin/fn_262B0_test: src/recomp/fn_262B0_test.c src/recomp/redraw_picture_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/redraw_picture_block.c src/recomp/fn_262B0_test.c

bin/fn_1B51C_test: src/recomp/fn_1B51C_test.c src/recomp/detect_tandy_bios.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/detect_tandy_bios.c src/recomp/fn_1B51C_test.c

bin/fn_2EA04_test: src/recomp/fn_2EA04_test.c src/recomp/default_drive_is_remote.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/default_drive_is_remote.c src/recomp/fn_2EA04_test.c

bin/fn_0D885_test: src/recomp/fn_0D885_test.c src/recomp/load_view_level.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_view_level.c src/recomp/fn_0D885_test.c

bin/fn_0B354_test: src/recomp/fn_0B354_test.c src/recomp/set_month_widget.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_month_widget.c src/recomp/fn_0B354_test.c

bin/fn_10942_test: src/recomp/fn_10942_test.c src/recomp/draw_line.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_line.c src/recomp/fn_10942_test.c

bin/fn_19962_test: src/recomp/fn_19962_test.c src/recomp/animate_level_actors.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_level_actors.c src/recomp/fn_19962_test.c

bin/fn_2F0CD_test: src/recomp/fn_2F0CD_test.c src/recomp/compact_heap.c src/recomp/copy_huge_words.c src/recomp/free_heap_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/compact_heap.c src/recomp/copy_huge_words.c src/recomp/free_heap_block.c src/recomp/fn_2F0CD_test.c

bin/fn_09DC7_test: src/recomp/fn_09DC7_test.c src/recomp/draw_mode_x_run.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_mode_x_run.c src/recomp/fn_09DC7_test.c

bin/fn_0B4E7_test: src/recomp/fn_0B4E7_test.c src/recomp/handle_ctrl_hotkeys.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/handle_ctrl_hotkeys.c src/recomp/fn_0B4E7_test.c

bin/fn_0E359_test: src/recomp/fn_0E359_test.c src/recomp/load_sprite_control.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_sprite_control.c src/recomp/fn_0E359_test.c

bin/fn_1A39A_test: src/recomp/fn_1A39A_test.c src/recomp/step_level_object_scripts.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_level_object_scripts.c src/recomp/fn_1A39A_test.c

bin/fn_1A4EA_test: src/recomp/fn_1A4EA_test.c src/recomp/step_object_script.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_object_script.c src/recomp/fn_1A4EA_test.c

bin/fn_2C75E_test: src/recomp/fn_2C75E_test.c src/recomp/remove_pen_dino.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/remove_pen_dino.c src/recomp/fn_2C75E_test.c

bin/fn_2E927_test: src/recomp/fn_2E927_test.c src/recomp/write_network_use_stamp.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/write_network_use_stamp.c src/recomp/fn_2E927_test.c

bin/fn_2EA5D_test: src/recomp/fn_2EA5D_test.c src/recomp/check_network_use_stamp.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/check_network_use_stamp.c src/recomp/fn_2EA5D_test.c

bin/fn_2F33A_test: src/recomp/fn_2F33A_test.c src/recomp/alloc_heap_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/alloc_heap_block.c src/recomp/fn_2F33A_test.c

bin/fn_090E4_test: src/recomp/fn_090E4_test.c src/recomp/set_video_mode_for_driver.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_video_mode_for_driver.c src/recomp/fn_090E4_test.c

bin/fn_0B37E_test: src/recomp/fn_0B37E_test.c src/recomp/draw_month_widget.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_month_widget.c src/recomp/fn_0B37E_test.c
bin/fn_0F6A4_test: src/recomp/fn_0F6A4_test.c src/recomp/fade_in_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fade_in_palette.c src/recomp/fn_0F6A4_test.c

bin/fn_10F77_test: src/recomp/fn_10F77_test.c src/recomp/chars_pixel_width.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/chars_pixel_width.c src/recomp/fn_10F77_test.c

bin/fn_1426B_test: src/recomp/fn_1426B_test.c src/recomp/add_draw_list_entry.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_draw_list_entry.c src/recomp/fn_1426B_test.c

bin/fn_14CFC_test: src/recomp/fn_14CFC_test.c src/recomp/update_park_actor.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_park_actor.c src/recomp/fn_14CFC_test.c

bin/fn_1518F_test: src/recomp/fn_1518F_test.c src/recomp/spawn_park_actor.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/spawn_park_actor.c src/recomp/fn_1518F_test.c

bin/fn_176EC_test: src/recomp/fn_176EC_test.c src/recomp/mark_table_records_for_id.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_table_records_for_id.c src/recomp/fn_176EC_test.c

bin/fn_180AF_test: src/recomp/fn_180AF_test.c src/recomp/play_manley_card.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/play_manley_card.c src/recomp/fn_180AF_test.c

bin/fn_19D34_test: src/recomp/fn_19D34_test.c src/recomp/step_act_objects.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_act_objects.c src/recomp/fn_19D34_test.c

bin/fn_0B5A0_test: src/recomp/fn_0B5A0_test.c src/recomp/play_demo_record.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/play_demo_record.c src/recomp/fn_0B5A0_test.c

bin/fn_0B666_test: src/recomp/fn_0B666_test.c src/recomp/play_view_music.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/play_view_music.c src/recomp/fn_0B666_test.c

bin/fn_0BB29_test: src/recomp/fn_0BB29_test.c src/recomp/find_hotspot_at.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_hotspot_at.c src/recomp/fn_0BB29_test.c

bin/fn_0BBB0_test: src/recomp/fn_0BBB0_test.c src/recomp/find_park_item_index.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_park_item_index.c src/recomp/fn_0BBB0_test.c

bin/fn_0C029_test: src/recomp/fn_0C029_test.c src/recomp/scroll_bottom_icon_bar.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/scroll_bottom_icon_bar.c src/recomp/fn_0C029_test.c

bin/fn_0C5D0_test: src/recomp/fn_0C5D0_test.c src/recomp/get_state_changed.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_state_changed.c src/recomp/fn_0C5D0_test.c

bin/fn_0C6A6_test: src/recomp/fn_0C6A6_test.c src/recomp/game_startup.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/game_startup.c src/recomp/fn_0C6A6_test.c

bin/fn_0CC83_test: src/recomp/fn_0CC83_test.c src/recomp/get_path_buffer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_path_buffer.c src/recomp/fn_0CC83_test.c

bin/fn_0CF75_test: src/recomp/fn_0CF75_test.c src/recomp/read_be16.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_be16.c src/recomp/fn_0CF75_test.c

bin/fn_0D689_test: src/recomp/fn_0D689_test.c src/recomp/is_win30_real_or_std_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_win30_real_or_std_mode.c src/recomp/fn_0D689_test.c

bin/fn_0D6C3_test: src/recomp/fn_0D6C3_test.c src/recomp/is_windows_enhanced_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_windows_enhanced_mode.c src/recomp/fn_0D6C3_test.c

bin/fn_0D6FD_test: src/recomp/fn_0D6FD_test.c src/recomp/is_dos_task_switcher.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_dos_task_switcher.c src/recomp/fn_0D6FD_test.c

bin/fn_0D794_test: src/recomp/fn_0D794_test.c src/recomp/get_win30_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_win30_mode.c src/recomp/fn_0D794_test.c

bin/fn_0D825_test: src/recomp/fn_0D825_test.c src/recomp/is_running_under_windows.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_running_under_windows.c src/recomp/fn_0D825_test.c

bin/fn_0E281_test: src/recomp/fn_0E281_test.c src/recomp/load_sprite_from_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_sprite_from_file.c src/recomp/fn_0E281_test.c

bin/fn_0EA3E_test: src/recomp/fn_0EA3E_test.c src/recomp/unpack_rle_bytes.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/unpack_rle_bytes.c src/recomp/fn_0EA3E_test.c

bin/fn_0EC2D_test: src/recomp/fn_0EC2D_test.c src/recomp/load_source_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_source_palette.c src/recomp/fn_0EC2D_test.c

bin/fn_1092C_test: src/recomp/fn_1092C_test.c src/recomp/set_rect_fill_rows.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_rect_fill_rows.c src/recomp/fn_1092C_test.c

bin/fn_13916_test: src/recomp/fn_13916_test.c src/recomp/wait_key_blink_cursor.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/wait_key_blink_cursor.c src/recomp/fn_13916_test.c

bin/fn_13F21_test: src/recomp/fn_13F21_test.c src/recomp/clear_dino_slots.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_dino_slots.c src/recomp/fn_13F21_test.c

bin/fn_15437_test: src/recomp/fn_15437_test.c src/recomp/step_park_actor.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_park_actor.c src/recomp/fn_15437_test.c

bin/fn_15ABA_test: src/recomp/fn_15ABA_test.c src/recomp/step_dino_ai_4bd0.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4bd0.c src/recomp/fn_15ABA_test.c

bin/fn_16527_test: src/recomp/fn_16527_test.c src/recomp/step_dino_ai_5008.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_5008.c src/recomp/fn_16527_test.c

bin/fn_17198_test: src/recomp/fn_17198_test.c src/recomp/release_pen_sprite.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/release_pen_sprite.c src/recomp/fn_17198_test.c

bin/fn_17874_test: src/recomp/fn_17874_test.c src/recomp/load_pen_dino_sprites.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_pen_dino_sprites.c src/recomp/fn_17874_test.c

bin/fn_181AB_test: src/recomp/fn_181AB_test.c src/recomp/save_top_ten.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_top_ten.c src/recomp/fn_181AB_test.c

bin/fn_18662_test: src/recomp/fn_18662_test.c src/recomp/cycle_rainbow_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/cycle_rainbow_palette.c src/recomp/fn_18662_test.c

bin/fn_197AD_test: src/recomp/fn_197AD_test.c src/recomp/write_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/write_file.c src/recomp/fn_197AD_test.c

bin/fn_197E0_test: src/recomp/fn_197E0_test.c src/recomp/get_file_length.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_file_length.c src/recomp/fn_197E0_test.c

bin/fn_1A566_test: src/recomp/fn_1A566_test.c src/recomp/is_script_action_cmd.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_script_action_cmd.c src/recomp/fn_1A566_test.c

bin/fn_1A5DA_test: src/recomp/fn_1A5DA_test.c src/recomp/is_script_cond_cmd.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/is_script_cond_cmd.c src/recomp/fn_1A5DA_test.c

bin/fn_1A965_test: src/recomp/fn_1A965_test.c src/recomp/set_script_flag.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_script_flag.c src/recomp/fn_1A965_test.c

bin/fn_1A986_test: src/recomp/fn_1A986_test.c src/recomp/add_act_flag.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_act_flag.c src/recomp/fn_1A986_test.c

bin/fn_1A9A7_test: src/recomp/fn_1A9A7_test.c src/recomp/clear_act_flag.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_act_flag.c src/recomp/fn_1A9A7_test.c

bin/fn_1A9E4_test: src/recomp/fn_1A9E4_test.c src/recomp/set_act_wait_timer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_wait_timer.c src/recomp/fn_1A9E4_test.c

bin/fn_1AA17_test: src/recomp/fn_1AA17_test.c src/recomp/set_act_custom_anim.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_custom_anim.c src/recomp/fn_1AA17_test.c

bin/fn_1AAAE_test: src/recomp/fn_1AAAE_test.c src/recomp/set_act_anim_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_anim_mode.c src/recomp/fn_1AAAE_test.c

bin/fn_1AB88_test: src/recomp/fn_1AB88_test.c src/recomp/set_act_object_x.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/wide_wings.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_object_x.c src/recomp/fn_1AB88_test.c

bin/fn_1ABAC_test: src/recomp/fn_1ABAC_test.c src/recomp/set_act_object_y.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_object_y.c src/recomp/fn_1ABAC_test.c

bin/fn_1ABD0_test: src/recomp/fn_1ABD0_test.c src/recomp/set_act_object_priority.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_object_priority.c src/recomp/fn_1ABD0_test.c

bin/fn_1AE37_test: src/recomp/fn_1AE37_test.c src/recomp/set_act_target_x.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_target_x.c src/recomp/fn_1AE37_test.c

bin/fn_1AE5B_test: src/recomp/fn_1AE5B_test.c src/recomp/set_act_target_y.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_target_y.c src/recomp/fn_1AE5B_test.c

bin/fn_1AE7F_test: src/recomp/fn_1AE7F_test.c src/recomp/set_act_wait_condition.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h src/recomp/wide_wings.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_wait_condition.c src/recomp/fn_1AE7F_test.c

bin/fn_1AEC5_test: src/recomp/fn_1AEC5_test.c src/recomp/set_act_object_id.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_act_object_id.c src/recomp/fn_1AEC5_test.c

bin/fn_1AEE6_test: src/recomp/fn_1AEE6_test.c src/recomp/eval_act_script_condition.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/eval_act_script_condition.c src/recomp/fn_1AEE6_test.c

bin/fn_1B55B_test: src/recomp/fn_1B55B_test.c src/recomp/detect_video_adapter.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/detect_video_adapter.c src/recomp/fn_1B55B_test.c

bin/fn_1B677_test: src/recomp/fn_1B677_test.c src/recomp/show_next_ticker_message.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_next_ticker_message.c src/recomp/fn_1B677_test.c

bin/fn_1C161_test: src/recomp/fn_1C161_test.c src/recomp/tick_script_flag_timer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/tick_script_flag_timer.c src/recomp/fn_1C161_test.c

bin/fn_2E634_test: src/recomp/fn_2E634_test.c src/recomp/init_swap_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_swap_file.c src/recomp/fn_2E634_test.c

bin/fn_2E79A_test: src/recomp/fn_2E79A_test.c src/recomp/verify_product_license.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/verify_product_license.c src/recomp/fn_2E79A_test.c

bin/fn_2E89F_test: src/recomp/fn_2E89F_test.c src/recomp/acquire_network_use_stamp.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/acquire_network_use_stamp.c src/recomp/fn_2E89F_test.c

bin/fn_2EB23_test: src/recomp/fn_2EB23_test.c src/recomp/read_product_pf.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/read_product_pf.c src/recomp/fn_2EB23_test.c

bin/fn_2EBB5_test: src/recomp/fn_2EBB5_test.c src/recomp/write_product_pf.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/write_product_pf.c src/recomp/fn_2EBB5_test.c

bin/fn_2EC25_test: src/recomp/fn_2EC25_test.c src/recomp/show_disk_damaged_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_disk_damaged_error.c src/recomp/fn_2EC25_test.c

bin/fn_2EC83_test: src/recomp/fn_2EC83_test.c src/recomp/show_bad_duplication_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_bad_duplication_error.c src/recomp/fn_2EC83_test.c

bin/fn_2ECCD_test: src/recomp/fn_2ECCD_test.c src/recomp/show_demo_expired_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_demo_expired_error.c src/recomp/fn_2ECCD_test.c

bin/fn_24D83_test: src/recomp/fn_24D83_test.c src/recomp/tick_clear_message_panel.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/tick_clear_message_panel.c src/recomp/fn_24D83_test.c

bin/fn_2BA4A_test: src/recomp/fn_2BA4A_test.c src/recomp/allocate_concession_staff.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/allocate_concession_staff.c src/recomp/fn_2BA4A_test.c

bin/fn_2CA18_test: src/recomp/fn_2CA18_test.c src/recomp/quarter_end_blocked_in_view.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/quarter_end_blocked_in_view.c src/recomp/fn_2CA18_test.c

bin/fn_2CD14_test: src/recomp/fn_2CD14_test.c src/recomp/redraw_current_park_view.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/redraw_current_park_view.c src/recomp/fn_2CD14_test.c

bin/fn_090C9_test: src/recomp/fn_090C9_test.c src/recomp/init_video_mode.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_video_mode.c src/recomp/fn_090C9_test.c

bin/fn_0912E_test: src/recomp/fn_0912E_test.c src/recomp/decompress_rle_or_copy.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/decompress_rle_or_copy.c src/recomp/fn_0912E_test.c

bin/fn_0937C_test: src/recomp/fn_0937C_test.c src/recomp/copy_window_rect_to_buf.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_window_rect_to_buf.c src/recomp/fn_0937C_test.c

bin/fn_093D2_test: src/recomp/fn_093D2_test.c src/recomp/copy_buf_to_window_rect.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_buf_to_window_rect.c src/recomp/fn_093D2_test.c

bin/fn_09501_test: src/recomp/fn_09501_test.c src/recomp/set_mode_x_display_start.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_mode_x_display_start.c src/recomp/fn_09501_test.c

bin/fn_0A561_test: src/recomp/fn_0A561_test.c src/recomp/clear_linear_window_rows.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_linear_window_rows.c src/recomp/fn_0A561_test.c

bin/fn_0AA8F_test: src/recomp/fn_0AA8F_test.c src/recomp/copy_linear_window_rect.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_linear_window_rect.c src/recomp/fn_0AA8F_test.c

bin/fn_0AB68_test: src/recomp/fn_0AB68_test.c src/recomp/copy_window_rect_nowrap.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_window_rect_nowrap.c src/recomp/fn_0AB68_test.c

bin/fn_0ABE8_test: src/recomp/fn_0ABE8_test.c src/recomp/init_linear_window.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_linear_window.c src/recomp/fn_0ABE8_test.c

bin/fn_0AC38_test: src/recomp/fn_0AC38_test.c src/recomp/copy_linear_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_linear_block.c src/recomp/fn_0AC38_test.c

bin/fn_0ACC7_test: src/recomp/fn_0ACC7_test.c src/recomp/copy_far_bytes.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/copy_far_bytes.c src/recomp/fn_0ACC7_test.c

bin/fn_0B2D4_test: src/recomp/fn_0B2D4_test.c src/recomp/init_view_entry.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_view_entry.c src/recomp/fn_0B2D4_test.c

bin/fn_0B332_test: src/recomp/fn_0B332_test.c src/recomp/noop_far_return.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/noop_far_return.c src/recomp/fn_0B332_test.c

bin/fn_0B342_test: src/recomp/fn_0B342_test.c src/recomp/start_month_widget_animation.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_month_widget_animation.c src/recomp/fn_0B342_test.c

bin/fn_0B40A_test: src/recomp/fn_0B40A_test.c src/recomp/animate_view_flyby.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_view_flyby.c src/recomp/fn_0B40A_test.c

bin/fn_0B6CD_test: src/recomp/fn_0B6CD_test.c src/recomp/redraw_view_page.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/redraw_view_page.c src/recomp/fn_0B6CD_test.c

bin/fn_0B9EE_test: src/recomp/fn_0B9EE_test.c src/recomp/remove_hotspot_by_id.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/remove_hotspot_by_id.c src/recomp/fn_0B9EE_test.c

bin/fn_0BBF0_test: src/recomp/fn_0BBF0_test.c src/recomp/add_bottom_bar_icon.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_bottom_bar_icon.c src/recomp/fn_0BBF0_test.c

bin/fn_0BEB6_test: src/recomp/fn_0BEB6_test.c src/recomp/get_icon_state.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_icon_state.c src/recomp/fn_0BEB6_test.c

bin/fn_0BEEA_test: src/recomp/fn_0BEEA_test.c src/recomp/enable_dragged_icons.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enable_dragged_icons.c src/recomp/fn_0BEEA_test.c

bin/fn_0C0D9_test: src/recomp/fn_0C0D9_test.c src/recomp/save_screen_tables.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/save_screen_tables.c src/recomp/fn_0C0D9_test.c

bin/fn_0C15D_test: src/recomp/fn_0C15D_test.c src/recomp/restore_screen_tables.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/restore_screen_tables.c src/recomp/fn_0C15D_test.c

bin/fn_0C3F6_test: src/recomp/fn_0C3F6_test.c src/recomp/mark_dirty_rect_other_map.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mark_dirty_rect_other_map.c src/recomp/fn_0C3F6_test.c

bin/fn_0C607_test: src/recomp/fn_0C607_test.c src/recomp/set_timer_deadline.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_timer_deadline.c src/recomp/fn_0C607_test.c

bin/fn_0C631_test: src/recomp/fn_0C631_test.c src/recomp/get_timer_deadline.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_timer_deadline.c src/recomp/fn_0C631_test.c

bin/fn_0C662_test: src/recomp/fn_0C662_test.c src/recomp/poll_skip_or_timeout.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/poll_skip_or_timeout.c src/recomp/fn_0C662_test.c

bin/fn_0CF9D_test: src/recomp/fn_0CF9D_test.c src/recomp/write_be16.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/write_be16.c src/recomp/fn_0CF9D_test.c

bin/fn_0D847_test: src/recomp/fn_0D847_test.c src/recomp/get_dos_version.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/get_dos_version.c src/recomp/fn_0D847_test.c

bin/fn_0DC9E_test: src/recomp/fn_0DC9E_test.c src/recomp/reload_view_level.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reload_view_level.c src/recomp/fn_0DC9E_test.c

bin/fn_0DD23_test: src/recomp/fn_0DD23_test.c src/recomp/load_level_entries.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_level_entries.c src/recomp/fn_0DD23_test.c

bin/fn_0E1D5_test: src/recomp/fn_0E1D5_test.c src/recomp/create_object_from_entry.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/create_object_from_entry.c src/recomp/fn_0E1D5_test.c

bin/fn_0ACEC_test: src/recomp/fn_0ACEC_test.c src/recomp/load_palette_retrace.c src/recomp/clean_ops.h src/recomp/x86ops.h src/recomp/test/harness.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_palette_retrace.c src/recomp/fn_0ACEC_test.c
bin/fn_0FC7D_test: src/recomp/fn_0FC7D_test.c src/recomp/clear_page_rows.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_page_rows.c src/recomp/fn_0FC7D_test.c

bin/fn_0FEF3_test: src/recomp/fn_0FEF3_test.c src/recomp/replace_sprite_colour.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/replace_sprite_colour.c src/recomp/fn_0FEF3_test.c

bin/fn_0FF69_test: src/recomp/fn_0FF69_test.c src/recomp/clip_blit_rect.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clip_blit_rect.c src/recomp/fn_0FF69_test.c

bin/fn_10032_test: src/recomp/fn_10032_test.c src/recomp/set_clip_rect.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_clip_rect.c src/recomp/fn_10032_test.c

bin/fn_10903_test: src/recomp/fn_10903_test.c src/recomp/plot_pixel.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/plot_pixel.c src/recomp/fn_10903_test.c

bin/fn_10D19_test: src/recomp/fn_10D19_test.c src/recomp/set_font_colour.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/set_font_colour.c src/recomp/fn_10D19_test.c

bin/fn_10DBC_test: src/recomp/fn_10DBC_test.c src/recomp/render_text_buffer.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/render_text_buffer.c src/recomp/fn_10DBC_test.c

bin/fn_10EEB_test: src/recomp/fn_10EEB_test.c src/recomp/unlock_font_handles.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/unlock_font_handles.c src/recomp/fn_10EEB_test.c

bin/fn_12F32_test: src/recomp/fn_12F32_test.c src/recomp/draw_dialog_frame.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_dialog_frame.c src/recomp/fn_12F32_test.c

bin/fn_13780_test: src/recomp/fn_13780_test.c src/recomp/dim_dialog_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dim_dialog_palette.c src/recomp/fn_13780_test.c

bin/fn_13898_test: src/recomp/fn_13898_test.c src/recomp/restore_dialog_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/restore_dialog_palette.c src/recomp/fn_13898_test.c

bin/fn_13C59_test: src/recomp/fn_13C59_test.c src/recomp/advance_pen_field_a.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/advance_pen_field_a.c src/recomp/fn_13C59_test.c

bin/fn_13CA7_test: src/recomp/fn_13CA7_test.c src/recomp/build_pen_ground_tables.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/build_pen_ground_tables.c src/recomp/fn_13CA7_test.c

bin/fn_13E1C_test: src/recomp/fn_13E1C_test.c src/recomp/free_pen_ground_tables.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/free_pen_ground_tables.c src/recomp/fn_13E1C_test.c

bin/fn_13E5D_test: src/recomp/fn_13E5D_test.c src/recomp/place_dino_hotspot.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/place_dino_hotspot.c src/recomp/fn_13E5D_test.c

bin/fn_140D1_test: src/recomp/fn_140D1_test.c src/recomp/draw_pen_overlays.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_pen_overlays.c src/recomp/fn_140D1_test.c

bin/fn_14177_test: src/recomp/fn_14177_test.c src/recomp/animate_pen_records.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/animate_pen_records.c src/recomp/fn_14177_test.c

bin/fn_13638_test: src/recomp/fn_13638_test.c src/recomp/dialog_park_loop.c src/recomp/clean_ops.h src/recomp/dgroup.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/dialog_park_loop.c src/recomp/fn_13638_test.c

bin/fn_1863E_test: src/recomp/fn_1863E_test.c src/recomp/title_intro_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/title_intro_click_handler.c src/recomp/fn_1863E_test.c

bin/fn_1898A_test: src/recomp/fn_1898A_test.c src/recomp/screen_mode_2_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/screen_mode_2_click_handler.c src/recomp/fn_1898A_test.c

bin/fn_18C63_test: src/recomp/fn_18C63_test.c src/recomp/park_view_intro_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/park_view_intro_click_handler.c src/recomp/fn_18C63_test.c

bin/fn_19158_test: src/recomp/fn_19158_test.c src/recomp/step_title_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_title_screen.c src/recomp/fn_19158_test.c

bin/fn_19224_test: src/recomp/fn_19224_test.c src/recomp/start_title_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_title_screen.c src/recomp/fn_19224_test.c

bin/fn_193A8_test: src/recomp/fn_193A8_test.c src/recomp/enter_credits_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_credits_screen.c src/recomp/fn_193A8_test.c

bin/fn_193CE_test: src/recomp/fn_193CE_test.c src/recomp/credits_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/credits_click_handler.c src/recomp/fn_193CE_test.c

bin/fn_193F2_test: src/recomp/fn_193F2_test.c src/recomp/fade_credits_palette.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/fade_credits_palette.c src/recomp/fn_193F2_test.c

bin/fn_19509_test: src/recomp/fn_19509_test.c src/recomp/run_exit_sequence.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Wno-invalid-noreturn -Isrc/recomp -o $@ src/recomp/run_exit_sequence.c src/recomp/fn_19509_test.c

bin/fn_19840_test: src/recomp/fn_19840_test.c src/recomp/reset_all_object_records.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reset_all_object_records.c src/recomp/fn_19840_test.c

bin/fn_1A649_test: src/recomp/fn_1A649_test.c src/recomp/run_object_script_command.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/run_object_script_command.c src/recomp/fn_1A649_test.c
bin/fn_14211_test: src/recomp/fn_14211_test.c src/recomp/draw_draw_list.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_draw_list.c src/recomp/fn_14211_test.c

bin/fn_14326_test: src/recomp/fn_14326_test.c src/recomp/update_actor_slots.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_actor_slots.c src/recomp/fn_14326_test.c

bin/fn_14AB3_test: src/recomp/fn_14AB3_test.c src/recomp/plan_actor_path.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/plan_actor_path.c src/recomp/fn_14AB3_test.c

bin/fn_1555C_test: src/recomp/fn_1555C_test.c src/recomp/init_park_actors.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_park_actors.c src/recomp/fn_1555C_test.c

bin/fn_15615_test: src/recomp/fn_15615_test.c src/recomp/update_park_actor_sprites.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_park_actor_sprites.c src/recomp/fn_15615_test.c

bin/fn_15764_test: src/recomp/fn_15764_test.c src/recomp/step_dino_ai_4a3a.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4a3a.c src/recomp/fn_15764_test.c

bin/fn_1590A_test: src/recomp/fn_1590A_test.c src/recomp/step_dino_ai_4ab2.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4ab2.c src/recomp/fn_1590A_test.c

bin/fn_15BE6_test: src/recomp/fn_15BE6_test.c src/recomp/step_dino_ai_4ca2.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4ca2.c src/recomp/fn_15BE6_test.c

bin/fn_15CBF_test: src/recomp/fn_15CBF_test.c src/recomp/step_dino_ai_4cde.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4cde.c src/recomp/fn_15CBF_test.c

bin/fn_15E16_test: src/recomp/fn_15E16_test.c src/recomp/step_dino_ai_4d56.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4d56.c src/recomp/fn_15E16_test.c

bin/fn_15F9E_test: src/recomp/fn_15F9E_test.c src/recomp/step_dino_ai_4e0a.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4e0a.c src/recomp/fn_15F9E_test.c

bin/fn_160F9_test: src/recomp/fn_160F9_test.c src/recomp/step_dino_ai_4ea0.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4ea0.c src/recomp/fn_160F9_test.c

bin/fn_161C8_test: src/recomp/fn_161C8_test.c src/recomp/step_dino_ai_4edc.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4edc.c src/recomp/fn_161C8_test.c

bin/fn_163B8_test: src/recomp/fn_163B8_test.c src/recomp/step_dino_ai_4f72.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_4f72.c src/recomp/fn_163B8_test.c

bin/fn_16692_test: src/recomp/fn_16692_test.c src/recomp/step_dino_ai_5062.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_5062.c src/recomp/fn_16692_test.c

bin/fn_16897_test: src/recomp/fn_16897_test.c src/recomp/step_dino_ai_5116.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_5116.c src/recomp/fn_16897_test.c

bin/fn_169B3_test: src/recomp/fn_169B3_test.c src/recomp/step_dino_ai_51e8.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_51e8.c src/recomp/fn_169B3_test.c

bin/fn_16A9A_test: src/recomp/fn_16A9A_test.c src/recomp/step_dino_ai_529c.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_529c.c src/recomp/fn_16A9A_test.c

bin/fn_16B49_test: src/recomp/fn_16B49_test.c src/recomp/step_dino_ai_52ba.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_dino_ai_52ba.c src/recomp/fn_16B49_test.c

bin/fn_17118_test: src/recomp/fn_17118_test.c src/recomp/load_pens_picture.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_pens_picture.c src/recomp/fn_17118_test.c

bin/fn_17167_test: src/recomp/fn_17167_test.c src/recomp/randomize_pen_frame_offsets.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/randomize_pen_frame_offsets.c src/recomp/fn_17167_test.c

bin/fn_17751_test: src/recomp/fn_17751_test.c src/recomp/clear_pen_record_marks.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_pen_record_marks.c src/recomp/fn_17751_test.c

bin/fn_20319_test: src/recomp/fn_20319_test.c src/recomp/draw_cash_caption.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_cash_caption.c src/recomp/fn_20319_test.c

bin/fn_2078E_test: src/recomp/fn_2078E_test.c src/recomp/picture_view_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picture_view_click_handler.c src/recomp/fn_2078E_test.c

bin/fn_20817_test: src/recomp/fn_20817_test.c src/recomp/enter_picture_view_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_picture_view_screen.c src/recomp/fn_20817_test.c

bin/fn_20BF0_test: src/recomp/fn_20BF0_test.c src/recomp/draw_report_year_buttons.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_report_year_buttons.c src/recomp/fn_20BF0_test.c

bin/fn_20E28_test: src/recomp/fn_20E28_test.c src/recomp/draw_triple_line.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_triple_line.c src/recomp/fn_20E28_test.c

bin/fn_21A8F_test: src/recomp/fn_21A8F_test.c src/recomp/draw_quarterly_admission_columns.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_quarterly_admission_columns.c src/recomp/fn_21A8F_test.c

bin/fn_21CAC_test: src/recomp/fn_21CAC_test.c src/recomp/draw_pen_selection_marker.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_pen_selection_marker.c src/recomp/fn_21CAC_test.c

bin/fn_228FB_test: src/recomp/fn_228FB_test.c src/recomp/enter_office_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_office_screen.c src/recomp/fn_228FB_test.c

bin/fn_22964_test: src/recomp/fn_22964_test.c src/recomp/office_help_key_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/office_help_key_handler.c src/recomp/fn_22964_test.c

bin/fn_229E8_test: src/recomp/fn_229E8_test.c src/recomp/office_screen_draw_hook.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/office_screen_draw_hook.c src/recomp/fn_229E8_test.c

bin/fn_22A4B_test: src/recomp/fn_22A4B_test.c src/recomp/plural_suffix.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/plural_suffix.c src/recomp/fn_22A4B_test.c

bin/fn_1B1C4_test: src/recomp/fn_1B1C4_test.c src/recomp/mirror_object_frame_rows.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/mirror_object_frame_rows.c src/recomp/fn_1B1C4_test.c

bin/fn_1B2AC_test: src/recomp/fn_1B2AC_test.c src/recomp/decode_object_script_command.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/decode_object_script_command.c src/recomp/fn_1B2AC_test.c

bin/fn_1B5D1_test: src/recomp/fn_1B5D1_test.c src/recomp/show_key_help_message.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_key_help_message.c src/recomp/fn_1B5D1_test.c

bin/fn_1D1A4_test: src/recomp/fn_1D1A4_test.c src/recomp/draw_land_slot_border.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_land_slot_border.c src/recomp/fn_1D1A4_test.c

bin/fn_1D656_test: src/recomp/fn_1D656_test.c src/recomp/show_land_screen_help.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_land_screen_help.c src/recomp/fn_1D656_test.c

bin/fn_1D786_test: src/recomp/fn_1D786_test.c src/recomp/step_land_sprite_0.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/step_land_sprite_0.c src/recomp/fn_1D786_test.c

bin/fn_1E556_test: src/recomp/fn_1E556_test.c src/recomp/load_panel_object_view.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_panel_object_view.c src/recomp/fn_1E556_test.c

bin/fn_1E6DB_test: src/recomp/fn_1E6DB_test.c src/recomp/update_staff_hire_icons.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_staff_hire_icons.c src/recomp/fn_1E6DB_test.c

bin/fn_23514_test: src/recomp/fn_23514_test.c src/recomp/store_help_key_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/store_help_key_handler.c src/recomp/fn_23514_test.c

bin/fn_23AAE_test: src/recomp/fn_23AAE_test.c src/recomp/enter_store_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_store_screen.c src/recomp/fn_23AAE_test.c

bin/fn_24532_test: src/recomp/fn_24532_test.c src/recomp/setup_store_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/setup_store_screen.c src/recomp/fn_24532_test.c

bin/fn_24626_test: src/recomp/fn_24626_test.c src/recomp/reload_blueprint_picture.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/reload_blueprint_picture.c src/recomp/fn_24626_test.c

bin/fn_247FA_test: src/recomp/fn_247FA_test.c src/recomp/draw_dinomart_species_picture.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_dinomart_species_picture.c src/recomp/fn_247FA_test.c

bin/fn_24896_test: src/recomp/fn_24896_test.c src/recomp/position_dinocity_banner.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/position_dinocity_banner.c src/recomp/fn_24896_test.c

bin/fn_25019_test: src/recomp/fn_25019_test.c src/recomp/species_has_pen_space.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/species_has_pen_space.c src/recomp/fn_25019_test.c

bin/fn_258BB_test: src/recomp/fn_258BB_test.c src/recomp/draw_centered_money_box.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_centered_money_box.c src/recomp/fn_258BB_test.c

bin/fn_26197_test: src/recomp/fn_26197_test.c src/recomp/enter_picture_text_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/enter_picture_text_screen.c src/recomp/fn_26197_test.c

bin/fn_261C0_test: src/recomp/fn_261C0_test.c src/recomp/picture_screen_click_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picture_screen_click_handler.c src/recomp/fn_261C0_test.c

bin/fn_26290_test: src/recomp/fn_26290_test.c src/recomp/picture_text_draw_hook_noop.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picture_text_draw_hook_noop.c src/recomp/fn_26290_test.c

bin/fn_262A0_test: src/recomp/fn_262A0_test.c src/recomp/unreferenced_noop_hook.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/unreferenced_noop_hook.c src/recomp/fn_262A0_test.c

bin/fn_26319_test: src/recomp/fn_26319_test.c src/recomp/picture_text_help_key_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/picture_text_help_key_handler.c src/recomp/fn_26319_test.c
bin/fn_2D2FC_test: src/recomp/fn_2D2FC_test.c src/recomp/format_count_or_article.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/format_count_or_article.c src/recomp/fn_2D2FC_test.c

bin/fn_2D34A_test: src/recomp/fn_2D34A_test.c src/recomp/plural_suffix_for_name.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/plural_suffix_for_name.c src/recomp/fn_2D34A_test.c

bin/fn_2D760_test: src/recomp/fn_2D760_test.c src/recomp/clear_species_pool.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/clear_species_pool.c src/recomp/fn_2D760_test.c

bin/fn_2D772_test: src/recomp/fn_2D772_test.c src/recomp/add_species_to_pool.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/add_species_to_pool.c src/recomp/fn_2D772_test.c

bin/fn_2D79A_test: src/recomp/fn_2D79A_test.c src/recomp/take_random_species_from_pool.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/take_random_species_from_pool.c src/recomp/fn_2D79A_test.c

bin/fn_2D808_test: src/recomp/fn_2D808_test.c src/recomp/species_pool_count.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/species_pool_count.c src/recomp/fn_2D808_test.c

bin/fn_2E598_test: src/recomp/fn_2E598_test.c src/recomp/end_park_session.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/end_park_session.c src/recomp/fn_2E598_test.c

bin/fn_2E5C1_test: src/recomp/fn_2E5C1_test.c src/recomp/show_memory_error.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_memory_error.c src/recomp/fn_2E5C1_test.c

bin/fn_2F041_test: src/recomp/fn_2F041_test.c src/recomp/find_heap_paragraphs.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/find_heap_paragraphs.c src/recomp/fn_2F041_test.c

bin/fn_2F0C3_test: src/recomp/fn_2F0C3_test.c src/recomp/compact_heap_far.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/compact_heap_far.c src/recomp/fn_2F0C3_test.c

bin/fn_2F55B_test: src/recomp/fn_2F55B_test.c src/recomp/lock_resident_handle.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/lock_resident_handle.c src/recomp/fn_2F55B_test.c

bin/fn_2F576_test: src/recomp/fn_2F576_test.c src/recomp/handle_block_size.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/handle_block_size.c src/recomp/fn_2F576_test.c

# INT 21h/3Dh access mode: links the game objects except boot.o (which has main).
bin/dos_open_mode_test: src/recomp/dos_open_mode_test.c $(filter-out bin/boot.o,$(OBJ))
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -D_DEFAULT_SOURCE -Isrc/recomp -Isrc -o $@ src/recomp/dos_open_mode_test.c $(filter-out bin/boot.o,$(OBJ)) $(LDFLAGS)

bin/species_dispatch_test: src/recomp/species_dispatch_test.c
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -o $@ src/recomp/species_dispatch_test.c
bin/fn_2FB3E_test: src/recomp/fn_2FB3E_test.c src/recomp/probe_ems_driver.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/probe_ems_driver.c src/recomp/fn_2FB3E_test.c

bin/fn_2FB80_test: src/recomp/fn_2FB80_test.c src/recomp/init_swap_file_loader.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/init_swap_file_loader.c src/recomp/fn_2FB80_test.c

bin/fn_2FB90_test: src/recomp/fn_2FB90_test.c src/recomp/close_swap_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/close_swap_file.c src/recomp/fn_2FB90_test.c

bin/fn_2FB9B_test: src/recomp/fn_2FB9B_test.c src/recomp/store_block_in_swap_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/store_block_in_swap_file.c src/recomp/fn_2FB9B_test.c

bin/fn_2FC0D_test: src/recomp/fn_2FC0D_test.c src/recomp/load_block_from_swap_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_block_from_swap_file.c src/recomp/fn_2FC0D_test.c

bin/fn_2FC9C_test: src/recomp/fn_2FC9C_test.c src/recomp/open_swap_file.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/open_swap_file.c src/recomp/fn_2FC9C_test.c

bin/fn_2FCAB_test: src/recomp/fn_2FCAB_test.c src/recomp/misaligned_init_xms_loader.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/misaligned_init_xms_loader.c src/recomp/fn_2FCAB_test.c

bin/fn_2FCF9_test: src/recomp/fn_2FCF9_test.c src/recomp/free_xms_block.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/free_xms_block.c src/recomp/fn_2FCF9_test.c

bin/fn_2FD04_test: src/recomp/fn_2FD04_test.c src/recomp/store_block_in_xms.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/store_block_in_xms.c src/recomp/fn_2FD04_test.c

bin/fn_2FDAF_test: src/recomp/fn_2FDAF_test.c src/recomp/load_block_from_xms.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/load_block_from_xms.c src/recomp/fn_2FDAF_test.c

bin/fn_2FE4B_test: src/recomp/fn_2FE4B_test.c src/recomp/probe_xms_driver.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/probe_xms_driver.c src/recomp/fn_2FE4B_test.c

bin/fn_2FE69_test: src/recomp/fn_2FE69_test.c src/recomp/misaligned_init_extmem_loader.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/misaligned_init_extmem_loader.c src/recomp/fn_2FE69_test.c

bin/fn_1F5FF_test: src/recomp/fn_1F5FF_test.c src/recomp/food_shop_help_key_handler.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/food_shop_help_key_handler.c src/recomp/fn_1F5FF_test.c

bin/fn_1FB8B_test: src/recomp/fn_1FB8B_test.c src/recomp/draw_food_stock_counts.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/draw_food_stock_counts.c src/recomp/fn_1FB8B_test.c

bin/fn_1FE28_test: src/recomp/fn_1FE28_test.c src/recomp/place_flyby_critter.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/place_flyby_critter.c src/recomp/fn_1FE28_test.c

bin/fn_201E8_test: src/recomp/fn_201E8_test.c src/recomp/start_food_shop_screen.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/start_food_shop_screen.c src/recomp/fn_201E8_test.c

bin/fn_202CA_test: src/recomp/fn_202CA_test.c src/recomp/show_buy_screen_help.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/show_buy_screen_help.c src/recomp/fn_202CA_test.c

bin/fn_1BDA2_test: src/recomp/fn_1BDA2_test.c src/recomp/update_mall_scene.c src/recomp/clean_ops.h src/recomp/test/harness.h src/recomp/test/callee_stub.h src/recomp/cpu.h src/recomp/gen/recomp_all.h
	mkdir -p bin
	$(CC) -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o $@ src/recomp/update_mall_scene.c src/recomp/fn_1BDA2_test.c
