/* ov05_F_0000 candidate 01: header declarations (derived) + structured body */
struct Blob { int w0; int w2; char f4[48]; char b52; };
struct Pos { int x; int y; };
extern float plane_heading_vectors[32];
extern float plane_speed;
extern int plane_first_visible_segment;
extern int plane_current_segment;
extern char plane_collision_recovery_pending;
extern char plane_caught_in_power_line;
extern char plane_whale_spout_hit;
extern char plane_ground_bounces;
extern char plane_scene_palette[1];
extern char keyboard_direction_input_enabled;
extern long audio_channel_0_stream;
extern long palette_cycle_callback_index;
extern char palette_cycle_countdown_step;
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long arc_file;
extern char game_day;
extern long screen_foreground_pen;
extern struct Blob flight_player_plane_sprite;
extern int flight_player_plane_sprite_y;
extern int flight_player_plane_sprite_bitmap_bytes_per_row;
extern int flight_player_plane_sprite_bitmap_rows;
extern char flight_player_plane_sprite_planes[1];
extern char flight_player_plane_sprite_frame;
extern long plane_object_bitmaps[17];
extern char flight_shed_1_sprite_bitmap_bytes_per_row[1];
extern char flight_shed_1_sprite_bitmap_rows[1];
extern char flight_shed_1_sprite_planes[1];
extern char flight_cloud_sprites_bitmap_bytes_per_row[1];
extern char flight_cloud_sprites_bitmap_rows[1];
extern char flight_cloud_sprites_planes[1];
extern struct Pos *flight_mountain_bitmap;
extern int flight_balloon_sprite_bitmap_bytes_per_row;
extern int flight_balloon_sprite_bitmap_rows;
extern char flight_balloon_sprite_planes[1];
extern int flight_balloon_basket_sprite_bitmap_bytes_per_row;
extern int flight_balloon_basket_sprite_bitmap_rows;
extern char flight_balloon_basket_sprite_planes[1];
extern int flight_balloon_throwing_basket_sprite_bitmap_bytes_per_row;
extern int flight_balloon_throwing_basket_sprite_bitmap_rows;
extern char flight_balloon_throwing_basket_sprite_planes[1];
extern int flight_rocket_sprite_bitmap_bytes_per_row;
extern int flight_rocket_sprite_bitmap_rows;
extern char flight_rocket_sprite_planes[1];
extern char flight_piano_sprite_bitmap_bytes_per_row[1];
extern char flight_piano_sprite_bitmap_rows[1];
extern char flight_piano_sprite_planes[1];
extern char flight_refrigerator_sprite_bitmap_bytes_per_row[1];
extern char flight_refrigerator_sprite_bitmap_rows[1];
extern char flight_refrigerator_sprite_planes[1];
extern int flight_anvil_sprite_bitmap_bytes_per_row;
extern int flight_anvil_sprite_bitmap_rows;
extern char flight_anvil_sprite_planes[1];
extern int flight_ten_ton_weight_sprite_bitmap_bytes_per_row;
extern int flight_ten_ton_weight_sprite_bitmap_rows;
extern char flight_ten_ton_weight_sprite_planes[1];
extern char flight_storm_cloud_sprites_bitmap_bytes_per_row[1];
extern char flight_storm_cloud_sprites_bitmap_rows[1];
extern char flight_storm_cloud_sprites_planes[1];
extern int flight_small_lightning_sprite_bitmap_bytes_per_row;
extern int flight_small_lightning_sprite_bitmap_rows;
extern char flight_small_lightning_sprite_planes[1];
extern int flight_large_lightning_sprite_bitmap_bytes_per_row;
extern int flight_large_lightning_sprite_bitmap_rows;
extern char flight_large_lightning_sprite_planes[1];
extern struct Pos *flight_radio_tower_bitmap;
extern int flight_saucer_sprite;
extern int flight_saucer_sprite_y;
extern int flight_saucer_sprite_frame_rows;
extern int flight_saucer_sprite_bitmap_bytes_per_row;
extern int flight_saucer_sprite_bitmap_rows;
extern char flight_saucer_sprite_planes[1];
extern int flight_plane_in_beam_sprite;
extern int flight_plane_in_beam_sprite_y;
extern int flight_plane_in_beam_sprite_bitmap_bytes_per_row;
extern int flight_plane_in_beam_sprite_bitmap_rows;
extern char flight_plane_in_beam_sprite_planes[1];
extern int flight_saucer_beam_sprite;
extern int flight_saucer_beam_sprite_y;
extern int flight_saucer_beam_sprite_bitmap_bytes_per_row;
extern int flight_saucer_beam_sprite_bitmap_rows;
extern char flight_saucer_beam_sprite_planes[1];
extern int flight_day_calendar_sprite;
extern int flight_day_calendar_sprite_y;
extern int flight_day_calendar_sprite_bitmap_bytes_per_row;
extern int flight_day_calendar_sprite_bitmap_rows;
extern char flight_day_calendar_sprite_planes[1];
extern int flight_progress_bar_sprite;
extern int flight_progress_bar_sprite_y;
extern int flight_progress_bar_sprite_bitmap_bytes_per_row;
extern int flight_progress_bar_sprite_bitmap_rows;
extern char flight_progress_bar_sprite_planes[1];
extern int flight_progress_player_sprite;
extern int flight_progress_player_sprite_bitmap_bytes_per_row;
extern int flight_progress_player_sprite_bitmap_rows;
extern char flight_progress_player_sprite_planes[1];
extern int flight_whale_spout_1_sprite_bitmap_bytes_per_row;
extern int flight_whale_spout_1_sprite_bitmap_rows;
extern char flight_whale_spout_1_sprite_planes[1];
extern int flight_whale_spout_2_sprite_bitmap_bytes_per_row;
extern int flight_whale_spout_2_sprite_bitmap_rows;
extern char flight_whale_spout_2_sprite_planes[1];
extern int flight_whale_1_sprite_bitmap_bytes_per_row;
extern int flight_whale_1_sprite_bitmap_rows;
extern char flight_whale_1_sprite_planes[1];
extern int flight_whale_2_sprite_bitmap_bytes_per_row;
extern int flight_whale_2_sprite_bitmap_rows;
extern char flight_whale_2_sprite_planes[1];
extern int flight_whale_3_sprite_bitmap_bytes_per_row;
extern int flight_whale_3_sprite_bitmap_rows;
extern char flight_whale_3_sprite_planes[1];
extern int flight_barn_sprite_bitmap_bytes_per_row;
extern int flight_barn_sprite_bitmap_rows;
extern char flight_barn_sprite_planes[1];
extern int flight_power_lines_sprite_bitmap_bytes_per_row;
extern int flight_power_lines_sprite_bitmap_rows;
extern char flight_power_lines_sprite_planes[1];
extern char flight_crashed_plane_sprite;
extern int flight_crashed_plane_sprite_bitmap_bytes_per_row;
extern int flight_crashed_plane_sprite_bitmap_rows;
extern char flight_crashed_plane_sprite_planes[1];
extern char flight_crashed_plane_sprite_frame;
extern int flight_crash_smoke_sprite;
extern int flight_crash_smoke_sprite_y;
extern int flight_crash_smoke_sprite_bitmap_bytes_per_row;
extern int flight_crash_smoke_sprite_bitmap_rows;
extern char flight_crash_smoke_sprite_planes[1];
extern char flight_crash_smoke_sprite_frame;
extern int flight_explosion_sprite_bitmap_bytes_per_row;
extern int flight_explosion_sprite_bitmap_rows;
extern char flight_explosion_sprite_planes[1];
extern int flight_rocket_launcher_sprite_bitmap_bytes_per_row;
extern int flight_rocket_launcher_sprite_bitmap_rows;
extern char flight_rocket_launcher_sprite_planes[1];
extern int flight_water_splash_sprite_bitmap_bytes_per_row;
extern int flight_water_splash_sprite_bitmap_rows;
extern char flight_water_splash_sprite_planes[1];
extern int flight_rival_plane_sprite;
extern int flight_rival_plane_sprite_y;
extern int flight_rival_plane_sprite_bitmap_bytes_per_row;
extern int flight_rival_plane_sprite_bitmap_rows;
extern char flight_rival_plane_sprite_planes[1];
extern int flight_progress_rival_sprite_bitmap_bytes_per_row;
extern int flight_progress_rival_sprite_bitmap_rows;
extern char flight_progress_rival_sprite_planes[1];
extern int flight_level_plane_sprite;
extern int flight_level_plane_sprite_bitmap_bytes_per_row;
extern int flight_level_plane_sprite_bitmap_rows;
extern char flight_level_plane_sprite_planes[1];
extern int flight_exhaust_puff_sprite;
extern int flight_exhaust_puff_sprite_bitmap_bytes_per_row;
extern int flight_exhaust_puff_sprite_bitmap_rows;
extern char flight_exhaust_puff_sprite_planes[1];
extern int flight_wind_sock_sprite_bitmap_bytes_per_row;
extern int flight_wind_sock_sprite_bitmap_rows;
extern char flight_wind_sock_sprite_planes[1];
extern int flight_airport_sign_sprite;
extern int flight_airport_sign_sprite_bitmap_bytes_per_row;
extern int flight_airport_sign_sprite_bitmap_rows;
extern char flight_airport_sign_sprite_planes[1];
extern float plane_side_slip_vectors[32];
extern float plane_screen_x;
extern float plane_screen_y;
extern int plane_steer_down_pressed;
extern int plane_steer_up_pressed;
extern int plane_heading;
extern char plane_heading_low_byte;
extern int plane_course_segments;
extern int plane_power_line_1_x;
extern int plane_power_line_1_y;
extern int plane_power_line_2_x;
extern int plane_power_line_2_y;
extern int plane_scroll_offset;
extern int plane_rival_segment;
extern int plane_rival_segment_offset;
extern int plane_day_counted_segment;
extern char plane_races_rival;
extern char plane_propeller_frame;
extern char plane_reward_text_step;
extern int plane_scene_pass_count;
extern char unread_scene_flag;
extern char plane_course_has_storm;
extern char plane_course_has_radio_tower;
extern char plane_course_has_mountain;
extern char plane_course_has_saucer;
extern int draw_decimal_value();
extern int request_disk();
extern int arc_read_index();
extern int LoadIT();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int fade_palette_to_black();
extern int draw_masked_sprite();
extern int draw_text();
extern int free_bitmap_planes();
extern int free_bitmap();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern unsigned int next_random_number();
extern int load_scene_sample_set();
extern int free_scene_sample_set();
extern int play_sound();
extern int Close();
extern int Delay();
extern long Open();
extern int BltBitMap();
extern int Draw();
extern int Move();
extern int SetAPen();
extern int SetRast();
extern int plane_draw_scrolling_frame();
extern long plane_update_flight_state();
extern int plane_draw_and_check_segment_objects();
extern int plane_check_segment_interactions();
extern int plane_shake_scene_object();
extern int plane_load_course_scene_assets();

