extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern int office_scrooge_head_sprite;
extern int office_scrooge_head_sprite_bitmap_rows;
extern int opening_large_balloon_sprite;
extern int opening_small_balloon_sprite;
extern int opening_glomgold_body_sprite;
extern int opening_glomgold_body_sprite_bitmap_rows;
extern int opening_glomgold_talking_head_sprite;
extern int opening_glomgold_talking_head_sprite_bitmap_rows;
extern int opening_glomgold_head_sprite;
extern int opening_glomgold_head_sprite_bitmap_rows;
extern int opening_glomgold_arm_sprite;
extern int opening_glomgold_arm_sprite_bitmap_rows;
extern int opening_glomgold_hand_sprite;
extern int opening_glomgold_hand_sprite_bitmap_rows;
extern char input_fire_action_pending;
extern int opening_glomgold_sprite;
extern int opening_glomgold_sprite_bitmap_bytes_per_row;
extern int opening_glomgold_sprite_planes;
extern char opening_glomgold_sprite_frame;
extern int office_scrooge_head_sprite_bitmap_bytes_per_row;
extern char office_scrooge_head_sprite_planes;
extern char office_scrooge_head_sprite_frame;
extern int opening_glomgold_body_sprite_bitmap_bytes_per_row;
extern char opening_glomgold_body_sprite_planes;
extern int opening_glomgold_head_sprite_bitmap_bytes_per_row;
extern char opening_glomgold_head_sprite_planes;
extern int opening_glomgold_talking_head_sprite_bitmap_bytes_per_row;
extern char opening_glomgold_talking_head_sprite_planes;
extern int opening_glomgold_arm_sprite_bitmap_bytes_per_row;
extern char opening_glomgold_arm_sprite_planes;
extern int opening_glomgold_hand_sprite_bitmap_bytes_per_row;
extern char opening_glomgold_hand_sprite_planes;
extern int invest_office_palette;
extern int office_vault_door_sprite;
extern int opening_glomgold_sprite_y;
extern int opening_glomgold_sprite_frame_bytes_per_row;
extern int office_scrooge_head_sprite_y;
extern int office_scrooge_head_sprite_frame_bytes_per_row;
extern int G_h01_50F2;
extern int G_h01_50F8;
extern int opening_glomgold_sprite_bitmap_rows;
extern int G_h01_50BC;
extern int G_h01_50C2;
extern int opening_glomgold_body_sprite_y;
extern int opening_glomgold_body_sprite_frame_bytes_per_row;
extern int G_h01_5236;
extern int G_h01_523C;
extern int opening_glomgold_head_sprite_y;
extern int opening_glomgold_head_sprite_frame_bytes_per_row;
extern int G_h01_52A2;
extern int G_h01_52A8;
extern int opening_glomgold_talking_head_sprite_y;
extern int G_h01_526C;
extern int G_h01_52D8;
extern int G_h01_530E;
extern int G_h01_5272;
extern int opening_glomgold_arm_sprite_y;
extern int G_h01_52DE;
extern int opening_glomgold_hand_sprite_y;
extern int opening_glomgold_hand_sprite_frame_bytes_per_row;
extern int G_h01_5314;

extern int request_disk();
extern int Delay();
extern int LoadIT();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int fade_palette_to_black();
extern int draw_masked_sprite();
extern int free_bitmap_planes();
extern int poll_controller_and_keyboard_input();
extern int play_sound();
extern int BltBitMap();
extern int load_opening_animation_assets();
extern int show_opening_speech_left();
extern int show_opening_speech_right();
extern int free_opening_animation_sprites();

