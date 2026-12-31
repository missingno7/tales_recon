/* Candidate v2 for ov12_F_0000: v1 with the poll loop as a for loop (test at bottom after entry branch). */
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long arc_file;
extern char money_bin_scene_palette[1];
extern int money_bin_bonus_triggered;
extern char money_bin_diving_board_sprite_frame;
extern char money_bin_diving_scrooge_sprite_frame;
extern char money_bin_emerging_scrooge_sprite_frame;
extern char money_bin_waving_scrooge_sprite_frame;
extern char money_bin_tipped_back_scrooge_sprite_frame;
extern char money_bin_spouting_scrooge_sprite_frame;
extern int money_bin_diving_scrooge_sprite;
extern int money_bin_diving_scrooge_sprite_y;
extern int money_bin_diving_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_diving_scrooge_sprite_bitmap_rows;
extern int money_bin_diving_scrooge_sprite_planes;
extern int money_bin_dive_splash_sprite;
extern int money_bin_dive_splash_sprite_y;
extern int money_bin_dive_splash_sprite_bitmap_bytes_per_row;
extern int money_bin_dive_splash_sprite_bitmap_rows;
extern int money_bin_dive_splash_sprite_planes;
extern int money_bin_flying_coins_sprite;
extern int money_bin_flying_coins_sprite_y;
extern int money_bin_flying_coins_sprite_bitmap_bytes_per_row;
extern int money_bin_flying_coins_sprite_bitmap_rows;
extern int money_bin_flying_coins_sprite_planes;
extern int money_bin_diving_board_sprite;
extern int money_bin_diving_board_sprite_y;
extern int money_bin_diving_board_sprite_bitmap_bytes_per_row;
extern int money_bin_diving_board_sprite_bitmap_rows;
extern int money_bin_diving_board_sprite_planes;
extern int money_bin_emerging_scrooge_sprite;
extern int money_bin_emerging_scrooge_sprite_y;
extern int money_bin_emerging_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_emerging_scrooge_sprite_bitmap_rows;
extern int money_bin_emerging_scrooge_sprite_planes;
extern int money_bin_sitting_scrooge_sprite;
extern int money_bin_sitting_scrooge_sprite_y;
extern int money_bin_sitting_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_sitting_scrooge_sprite_bitmap_rows;
extern int money_bin_sitting_scrooge_sprite_planes;
extern int money_bin_waving_scrooge_sprite;
extern int money_bin_waving_scrooge_sprite_y;
extern int money_bin_waving_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_waving_scrooge_sprite_bitmap_rows;
extern int money_bin_waving_scrooge_sprite_planes;
extern int money_bin_coin_heap_sprite;
extern int money_bin_coin_heap_sprite_y;
extern int money_bin_coin_heap_sprite_bitmap_bytes_per_row;
extern int money_bin_coin_heap_sprite_bitmap_rows;
extern int money_bin_coin_heap_sprite_planes;
extern int money_bin_tipped_back_scrooge_sprite;
extern int money_bin_tipped_back_scrooge_sprite_y;
extern int money_bin_tipped_back_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_tipped_back_scrooge_sprite_bitmap_rows;
extern int money_bin_tipped_back_scrooge_sprite_planes;
extern int money_bin_spouting_scrooge_sprite;
extern int money_bin_spouting_scrooge_sprite_y;
extern int money_bin_spouting_scrooge_sprite_bitmap_bytes_per_row;
extern int money_bin_spouting_scrooge_sprite_bitmap_rows;
extern int money_bin_spouting_scrooge_sprite_planes;
extern int clear_input_direction_and_fire_state();
extern int SetRast();
extern int request_disk();
extern long Open();
extern int arc_read_index();
extern int LoadIT();
extern int free_scene_sample_set();
extern int load_scene_sample_set();
extern int BltBitMap();
extern int draw_masked_sprite();
extern int fade_palette_to_black();
extern int play_sound();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int Delay();
extern int free_bitmap_planes();
extern int Close();
extern int poll_controller_and_keyboard_input();