/* ov05_F_0000: mode-driven state machine (mode from plane_check_segment_interactions); FFP float math through m.lib. Mechanical names only; four gotos remain at shared joins. */
struct R54 { char b[54]; };
#define RECW(base, i) (*(int *)((struct R54 *)&(base) + (i)))
#define RECA(base, i) ((char *)((struct R54 *)&(base) + (i)))
#define DRAW_PAIR() \
    SetAPen(screen_rast_port, (long)*(char *)screen_foreground_pen); \
    Move(screen_rast_port, (long)plane_power_line_1_x, (long)plane_power_line_1_y); \
    Draw(screen_rast_port, (long)((int)plane_screen_x + k), (long)((int)plane_screen_y + 20)); \
    SetAPen(screen_rast_port, (long)*(char *)screen_foreground_pen); \
    Move(screen_rast_port, (long)plane_power_line_2_x, (long)plane_power_line_2_y); \
    Draw(screen_rast_port, (long)((int)plane_screen_x + k), (long)((int)plane_screen_y + 20));

recovered(a, b)
int a;
char b;
{
    int key;
    int mode;
    int i;
    int j;
    int k;
    int t;
    char *p;
    long sv;
    char c15;
    int ctr;
    int st;
    char c1b;
    char c1c;

    keyboard_direction_input_enabled = 0;
    unread_scene_flag = 0;
    ctr = 0;
    plane_reward_text_step = 0;
    c1c = 0;
    plane_scroll_offset = 0;
    plane_speed = 0.0;
    plane_current_segment = 0;
    plane_first_visible_segment = 0;
    plane_ground_bounces = 0;
    plane_propeller_frame = 0;
    plane_heading = 0;
    plane_steer_up_pressed = 0;
    plane_steer_down_pressed = 0;
    plane_caught_in_power_line = 0;
    plane_collision_recovery_pending = 0;
    plane_whale_spout_hit = 0;
    mode = 0;
    c15 = 0;
    plane_day_counted_segment = 0;
    c1b = game_day;
    plane_rival_segment_offset = 0;
    plane_scroll_offset = 0;
    plane_rival_segment = 0;
    plane_races_rival = b;
    plane_course_segments = a * 42;
    sv = arc_file;

    request_disk(1);
    arc_file = Open("DT1:plane.arc", 1005L);
    arc_read_index(arc_file);
    plane_load_course_scene_assets();
    LoadIT(61, &flight_player_plane_sprite);
    LoadIT(62, &flight_day_calendar_sprite);
    LoadIT(63, &flight_progress_bar_sprite);
    LoadIT(64, &flight_progress_player_sprite);
    LoadIT(65, &flight_level_plane_sprite);
    LoadIT(66, &flight_exhaust_puff_sprite);
    LoadIT(67, &flight_airport_sign_sprite);
    flight_day_calendar_sprite = 8;
    flight_day_calendar_sprite_y = 0xb2;
    flight_progress_bar_sprite = 0x48;
    flight_progress_bar_sprite_y = 0xb9;
    play_sound(0);
    free_scene_sample_set();
    request_disk(1);
    load_scene_sample_set(5);
    request_disk(1);
    arc_read_index(arc_file);
    Close(arc_file);
    arc_file = sv;
    arc_read_index(arc_file);
    fade_palette_to_black();
    SetRast(screen_rast_port, 7L);
    switch_display_buffer();
    palette_fade_target = &plane_scene_palette;
    fade_palette_to_target(&plane_scene_palette);
    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    flight_rival_plane_sprite_y = 0x18;
    flight_rival_plane_sprite = 0;

    for (i = 0; i < 16; i++) {
        plane_side_slip_vectors[2 * i] = plane_heading_vectors[2 * i] * 0.6;
        plane_side_slip_vectors[2 * i + 1] = plane_heading_vectors[2 * i + 1] * 0.6;
    }
    plane_screen_x = 0.0;
    plane_screen_y = 139.0;
    play_sound(9);
    clear_input_direction_and_fire_state();

    for (;;) {
        p = (char *)plane_update_flight_state();
        t = (int)plane_speed;
        play_sound((t << 11) | 8);
        if (p == (char *)&flight_crashed_plane_sprite)
            goto CC2;
        ctr = ctr + 1;
        plane_scene_pass_count = ctr;
        if ((unsigned int)ctr > (unsigned int)60000)
            ctr = 60000;
        plane_draw_scrolling_frame(p);
        if (plane_reward_text_step != 0 && plane_reward_text_step < 8 && (plane_reward_text_step & 1)) {
            draw_text(0x90, 0x50, "$50", 4, 9);
            plane_reward_text_step = plane_reward_text_step + 1;
            if (plane_reward_text_step >= 16)
                plane_reward_text_step = 0;
        }
        switch_display_buffer();
        mode = plane_check_segment_interactions();
        key = poll_controller_and_keyboard_input();
        if (key & 0x80) {
            if (plane_speed < 14)
                plane_speed = plane_speed + 0.5;
            else
                plane_speed = plane_speed + -0.25;
        } else {
            if (plane_speed >= 0.01) {
                plane_speed = plane_speed + -0.15;
                if (plane_speed < 0)
                    plane_speed = 0.0;
            }
        }
        if ((key & 0x3f) == 1)
            plane_steer_up_pressed = 1;
        else if ((key & 0x3f) == 5)
            plane_steer_down_pressed = 1;

        if (mode == 0)
            goto L430;
        if (mode == 1) {
            plane_scroll_offset = 0;
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
            switch_display_buffer();
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
            play_sound(0x3c);
            plane_shake_scene_object();
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            switch_display_buffer();
            while (audio_channel_0_stream != 0)
                ;
            goto CC2;
        }
        goto CC2;

    L430:
        if (plane_whale_spout_hit != 0) {
            plane_speed = 0.5;
            if (plane_whale_spout_hit == 1)
                j = 8;
            else if (plane_whale_spout_hit == 2)
                j = 13;
            p = (char *)&flight_player_plane_sprite;
            ((struct Blob *)p)->b52 = plane_heading_low_byte;
            for (i = 0; i < j; i++) {
                plane_screen_y = plane_screen_y + -5;
                ((struct Blob *)p)->w2 = (int)plane_screen_y;
                plane_draw_scrolling_frame(p);
                switch_display_buffer();
            }
            plane_whale_spout_hit = 0;
            continue;
        }
        if (plane_collision_recovery_pending != 0) {
            plane_heading = 0;
            play_sound(0x2f);
            for (j = 0; j < 6; j++) {
                flight_plane_in_beam_sprite = flight_saucer_beam_sprite + 18;
                flight_plane_in_beam_sprite_y = flight_saucer_beam_sprite_y + 22;
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_and_check_segment_objects(plane_current_segment);
                switch_display_buffer();
            }
            k = (unsigned int)next_random_number() % 20;
            if (k < 6)
                k = 6;
            plane_first_visible_segment = plane_first_visible_segment - k;
            plane_scroll_offset = 0;
            if (plane_first_visible_segment < 0)
                plane_first_visible_segment = 0;
            plane_current_segment = plane_first_visible_segment;
            plane_scroll_offset = 0;
            flight_saucer_sprite = 0;
            flight_saucer_beam_sprite = flight_saucer_sprite + 7;
            flight_plane_in_beam_sprite = flight_saucer_beam_sprite + 18;
            i = -20;
            flight_saucer_sprite_y = i;
            flight_saucer_beam_sprite_y = flight_saucer_sprite_y + flight_saucer_sprite_frame_rows - 11;
            flight_plane_in_beam_sprite_y = flight_saucer_beam_sprite_y + 22;
            plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
            draw_masked_sprite(&flight_saucer_sprite);
            draw_masked_sprite(&flight_saucer_beam_sprite);
            draw_masked_sprite(&flight_plane_in_beam_sprite);
            plane_draw_and_check_segment_objects(plane_first_visible_segment);
            palette_cycle_countdown_step = 0;
            palette_cycle_callback_index = 0;
            fade_palette_to_black();
            switch_display_buffer();
            palette_fade_target = &plane_scene_palette;
            fade_palette_to_target(&plane_scene_palette);
            while (i < 50) {
                flight_saucer_sprite_y = i;
                flight_saucer_beam_sprite_y = flight_saucer_sprite_y + flight_saucer_sprite_frame_rows - 11;
                flight_plane_in_beam_sprite_y = flight_saucer_beam_sprite_y + 22;
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_and_check_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
                i = i + 6;
            }
            for (j = 0; j <= 5; j++) {
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                if (j < 3)
                    draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_and_check_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
            }
            plane_screen_x = (float)flight_plane_in_beam_sprite;
            plane_screen_y = (float)flight_plane_in_beam_sprite_y;
            flight_player_plane_sprite_frame = plane_heading_low_byte;
            flight_player_plane_sprite.w0 = (int)plane_screen_x;
            flight_player_plane_sprite_y = (int)plane_screen_y;
            while (i > -52) {
                plane_draw_scrolling_frame(&flight_player_plane_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_player_plane_sprite);
                plane_draw_and_check_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
                i = i - 6;
                flight_saucer_sprite_y = i;
            }
            if (plane_speed < 3)
                plane_speed = 3.0;
            plane_collision_recovery_pending = 0;
            plane_caught_in_power_line = 0;
            plane_steer_down_pressed = 0;
            plane_steer_up_pressed = 0;
            clear_input_direction_and_fire_state();
            continue;
        }
        if (plane_caught_in_power_line == 0)
            continue;
        if (plane_heading < 5 || plane_heading > 11) {
            k = 20;
            plane_heading = 0;
        } else {
            plane_heading = 8;
            k = 5;
        }
        flight_player_plane_sprite_frame = plane_heading_low_byte;
        *(char *)screen_foreground_pen = 7;
        play_sound(0x2c);
        while (plane_speed > 0) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_PAIR()
            plane_draw_and_check_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_and_check_segment_objects(plane_current_segment + 1);
            switch_display_buffer();
            plane_screen_x += plane_heading_vectors[2 * plane_heading] * plane_speed;
            plane_screen_y -= plane_heading_vectors[2 * plane_heading + 1] * plane_speed;
            if (plane_screen_x >= 288) {
                plane_screen_x = 288.0;
                plane_speed = 1.0;
                break;
            }
            if (plane_screen_x <= 0) {
                plane_screen_x = 0.0;
                plane_speed = 1.0;
                break;
            }
            flight_player_plane_sprite.w0 = (int)plane_screen_x;
            flight_player_plane_sprite_y = (int)plane_screen_y;
            plane_speed = plane_speed + -1;
        }
        for (j = 0; j < 3; j++) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_PAIR()
            plane_draw_and_check_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_and_check_segment_objects(plane_current_segment + 1);
            switch_display_buffer();
        }
        if (plane_heading == 0) {
            plane_heading = 8;
            i = plane_power_line_2_x - 20;
            j = (int)plane_screen_x;
            k = 20;
        } else {
            plane_heading = 0;
            i = -(plane_power_line_2_x + 32);
            j = (int)(-plane_screen_x);
            k = 5;
        }
        flight_player_plane_sprite_frame = plane_heading_low_byte;
        play_sound(0x3d);
        while (j > i) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_PAIR()
            plane_draw_and_check_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_and_check_segment_objects(plane_current_segment + 1);
            switch_display_buffer();
            plane_screen_x += plane_heading_vectors[2 * plane_heading] * plane_speed;
            plane_screen_y -= plane_heading_vectors[2 * plane_heading + 1] * plane_speed;
            if (plane_screen_x >= 288) {
                plane_screen_x = 288.0;
                break;
            }
            if (plane_screen_x <= 0) {
                plane_screen_x = 0.0;
                break;
            }
            if (j <= 0)
                j = (int)(-plane_screen_x);
            else
                j = (int)plane_screen_x;
            flight_player_plane_sprite.w0 = (int)plane_screen_x;
            flight_player_plane_sprite_y = (int)plane_screen_y;
            plane_speed = plane_speed + 1;
        }
        play_sound(0x30);
        plane_caught_in_power_line = 0;
        plane_steer_down_pressed = 0;
        plane_steer_up_pressed = 0;
        clear_input_direction_and_fire_state();
        continue;
    }