recovered()
{
    int state;
    int index;
    char coordinates[10];
    coordinates[0] = -57;
    coordinates[1] = 29;
    coordinates[2] = -23;
    coordinates[3] = 25;
    coordinates[4] = 36;
    coordinates[5] = 30;
    coordinates[6] = 49;
    coordinates[7] = 29;
    coordinates[8] = 99;
    coordinates[9] = 29;

    load_opening_animation_assets();
    request_disk(1);
    LoadIT(8, &office_scrooge_head_sprite);
    poll_controller_and_keyboard_input();
    office_scrooge_head_sprite = 0xd8;
    office_scrooge_head_sprite_y = 0x20;
    office_scrooge_head_sprite_frame = 0;
    draw_masked_sprite(&office_scrooge_head_sprite);
    fade_palette_to_black();
    poll_controller_and_keyboard_input();
    switch_display_buffer();

    palette_fade_target = (char *)&invest_office_palette;
    fade_palette_to_target((char *)&invest_office_palette);
    BltBitMap(
        archive_image_bitmap, 0L, 0L,
        active_screen_bitmap, 0L, 0L,
        0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
    draw_masked_sprite(&office_scrooge_head_sprite);
    switch_display_buffer();

    LoadIT(9, &opening_glomgold_sprite);
    LoadIT(11, &opening_glomgold_body_sprite);
    LoadIT(12, &opening_glomgold_head_sprite);
    LoadIT(13, &opening_glomgold_talking_head_sprite);
    LoadIT(14, &opening_glomgold_arm_sprite);
    LoadIT(15, &opening_glomgold_hand_sprite);
    poll_controller_and_keyboard_input();
    opening_glomgold_body_sprite = 0x7f;
    opening_glomgold_body_sprite_y = 0x22;
    opening_glomgold_head_sprite = 0x97;
    opening_glomgold_head_sprite_y = 0x22;
    opening_glomgold_hand_sprite = 0xba;
    opening_glomgold_hand_sprite_y = 0x67;
    play_sound(0x6e);

    state = 2;
    index = 0;
    goto frame_test;
frame_body:
        if (state == 4)
            state = 0;
        opening_glomgold_sprite = coordinates[index * 2];
        opening_glomgold_sprite_y = coordinates[index * 2 + 1];
        opening_glomgold_sprite_frame = state;
        BltBitMap(
            archive_image_bitmap, 0L, 0x14L,
            active_screen_bitmap, 0L, 0x14L,
            0x140L, 0x82L, 0xc0L, 0xffL, 0L);
        if (index == 0)
            office_scrooge_head_sprite_frame = 1;
        draw_masked_sprite(&office_scrooge_head_sprite);
        draw_masked_sprite(&opening_glomgold_sprite);
        poll_controller_and_keyboard_input();
        if (input_fire_action_pending) {
            free_bitmap_planes(&office_scrooge_head_sprite_planes, office_scrooge_head_sprite_bitmap_bytes_per_row, office_scrooge_head_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_sprite_planes, opening_glomgold_sprite_bitmap_bytes_per_row, opening_glomgold_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_body_sprite_planes, opening_glomgold_body_sprite_bitmap_bytes_per_row, opening_glomgold_body_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_head_sprite_planes, opening_glomgold_head_sprite_bitmap_bytes_per_row, opening_glomgold_head_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_talking_head_sprite_planes, opening_glomgold_talking_head_sprite_bitmap_bytes_per_row, opening_glomgold_talking_head_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_arm_sprite_planes, opening_glomgold_arm_sprite_bitmap_bytes_per_row, opening_glomgold_arm_sprite_bitmap_rows);
            free_bitmap_planes(&opening_glomgold_hand_sprite_planes, opening_glomgold_hand_sprite_bitmap_bytes_per_row, opening_glomgold_hand_sprite_bitmap_rows);
            play_sound(0);
            return;
        }
        switch_display_buffer();
        Delay(10L);
        ++state;
        ++index;
frame_test:
    if (index < 5)
        goto frame_body;

    BltBitMap(
        archive_image_bitmap, 0L, 0x14L,
        active_screen_bitmap, 0L, 0x14L,
        0x140L, 0x82L, 0xc0L, 0xffL, 0L);
    draw_masked_sprite(&opening_glomgold_body_sprite);
    draw_masked_sprite(&opening_glomgold_hand_sprite);
    draw_masked_sprite(&opening_glomgold_head_sprite);
    draw_masked_sprite(&office_scrooge_head_sprite);
    switch_display_buffer();
    free_bitmap_planes(&opening_glomgold_sprite_planes, opening_glomgold_sprite_bitmap_bytes_per_row, opening_glomgold_sprite_bitmap_rows);
    poll_controller_and_keyboard_input();
    if (input_fire_action_pending) {
        free_bitmap_planes(&office_scrooge_head_sprite_planes, office_scrooge_head_sprite_bitmap_bytes_per_row, office_scrooge_head_sprite_bitmap_rows);
        play_sound(0);
        return;
    }

    request_disk(1);
    LoadIT(10, &opening_large_balloon_sprite);
    poll_controller_and_keyboard_input();
    show_opening_speech_left(1, 5, 8);
    show_opening_speech_left(6, 10, 8);
    LoadIT(16, &opening_small_balloon_sprite);
    show_opening_speech_right(1, 3, 5);
    show_opening_speech_right(4, 6, 4);
    poll_controller_and_keyboard_input();
    if (input_fire_action_pending) {
        free_opening_animation_sprites();
        free_bitmap_planes(&office_scrooge_head_sprite_planes, office_scrooge_head_sprite_bitmap_bytes_per_row, office_scrooge_head_sprite_bitmap_rows);
        play_sound(0);
        return;
    }

    show_opening_speech_left(11, 14, 6);
    show_opening_speech_left(15, 19, 6);
    show_opening_speech_left(20, 23, 5);
    show_opening_speech_left(24, 26, 5);
    poll_controller_and_keyboard_input();
    if (input_fire_action_pending) {
        free_opening_animation_sprites();
        free_bitmap_planes(&office_scrooge_head_sprite_planes, office_scrooge_head_sprite_bitmap_bytes_per_row, office_scrooge_head_sprite_bitmap_rows);
        play_sound(0);
        return;
    }

    show_opening_speech_right(7, 9, 5);
    show_opening_speech_right(10, 12, 5);
    show_opening_speech_right(13, 13, 1);
    show_opening_speech_right(13, 14, 1);
    show_opening_speech_right(13, 15, 1);
    free_opening_animation_sprites();
    free_bitmap_planes(&office_scrooge_head_sprite_planes, office_scrooge_head_sprite_bitmap_bytes_per_row, office_scrooge_head_sprite_bitmap_rows);
}
