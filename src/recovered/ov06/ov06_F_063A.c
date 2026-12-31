struct Rec {
    int f0;
    int f2;
    int f4;
    int f6;
    char rest[46];
};

extern int request_disk();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int draw_masked_sprite();
extern int draw_text();
extern int free_bitmap_planes();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern unsigned int next_random_number();
extern int load_scene_sample_set();
extern int free_scene_sample_set();
extern int play_sound();
extern int Delay();
extern int BltBitMap();
extern int endgame_animate_wealth_totals();
extern int endgame_draw_positioned_sprite_group();

extern char endgame_comparison_palette;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long player_banked_cash;
extern long rival_banked_cash;
extern char wealth_scrooge_portrait_sprite_frame;
extern char wealth_glomgold_portrait_sprite_frame;
extern struct Rec wealth_gold_pile_1_sprite[6];
extern int wealth_rival_top_pile_x;
extern int wealth_rival_top_pile_y;
extern int wealth_player_top_pile_x;
extern int wealth_player_top_pile_y;
extern int wealth_beam_right_down_sprite;
extern int wealth_beam_right_down_sprite_bitmap_bytes_per_row;
extern int wealth_beam_right_down_sprite_bitmap_rows;
extern int wealth_beam_right_down_sprite_planes;
extern int wealth_beam_leaning_right_sprite;
extern int wealth_beam_leaning_right_sprite_bitmap_bytes_per_row;
extern int wealth_beam_leaning_right_sprite_bitmap_rows;
extern int wealth_beam_leaning_right_sprite_planes;
extern int wealth_beam_level_sprite;
extern int wealth_beam_level_sprite_bitmap_bytes_per_row;
extern int wealth_beam_level_sprite_bitmap_rows;
extern int wealth_beam_level_sprite_planes;
extern int wealth_beam_left_down_sprite;
extern int wealth_beam_left_down_sprite_bitmap_bytes_per_row;
extern int wealth_beam_left_down_sprite_bitmap_rows;
extern int wealth_beam_left_down_sprite_planes;
extern int wealth_beam_leaning_left_sprite;
extern int wealth_beam_leaning_left_sprite_bitmap_bytes_per_row;
extern int wealth_beam_leaning_left_sprite_bitmap_rows;
extern int wealth_beam_leaning_left_sprite_planes;
extern int wealth_scale_pan_sprite_bitmap_bytes_per_row;
extern int wealth_scale_pan_sprite_bitmap_rows;
extern int wealth_scale_pan_sprite_planes;
extern int wealth_glomgold_portrait_sprite;
extern int wealth_glomgold_portrait_sprite_bitmap_bytes_per_row;
extern int wealth_glomgold_portrait_sprite_bitmap_rows;
extern int wealth_glomgold_portrait_sprite_planes;
extern int wealth_scrooge_portrait_sprite;
extern int wealth_scrooge_portrait_sprite_bitmap_bytes_per_row;
extern int wealth_scrooge_portrait_sprite_bitmap_rows;
extern int wealth_scrooge_portrait_sprite_planes;
extern int wealth_sparkle_sprite;
extern int wealth_sparkle_sprite_y;
extern char wealth_sparkle_sprite_frame;
extern int wealth_level_left_x;
extern int wealth_level_right_x;
extern int wealth_level_left_y;
extern int wealth_level_right_y;
extern int wealth_steep_left_x;
extern int wealth_steep_right_x;
extern int wealth_steep_high_y;
extern int wealth_steep_low_y;
extern int wealth_leaning_left_x;
extern int wealth_leaning_right_x;
extern int wealth_leaning_high_y;
extern int wealth_leaning_low_y;