CC2:
    if (mode == 2) {
        st = 2;
    } else if (p == (char *)&flight_crashed_plane_sprite) {
        play_sound(0);
        flight_crash_smoke_sprite = (int)(plane_screen_x + -3);
        flight_crash_smoke_sprite_y = (int)(plane_screen_y + -21);
        Delay(5L);
        play_sound(0x2b);
        for (i = 0; i <= 24; i++) {
            plane_draw_scrolling_frame(&flight_crashed_plane_sprite);
            flight_crash_smoke_sprite_frame = i % 3;
            if (i < 13)
                flight_crashed_plane_sprite_frame = i / 3;
            draw_masked_sprite(&flight_crashed_plane_sprite);
            draw_masked_sprite(&flight_crash_smoke_sprite);
            switch_display_buffer();
        }
        st = 0;
    } else {
        st = 1;
    }

D8E:
    free_bitmap_planes(&flight_player_plane_sprite_planes, flight_player_plane_sprite_bitmap_bytes_per_row, flight_player_plane_sprite_bitmap_rows);
    for (i = 0; i < 17; i++)
        free_bitmap(plane_object_bitmaps[i]);
    for (i = 0; i < 2; i++) {
        free_bitmap_planes(RECA(flight_cloud_sprites_planes, i), RECW(flight_cloud_sprites_bitmap_bytes_per_row, i), RECW(flight_cloud_sprites_bitmap_rows, i));
        free_bitmap_planes(RECA(flight_piano_sprite_planes, i), RECW(flight_piano_sprite_bitmap_bytes_per_row, i), RECW(flight_piano_sprite_bitmap_rows, i));
        free_bitmap_planes(RECA(flight_refrigerator_sprite_planes, i), RECW(flight_refrigerator_sprite_bitmap_bytes_per_row, i), RECW(flight_refrigerator_sprite_bitmap_rows, i));
        free_bitmap_planes(RECA(flight_shed_1_sprite_planes, i), RECW(flight_shed_1_sprite_bitmap_bytes_per_row, i), RECW(flight_shed_1_sprite_bitmap_rows, i));
        if (plane_course_has_storm != 0)
            free_bitmap_planes(RECA(flight_storm_cloud_sprites_planes, i), RECW(flight_storm_cloud_sprites_bitmap_bytes_per_row, i), RECW(flight_storm_cloud_sprites_bitmap_rows, i));
    }
    free_bitmap_planes(&flight_anvil_sprite_planes, flight_anvil_sprite_bitmap_bytes_per_row, flight_anvil_sprite_bitmap_rows);
    free_bitmap_planes(&flight_ten_ton_weight_sprite_planes, flight_ten_ton_weight_sprite_bitmap_bytes_per_row, flight_ten_ton_weight_sprite_bitmap_rows);
    free_bitmap_planes(&flight_balloon_sprite_planes, flight_balloon_sprite_bitmap_bytes_per_row, flight_balloon_sprite_bitmap_rows);
    free_bitmap_planes(&flight_rocket_sprite_planes, flight_rocket_sprite_bitmap_bytes_per_row, flight_rocket_sprite_bitmap_rows);
    free_bitmap_planes(&flight_balloon_basket_sprite_planes, flight_balloon_basket_sprite_bitmap_bytes_per_row, flight_balloon_basket_sprite_bitmap_rows);
    free_bitmap_planes(&flight_balloon_throwing_basket_sprite_planes, flight_balloon_throwing_basket_sprite_bitmap_bytes_per_row, flight_balloon_throwing_basket_sprite_bitmap_rows);
    if (plane_course_has_storm != 0) {
        free_bitmap_planes(&flight_small_lightning_sprite_planes, flight_small_lightning_sprite_bitmap_bytes_per_row, flight_small_lightning_sprite_bitmap_rows);
        free_bitmap_planes(&flight_large_lightning_sprite_planes, flight_large_lightning_sprite_bitmap_bytes_per_row, flight_large_lightning_sprite_bitmap_rows);
    }
    if (plane_course_has_radio_tower != 0)
        free_bitmap(flight_radio_tower_bitmap);
    if (plane_course_has_mountain != 0)
        free_bitmap(flight_mountain_bitmap);
    if (plane_course_has_saucer != 0) {
        free_bitmap_planes(&flight_saucer_sprite_planes, flight_saucer_sprite_bitmap_bytes_per_row, flight_saucer_sprite_bitmap_rows);
        free_bitmap_planes(&flight_plane_in_beam_sprite_planes, flight_plane_in_beam_sprite_bitmap_bytes_per_row, flight_plane_in_beam_sprite_bitmap_rows);
        free_bitmap_planes(&flight_saucer_beam_sprite_planes, flight_saucer_beam_sprite_bitmap_bytes_per_row, flight_saucer_beam_sprite_bitmap_rows);
    }
    free_bitmap_planes(&flight_progress_bar_sprite_planes, flight_progress_bar_sprite_bitmap_bytes_per_row, flight_progress_bar_sprite_bitmap_rows);
    free_bitmap_planes(&flight_progress_player_sprite_planes, flight_progress_player_sprite_bitmap_bytes_per_row, flight_progress_player_sprite_bitmap_rows);
    free_bitmap_planes(&flight_whale_spout_1_sprite_planes, flight_whale_spout_1_sprite_bitmap_bytes_per_row, flight_whale_spout_1_sprite_bitmap_rows);
    free_bitmap_planes(&flight_whale_spout_2_sprite_planes, flight_whale_spout_2_sprite_bitmap_bytes_per_row, flight_whale_spout_2_sprite_bitmap_rows);
    free_bitmap_planes(&flight_whale_1_sprite_planes, flight_whale_1_sprite_bitmap_bytes_per_row, flight_whale_1_sprite_bitmap_rows);
    free_bitmap_planes(&flight_whale_2_sprite_planes, flight_whale_2_sprite_bitmap_bytes_per_row, flight_whale_2_sprite_bitmap_rows);
    free_bitmap_planes(&flight_whale_3_sprite_planes, flight_whale_3_sprite_bitmap_bytes_per_row, flight_whale_3_sprite_bitmap_rows);
    free_bitmap_planes(&flight_barn_sprite_planes, flight_barn_sprite_bitmap_bytes_per_row, flight_barn_sprite_bitmap_rows);
    free_bitmap_planes(&flight_power_lines_sprite_planes, flight_power_lines_sprite_bitmap_bytes_per_row, flight_power_lines_sprite_bitmap_rows);
    free_bitmap_planes(&flight_crashed_plane_sprite_planes, flight_crashed_plane_sprite_bitmap_bytes_per_row, flight_crashed_plane_sprite_bitmap_rows);
    free_bitmap_planes(&flight_crash_smoke_sprite_planes, flight_crash_smoke_sprite_bitmap_bytes_per_row, flight_crash_smoke_sprite_bitmap_rows);
    free_bitmap_planes(&flight_explosion_sprite_planes, flight_explosion_sprite_bitmap_bytes_per_row, flight_explosion_sprite_bitmap_rows);
    free_bitmap_planes(&flight_rocket_launcher_sprite_planes, flight_rocket_launcher_sprite_bitmap_bytes_per_row, flight_rocket_launcher_sprite_bitmap_rows);
    free_bitmap_planes(&flight_water_splash_sprite_planes, flight_water_splash_sprite_bitmap_bytes_per_row, flight_water_splash_sprite_bitmap_rows);
    if (plane_races_rival != 0) {
        free_bitmap_planes(&flight_rival_plane_sprite_planes, flight_rival_plane_sprite_bitmap_bytes_per_row, flight_rival_plane_sprite_bitmap_rows);
        free_bitmap_planes(&flight_progress_rival_sprite_planes, flight_progress_rival_sprite_bitmap_bytes_per_row, flight_progress_rival_sprite_bitmap_rows);
    }
    free_bitmap_planes(&flight_exhaust_puff_sprite_planes, flight_exhaust_puff_sprite_bitmap_bytes_per_row, flight_exhaust_puff_sprite_bitmap_rows);
    free_bitmap_planes(&flight_level_plane_sprite_planes, flight_level_plane_sprite_bitmap_bytes_per_row, flight_level_plane_sprite_bitmap_rows);
    if (st == 1) {
        if ((unsigned int)ctr < (unsigned int)(plane_course_segments * 5))
            c1c = -1;
        else if ((unsigned int)ctr > (unsigned int)(plane_course_segments * 11))
            c1c = 1;
    }
    game_day = c1b;
    game_day = game_day + c1c + a;
    for (i = 0; i <= 1; i++) {
        draw_masked_sprite(&flight_day_calendar_sprite);
        if (game_day < 10)
            draw_decimal_value(0x12, 0xb8, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
        else
            draw_decimal_value(0x0e, 0xb8, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
        switch_display_buffer();
    }
    free_bitmap_planes(&flight_day_calendar_sprite_planes, flight_day_calendar_sprite_bitmap_bytes_per_row, flight_day_calendar_sprite_bitmap_rows);
    free_bitmap_planes(&flight_wind_sock_sprite_planes, flight_wind_sock_sprite_bitmap_bytes_per_row, flight_wind_sock_sprite_bitmap_rows);
    free_bitmap_planes(&flight_airport_sign_sprite_planes, flight_airport_sign_sprite_bitmap_bytes_per_row, flight_airport_sign_sprite_bitmap_rows);
    play_sound(0);
    free_scene_sample_set();
    request_disk(1);
    if (st == 0) {
        i = (unsigned int)next_random_number() % 3;
        switch (i) {
        case 0:
            load_scene_sample_set(6);
            break;
        case 1:
            load_scene_sample_set(19);
            break;
        case 2:
            load_scene_sample_set(20);
            break;
        }
        palette_cycle_countdown_step = 0;
        palette_cycle_callback_index = 0;
        fade_palette_to_black();
        play_sound(0x77);
        Delay(0x32L);
        while (audio_channel_0_stream != 0)
            ;
        free_scene_sample_set();
    }
    palette_cycle_countdown_step = 0;
    palette_cycle_callback_index = 0;
    request_disk(1);
    arc_file = sv;
    arc_read_index(arc_file);
    if (st == 2)
        st = 0;
    keyboard_direction_input_enabled = 1;
    return st;
}
