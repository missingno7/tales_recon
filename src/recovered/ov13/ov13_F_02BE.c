/* Declarations already used by canonical sources: candidate views, not provenance.
   Reuse them unless a hypothesis needs a different view (then that is the controlled change). */
extern int investment_chart_is_shown; /* 1x; w2 */
extern long screen_rast_port; /* 13x; w4 */
extern long archive_image_bitmap; /* 15x; w4 */
extern long active_screen_bitmap; /* 16x; w4 */
extern char *palette_fade_target; /* 3x; w4 */
extern long arc_file; /* 5x; w4 */
struct UiState;
extern struct UiState office_scrooge_head_sprite;
extern int office_vault_door_sprite; /* 2x */
extern int office_vault_wheel_sprite; /* 2x */
extern int office_vault_bolt_sprite; /* 2x */
extern int office_scrooge_arm_sprite; /* 1x; w2 */
extern int office_scrooge_arm_sprite_y; /* 1x; w2 */
extern char office_scrooge_arm_sprite_frame; /* 1x; w1 */
extern int request_disk(); /* 10x */
extern int arc_read_index(); /* 4x */
extern int LoadIT(); /* 5x; alt long () x2 */
extern int switch_display_buffer(); /* 13x */
extern int fade_palette_to_target(); /* 3x */
extern int fade_palette_to_black(); /* 4x */
extern int draw_masked_sprite(); /* 20x; alt void () x2 */
extern int draw_text(); /* 9x */
extern int free_bitmap_planes(); /* 6x */
extern int clear_input_direction_and_fire_state(); /* 4x */
extern int poll_controller_and_keyboard_input(); /* 4x; alt char () x1 */
extern int load_scene_sample_set(); /* 3x */
extern int free_scene_sample_set(); /* 5x */
extern int play_sound(); /* 19x */
extern int Delay(); /* 8x */
extern int BltBitMap(); /* 16x */
extern int SetRast(); /* 5x */
extern int initialize_office_menu_scene(); /* 1x */
/* invest_office_palette: no canonical view */
/* audio_channel_0_stream: no canonical view; w4 */
/* unread_scene_flag: no canonical view; w1 */
/* office_control_center_map_sprite: inside G_h01_A6B0+22 (struct Record [36]); w2 */
/* office_control_center_map_sprite_y: inside G_h01_A6B0+24 (struct Record [36]); w2 */
/* office_control_center_map_sprite_bitmap_bytes_per_row: inside G_h01_A6B0+30 (struct Record [36]); w2 */
/* office_control_center_map_sprite_bitmap_rows: inside G_h01_A6B0+32 (struct Record [36]); w2 */
/* office_control_center_map_sprite_planes: inside G_h01_A6B0+38 (struct Record [36]) */
/* office_control_center_console_sprite: inside G_h01_A6B0+76 (struct Record [36]); w2 */
/* office_control_center_console_sprite_y: inside G_h01_A6B0+78 (struct Record [36]); w2 */
/* office_control_center_console_sprite_bitmap_bytes_per_row: inside G_h01_A6B0+84 (struct Record [36]); w2 */
/* office_control_center_console_sprite_bitmap_rows: inside G_h01_A6B0+86 (struct Record [36]); w2 */
/* office_control_center_console_sprite_planes: inside G_h01_A6B0+92 (struct Record [36]) */
/* office_investment_chart_sprite: inside G_h01_A6B0+130 (struct Record [36]); w2 */
/* office_investment_chart_sprite_y: inside G_h01_A6B0+132 (struct Record [36]); w2 */
/* office_investment_chart_sprite_bitmap_bytes_per_row: inside G_h01_A6B0+138 (struct Record [36]); w2 */
/* office_investment_chart_sprite_bitmap_rows: inside G_h01_A6B0+140 (struct Record [36]); w2 */
/* office_investment_chart_sprite_planes: inside G_h01_A6B0+146 (struct Record [36]) */
/* free_office_menu_sprite_planes: no canonical view */
/* animate_office_to_money_bin: no canonical view */


extern long audio_channel_0_stream;
extern char invest_office_palette;
extern char unread_scene_flag;
extern int office_control_center_map_sprite;
extern int office_control_center_map_sprite_y;
extern int office_control_center_map_sprite_bitmap_bytes_per_row;
extern int office_control_center_map_sprite_bitmap_rows;
extern char office_control_center_map_sprite_planes;
extern int office_control_center_console_sprite;
extern int office_control_center_console_sprite_y;
extern int office_control_center_console_sprite_bitmap_bytes_per_row;
extern int office_control_center_console_sprite_bitmap_rows;
extern char office_control_center_console_sprite_planes;
extern int office_investment_chart_sprite;
extern int office_investment_chart_sprite_y;
extern int office_investment_chart_sprite_bitmap_bytes_per_row;
extern int office_investment_chart_sprite_bitmap_rows;
extern char office_investment_chart_sprite_planes;
extern int free_office_menu_sprite_planes();
extern int animate_office_to_money_bin();