recovered()
{
    struct Rec *p4;
    struct Rec *p8;
    int wa;
    int wc;
    int ce;
    int kd;
    int y12;
    int x14;
    int m16;
    int r18;
    int d1;
    int i;
    int st;
    int o20;
    int o22;
    int l24;
    int l26;
    int l28;
    int r2a;
    int f2c;
    int sh;

    f2c = 1;
    sh = 3;
    ce = 0;
    kd = 0;
    st = 1;
    l26 = 0;
    l24 = 4;
    o20 = 1;
    o22 = 1;
    x14 = (rival_banked_cash / 10000L > 4L) ? 4 : rival_banked_cash / 10000L;
    y12 = (player_banked_cash / 10000L > 4L) ? 4 : player_banked_cash / 10000L;
    if (rival_banked_cash == 0L)
        x14 = -1;
    if (player_banked_cash == 0L)
        y12 = -1;
    d1 = x14 - y12;
    if (d1 < -2)
        r18 = 0;
    else if (d1 < 0)
        r18 = 1;
    else if (d1 == 0)
        r18 = 2;
    else if (d1 < 3)
        r18 = 3;
    else
        r18 = 4;
    m16 = 2;
    l28 = r18 + 14;
    r2a = l28;
    if (x14 == -1 && y12 == -1)
        l28 = 0;
    i = 0;
    for (; i <= l28; i++) {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch (m16) {
        case 0:
            endgame_draw_positioned_sprite_group(wealth_steep_left_x, wealth_steep_high_y, wealth_steep_right_x, wealth_steep_low_y, &wealth_beam_right_down_sprite, 1, x14, y12);
            break;
        case 1:
            endgame_draw_positioned_sprite_group(wealth_leaning_left_x, wealth_leaning_high_y, wealth_leaning_right_x, wealth_leaning_low_y, &wealth_beam_leaning_right_sprite, 1, x14, y12);
            break;
        case 2:
            endgame_draw_positioned_sprite_group(wealth_level_left_x, wealth_level_left_y, wealth_level_right_x, wealth_level_right_y, &wealth_beam_level_sprite, 2, x14, y12);
            break;
        case 3:
            endgame_draw_positioned_sprite_group(wealth_leaning_left_x, wealth_leaning_low_y, wealth_leaning_right_x, wealth_leaning_high_y, &wealth_beam_leaning_left_sprite, 3, x14, y12);
            break;
        case 4:
            endgame_draw_positioned_sprite_group(wealth_steep_left_x, wealth_steep_low_y, wealth_steep_right_x, wealth_steep_high_y, &wealth_beam_left_down_sprite, 3, x14, y12);
            break;
        default:
            break;
        }
        draw_masked_sprite(&wealth_glomgold_portrait_sprite);
        draw_masked_sprite(&wealth_scrooge_portrait_sprite);
        draw_text(106, 179, "$$$$$$$$$$", 1, 4);
        draw_text(106, 191, "$$$$$$$$$$", 1, 4);
        if (f2c) {
            switch_display_buffer();
            palette_fade_target = (char *)&endgame_comparison_palette;
            fade_palette_to_target(&endgame_comparison_palette);
            f2c = 0;
        } else {
            switch_display_buffer();
        }
        if (i < l28) {
            if (i > r2a / 3 && r18 > 0 && r18 < 4 && m16 > 0 && m16 < 4 && o22) {
                o22 = 0;
                l24 = 3;
                l26 = 1;
            }
            m16 = m16 + st;
            if (m16 > l24) {
                m16 = l24 - 1;
                st = -1;
                play_sound(67);
            } else if (m16 < l26) {
                m16 = l26 + 1;
                st = 1;
                play_sound(68);
            }
        } else if (i == l28 && o20) {
            i = l28 - 1;
            o20 = 0;
        }
        if (i > r2a / 3 && i <= 2 * (r2a / 3))
            ;
        else
            (i > 2 * (r2a / 3));
    }
    draw_text(106, 179, "          ", 1, 12);
    draw_text(106, 191, "          ", 1, 12);
    switch_display_buffer();
    draw_text(106, 179, "          ", 1, 12);
    draw_text(106, 191, "          ", 1, 12);
    switch_display_buffer();
    endgame_animate_wealth_totals(186, 186, rival_banked_cash, player_banked_cash, 1, 0);
    wealth_scrooge_portrait_sprite_frame = m16;
    wealth_glomgold_portrait_sprite_frame = m16;
    draw_masked_sprite(&wealth_scrooge_portrait_sprite);
    draw_masked_sprite(&wealth_glomgold_portrait_sprite);
    switch_display_buffer();
    if (wealth_glomgold_portrait_sprite_frame == 4) {
        i = 0;
        do {
            wealth_glomgold_portrait_sprite_frame = 4;
            wealth_scrooge_portrait_sprite_frame = 5;
            draw_masked_sprite(&wealth_scrooge_portrait_sprite);
            draw_masked_sprite(&wealth_glomgold_portrait_sprite);
            switch_display_buffer();
            wealth_glomgold_portrait_sprite_frame = 5;
            wealth_scrooge_portrait_sprite_frame = 5;
            draw_masked_sprite(&wealth_scrooge_portrait_sprite);
            draw_masked_sprite(&wealth_glomgold_portrait_sprite);
            switch_display_buffer();
            i++;
        } while (i < 7);
    }
    BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
    switch_display_buffer();
    clear_input_direction_and_fire_state();
    free_bitmap_planes(&wealth_beam_right_down_sprite_planes, wealth_beam_right_down_sprite_bitmap_bytes_per_row, wealth_beam_right_down_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_beam_leaning_right_sprite_planes, wealth_beam_leaning_right_sprite_bitmap_bytes_per_row, wealth_beam_leaning_right_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_beam_level_sprite_planes, wealth_beam_level_sprite_bitmap_bytes_per_row, wealth_beam_level_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_beam_left_down_sprite_planes, wealth_beam_left_down_sprite_bitmap_bytes_per_row, wealth_beam_left_down_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_beam_leaning_left_sprite_planes, wealth_beam_leaning_left_sprite_bitmap_bytes_per_row, wealth_beam_leaning_left_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_scale_pan_sprite_planes, wealth_scale_pan_sprite_bitmap_bytes_per_row, wealth_scale_pan_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_glomgold_portrait_sprite_planes, wealth_glomgold_portrait_sprite_bitmap_bytes_per_row, wealth_glomgold_portrait_sprite_bitmap_rows);
    free_bitmap_planes(&wealth_scrooge_portrait_sprite_planes, wealth_scrooge_portrait_sprite_bitmap_bytes_per_row, wealth_scrooge_portrait_sprite_bitmap_rows);
    free_scene_sample_set();
    request_disk(2);
    i = next_random_number() % 5;
    if (player_banked_cash > rival_banked_cash) {
        switch (i) {
        case 0:
        case 1:
            load_scene_sample_set(26);
            break;
        case 2:
        case 3:
            load_scene_sample_set(31);
            break;
        case 4:
        case 5:
            load_scene_sample_set(32);
            break;
        }
    } else {
        switch (i) {
        case 0:
            load_scene_sample_set(29);
            break;
        case 1:
            load_scene_sample_set(33);
            break;
        case 2:
            load_scene_sample_set(35);
            break;
        case 3:
            load_scene_sample_set(36);
            break;
        case 4:
            load_scene_sample_set(37);
            break;
        case 5:
            load_scene_sample_set(38);
            break;
        }
    }
    play_sound(119);
    Delay(300L);
    free_scene_sample_set();
    p4 = &wealth_gold_pile_1_sprite[x14];
    p8 = &wealth_gold_pile_1_sprite[y12];
    for (;;) {
        if (poll_controller_and_keyboard_input() & 0x80) {
            play_sound(36);
            break;
        }
        if (ce > 4) {
            kd = 0;
            ce = 0;
        }
        if (next_random_number() % 100 > 50 || ce != 0) {
            if (ce == 0) {
                BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                switch_display_buffer();
                BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                switch_display_buffer();
                if ((next_random_number() & 1) && x14 >= 0) {
                    kd = 1;
                    wc = p4->f6;
                    wa = p4->f4 << sh;
                    wc = next_random_number() % wc;
                    if (wc < (p4->f6 >> 1)) {
                        wa = (p4->f4 << sh) >> 1;
                        wa = wa - 5;
                    } else {
                        wa = next_random_number() % wa;
                    }
                    if (wa < 14)
                        wa = 14;
                    else if (wa > (p4->f4 << sh) - 16)
                        wa = (p4->f4 << sh) - 16;
                } else if (y12 >= 0) {
                    kd = 2;
                    wc = p8->f6;
                    wa = p8->f4 << 3;
                    wc = next_random_number() % wc;
                    if (wc < (p8->f6 >> 1)) {
                        wa = (p8->f4 << sh) >> 1;
                        wa = wa - 5;
                    } else {
                        wa = next_random_number() % wa;
                    }
                    if (wa < 14)
                        wa = 14;
                    else if (wa > (p8->f4 << sh) - 16)
                        wa = (p8->f4 << sh) - 16;
                }
            }
            if (kd == 1 && x14 >= 0) {
                wealth_sparkle_sprite = wealth_rival_top_pile_x + wa;
                wealth_sparkle_sprite_y = wealth_rival_top_pile_y + wc;
                wealth_sparkle_sprite_frame = ce++;
                if (wealth_sparkle_sprite < 0)
                    wealth_sparkle_sprite = 0;
                BltBitMap(archive_image_bitmap, (long)(unsigned int)(wealth_sparkle_sprite & 0xfff8), (long)wealth_sparkle_sprite_y, active_screen_bitmap,
                           (long)(unsigned int)(wealth_sparkle_sprite & 0xfff8), (long)wealth_sparkle_sprite_y, 0x20L, 0x12L, 0xc0L, 0xffL, 0L);
                draw_masked_sprite(&wealth_sparkle_sprite);
            } else if (kd == 2 && y12 >= 0) {
                wealth_sparkle_sprite = wealth_player_top_pile_x + wa;
                wealth_sparkle_sprite_y = wealth_player_top_pile_y + wc;
                wealth_sparkle_sprite_frame = ce++;
                if (wealth_sparkle_sprite < 0)
                    wealth_sparkle_sprite = 0;
                BltBitMap(archive_image_bitmap, (long)(unsigned int)(wealth_sparkle_sprite & 0xfff8), (long)wealth_sparkle_sprite_y, active_screen_bitmap,
                           (long)(unsigned int)(wealth_sparkle_sprite & 0xfff8), (long)wealth_sparkle_sprite_y, 0x20L, 0x12L, 0xc0L, 0xffL, 0L);
                draw_masked_sprite(&wealth_sparkle_sprite);
            }
            switch_display_buffer();
            Delay(5L);
        } else {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            switch_display_buffer();
            Delay(50L);
        }
    }
    clear_input_direction_and_fire_state();
}