recovered()
{
    int i;
    int j;
    char flag;
    long saved;
    int ret;

    flag = 0;
    clear_input_direction_and_fire_state();
    SetRast(screen_rast_port, 0L);
    saved = arc_file;
    request_disk(1);
    arc_file = Open("DT1:mbin.arc", 1005L);
    arc_read_index(arc_file);
    LoadIT(0, archive_image_bitmap);
    LoadIT(1, &money_bin_diving_scrooge_sprite);
    money_bin_diving_scrooge_sprite = 0xb2;
    money_bin_diving_scrooge_sprite_y = 0x35;
    LoadIT(2, &money_bin_dive_splash_sprite);
    LoadIT(3, &money_bin_flying_coins_sprite);
    LoadIT(4, &money_bin_diving_board_sprite);
    money_bin_diving_board_sprite = 0xba;
    money_bin_diving_board_sprite_y = 0x5e;
    money_bin_diving_board_sprite_frame = 0;
    free_scene_sample_set();
    request_disk(1);
    load_scene_sample_set(12);
    request_disk(1);
    arc_read_index(arc_file);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    fade_palette_to_black();
    play_sound(38);
    switch_display_buffer();
    palette_fade_target = money_bin_scene_palette;
    fade_palette_to_target(&money_bin_scene_palette);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);

    for (i = 0, j = 0; i < 6; i++, j++) {
        if (j > 1)
            j = 0;
        if (j == 0) {
            money_bin_diving_scrooge_sprite = 0xb2;
            money_bin_diving_scrooge_sprite_y = 0x35;
        } else if (j == 1) {
            money_bin_diving_scrooge_sprite = 0xb3;
            money_bin_diving_scrooge_sprite_y = 0x35;
        }
        money_bin_diving_scrooge_sprite_frame = j;
        BltBitMap(archive_image_bitmap, 160L, 0L, active_screen_bitmap, 160L, 0L, 160L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(20L);
    }

    for (j = 2; !(poll_controller_and_keyboard_input() & 0x80); j++) {
        if (j > 3)
            j = 2;
        if (j == 2) {
            money_bin_diving_scrooge_sprite = 0xb2;
            money_bin_diving_scrooge_sprite_y = 0x35;
            money_bin_diving_board_sprite_frame = 0;
        } else if (j == 3) {
            money_bin_diving_scrooge_sprite = 0xb4;
            money_bin_diving_scrooge_sprite_y = 0x3c;
            money_bin_diving_board_sprite_frame = 1;
        }
        money_bin_diving_scrooge_sprite_frame = j;
        BltBitMap(archive_image_bitmap, 160L, 0L, active_screen_bitmap, 160L, 0L, 160L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(10L);
    }
    if (j == 3 && money_bin_bonus_triggered == 0) {
        flag = 1;
        money_bin_bonus_triggered = 1;
    }

    play_sound(37);
    money_bin_diving_scrooge_sprite_frame = 4;
    money_bin_diving_scrooge_sprite = 0xb0;
    money_bin_diving_scrooge_sprite_y = 0x49;
    BltBitMap(archive_image_bitmap, 160L, 0L, active_screen_bitmap, 160L, 0L, 160L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite_frame = 2;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite_frame = 5;
    money_bin_diving_scrooge_sprite = 0xa2;
    money_bin_diving_scrooge_sprite_y = 0x21;
    BltBitMap(archive_image_bitmap, 160L, 0L, active_screen_bitmap, 160L, 0L, 160L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite_frame = 3;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite_frame = 5;
    money_bin_diving_scrooge_sprite = 0x9a;
    money_bin_diving_scrooge_sprite_y = 8;
    BltBitMap(archive_image_bitmap, 160L, 0L, active_screen_bitmap, 160L, 0L, 160L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite_frame = 0;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);

    for (i = 0; i < 5; i++) {
        if (i == 0) {
            money_bin_diving_scrooge_sprite_frame = 6;
            money_bin_diving_scrooge_sprite = 0x83;
            money_bin_diving_scrooge_sprite_y = 1;
        } else if (i == 1) {
            money_bin_diving_scrooge_sprite = 0x70;
            money_bin_diving_scrooge_sprite_y = 1;
        } else if (i == 2) {
            money_bin_diving_scrooge_sprite_frame = 7;
            money_bin_diving_scrooge_sprite = 0x6a;
            money_bin_diving_scrooge_sprite_y = 0x13;
        } else if (i == 3) {
            money_bin_diving_scrooge_sprite = 0x69;
            money_bin_diving_scrooge_sprite_y = 0x27;
        } else {
            money_bin_diving_scrooge_sprite = 0x69;
            money_bin_diving_scrooge_sprite_y = 0x41;
        }
        BltBitMap(archive_image_bitmap, 104L, 0L, active_screen_bitmap, 104L, 0L, 160L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    money_bin_diving_scrooge_sprite_frame = 8;
    money_bin_diving_scrooge_sprite = 0x63;
    money_bin_diving_scrooge_sprite_y = 0x5c;
    BltBitMap(archive_image_bitmap, 88L, 0L, active_screen_bitmap, 88L, 0L, 80L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite_frame = 9;
    money_bin_diving_scrooge_sprite = 0x71;
    money_bin_diving_scrooge_sprite_y = 0x59;
    BltBitMap(archive_image_bitmap, 88L, 0L, active_screen_bitmap, 88L, 0L, 80L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_dive_splash_sprite = 0x6d;
    money_bin_dive_splash_sprite_y = 0x77;
    BltBitMap(archive_image_bitmap, 88L, 0L, active_screen_bitmap, 88L, 0L, 80L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_dive_splash_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    play_sound(7);

    for (i = 0; i < 6; i++) {
        if (i == 0) {
            money_bin_flying_coins_sprite = 0x6d;
            money_bin_flying_coins_sprite_y = 0x6e;
        } else if (i == 1) {
            money_bin_flying_coins_sprite = 0x68;
            money_bin_flying_coins_sprite_y = 0x72;
        } else if (i == 2) {
            money_bin_flying_coins_sprite = 0x65;
            money_bin_flying_coins_sprite_y = 0x77;
        } else if (i == 3) {
            money_bin_flying_coins_sprite = 0x60;
            money_bin_flying_coins_sprite_y = 0x78;
        } else if (i == 4) {
            money_bin_flying_coins_sprite = 0x5c;
            money_bin_flying_coins_sprite_y = 0x7c;
        } else {
            money_bin_flying_coins_sprite = 0x5e;
            money_bin_flying_coins_sprite_y = 0x85;
        }
        BltBitMap(archive_image_bitmap, 88L, 0L, active_screen_bitmap, 88L, 0L, 80L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&money_bin_flying_coins_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
    free_bitmap_planes(&money_bin_diving_scrooge_sprite_planes, money_bin_diving_scrooge_sprite_bitmap_bytes_per_row, money_bin_diving_scrooge_sprite_bitmap_rows);
    free_bitmap_planes(&money_bin_dive_splash_sprite_planes, money_bin_dive_splash_sprite_bitmap_bytes_per_row, money_bin_dive_splash_sprite_bitmap_rows);
    free_bitmap_planes(&money_bin_diving_board_sprite_planes, money_bin_diving_board_sprite_bitmap_bytes_per_row, money_bin_diving_board_sprite_bitmap_rows);
    free_bitmap_planes(&money_bin_flying_coins_sprite_planes, money_bin_flying_coins_sprite_bitmap_bytes_per_row, money_bin_flying_coins_sprite_bitmap_rows);
    request_disk(1);
    LoadIT(5, &money_bin_emerging_scrooge_sprite);
    LoadIT(6, &money_bin_sitting_scrooge_sprite);
    play_sound(2);

    for (i = 0; i < 6; i++) {
        money_bin_emerging_scrooge_sprite_frame = i;
        if (i == 0) {
            money_bin_emerging_scrooge_sprite = 0x27;
            money_bin_emerging_scrooge_sprite_y = 0x68;
        } else if (i == 1) {
            money_bin_emerging_scrooge_sprite = 0x28;
            money_bin_emerging_scrooge_sprite_y = 0x72;
        } else if (i == 2) {
            money_bin_emerging_scrooge_sprite = 0x2c;
            money_bin_emerging_scrooge_sprite_y = 0x76;
        } else if (i == 3) {
            money_bin_emerging_scrooge_sprite = 0x30;
            money_bin_emerging_scrooge_sprite_y = 0x62;
        } else if (i == 4) {
            money_bin_emerging_scrooge_sprite = 0x40;
            money_bin_emerging_scrooge_sprite_y = 0x5b;
        } else {
            money_bin_emerging_scrooge_sprite = 0x44;
            money_bin_emerging_scrooge_sprite_y = 0x5e;
        }
        BltBitMap(archive_image_bitmap, 32L, 0L, active_screen_bitmap, 32L, 0L, 160L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&money_bin_emerging_scrooge_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    BltBitMap(archive_image_bitmap, 32L, 0L, active_screen_bitmap, 32L, 0L, 160L, 200L, 192L, 255L, 0L);
    money_bin_sitting_scrooge_sprite = 0x4b;
    money_bin_sitting_scrooge_sprite_y = 0x60;
    draw_masked_sprite(&money_bin_sitting_scrooge_sprite);
    switch_display_buffer();
    Delay(5L);
    free_bitmap_planes(&money_bin_emerging_scrooge_sprite_planes, money_bin_emerging_scrooge_sprite_bitmap_bytes_per_row, money_bin_emerging_scrooge_sprite_bitmap_rows);

    if (flag) {
        free_bitmap_planes(&money_bin_sitting_scrooge_sprite_planes, money_bin_sitting_scrooge_sprite_bitmap_bytes_per_row, money_bin_sitting_scrooge_sprite_bitmap_rows);
        request_disk(1);
        LoadIT(7, &money_bin_waving_scrooge_sprite);
        money_bin_waving_scrooge_sprite = 0x4b;
        money_bin_waving_scrooge_sprite_y = 0x62;
        for (i = 0, j = 0; i < 14; i++, j++) {
            if (j > 1)
                j = 0;
            money_bin_waving_scrooge_sprite_frame = j;
            BltBitMap(archive_image_bitmap, 32L, 0L, active_screen_bitmap, 32L, 0L, 160L, 200L, 192L, 255L, 0L);
            draw_masked_sprite(&money_bin_waving_scrooge_sprite);
            switch_display_buffer();
            Delay(5L);
        }
        free_bitmap_planes(&money_bin_waving_scrooge_sprite_planes, money_bin_waving_scrooge_sprite_bitmap_bytes_per_row, money_bin_waving_scrooge_sprite_bitmap_rows);
        ret = 1;
        play_sound(32);
    } else {
        request_disk(1);
        LoadIT(8, &money_bin_coin_heap_sprite);
        LoadIT(9, &money_bin_tipped_back_scrooge_sprite);
        LoadIT(10, &money_bin_spouting_scrooge_sprite);
        money_bin_coin_heap_sprite = 0x51;
        money_bin_coin_heap_sprite_y = 0x8b;
        money_bin_tipped_back_scrooge_sprite = 0x56;
        money_bin_tipped_back_scrooge_sprite_y = 0x49;
        money_bin_spouting_scrooge_sprite = 0x56;
        money_bin_spouting_scrooge_sprite_y = 0x4a;
        play_sound(64);
        for (i = 0; i < 14; i++) {
            BltBitMap(archive_image_bitmap, 32L, 0L, active_screen_bitmap, 32L, 0L, 160L, 200L, 192L, 255L, 0L);
            if (i < 7) {
                money_bin_tipped_back_scrooge_sprite_frame = i;
                draw_masked_sprite(&money_bin_tipped_back_scrooge_sprite);
                draw_masked_sprite(&money_bin_coin_heap_sprite);
            } else {
                money_bin_spouting_scrooge_sprite_frame = i;
                draw_masked_sprite(&money_bin_spouting_scrooge_sprite);
                draw_masked_sprite(&money_bin_coin_heap_sprite);
            }
            switch_display_buffer();
        }
        BltBitMap(archive_image_bitmap, 32L, 0L, active_screen_bitmap, 32L, 0L, 160L, 200L, 192L, 255L, 0L);
        money_bin_sitting_scrooge_sprite = 0x4b;
        money_bin_sitting_scrooge_sprite_y = 0x60;
        draw_masked_sprite(&money_bin_sitting_scrooge_sprite);
        switch_display_buffer();
        free_bitmap_planes(&money_bin_sitting_scrooge_sprite_planes, money_bin_sitting_scrooge_sprite_bitmap_bytes_per_row, money_bin_sitting_scrooge_sprite_bitmap_rows);
        Delay(5L);
        free_bitmap_planes(&money_bin_coin_heap_sprite_planes, money_bin_coin_heap_sprite_bitmap_bytes_per_row, money_bin_coin_heap_sprite_bitmap_rows);
        free_bitmap_planes(&money_bin_tipped_back_scrooge_sprite_planes, money_bin_tipped_back_scrooge_sprite_bitmap_bytes_per_row, money_bin_tipped_back_scrooge_sprite_bitmap_rows);
        free_bitmap_planes(&money_bin_spouting_scrooge_sprite_planes, money_bin_spouting_scrooge_sprite_bitmap_bytes_per_row, money_bin_spouting_scrooge_sprite_bitmap_rows);
        ret = 0;
    }

    Close(arc_file);
    arc_file = saved;
    request_disk(1);
    arc_read_index(arc_file);
    clear_input_direction_and_fire_state();
    free_scene_sample_set();
    return ret;
}