recovered()
{
    int choice, result, done, i;
    unsigned char input;

    done = 0;
    play_sound(0x21);
    while (audio_channel_0_stream != 0)
        ;
    SetRast(screen_rast_port, 0L);
    play_sound(0);
    initialize_office_menu_scene(0, 0, 1);
    free_scene_sample_set();
    request_disk(1);
    load_scene_sample_set(1);
    request_disk(1);
    arc_read_index(arc_file);
    fade_palette_to_black();
    play_sound(6);
    switch_display_buffer();
    palette_fade_target = &invest_office_palette;
    fade_palette_to_target(&invest_office_palette);
    unread_scene_flag = 0;
    result = 0x23;
    for (;;) {
        if (done)
            break;
        input = 0;
        choice = 0;
        for (;;) {
            if (input & 0x80)
                goto state_dispatch;
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
                    0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
        draw_masked_sprite(&office_scrooge_head_sprite);
        draw_masked_sprite(&office_vault_door_sprite);
        draw_masked_sprite(&office_vault_wheel_sprite);
        draw_masked_sprite(&office_vault_bolt_sprite);
        draw_masked_sprite(&office_scrooge_arm_sprite);
        input = poll_controller_and_keyboard_input();
        switch (input & 0x3f) {
                    case 1:
                        draw_text(0x76, 0x0b, "MONEY BIN", 0, 0);
                        draw_text(0x78, 0x0a, "MONEY BIN", 1, 0);
                        choice = 2;
                        switch_display_buffer();
                        break;
                    case 3:
                        draw_text(0xc6, 0x21, "CONTROL CENTER", 0, 0);
                        draw_text(0xc8, 0x20, "CONTROL CENTER", 1, 0);
                        choice = 1;
                        switch_display_buffer();
                        break;
                    case 7:
                        draw_text(0x0c, 0x21, "INVESTMENTS", 0, 0);
                        draw_text(0x0e, 0x20, "INVESTMENTS", 1, 0);
                        choice = 3;
                        switch_display_buffer();
                        break;
                    default:
                        choice = 0;
                        switch_display_buffer();
                        break;
                    }            Delay(1L);
        }
    state_dispatch:
        switch (choice) {
                case 1:
                    request_disk(1);
                    LoadIT(0x11, &office_control_center_map_sprite);
                    LoadIT(0x12, &office_control_center_console_sprite);
                    play_sound(0);
                    initialize_office_menu_scene(0, 0, 0);
                    office_control_center_map_sprite = 0x108;
                    office_control_center_map_sprite_y = 0;
                    draw_masked_sprite(&office_control_center_map_sprite);
                    office_control_center_console_sprite = 0xd0;
                    office_control_center_console_sprite_y = 0;
                    draw_masked_sprite(&office_control_center_console_sprite);
                    draw_masked_sprite(&office_scrooge_head_sprite);
                    switch_display_buffer();
                    free_bitmap_planes(&office_control_center_console_sprite_planes, office_control_center_console_sprite_bitmap_bytes_per_row, office_control_center_console_sprite_bitmap_rows);
                    free_bitmap_planes(&office_control_center_map_sprite_planes, office_control_center_map_sprite_bitmap_bytes_per_row, office_control_center_map_sprite_bitmap_rows);
                    free_office_menu_sprite_planes();
                    play_sound(5);
                    result = 0x28;
                    done = 1;
                    break;
                case 2:
                    play_sound(0);
                    animate_office_to_money_bin();
                    free_office_menu_sprite_planes();
                    result = 0x26;
                    done = 1;
                    break;
                case 3:
                    request_disk(1);
                    LoadIT(0x13, &office_investment_chart_sprite);
                    play_sound(0);
                    initialize_office_menu_scene(0, 0, 0);
                    office_scrooge_arm_sprite = 0x21;
                    office_scrooge_arm_sprite_y = 0x30;
                    office_scrooge_arm_sprite_frame = 0;
                    office_investment_chart_sprite = 9;
                    office_investment_chart_sprite_y = 0x10;
                    draw_masked_sprite(&office_investment_chart_sprite);
                    draw_masked_sprite(&office_scrooge_arm_sprite);
                    switch_display_buffer();
                    draw_masked_sprite(&office_scrooge_arm_sprite);
                    draw_masked_sprite(&office_investment_chart_sprite);
                    play_sound(3);
                    investment_chart_is_shown = 1;
                    i = 0;
                    do {
                        initialize_office_menu_scene(0, 0, 0);
                        draw_masked_sprite(&office_investment_chart_sprite);
                        office_scrooge_arm_sprite_frame = i;
                        draw_masked_sprite(&office_scrooge_arm_sprite);
                        switch_display_buffer();
                        Delay(10L);
                        ++i;
                    } while (i <= 3);
                    initialize_office_menu_scene(0, 0, 0);
                    draw_masked_sprite(&office_investment_chart_sprite);
                    office_scrooge_arm_sprite_frame = 3;
                    draw_masked_sprite(&office_scrooge_arm_sprite);
                    switch_display_buffer();
                    Delay(10L);
                    switch_display_buffer();
                    investment_chart_is_shown = 0;
                    free_bitmap_planes(&office_investment_chart_sprite_planes, office_investment_chart_sprite_bitmap_bytes_per_row, office_investment_chart_sprite_bitmap_rows);
                    free_office_menu_sprite_planes();
                    result = 0x27;
                    done = 1;
                    break;
                }
    }

    clear_input_direction_and_fire_state();
    unread_scene_flag = 1;
    return result;
}