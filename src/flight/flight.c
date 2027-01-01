/* Flight overlay (ov05), in original address order: the plane between two places. Readability grouping
 * only; no claim of historical source filenames or original object/TU boundaries.
 *
 * A course is 42 segments of 80 pixels for each day of the journey; four are on the screen. Each has a
 * kind of ground and may have objects. The heading is one of 16, 0 to the right and 4 straight up.
 */

#include "game.h"

#define SEGMENT_WIDTH 80
#define SEGMENTS_A_DAY 42
#define GROUND_Y 176

/* Grounds, by their picture. The hilly ones come in pairs, a left and a right half. */
#define PLAIN 0
#define HILL_UNDER_MOUNTAIN 11
#define WATER 12
#define RIGHT_SHORE 13
#define LEFT_SHORE 14
#define RUNWAY 15
#define END_OF_RUNWAY 16
#define SEA 21
#define MIXED 20

/* Objects, by their picture. */
#define BALLOON 17
#define BASKET 18
#define PIANO 20
#define REFRIGERATOR 22
#define ANVIL 24
#define TEN_TON_WEIGHT 25
#define SHED_AT_START 26
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define SAUCER 29
#define BEAM 31
#define ROCKET 32
#define CLOUD 33
#define OTHER_CLOUD 34
#define MOUNTAIN 35
#define OTHER_MOUNTAIN 36
#define STORM_CLOUD 40
#define OTHER_STORM_CLOUD 41
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define SMALL_SPOUT 44
#define LARGE_SPOUT 45
#define WHALE 46
#define BARN 49
#define POWER_LINES 52
#define ROCKET_LAUNCHER 56
#define WIND_SOCK 58

/* What plane_check_contacts found, and how a flight ends. */
#define NOTHING 0
#define REACHED_SHED 1
#define RIVAL_WAS_FASTER 2
#define CRASHED 0

struct Segment {
    int ground;
    int first_object;
};

/* The objects of a segment follow one another. A rocket stands behind its launcher, a balloon before its
 * basket and its load, a storm cloud before its two bolts of lightning; they use each other's fields.
 */
struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};

struct Size {
    int width, height;
};

struct Sprite *plane_update_flight_state();
extern struct Segment plane_segments[130];
extern struct FlightObject plane_objects[260];
extern long plane_ground_bitmaps[17];
extern int plane_course_segments, plane_first_visible_segment, plane_current_segment, plane_scroll_offset;
extern int plane_day_counted_segment, plane_passes;

extern float plane_screen_x, plane_screen_y, plane_speed;
extern float plane_heading_vectors[32], plane_side_slip_vectors[32];
extern int plane_heading;
extern int plane_steer_up_pressed, plane_steer_down_pressed;
extern char plane_propeller_frame, plane_ground_bounces;
extern int plane_collision_top, plane_collision_bottom, plane_collision_left, plane_collision_right;
extern char plane_heading_left_collision_offsets[16], plane_heading_top_collision_offsets[16];
extern char plane_heading_right_collision_offsets[16], plane_heading_bottom_collision_offsets[16];

extern char plane_races_rival;
extern int plane_rival_segment, plane_rival_segment_offset;

/* What an object did to the plane. */
extern char plane_whale_spout_hit, plane_is_caught_by_beam, plane_caught_in_power_line, plane_beam_passes;
extern int plane_is_in_barn, plane_barn_is_paid, plane_barn_left, plane_barn_right, plane_barn_roof_y;
extern int plane_power_line_1_x, plane_power_line_1_y, plane_power_line_2_x, plane_power_line_2_y;
extern int plane_last_contact_segment, plane_last_contact_type, plane_unused_0a90;
extern char plane_reward_text_step;
extern char plane_course_has_storm, plane_course_has_mountain, plane_course_has_radio_tower, plane_course_has_saucer;

extern char plane_scene_palette[1];
extern struct Size *flight_mountain_bitmap, *flight_radio_tower_bitmap;
extern struct Sprite flight_player_plane_sprite, flight_level_plane_sprite, flight_crashed_plane_sprite, flight_plane_in_beam_sprite;
extern struct Sprite flight_exhaust_puff_sprite, flight_crash_smoke_sprite, flight_water_splash_sprite, flight_rival_plane_sprite;
extern struct Sprite flight_day_calendar_sprite, flight_progress_bar_sprite, flight_progress_player_sprite, flight_progress_rival_sprite;
extern struct Sprite flight_shed_1_sprite, flight_shed_2_sprite, flight_airport_sign_sprite, flight_wind_sock_sprite, flight_barn_sprite;
extern struct Sprite flight_cloud_sprites[2], flight_storm_cloud_sprites[2], flight_small_lightning_sprite, flight_large_lightning_sprite;
extern struct Sprite flight_balloon_sprite, flight_balloon_basket_sprite, flight_balloon_throwing_basket_sprite;
extern struct Sprite flight_piano_sprite, flight_broken_piano_sprite, flight_refrigerator_sprite, flight_open_refrigerator_sprite;
extern struct Sprite flight_anvil_sprite, flight_ten_ton_weight_sprite;
extern struct Sprite flight_rocket_sprite, flight_rocket_launcher_sprite, flight_explosion_sprite, flight_power_lines_sprite;
extern struct Sprite flight_whale_1_sprite, flight_whale_2_sprite, flight_whale_3_sprite, flight_whale_spout_1_sprite, flight_whale_spout_2_sprite;
extern struct Sprite flight_saucer_sprite, flight_saucer_beam_sprite;

#define LOW_BYTE(value) ((char *)&value)[1]
#define PIXELS(sprite) sprite.frame_bytes_per_row << to_pixels
#define SET_CHANCES(mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn) \
    plane_set_chances(&mountain_chance, &saucer_chance, &cloud_chance, &storm_chance, &whale_chance, \
                      &lines_chance, &rocket_chance, &tower_chance, &balloon_chance, &barn_chance, \
                      mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn)
#define DRAW_CAUGHT_LINES() \
    DRAW_LINE(plane_power_line_1_x, plane_power_line_1_y, (int)plane_screen_x + k, (int)plane_screen_y + 20); \
    DRAW_LINE(plane_power_line_2_x, plane_power_line_2_y, (int)plane_screen_x + k, (int)plane_screen_y + 20)

/* One journey of so many days, alone or in a race with the rival. The result is 1 when the plane reached the
 * shed: 0 after a crash or when the rival was faster. A fast flight saves a day, a slow one costs one. */
plane_scene(days, has_rival)
int days;
char has_rival;
{
    int key;
    int contact;
    int i;
    int j;
    int k;
    int speed;
    struct Sprite *plane;
    long main_archive;
    char unused;
    int passes;
    int result;
    char day_at_start;
    char extra_days;

    keyboard_direction_input_enabled = 0;
    unread_scene_flag = 0;
    passes = 0;
    plane_reward_text_step = 0;
    extra_days = 0;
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
    plane_is_caught_by_beam = 0;
    plane_whale_spout_hit = 0;
    contact = 0;
    unused = 0;
    plane_day_counted_segment = 0;
    day_at_start = game_day;
    plane_rival_segment_offset = 0;
    plane_scroll_offset = 0;
    plane_rival_segment = 0;
    plane_races_rival = has_rival;
    plane_course_segments = days * SEGMENTS_A_DAY;
    main_archive = arc_file;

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
    flight_day_calendar_sprite.x = 8;
    flight_day_calendar_sprite.y = 178;
    flight_progress_bar_sprite.x = 72;
    flight_progress_bar_sprite.y = 185;
    play_sound(NO_SOUND);
    free_scene_sample_set();
    request_disk(1);
    load_scene_sample_set(5);
    request_disk(1);
    arc_read_index(arc_file);
    Close(arc_file);
    arc_file = main_archive;
    arc_read_index(arc_file);
    fade_palette_to_black();
    SetRast(screen_rast_port, 7L);
    switch_display_buffer();
    palette_fade_target = plane_scene_palette;
    fade_palette_to_target(plane_scene_palette);
    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    flight_rival_plane_sprite.y = 24;
    flight_rival_plane_sprite.x = 0;

    for (i = 0; i < 16; i++) {
        plane_side_slip_vectors[2 * i] = plane_heading_vectors[2 * i] * 0.6;
        plane_side_slip_vectors[2 * i + 1] = plane_heading_vectors[2 * i + 1] * 0.6;
    }
    plane_screen_x = 0.0;
    plane_screen_y = 139.0;
    play_sound(9);
    clear_input_direction_and_fire_state();

    for (;;) {
        plane = plane_update_flight_state();
        speed = (int)plane_speed;
        play_sound((speed << 11) | 8);
        if (plane == &flight_crashed_plane_sprite)
            goto flight_is_over;
        passes = passes + 1;
        plane_passes = passes;
        if ((unsigned int)passes > (unsigned int)60000)
            passes = 60000;
        plane_draw_scrolling_frame(plane);
        if (plane_reward_text_step != 0 && plane_reward_text_step < 8 && (plane_reward_text_step & 1)) {
            draw_text(144, 80, "$50", 4, 9);
            plane_reward_text_step = plane_reward_text_step + 1;
            if (plane_reward_text_step >= 16)
                plane_reward_text_step = 0;
        }
        switch_display_buffer();
        contact = plane_check_contacts();
        key = poll_controller_and_keyboard_input();
        if (key & 128) {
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
        if ((key & 63) == 1)
            plane_steer_up_pressed = 1;
        else if ((key & 63) == 5)
            plane_steer_down_pressed = 1;

        if (contact == 0)
            goto no_contact;
        if (contact == 1) {
            plane_scroll_offset = 0;
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            KEEP_SCREEN_AS_BACKGROUND();
            switch_display_buffer();
            DRAW_BACKGROUND();
            play_sound(60);
            plane_roll_into_shed();
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            switch_display_buffer();
            WAIT_FOR_SOUND();
            goto flight_is_over;
        }
        goto flight_is_over;

    no_contact:
        if (plane_whale_spout_hit != 0) {
            plane_speed = 0.5;
            if (plane_whale_spout_hit == 1)
                j = 8;
            else if (plane_whale_spout_hit == 2)
                j = 13;
            plane = &flight_player_plane_sprite;
            plane->frame = LOW_BYTE(plane_heading);
            for (i = 0; i < j; i++) {
                plane_screen_y = plane_screen_y + -5;
                plane->y = (int)plane_screen_y;
                plane_draw_scrolling_frame(plane);
                switch_display_buffer();
            }
            plane_whale_spout_hit = 0;
            continue;
        }
        if (plane_is_caught_by_beam != 0) {
            plane_heading = 0;
            play_sound(47);
            for (j = 0; j < 6; j++) {
                flight_plane_in_beam_sprite.x = flight_saucer_beam_sprite.x + 18;
                flight_plane_in_beam_sprite.y = flight_saucer_beam_sprite.y + 22;
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_segment_objects(plane_current_segment);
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
            flight_saucer_sprite.x = 0;
            flight_saucer_beam_sprite.x = flight_saucer_sprite.x + 7;
            flight_plane_in_beam_sprite.x = flight_saucer_beam_sprite.x + 18;
            i = -20;
            flight_saucer_sprite.y = i;
            flight_saucer_beam_sprite.y = flight_saucer_sprite.y + flight_saucer_sprite.frame_rows - 11;
            flight_plane_in_beam_sprite.y = flight_saucer_beam_sprite.y + 22;
            plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
            draw_masked_sprite(&flight_saucer_sprite);
            draw_masked_sprite(&flight_saucer_beam_sprite);
            draw_masked_sprite(&flight_plane_in_beam_sprite);
            plane_draw_segment_objects(plane_first_visible_segment);
            palette_cycle_countdown_step = 0;
            palette_cycle_callback_index = 0;
            fade_palette_to_black();
            switch_display_buffer();
            palette_fade_target = plane_scene_palette;
            fade_palette_to_target(plane_scene_palette);
            while (i < 50) {
                flight_saucer_sprite.y = i;
                flight_saucer_beam_sprite.y = flight_saucer_sprite.y + flight_saucer_sprite.frame_rows - 11;
                flight_plane_in_beam_sprite.y = flight_saucer_beam_sprite.y + 22;
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
                i = i + 6;
            }
            for (j = 0; j <= 5; j++) {
                plane_draw_scrolling_frame(&flight_plane_in_beam_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                if (j < 3)
                    draw_masked_sprite(&flight_saucer_beam_sprite);
                draw_masked_sprite(&flight_plane_in_beam_sprite);
                plane_draw_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
            }
            plane_screen_x = (float)flight_plane_in_beam_sprite.x;
            plane_screen_y = (float)flight_plane_in_beam_sprite.y;
            flight_player_plane_sprite.frame = LOW_BYTE(plane_heading);
            flight_player_plane_sprite.x = (int)plane_screen_x;
            flight_player_plane_sprite.y = (int)plane_screen_y;
            while (i > -52) {
                plane_draw_scrolling_frame(&flight_player_plane_sprite);
                draw_masked_sprite(&flight_saucer_sprite);
                draw_masked_sprite(&flight_player_plane_sprite);
                plane_draw_segment_objects(plane_first_visible_segment);
                switch_display_buffer();
                i = i - 6;
                flight_saucer_sprite.y = i;
            }
            if (plane_speed < 3)
                plane_speed = 3.0;
            plane_is_caught_by_beam = 0;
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
        flight_player_plane_sprite.frame = LOW_BYTE(plane_heading);
        *screen_foreground_pen = 7;
        play_sound(44);
        while (plane_speed > 0) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_CAUGHT_LINES();
            plane_draw_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_segment_objects(plane_current_segment + 1);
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
            flight_player_plane_sprite.x = (int)plane_screen_x;
            flight_player_plane_sprite.y = (int)plane_screen_y;
            plane_speed = plane_speed + -1;
        }
        for (j = 0; j < 3; j++) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_CAUGHT_LINES();
            plane_draw_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_segment_objects(plane_current_segment + 1);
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
        flight_player_plane_sprite.frame = LOW_BYTE(plane_heading);
        play_sound(61);
        while (j > i) {
            plane_draw_scrolling_frame(&flight_player_plane_sprite);
            DRAW_CAUGHT_LINES();
            plane_draw_segment_objects(plane_current_segment);
            if (plane_current_segment - plane_first_visible_segment < 3)
                plane_draw_segment_objects(plane_current_segment + 1);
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
            flight_player_plane_sprite.x = (int)plane_screen_x;
            flight_player_plane_sprite.y = (int)plane_screen_y;
            plane_speed = plane_speed + 1;
        }
        play_sound(48);
        plane_caught_in_power_line = 0;
        plane_steer_down_pressed = 0;
        plane_steer_up_pressed = 0;
        clear_input_direction_and_fire_state();
        continue;
    }

flight_is_over:
    if (contact == 2) {
        result = 2;
    } else if (plane == &flight_crashed_plane_sprite) {
        play_sound(NO_SOUND);
        flight_crash_smoke_sprite.x = (int)(plane_screen_x + -3);
        flight_crash_smoke_sprite.y = (int)(plane_screen_y + -21);
        Delay(5L);
        play_sound(43);
        for (i = 0; i <= 24; i++) {
            plane_draw_scrolling_frame(&flight_crashed_plane_sprite);
            flight_crash_smoke_sprite.frame = i % 3;
            if (i < 13)
                flight_crashed_plane_sprite.frame = i / 3;
            draw_masked_sprite(&flight_crashed_plane_sprite);
            draw_masked_sprite(&flight_crash_smoke_sprite);
            switch_display_buffer();
        }
        result = 0;
    } else {
        result = 1;
    }

land:
    FREE_SPRITE(flight_player_plane_sprite);
    for (i = 0; i < 17; i++)
        free_bitmap(plane_ground_bitmaps[i]);
    for (i = 0; i < 2; i++) {
        FREE_SPRITE(flight_cloud_sprites[i]);
        FREE_SPRITE((&flight_piano_sprite)[i]);
        FREE_SPRITE((&flight_refrigerator_sprite)[i]);
        FREE_SPRITE((&flight_shed_1_sprite)[i]);
        if (plane_course_has_storm != 0)
            FREE_SPRITE(flight_storm_cloud_sprites[i]);
    }
    FREE_SPRITE(flight_anvil_sprite);
    FREE_SPRITE(flight_ten_ton_weight_sprite);
    FREE_SPRITE(flight_balloon_sprite);
    FREE_SPRITE(flight_rocket_sprite);
    FREE_SPRITE(flight_balloon_basket_sprite);
    FREE_SPRITE(flight_balloon_throwing_basket_sprite);
    if (plane_course_has_storm != 0) {
        FREE_SPRITE(flight_small_lightning_sprite);
        FREE_SPRITE(flight_large_lightning_sprite);
    }
    if (plane_course_has_radio_tower != 0)
        free_bitmap(flight_radio_tower_bitmap);
    if (plane_course_has_mountain != 0)
        free_bitmap(flight_mountain_bitmap);
    if (plane_course_has_saucer != 0) {
        FREE_SPRITE(flight_saucer_sprite);
        FREE_SPRITE(flight_plane_in_beam_sprite);
        FREE_SPRITE(flight_saucer_beam_sprite);
    }
    FREE_SPRITE(flight_progress_bar_sprite);
    FREE_SPRITE(flight_progress_player_sprite);
    FREE_SPRITE(flight_whale_spout_1_sprite);
    FREE_SPRITE(flight_whale_spout_2_sprite);
    FREE_SPRITE(flight_whale_1_sprite);
    FREE_SPRITE(flight_whale_2_sprite);
    FREE_SPRITE(flight_whale_3_sprite);
    FREE_SPRITE(flight_barn_sprite);
    FREE_SPRITE(flight_power_lines_sprite);
    FREE_SPRITE(flight_crashed_plane_sprite);
    FREE_SPRITE(flight_crash_smoke_sprite);
    FREE_SPRITE(flight_explosion_sprite);
    FREE_SPRITE(flight_rocket_launcher_sprite);
    FREE_SPRITE(flight_water_splash_sprite);
    if (plane_races_rival != 0) {
        FREE_SPRITE(flight_rival_plane_sprite);
        FREE_SPRITE(flight_progress_rival_sprite);
    }
    FREE_SPRITE(flight_exhaust_puff_sprite);
    FREE_SPRITE(flight_level_plane_sprite);
    if (result == 1) {
        if ((unsigned int)passes < (unsigned int)(plane_course_segments * 5))
            extra_days = -1;
        else if ((unsigned int)passes > (unsigned int)(plane_course_segments * 11))
            extra_days = 1;
    }
    game_day = day_at_start;
    game_day = game_day + extra_days + days;
    for (i = 0; i <= 1; i++) {
        draw_masked_sprite(&flight_day_calendar_sprite);
        if (game_day < 10)
            draw_decimal_value(18, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
        else
            draw_decimal_value(14, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
        switch_display_buffer();
    }
    FREE_SPRITE(flight_day_calendar_sprite);
    FREE_SPRITE(flight_wind_sock_sprite);
    FREE_SPRITE(flight_airport_sign_sprite);
    play_sound(NO_SOUND);
    free_scene_sample_set();
    request_disk(1);
    if (result == 0) {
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
        play_sound(119);
        Delay(50L);
        WAIT_FOR_SOUND();
        free_scene_sample_set();
    }
    palette_cycle_countdown_step = 0;
    palette_cycle_callback_index = 0;
    request_disk(1);
    arc_file = main_archive;
    arc_read_index(arc_file);
    if (result == 2)
        result = 0;
    keyboard_direction_input_enabled = 1;
    return result;
}

/* Draws the ground and everything over it, and moves what moves by itself: the rival and the objects. */
plane_draw_scrolling_frame(plane)
struct Sprite *plane;
{
    int i;
    int found_plane;
    int segment_x;
    int end_x;
    int skipped;
    int screen_x;
    int width;
    int segment;
    int unused;
    struct FlightObject *object;
    long ground_bitmap;
    struct Segment *entry;

    found_plane = 0;
    SetRast(screen_rast_port, 9L);
    plane_draw_flight_progress();
    segment_x = -plane_scroll_offset;
    if (plane_scroll_offset >= 0) {
        i = plane_first_visible_segment;
    } else {
        segment_x -= 80;
        i = plane_first_visible_segment - 1;
    }
    segment = i;
    entry = &plane_segments[i];
    while (segment_x < 320) {
        ground_bitmap = plane_ground_bitmaps[entry->ground];
        skipped = 0;
        segment_x &= -8;
        screen_x = segment_x;
        width = 80;
        if (segment_x < 0) {
            width = segment_x + 80;
            skipped = -segment_x;
            screen_x = 0;
        } else if (segment_x > 240) {
            width = 320 - segment_x;
        }
        if (width > 0) {
            if (entry->ground >= 1 && entry->ground <= 10)
                BltBitMap(ground_bitmap, (long)skipped, 0L, active_screen_bitmap, (long)screen_x, 144L,
                          (long)width, 32L, 192L, 255L, 0L);
            else
                BltBitMap(ground_bitmap, (long)skipped, 0L, active_screen_bitmap, (long)screen_x, 160L,
                          (long)width, 16L, 192L, 255L, 0L);
        }
        if (entry->first_object != -1) {
            object = &plane_objects[entry->first_object];
            while (object->segment == i) {
                object->x = segment_x;
                switch (object->type) {
                case MOUNTAIN:
                case OTHER_MOUNTAIN:
                    if (width > 0)
                        BltBitMap(flight_mountain_bitmap, (long)skipped, 0L, active_screen_bitmap,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case RADIO_TOWER:
                    if (width > 0)
                        BltBitMap(flight_radio_tower_bitmap, (long)skipped, 0L, active_screen_bitmap,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case ROCKET:
                    object->x = object->x + 32;
                    break;
                case SHED_AT_END:
                    object->x = object->x + 40;
                    break;
                default:
                    break;
                }
                object++;
            }
        }
        if (plane_races_rival) {
            if (plane_rival_segment == i) {
                if (i >= plane_course_segments - 3 && flight_rival_plane_sprite.y < 149)
                    flight_rival_plane_sprite.y += 5;
                flight_rival_plane_sprite.x = plane_rival_segment_offset + segment_x;
                draw_masked_sprite(&flight_rival_plane_sprite);
            }
            plane_rival_segment_offset += 2;
            if (plane_rival_segment_offset > 79) {
                plane_rival_segment_offset = 0;
                plane_rival_segment++;
            }
        }
        if (plane_course_segments - 2 == i)
            end_x = segment_x;
        segment_x += 80;
        if (plane_screen_x < (float)segment_x) {
            if (found_plane == 0) {
                found_plane = 1;
                plane_current_segment = i;
            }
        }
        i++;
        entry++;
    }
    while (segment < i) {
        plane_update_segment_actors(segment);
        if (segment == plane_current_segment) {
            if (plane_heading == 0) {
                if (plane != &flight_crashed_plane_sprite && plane != &flight_plane_in_beam_sprite &&
                    plane != &flight_water_splash_sprite) {
                    flight_level_plane_sprite.x = (int)plane_screen_x;
                    flight_level_plane_sprite.y = (int)(plane_screen_y + 9);
                    flight_level_plane_sprite.frame = plane_propeller_frame;
                    draw_masked_sprite(&flight_level_plane_sprite);
                    if (plane_speed > 3 && plane_speed < 7) {
                        flight_exhaust_puff_sprite.frame = plane_propeller_frame;
                        flight_exhaust_puff_sprite.x = (int)(plane_screen_x + -30);
                        flight_exhaust_puff_sprite.y = (int)(plane_screen_y + 12);
                        draw_masked_sprite(&flight_exhaust_puff_sprite);
                    }
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                } else {
                    draw_masked_sprite(plane);
                }
            } else {
                draw_masked_sprite(plane);
                if (plane_heading == 1) {
                    flight_exhaust_puff_sprite.frame = plane_propeller_frame;
                    flight_exhaust_puff_sprite.x = (int)(plane_screen_x + -28);
                    flight_exhaust_puff_sprite.y = (int)(plane_screen_y + 18);
                    draw_masked_sprite(&flight_exhaust_puff_sprite);
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                } else if (plane_heading == 2) {
                    flight_exhaust_puff_sprite.frame = plane_propeller_frame;
                    flight_exhaust_puff_sprite.x = (int)(plane_screen_x + -28);
                    flight_exhaust_puff_sprite.y = (int)(plane_screen_y + 22);
                    draw_masked_sprite(&flight_exhaust_puff_sprite);
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                }
            }
        }
        plane_draw_segment_objects(segment);
        if (plane_course_segments - 2 == segment++) {
            flight_airport_sign_sprite.x = end_x + 40;
            flight_airport_sign_sprite.y = 149;
            draw_masked_sprite(&flight_airport_sign_sprite);
        }
    }
}

/* Moves the plane by its speed and heading; climbing costs speed and diving gives it. Returns the sprite to
 * draw: the plane, or the wreck after the second hard landing. */
struct Sprite *plane_update_flight_state()
{
    struct Sprite *plane;
    int lowest_y;
    float old_x;
    float moved;
    int i;
    int flies_right;

    old_x = plane_screen_x;
    if (plane_speed != 0) {
        plane_screen_x += plane_heading_vectors[plane_heading * 2] * plane_speed;
        plane_screen_y -= plane_heading_vectors[plane_heading * 2 + 1] * plane_speed;
    }
    if (plane_heading > 8 && plane_heading < 16) {
        plane_screen_x += plane_side_slip_vectors[plane_heading * 2];
        plane_screen_y -= plane_side_slip_vectors[plane_heading * 2 + 1];
        if (plane_heading == 12)
            plane_speed = plane_speed + 0.6;
        else
            plane_speed = plane_speed + 0.4;
    }
    if (plane_heading > 0 && plane_heading < 8) {
        plane_screen_x -= plane_side_slip_vectors[plane_heading * 2];
        plane_screen_y += plane_side_slip_vectors[plane_heading * 2 + 1];
        if (plane_heading == 4)
            plane_speed = plane_speed + -0.4;
        else
            plane_speed = plane_speed + -0.17;
    }
    if (plane_heading >= 4 && plane_heading <= 12) {
        if (plane_steer_down_pressed > 0 && plane_speed > 0) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (plane_steer_up_pressed > 0 && plane_speed > 2) {
            plane_heading--;
            if (plane_heading < 0)
                plane_heading += 16;
        }
    } else {
        if (plane_steer_down_pressed > 0 && plane_speed > 2) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (plane_steer_up_pressed > 0 && plane_speed > 0) {
            plane_heading--;
            if (plane_heading < 0)
                plane_heading += 16;
        }
    }

    if (plane_current_segment < 2 || plane_current_segment > plane_course_segments - 2)
        lowest_y = 139;
    else
        lowest_y = 144;
    moved = plane_screen_x - old_x;
    plane_scroll_offset = (int)((float)plane_scroll_offset + moved);
    if (plane_heading > 4 && plane_heading < 12)
        flies_right = 0;
    else
        flies_right = 1;

    if (plane_screen_x > 90 && flies_right != 0 && plane_current_segment < plane_course_segments - 2) {
        plane_scroll_offset = (int)((float)plane_scroll_offset + moved);
        plane_screen_x = 90.0;
    } else if (plane_screen_x < 80 && flies_right == 0 && plane_first_visible_segment != 0) {
        plane_scroll_offset = (int)((float)plane_scroll_offset + moved);
        plane_screen_x = 80.0;
    } else if (plane_current_segment == plane_course_segments && plane_screen_x > 288 &&
               plane_first_visible_segment + 3 == plane_course_segments) {
        plane_scroll_offset = 0;
        plane_screen_x = 288.0;
        plane_heading = 8;
    } else if (plane_current_segment == 0 && flies_right == 0 && plane_screen_x < 0.0) {
        plane_screen_x = 0.0;
        plane_heading = 0;
        plane_scroll_offset = 0;
    }

    if (plane_scroll_offset > 79) {
        if (plane_first_visible_segment + 3 < plane_course_segments)
            plane_first_visible_segment++;
        plane_scroll_offset -= 80;
    } else if (plane_scroll_offset < -79) {
        plane_scroll_offset += 80;
        if (plane_first_visible_segment > 0)
            plane_first_visible_segment--;
    }

    if ((plane_first_visible_segment + 3 >= plane_course_segments && plane_screen_x > 80) ||
        (plane_first_visible_segment == 0 && plane_current_segment < 2 && flies_right == 0))
        plane_scroll_offset = 0;

    if (plane_speed < 3 && plane_screen_y < (float)lowest_y)
        plane_heading = plane_heading_nose_down(plane_heading);
    if (plane_screen_y < 0.0) {
        plane_heading = plane_heading_nose_down(plane_heading);
        plane_screen_y = 0.0;
    } else if (plane_screen_y > (float)lowest_y) {
        if (plane_current_segment >= plane_course_segments - 1 &&
            (plane_heading > 12 || plane_heading == 0)) {
            plane_heading = 0;
            plane_screen_y = (float)lowest_y;
        } else if (plane_ground_bounces > 1) {
            plane_speed = 0.0;
            plane_heading = 0;
            plane_screen_y = (float)lowest_y;
            plane = &flight_crashed_plane_sprite;
            plane->frame = 0;
            plane->x = (int)(plane_screen_x + 8);
            plane->y = (int)(plane_screen_y + -14);
            if (plane_segments[plane_current_segment].ground == WATER) {
                play_sound(58);
                flight_water_splash_sprite.x = (int)(plane_screen_x + -24);
                flight_water_splash_sprite.y = 176 - flight_water_splash_sprite.frame_rows - 8;
                for (i = 1; i < 4; i++) {
                    plane_draw_scrolling_frame(&flight_water_splash_sprite);
                    switch_display_buffer();
                }
                return plane;
            } else {
                play_sound(43);
                return plane;
            }
        } else {
            plane_ground_bounces++;
            plane_screen_y = (float)(lowest_y - 4);
            if (plane_heading > 11) {
                plane_heading = 1;
                if (plane_speed < 4)
                    plane_speed = 4.0;
            } else if (plane_heading > 7) {
                plane_heading = 7;
                if (plane_speed < 4)
                    plane_speed = 4.0;
            } else {
                plane_heading = 5;
                plane_speed = 5.0;
            }
            play_sound(66);
        }
    }

    plane = &flight_player_plane_sprite;
    plane->frame = LOW_BYTE(plane_heading);
    plane->x = (int)plane_screen_x;
    plane->y = (int)plane_screen_y;
    plane_collision_top = (int)((float)plane_heading_top_collision_offsets[plane_heading] + plane_screen_y);
    plane_collision_bottom =
        (int)((float)plane_heading_bottom_collision_offsets[plane_heading] + plane_screen_y);
    plane_collision_left = (int)((float)plane_heading_left_collision_offsets[plane_heading] + plane_screen_x);
    plane_collision_right =
        (int)((float)plane_heading_right_collision_offsets[plane_heading] + plane_screen_x);
    plane_steer_up_pressed = 0;
    plane_steer_down_pressed = 0;
    return plane;
}

/* The things that act by themselves: a balloon drops its load over the plane, a rocket starts from below, a
 * whale spouts and a saucer catches the plane in its beam. */
plane_update_segment_actors(segment_index)
int segment_index;
{
    long unused;
    struct FlightObject *object;
    struct Sprite *broken_load;
    struct Sprite *load;
    int distance;
    int load_y;
    long unused_too;

    if (plane_segments[segment_index].first_object == -1)
        return;
    object = &plane_objects[plane_segments[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case BALLOON:
            flight_balloon_sprite.x = object->x;
            distance = object->y + object->height;
            if (plane_screen_y > (distance + 6))
                object->y++;
            else if (plane_screen_y < (distance - 6))
                object->y--;
            flight_balloon_sprite.y = object->y;
            draw_masked_sprite(&flight_balloon_sprite);
            distance = (int)(plane_screen_x - object->x);
            load_y = object->y + object->height;
            if (object->state == 0 && distance > -100 && distance < 100 && plane_screen_y > load_y) {
                if (object[2].height + 12 < 160 - object[2].height) {
                    object[2].type = 2;
                    object->state = 1;
                    object[1].state = 2;
                }
            }
            if (object[2].state == PIANO) {
                load = &flight_piano_sprite;
                broken_load = &flight_broken_piano_sprite;
            } else if (object[2].state == REFRIGERATOR) {
                load = &flight_refrigerator_sprite;
                broken_load = &flight_open_refrigerator_sprite;
            } else if (object[2].state == ANVIL) {
                load = &flight_anvil_sprite;
                broken_load = &flight_anvil_sprite;
            } else {
                load = &flight_ten_ton_weight_sprite;
                broken_load = &flight_ten_ton_weight_sprite;
            }
            switch (object->state) {
            case 0:
                flight_balloon_basket_sprite.x = flight_balloon_sprite.x + 16;
                object[1].y = flight_balloon_sprite.y + flight_balloon_sprite.frame_rows;
                flight_balloon_basket_sprite.y = object[1].y;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                break;
            case 1:
                flight_balloon_throwing_basket_sprite.y =
                    flight_balloon_sprite.y + flight_balloon_sprite.frame_rows;
                flight_balloon_throwing_basket_sprite.x = flight_balloon_sprite.x + 16;
                load->x = flight_balloon_sprite.x + 8;
                object[2].y = flight_balloon_throwing_basket_sprite.y + 4;
                load->y = object[2].y;
                draw_masked_sprite(load);
                draw_masked_sprite(&flight_balloon_throwing_basket_sprite);
                if (--object[1].state == 0) {
                    play_sound(51);
                    object->state = 2;
                }
                break;
            case 2:
                flight_balloon_basket_sprite.x = flight_balloon_sprite.x + 16;
                object[1].y = flight_balloon_sprite.y + flight_balloon_sprite.frame_rows;
                flight_balloon_basket_sprite.y = object[1].y;
                object[2].y = object[2].y + ++object[2].type;
                if (object[2].y > 160 - object[2].height) {
                    object[2].y = 160 - (object[2].height >> 1);
                    if (plane_segments[segment_index].ground < 12) {
                        if (object[2].state == REFRIGERATOR)
                            object[2].y -= 4;
                        else if (object[2].state == PIANO)
                            object[2].y -= 5;
                        load->x = flight_balloon_sprite.x + 8;
                        load->y = object[2].y;
                        draw_masked_sprite(load);
                        draw_masked_sprite(&flight_balloon_basket_sprite);
                        if (object[2].state == REFRIGERATOR)
                            object[2].y += 4;
                        else if (object[2].state == PIANO)
                            object[2].y += 5;
                        object[1].state = 8;
                        if (object[2].state == PIANO)
                            play_sound(40);
                        else if (object[2].state == REFRIGERATOR)
                            play_sound(41);
                        else if (object[2].state == ANVIL)
                            play_sound(56);
                        else
                            play_sound(52);
                        object->state = 3;
                        break;
                    }
                    if (object[2].state == PIANO)
                        object[2].y -= 5;
                    object[1].state = 2;
                    object->state = 4;
                }
                load->x = flight_balloon_sprite.x + 8;
                load->y = object[2].y;
                draw_masked_sprite(load);
                draw_masked_sprite(&flight_balloon_basket_sprite);
                break;
            case 3:
                if (object[1].state > 5) {
                    broken_load->x = flight_balloon_sprite.x + 8;
                    broken_load->y = object[2].y - 2;
                    draw_masked_sprite(broken_load);
                }
                flight_balloon_basket_sprite.x = flight_balloon_sprite.x + 16;
                object[1].y = flight_balloon_sprite.y + flight_balloon_sprite.frame_rows;
                flight_balloon_basket_sprite.y = object[1].y;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object->state = 0;
                }
                break;
            case 4:
                play_sound(58);
                flight_water_splash_sprite.x = flight_balloon_sprite.x - 12;
                flight_water_splash_sprite.y = 160 - flight_water_splash_sprite.frame_rows;
                draw_masked_sprite(&flight_water_splash_sprite);
                flight_balloon_basket_sprite.x = flight_balloon_sprite.x + 16;
                object[1].y = flight_balloon_sprite.y + flight_balloon_sprite.frame_rows;
                flight_balloon_basket_sprite.y = object[1].y;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object[1].state = 5;
                    object->state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case ROCKET:
            if (object->state == 0 && object[-1].timer == 3)
                object[-1].timer = 0;
            flight_rocket_launcher_sprite.x = object[-1].x;
            flight_rocket_launcher_sprite.y = object[-1].y;
            if (--object[-1].state == 0 && object[-1].timer < 2) {
                object[-1].state = 3;
                object[-1].timer++;
            }
            if (object[-1].state <= 0)
                object[-1].state = 3;
            flight_rocket_launcher_sprite.frame = object[-1].timer;
            draw_masked_sprite(&flight_rocket_launcher_sprite);
            distance = (int)(plane_screen_x - (float)object[-1].x);
            if (distance < -128 || distance > 128 || plane_screen_y > 134) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0 && object[-1].timer == 2) {
                play_sound(42);
                object[-1].timer = 3;
                object->state = 1;
                object->y = 144;
                object->timer = 2;
            } else if (object->state == 3 && object->timer > 2) {
                object->timer = 0;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < 0) {
                object[-1].timer = 0;
                object->y = 144;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < plane_screen_y && object->state < 3) {
                play_sound(49);
                object[-1].timer = 0;
                object->state = 3;
                object->timer = 0;
            }
            switch (object->state) {
            case 1:
                flight_rocket_sprite.frame = 0;
                flight_rocket_sprite.x = object->x;
                flight_rocket_sprite.y = object->y;
                object->y = object->y - 7;
                draw_masked_sprite(&flight_rocket_sprite);
                if (--object->timer == 0) {
                    object->timer = 2;
                    object->state = 2;
                }
                break;
            case 2:
                flight_rocket_sprite.frame = 1;
                flight_rocket_sprite.x = object->x;
                flight_rocket_sprite.y = object->y;
                object->y = object->y - 7;
                draw_masked_sprite(&flight_rocket_sprite);
                if (--object->timer == 0) {
                    object->timer = 3;
                    object->state = 1;
                }
                break;
            case 3:
            case 4:
            case 5:
                if (object->state == 3)
                    object->timer++;
                flight_explosion_sprite.frame = object->state - 3;
                flight_explosion_sprite.x = object->x;
                flight_explosion_sprite.y = object->y;
                draw_masked_sprite(&flight_explosion_sprite);
                object->state = object->state + 1;
                if (object->state > 5) {
                    object->state = 3;
                }
                break;
            default:
                break;
            }
            break;
        case WHALE:
            distance = (int)(plane_screen_x - object->x);
            if (plane_screen_y <
                    (160 - (flight_whale_spout_2_sprite.frame_rows + flight_whale_3_sprite.frame_rows)) ||
                distance < -120 || distance > 120) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0) {
                object->state = 1;
                object[1].state = 1;
                {
                    object++;
                    continue;
                }
            }
            if (distance < -128 || distance > 128) {
                if (object->state < 6) {
                    object->state = 6;
                    object[1].state = 8;
                }
            }
            switch (object->state) {
            case 1:
                flight_whale_1_sprite.x = object->x;
                flight_whale_1_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_1_sprite);
                if (--object[1].state == 0) {
                    object->state = 2;
                    object[1].state = 2;
                }
                break;
            case 2:
                flight_whale_2_sprite.x = object->x;
                flight_whale_2_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_2_sprite);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 2;
                }
                break;
            case 3:
                flight_whale_3_sprite.x = object->x;
                flight_whale_3_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--object[1].state == 0) {
                    play_sound(55);
                    object->state = 4;
                    object[1].state = 6;
                }
                break;
            case 4:
                flight_whale_spout_1_sprite.x = object->x;
                flight_whale_spout_1_sprite.y = object->y - flight_whale_spout_1_sprite.frame_rows;
                flight_whale_3_sprite.x = object->x;
                flight_whale_3_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_spout_1_sprite);
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--object[1].state == 0) {
                    object->state = 5;
                    object[1].state = 8;
                }
                break;
            case 5:
                flight_whale_spout_2_sprite.x = object->x;
                flight_whale_spout_2_sprite.y = object->y - flight_whale_spout_2_sprite.frame_rows;
                flight_whale_3_sprite.x = object->x;
                flight_whale_3_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_spout_2_sprite);
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 6;
                }
                break;
            case 6:
                flight_whale_2_sprite.x = object->x;
                flight_whale_2_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_2_sprite);
                if (--object[1].state == 0) {
                    object->state = 7;
                    object[1].state = 5;
                }
                break;
            case 7:
                flight_whale_1_sprite.x = object->x;
                flight_whale_1_sprite.y = object->y;
                draw_masked_sprite(&flight_whale_1_sprite);
                if (--object[1].state == 0) {
                    object->state = 0;
                    object[1].state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case SAUCER:
            distance = object->y + object->height;
            if (plane_screen_y > (distance + 6))
                object->y += 2;
            else if (plane_screen_y < (distance - 6))
                object->y -= 2;
            distance = 176 - flight_saucer_beam_sprite.frame_rows - object->height;
            if (object->y < -52)
                object->y = -52;
            else if (object->y > distance)
                object->y = distance;
            flight_saucer_sprite.x = object->x;
            flight_saucer_sprite.y = object->y;
            draw_masked_sprite(&flight_saucer_sprite);
            flight_saucer_beam_sprite.x = flight_saucer_sprite.x + 7;
            object[1].x = flight_saucer_beam_sprite.x;
            flight_saucer_beam_sprite.y = flight_saucer_sprite.y + flight_saucer_sprite.frame_rows - 11;
            object[1].y = flight_saucer_beam_sprite.y;
            if ((plane_screen_y > flight_saucer_beam_sprite.y &&
                 plane_screen_y < (flight_saucer_beam_sprite.y + flight_saucer_beam_sprite.frame_rows) &&
                 plane_screen_x < (object->width + flight_saucer_sprite.x + 16) &&
                 plane_screen_x > (flight_saucer_sprite.x - 16) && next_random_number() % 100 > 5) ||
                plane_beam_passes > 0) {
                draw_masked_sprite(&flight_saucer_beam_sprite);
                object[1].state = 1;
                if (plane_beam_passes == 0)
                    plane_beam_passes = 10;
                else
                    plane_beam_passes--;
            } else {
                object[1].state = 0;
            }
            break;
        case POWER_LINES:
            flight_power_lines_sprite.x = object->x;
            flight_power_lines_sprite.y = object->y;
            draw_masked_sprite(&flight_power_lines_sprite);
            break;
        default:
            break;
        }
        object++;
    }
}

plane_draw_segment_objects(segment_index)
int segment_index;
{
    int unused;
    char picture;
    int distance;
    unsigned int chance;
    struct FlightObject *object;

    if (plane_segments[segment_index].first_object == -1)
        return;
    object = &plane_objects[plane_segments[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case CLOUD:
            picture = object->state;
            flight_cloud_sprites[picture].x = object->x;
            flight_cloud_sprites[picture].y = object->y;
            draw_masked_sprite(&flight_cloud_sprites[picture]);
            break;
        case STORM_CLOUD:
            picture = object->state;
            flight_storm_cloud_sprites[picture].x = object->x;
            flight_storm_cloud_sprites[picture].y = object->y;
            draw_masked_sprite(&flight_storm_cloud_sprites[picture]);
            break;
        case SHED_AT_START:
            flight_shed_1_sprite.x = object->x;
            flight_shed_1_sprite.y = object->y;
            draw_masked_sprite(&flight_shed_1_sprite);
            break;
        case SHED_AT_END:
            flight_shed_2_sprite.x = object->x;
            flight_shed_2_sprite.y = object->y;
            draw_masked_sprite(&flight_shed_2_sprite);
            break;
        case WIND_SOCK:
            if (segment_index == 0)
                flight_wind_sock_sprite.x = object->x + 17;
            else
                flight_wind_sock_sprite.x = object->x + 62;
            flight_wind_sock_sprite.y = object->y;
            if (object->timer++ != 0) {
                object->timer = 0;
            } else {
                flight_wind_sock_sprite.frame = object->state;
                object->state = object->state + 1;
            }
            if (object->state > 2)
                object->state = next_random_number() % 3;
            draw_masked_sprite(&flight_wind_sock_sprite);
            break;
        case SMALL_LIGHTNING:
            chance = next_random_number() % 100;
            distance = (int)(plane_screen_x - (float)object->x);
            if (object->state == 0 && object[1].state == 0 && chance < 10 && distance > -96 &&
                distance < 96) {
                play_sound(54);
                object->state = object->state + 1;
            } else if (object->state <= 1 && object->state != 0) {
                object->state = object->state + 1;
                flight_small_lightning_sprite.x = object->x;
                flight_small_lightning_sprite.y = object->y;
                draw_masked_sprite(&flight_small_lightning_sprite);
            }
            break;
        case LARGE_LIGHTNING:
            if ((object - 1)->state > 1) {
                (object - 1)->state = 0;
                object->state = object->state + 1;
                flight_large_lightning_sprite.x = object->x;
                flight_large_lightning_sprite.y = object->y;
                draw_masked_sprite(&flight_large_lightning_sprite);
            } else if (object->state > 0 && object->state < 2) {
                object->state = object->state + 1;
                flight_large_lightning_sprite.x = object->x;
                flight_large_lightning_sprite.y = object->y;
                draw_masked_sprite(&flight_large_lightning_sprite);
                if (object->state == 2)
                    object->state = 0;
            }
            break;
        case BARN:
            plane_barn_left = object->x;
            plane_barn_right = object->x + object->width;
            plane_barn_roof_y = object->y + 16;
            if (plane_collision_top > plane_barn_roof_y + 16 && plane_collision_left > plane_barn_left &&
                plane_collision_right < plane_barn_right) {
                plane_is_in_barn = 1;
            } else {
                plane_is_in_barn = 0;
                plane_barn_is_paid = 0;
            }
            flight_barn_sprite.x = object->x;
            flight_barn_sprite.y = object->y;
            draw_masked_sprite(&flight_barn_sprite);
            break;
        default:
            break;
        }
        object++;
    }
}

/* A cloud turns the plane around and leaves it with another heading. */
plane_spin()
{
    int i;
    int old_heading;
    int new_heading;
    int must_choose;

    old_heading = plane_heading;
    new_heading = plane_heading;
    must_choose = 1;
    play_sound(46);
    for (i = 0; i < 6 || must_choose; i++) {
        if (must_choose) {
            new_heading = next_random_number() & 15;
            if (new_heading != old_heading)
                must_choose = 0;
            if (i >= 6)
                i = 0;
        }
        plane_heading += 2;
        if (plane_heading > 15)
            plane_heading = 0;
        flight_player_plane_sprite.frame = LOW_BYTE(plane_heading);
        plane_draw_scrolling_frame(&flight_player_plane_sprite);
        switch_display_buffer();
    }
    if (new_heading == 4)
        new_heading = 5;
    plane_heading = new_heading;
}

/* What the plane touches in its segment. Each object has a smaller outline than its picture. */
plane_check_contacts()
{
    int unused_x;
    int unused_y;
    int segment_index;
    int unused;
    struct FlightObject *object;
    int left;
    int right;
    int top;
    int bottom;

    if (plane_races_rival && plane_rival_segment >= plane_course_segments &&
        flight_rival_plane_sprite.x > 288)
        return 2;
    if (plane_last_contact_segment != plane_current_segment)
        plane_last_contact_segment = 0;
    unused_x = (int)(plane_screen_x + 16);
    unused_y = (int)(plane_screen_y + 16);
    segment_index = plane_current_segment;
    if (plane_segments[segment_index].first_object == -1)
        return 0;
    object = &plane_objects[plane_segments[segment_index].first_object];
    while (object->segment == segment_index) {
        if (plane_is_in_barn != 0) {
            if (plane_heading < 4 || plane_heading > 12)
                plane_heading = 0;
            else
                plane_heading = 8;
            if (plane_barn_is_paid == 0) {
                plane_is_in_barn = 0;
                play_sound(57);
                plane_reward_text_step = 1;
                total_money += 50;
                plane_barn_is_paid = 1;
            }
            return 0;
        }
        if (((object->type == SMALL_LIGHTNING || object->type == LARGE_LIGHTNING) && object->state == 0) ||
            ((object - 2)->type == BALLOON && ((object - 2)->state < 1 || (object - 2)->state > 3)) ||
            object->type == SHED_AT_START || object->type == WIND_SOCK) {
            object++;
            continue;
        }
        if ((object->type == SMALL_SPOUT && (object - 1)->state != 4) ||
            (object->type == LARGE_SPOUT && (object - 2)->state != 5)) {
            object++;
            continue;
        }
        if (object->type == BEAM && object->state == 0) {
            object++;
            continue;
        }
        top = object->y;
        bottom = object->y + object->height;
        left = object->x;
        right = object->x + object->width;
        switch (object->type) {
        case BALLOON:
            top += 10;
            left += 4;
            break;
        case STORM_CLOUD:
        case OTHER_STORM_CLOUD:
            bottom -= 5;
            top += 9;
            left += 20;
            right -= 20;
            break;
        case CLOUD:
        case OTHER_CLOUD:
            top += 9;
            left += 20;
            right -= 20;
            bottom += 3;
            break;
        case MOUNTAIN:
        case OTHER_MOUNTAIN:
            if (plane_speed > 7) {
                left = left + object->timer + 24;
                right = right + object->timer - 24;
            } else {
                left = left + object->timer + 30;
                right = right + object->timer - 30;
            }
            break;
        case RADIO_TOWER:
            if (plane_speed > 7) {
                left += 25;
                right -= 25;
            } else {
                left += 37;
                right -= 37;
            }
            break;
        case ROCKET:
            left -= 4;
            right += 4;
            break;
        case BEAM:
            left += 6;
            right -= 6;
            bottom -= 10;
            break;
        case SHED_AT_END:
            left += 8;
            top += 10;
            break;
        case POWER_LINES:
            left += 32;
            top += 6;
            break;
        case BARN:
            top += 16;
            bottom = top + 20;
            right = left + 80;
            left += 6;
            break;
        default:
            break;
        }
        if ((object - 2)->type == BALLOON && object->state != 20) {
            left -= 8;
            right += 8;
            top -= 8;
            bottom += 8;
        }
        if (plane_collision_bottom > top && plane_collision_top < bottom && plane_collision_right > left &&
            plane_collision_left < right) {
            if (plane_last_contact_segment == plane_current_segment &&
                object->type == plane_last_contact_type)
                return 0;
            switch (object->type) {
            case SMALL_LIGHTNING:
            case LARGE_LIGHTNING:
                plane_screen_y = 136.0;
                plane_heading = (next_random_number() & 1) ? 8 : 0;
                plane_unused_0a90 = 1;
                plane_last_contact_segment = segment_index;
                plane_last_contact_type = object->type;
                clear_input_direction_and_fire_state();
                plane_steer_up_pressed = 0;
                plane_steer_down_pressed = 0;
                return 0;
            case SMALL_SPOUT:
                plane_whale_spout_hit = 1;
                break;
            case POWER_LINES:
                plane_power_line_1_x = object->x + 64;
                plane_power_line_1_y = object->y + 8;
                plane_power_line_2_x = object->x + 48;
                plane_power_line_2_y = object->y + 35;
                plane_unused_0a90 = 1;
                plane_caught_in_power_line = 1;
                return 0;
            case LARGE_SPOUT:
                plane_whale_spout_hit = 2;
                break;
            case BEAM:
                plane_is_caught_by_beam = 1;
                break;
            case SHED_AT_END:
                plane_screen_x = 288.0;
                return 1;
            case CLOUD:
            case OTHER_CLOUD:
            case STORM_CLOUD:
            case OTHER_STORM_CLOUD:
                plane_spin();
                if (plane_heading > 8 && plane_heading < 16)
                    plane_speed = 1.0;
                plane_unused_0a90 = 1;
                plane_last_contact_segment = segment_index;
                plane_last_contact_type = object->type;
                return 0;
            case RADIO_TOWER:
                plane_heading = (plane_heading + 8) & 15;
                play_sound(53);
                return 0;
            case MOUNTAIN:
            case OTHER_MOUNTAIN:
                plane_heading = (plane_heading + 8) & 15;
                play_sound(50);
                return 0;
            case BARN:
                if (plane_collision_left > left && plane_collision_right < right) {
                    if (plane_collision_top < top) {
                        if (plane_heading > 8)
                            plane_heading = 16 - plane_heading;
                        else if (plane_heading == 0)
                            plane_heading = 2;
                        else if (plane_heading == 8)
                            plane_heading = 6;
                    } else {
                        if (plane_heading < 4 || plane_heading > 12)
                            plane_heading = 0;
                        else
                            plane_heading = 8;
                    }
                } else {
                    plane_heading = (plane_heading + 8) & 15;
                }
                plane_unused_0a90 = 1;
                play_sound(50);
                return 0;
            default:
                play_sound(66);
                break;
            }
            plane_heading = next_random_number() & 15;
            plane_last_contact_segment = segment_index;
            plane_last_contact_type = object->type;
            plane_unused_0a90 = 1;
            if (plane_heading > 8 && plane_heading < 16)
                plane_speed = 1.0;
            if (plane_screen_y >= 144)
                plane_heading = 0;
        }
        object++;
    }
    return 0;
}

/* The day, and how far the plane and the rival have come. */
plane_draw_flight_progress()
{
    float segment;
    float segments;

    segment = (float)plane_current_segment;
    segments = (float)plane_course_segments;
    *screen_foreground_pen = 4;
    DRAW_LINE(0, 176, 319, 176);
    DRAW_LINE(0, 199, 319, 199);
    DRAW_LINE(0, 177, 0, 199);
    DRAW_LINE(319, 177, 319, 199);
    draw_masked_sprite(&flight_day_calendar_sprite);
    if (plane_day_counted_segment + SEGMENTS_A_DAY <= plane_current_segment) {
        game_day++;
        plane_day_counted_segment += SEGMENTS_A_DAY;
    }
    if (game_day < 10)
        draw_decimal_value(18, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    else
        draw_decimal_value(14, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    draw_masked_sprite(&flight_progress_bar_sprite);
    if (plane_races_rival) {
        flight_progress_player_sprite.x = (int)(segment / segments * 208.0 + 72.0);
        flight_progress_player_sprite.y = 177;
        draw_masked_sprite(&flight_progress_player_sprite);
        flight_progress_rival_sprite.x = (int)((float)plane_rival_segment / segments * 208.0 + 72.0);
        flight_progress_rival_sprite.y = 186;
        draw_masked_sprite(&flight_progress_rival_sprite);
    } else {
        flight_progress_player_sprite.x = (int)(segment / segments * 208.0 + 72.0);
        flight_progress_player_sprite.y = 182;
        draw_masked_sprite(&flight_progress_player_sprite);
    }
}

/* A plane too slow to fly sinks over its nearer side. */
plane_heading_nose_down(heading)
int heading;
{
    if (heading > 0 && heading < 4)
        --heading;
    else if (heading == 0)
        heading = 15;
    else if (heading > 13 && heading <= 15)
        --heading;
    else if (heading >= 5 && heading <= 10)
        ++heading;
    return heading;
}

plane_roll_into_shed()
{
    int i;
    struct FlightObject *shed;
    int shed_y;

    shed = &plane_objects[plane_segments[plane_course_segments].first_object];
    shed_y = shed->y;
    for (i = 0; i < 26; i++) {
        flight_shed_2_sprite.y = shed_y - 2;
        draw_masked_sprite(&flight_shed_2_sprite);
        switch_display_buffer();
        flight_shed_2_sprite.y = shed_y + 2;
        draw_masked_sprite(&flight_shed_2_sprite);
        switch_display_buffer();
    }
    flight_shed_2_sprite.y = shed_y;
}

/* Chooses the ground in quarters of the course, then the big objects, and loads their pictures. */
plane_load_course_scene_assets()
{
    unsigned int choice;
    int j;
    int next_segment;
    int quarter;
    unsigned int ground;
    unsigned int other_ground;

    ground = 0;
    plane_course_has_storm = 0;
    plane_course_has_mountain = 0;
    plane_course_has_radio_tower = 0;
    plane_course_has_saucer = 0;
    for (j = 0; j < 130; j++) {
        plane_segments[j].first_object = -1;
        plane_segments[j].ground = 0;
    }
    for (j = 0; j < 260; j++) {
        plane_objects[j].segment = -1;
        plane_objects[j].type = -1;
    }
    next_segment = 0;
    quarter = plane_course_segments / 4;
    ground = next_random_number() % 100;
    if (ground < 8)
        ground = 7;
    else if (ground < 14)
        ground = 3;
    else if (ground < 18)
        ground = 1;
    else
        ground = 20;
    plane_generate_ground(quarter, ground, &next_segment);

    choice = next_random_number() % 100;
    if (choice < 33) {
        choice = next_random_number() & 1;
        if (choice == 1) {
            plane_generate_ground(quarter, 21, &next_segment);
            plane_generate_ground(quarter, ground, &next_segment);
        } else {
            plane_generate_ground(quarter, ground, &next_segment);
            plane_generate_ground(quarter, 21, &next_segment);
        }
        if (ground != 20) {
            ground = next_random_number() % 100;
            if (ground < 10)
                ground = 7;
            else if (ground < 20)
                ground = 3;
            else if (ground < 30)
                ground = 1;
            else
                ground = 20;
        }
        plane_generate_ground(quarter, ground, &next_segment);
    } else if (choice < 66) {
        for (j = 0; j < 2; j++)
            plane_generate_ground(quarter, 21, &next_segment);
        plane_generate_ground(quarter, ground, &next_segment);
    } else {
        for (j = 0; j < 3; j++) {
            if (ground != 20 && j == 1) {
                other_ground = next_random_number() % 100;
                if (other_ground < 10)
                    other_ground = 7;
                else if (ground < 20)
                    other_ground = 3;
                else if (ground < 30)
                    other_ground = 1;
                else
                    other_ground = 20;
                plane_generate_ground(quarter, other_ground, &next_segment);
            } else {
                plane_generate_ground(quarter, ground, &next_segment);
            }
        }
    }

    plane_segments[0].ground = RUNWAY;
    plane_segments[1].ground = END_OF_RUNWAY;
    plane_segments[plane_course_segments - 1].ground = RUNWAY;
    plane_segments[plane_course_segments].ground = END_OF_RUNWAY;

    for (j = 0; j < 17; j++)
        plane_ground_bitmaps[j] = 0;
    request_disk(1);
    plane_ground_bitmaps[0] = LoadIT(0, plane_ground_bitmaps[0]);
    plane_ground_bitmaps[1] = LoadIT(1, plane_ground_bitmaps[1]);
    plane_ground_bitmaps[2] = LoadIT(2, plane_ground_bitmaps[2]);
    plane_ground_bitmaps[3] = LoadIT(3, plane_ground_bitmaps[3]);
    plane_ground_bitmaps[4] = LoadIT(4, plane_ground_bitmaps[4]);
    plane_ground_bitmaps[5] = LoadIT(5, plane_ground_bitmaps[5]);
    plane_ground_bitmaps[6] = LoadIT(6, plane_ground_bitmaps[6]);
    plane_ground_bitmaps[7] = LoadIT(7, plane_ground_bitmaps[7]);
    plane_ground_bitmaps[8] = LoadIT(8, plane_ground_bitmaps[8]);
    plane_ground_bitmaps[9] = LoadIT(9, plane_ground_bitmaps[9]);
    plane_ground_bitmaps[10] = LoadIT(10, plane_ground_bitmaps[10]);
    plane_ground_bitmaps[11] = LoadIT(11, plane_ground_bitmaps[11]);
    plane_ground_bitmaps[12] = LoadIT(12, plane_ground_bitmaps[12]);
    plane_ground_bitmaps[13] = LoadIT(13, plane_ground_bitmaps[13]);
    plane_ground_bitmaps[14] = LoadIT(14, plane_ground_bitmaps[14]);
    plane_ground_bitmaps[15] = LoadIT(15, plane_ground_bitmaps[15]);
    plane_ground_bitmaps[16] = LoadIT(16, plane_ground_bitmaps[16]);

    LoadIT(17, &flight_balloon_sprite);
    LoadIT(18, &flight_balloon_basket_sprite);
    LoadIT(19, &flight_balloon_throwing_basket_sprite);
    LoadIT(20, &flight_piano_sprite);
    LoadIT(21, &flight_broken_piano_sprite);
    LoadIT(22, &flight_refrigerator_sprite);
    LoadIT(23, &flight_open_refrigerator_sprite);
    LoadIT(24, &flight_anvil_sprite);
    LoadIT(25, &flight_ten_ton_weight_sprite);
    LoadIT(26, &flight_shed_1_sprite);
    LoadIT(27, &flight_shed_2_sprite);
    LoadIT(32, &flight_rocket_sprite);
    LoadIT(33, flight_cloud_sprites);
    LoadIT(34, &flight_cloud_sprites[1]);

    flight_mountain_bitmap = 0;
    if ((choice = next_random_number() % 6) == 0) {
        flight_mountain_bitmap = LoadIT(35, flight_mountain_bitmap);
        plane_course_has_mountain = 1;
    } else if (choice == 1) {
        flight_mountain_bitmap = LoadIT(36, flight_mountain_bitmap);
        plane_course_has_mountain = 2;
    } else if (choice == 2) {
        flight_mountain_bitmap = LoadIT(37, flight_mountain_bitmap);
        plane_course_has_mountain = 3;
    } else if (choice == 3) {
        flight_mountain_bitmap = LoadIT(38, flight_mountain_bitmap);
        plane_course_has_mountain = 4;
    } else if (choice == 4) {
        flight_mountain_bitmap = LoadIT(39, flight_mountain_bitmap);
        plane_course_has_mountain = 5;
    } else {
        flight_radio_tower_bitmap = 0;
        flight_radio_tower_bitmap = LoadIT(28, flight_radio_tower_bitmap);
        plane_course_has_radio_tower = 1;
    }

    if (plane_races_rival != 0) {
        LoadIT(59, &flight_rival_plane_sprite);
        LoadIT(60, &flight_progress_rival_sprite);
    } else if (next_random_number() % 100 < 90) {
        if (plane_course_has_mountain != 3 && plane_course_has_mountain != 5 &&
            plane_course_has_radio_tower == 0)
            LoadIT(40, flight_storm_cloud_sprites);
        else
            LoadIT(41, flight_storm_cloud_sprites);
        LoadIT(41, &flight_storm_cloud_sprites[1]);
        LoadIT(42, &flight_small_lightning_sprite);
        LoadIT(43, &flight_large_lightning_sprite);
        plane_course_has_storm = 1;
    } else if (plane_course_has_mountain != 3 && plane_course_has_mountain != 5 &&
               plane_course_has_radio_tower == 0) {
        LoadIT(29, &flight_saucer_sprite);
        LoadIT(30, &flight_plane_in_beam_sprite);
        LoadIT(31, &flight_saucer_beam_sprite);
        plane_course_has_saucer = 1;
    }

    LoadIT(44, &flight_whale_spout_1_sprite);
    LoadIT(45, &flight_whale_spout_2_sprite);
    LoadIT(46, &flight_whale_1_sprite);
    LoadIT(47, &flight_whale_2_sprite);
    LoadIT(48, &flight_whale_3_sprite);
    LoadIT(49, &flight_barn_sprite);
    LoadIT(52, &flight_power_lines_sprite);
    LoadIT(53, &flight_crashed_plane_sprite);
    LoadIT(54, &flight_crash_smoke_sprite);
    LoadIT(55, &flight_explosion_sprite);
    LoadIT(56, &flight_rocket_launcher_sprite);
    LoadIT(57, &flight_water_splash_sprite);
    LoadIT(58, &flight_wind_sock_sprite);
    plane_populate_course_objects(plane_course_segments);
}

/* Fills the next segments with one kind of ground, or with a mixture. Hills are always whole pairs. */
plane_generate_ground(segments, ground, next_segment)
int segments;
char ground;
int *next_segment;
{
    int i;
    unsigned int choice;

    i = *next_segment;
    *next_segment = *next_segment + segments;
    if (i == 0)
        i = 2;
    if (ground == 21) {
        for (; i < *next_segment; i++) {
            if (plane_segments[i - 1].ground != WATER && plane_segments[i - 1].ground != LEFT_SHORE)
                plane_segments[i].ground = LEFT_SHORE;
            else
                plane_segments[i].ground = WATER;
        }
    } else {
        for (; i < *next_segment; i++) {
            if (plane_segments[i - 1].ground == WATER) {
                plane_segments[i].ground = RIGHT_SHORE;
                continue;
            }
            plane_segments[i].ground = 0;
            choice = next_random_number() % 100;
            if (plane_segments[i - 1].ground == 1)
                plane_segments[i].ground = 2;
            else if (plane_segments[i - 1].ground == 3)
                plane_segments[i].ground = 4;
            else if (plane_segments[i - 1].ground == 5)
                plane_segments[i].ground = 6;
            else if (plane_segments[i - 1].ground == 7)
                plane_segments[i].ground = HILL_UNDER_MOUNTAIN;
            else if (plane_segments[i - 1].ground == HILL_UNDER_MOUNTAIN)
                plane_segments[i].ground = 8;
            else if (plane_segments[i - 1].ground == 9)
                plane_segments[i].ground = 10;
            else if (ground == 7 && i < *next_segment - 2 && next_random_number() % 100 < 95)
                plane_segments[i].ground = 7;
            else if (ground == 3 && i < *next_segment - 2 && next_random_number() % 100 < 75)
                plane_segments[i].ground = 3;
            else if (ground == 1 && i < *next_segment - 2 && next_random_number() % 100 < 75)
                plane_segments[i].ground = 1;
            else if (choice < 80) {
                if (i < *next_segment - 2 && ground == 20) {
                    choice = next_random_number() % 5;
                    switch (choice) {
                    case 0:
                        plane_segments[i].ground = 1;
                        break;
                    case 1:
                        plane_segments[i].ground = 3;
                        break;
                    case 2:
                        plane_segments[i].ground = 5;
                        break;
                    case 3:
                        plane_segments[i].ground = 7;
                        break;
                    case 4:
                        plane_segments[i].ground = 9;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

/* Puts the objects into the course, by chance and by difficulty; the second half has more of them. Most kinds
 * do not follow one another directly. */
plane_populate_course_objects(segments)
int segments;
{
    unsigned int i;
    unsigned int chance;
    unsigned int picture;
    int total;
    struct FlightObject *object;
    int count;
    unsigned int choice;

    char mountain_chance, saucer_chance, cloud_chance, storm_chance, whale_chance, lines_chance,
        rocket_chance, tower_chance, balloon_chance, barn_chance;
    char had_barn, had_mountain, had_balloon, had_tower, had_whale, had_lines, unused, had_rocket,
        last_cloud_y, had_saucer;
    int to_pixels;

    total = 2;
    mountain_chance = 0;
    saucer_chance = 0;
    cloud_chance = 0;
    storm_chance = 0;
    whale_chance = 0;
    lines_chance = 0;
    rocket_chance = 0;
    tower_chance = 0;
    balloon_chance = 0;
    barn_chance = 0;
    had_barn = 0;
    had_mountain = 0;
    had_balloon = 0;
    had_tower = 0;
    had_whale = 0;
    had_lines = 0;
    unused = 0;
    had_rocket = 0;
    last_cloud_y = 0;
    had_saucer = 0;
    to_pixels = 3;
    object = plane_objects;
    plane_segments[0].first_object = 0;
    plane_add_object(0, 176 - flight_shed_1_sprite.frame_rows - 8, SHED_AT_START, 0,
                     PIXELS(flight_shed_1_sprite), flight_shed_1_sprite.frame_rows,
                     object++, &count);
    plane_add_object(0, 176 - flight_wind_sock_sprite.frame_rows - 36, WIND_SOCK, 0,
                     PIXELS(flight_wind_sock_sprite),
                     flight_wind_sock_sprite.frame_rows, object++, &count);
    choice = next_random_number();
    choice &= 3;

    for (i = 2; (unsigned int)i <= (unsigned int)(segments - 2) && total < 257; i++) {
        if (difficulty_level == 0 && i == 2) {
            SET_CHANCES(5, 0, 6, 2, 2, 4, 0, 0, 5, 5);
        } else if (difficulty_level == 0 && i == (segments >> 1)) {
            SET_CHANCES(10, 0, 12, 2, 6, 5, 4, 10, 9, 8);
        } else if (difficulty_level == 1 && i == 2) {
            SET_CHANCES(20, 0, 12, 2, 6, 10, 8, 40, 25, 15);
        } else if (difficulty_level == 1 && i == (segments >> 1)) {
            SET_CHANCES(40, 5, 22, 4, 10, 20, 13, 60, 40, 25);
        } else if (difficulty_level == 2 && i == 2) {
            SET_CHANCES(60, 10, 28, 6, 15, 35, 25, 80, 55, 35);
        } else if (difficulty_level == 2 && i == (segments >> 1)) {
            SET_CHANCES(80, 20, 35, 10, 25, 50, 35, 100, 70, 45);
        }

        count = 0;
        choice = next_random_number() % 6;

        if (plane_segments[i].ground == HILL_UNDER_MOUNTAIN && plane_course_has_mountain != 0 &&
            had_lines == 0 && next_random_number() % 100 < mountain_chance) {
            if (plane_segments[i].first_object == -1)
                plane_segments[i].first_object = total;
            had_mountain = 1;
            plane_add_object(i, 160 - flight_mountain_bitmap->height, MOUNTAIN, 0, flight_mountain_bitmap->width << 3,
                             flight_mountain_bitmap->height, object++, &count);
            if (plane_segments[i].ground < 10 && plane_segments[i].ground != 5 &&
                plane_segments[i].ground != 6 && next_random_number() % 100 < 40 &&
                (unsigned int)flight_mountain_bitmap->height > 80 && had_barn == 0) {
                had_barn = 1;
                plane_add_object(i, 176 - flight_barn_sprite.frame_rows, BARN, 0,
                                 PIXELS(flight_barn_sprite),
                                 flight_barn_sprite.frame_rows, object++, &count);
            }
            total += count;
            continue;
        }

        if (plane_segments[i].ground == HILL_UNDER_MOUNTAIN) {
            plane_segments[i].ground = 8;
            if (plane_segments[i + 1].ground != RUNWAY)
                plane_segments[i + 1].ground = 0;
        }

        if (next_random_number() % 100 < saucer_chance && had_saucer == 0 && had_mountain == 0 &&
            had_tower == 0 && had_barn == 0 && unused == 0 && had_lines == 0 && had_balloon == 0 &&
            had_rocket == 0 && had_whale == 0 && i > 5 &&
            plane_segments[i - 1].ground != HILL_UNDER_MOUNTAIN && plane_course_has_saucer != 0) {
            had_saucer = 1;
            if (plane_segments[i].first_object == -1)
                plane_segments[i].first_object = total;
            plane_add_object(i, -10, SAUCER, 0, PIXELS(flight_saucer_sprite),
                             flight_saucer_sprite.frame_rows, object++, &count);
            plane_add_object(i, 0, BEAM, 0, PIXELS(flight_saucer_beam_sprite),
                             flight_saucer_beam_sprite.frame_rows, object++, &count);
            if (plane_segments[i].ground < 11 && plane_segments[i].ground != 5 &&
                plane_segments[i].ground != 6 && plane_segments[i].ground != 7 &&
                plane_segments[i].ground != 8 && next_random_number() % 100 < 50 && had_barn == 0) {
                had_barn = 1;
                plane_add_object(i, 176 - flight_barn_sprite.frame_rows, BARN, 0,
                                 PIXELS(flight_barn_sprite),
                                 flight_barn_sprite.frame_rows, object++, &count);
                goto saucer_done;
            }
            if (next_random_number() % 100 < 35 && had_lines == 0 && plane_segments[i].ground < 11) {
                had_lines = 1;
                plane_add_object(i, 176 - flight_power_lines_sprite.frame_rows, POWER_LINES, 0,
                                 PIXELS(flight_power_lines_sprite),
                                 flight_power_lines_sprite.frame_rows, object++, &count);
            }
        saucer_done:
            total += count;
            continue;
        }

        chance = next_random_number() % 100;
        if (chance <= (unsigned int)cloud_chance) {
            if (plane_segments[i].first_object == -1)
                plane_segments[i].first_object = total;
            picture = (chance & 1) ? 0 : 1;
            if (chance > 18 && chance < 30)
                chance += 25;
            else if (chance > 2 && chance < 10)
                chance -= 16;
            if (last_cloud_y > chance - 10 && last_cloud_y < chance + 10) {
                if (next_random_number() & 1)
                    chance += 20;
                else
                    chance -= 20;
            }
            last_cloud_y = (char)chance;
            plane_add_object(i, chance, CLOUD, picture,
                             flight_cloud_sprites[picture].frame_bytes_per_row << to_pixels,
                             flight_cloud_sprites[picture].frame_rows, object++, &count);
        } else if (chance > (unsigned int)cloud_chance &&
                   chance < (unsigned int)cloud_chance + (unsigned int)storm_chance &&
                   plane_course_has_storm != 0) {
            if (plane_segments[i].first_object == -1)
                plane_segments[i].first_object = total;
            chance = next_random_number() % 50;
            if (chance > 10 && chance < 40)
                chance -= 20;
            picture = (next_random_number() & 1) ? 0 : 1;
            plane_add_object(i, chance, STORM_CLOUD, picture,
                             flight_storm_cloud_sprites[picture].frame_bytes_per_row << to_pixels,
                             flight_storm_cloud_sprites[picture].frame_rows, object++, &count);
            plane_add_object(i, flight_storm_cloud_sprites[picture].frame_rows + chance - 16, SMALL_LIGHTNING,
                             0, PIXELS(flight_small_lightning_sprite),
                             flight_small_lightning_sprite.frame_rows, object++, &count);
            plane_add_object(i, flight_storm_cloud_sprites[picture].frame_rows + chance - 16, LARGE_LIGHTNING,
                             0, PIXELS(flight_large_lightning_sprite),
                             flight_large_lightning_sprite.frame_rows, object++, &count);
            if (plane_segments[i].ground < 11 && plane_segments[i].ground != 5 &&
                plane_segments[i].ground != 6 && plane_segments[i].ground != 7 &&
                plane_segments[i].ground != 8 && next_random_number() % 100 < 20 && had_lines == 0 &&
                had_mountain == 0 && had_tower == 0 && had_barn == 0) {
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                had_barn = 1;
                plane_add_object(i, 176 - flight_barn_sprite.frame_rows, BARN, 0,
                                 PIXELS(flight_barn_sprite),
                                 flight_barn_sprite.frame_rows, object++, &count);
                goto storm_done;
            }
            if (plane_segments[i].ground < 11 && had_lines == 0 && had_mountain == 0 && had_tower == 0 &&
                had_barn == 0 && next_random_number() % 100 < 40) {
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                had_lines = 1;
                plane_add_object(i, 176 - flight_power_lines_sprite.frame_rows, POWER_LINES, 0,
                                 PIXELS(flight_power_lines_sprite),
                                 flight_power_lines_sprite.frame_rows, object++, &count);
            }
        storm_done:
            total += count;
            continue;
        }

        if (plane_segments[i].ground == WATER && next_random_number() % 100 < whale_chance &&
            had_whale == 0 && had_balloon == 0) {
            had_whale = 1;
            if (plane_segments[i].first_object == -1)
                plane_segments[i].first_object = total;
            plane_add_object(i, 139, WHALE, 0, PIXELS(flight_whale_1_sprite),
                             flight_whale_1_sprite.frame_rows, object++, &count);
            plane_add_object(i, 139 - flight_whale_spout_1_sprite.frame_rows, SMALL_SPOUT, 0,
                             PIXELS(flight_whale_spout_1_sprite),
                             flight_whale_spout_1_sprite.frame_rows, object++, &count);
            plane_add_object(i, 139 - flight_whale_spout_2_sprite.frame_rows, LARGE_SPOUT, 0,
                             PIXELS(flight_whale_spout_2_sprite),
                             flight_whale_spout_2_sprite.frame_rows, object++, &count);
            total += count;
            continue;
        }

        switch (choice) {
        case 0:
            if (plane_segments[i].ground < 11 && next_random_number() % 100 < lines_chance &&
                had_lines == 0 && had_mountain == 0 && had_tower == 0 && had_barn == 0) {
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                had_lines = 1;
                plane_add_object(i, 176 - flight_power_lines_sprite.frame_rows, POWER_LINES, 0,
                                 PIXELS(flight_power_lines_sprite),
                                 flight_power_lines_sprite.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        case 1:
        case 2:
            if (plane_segments[i].ground < 12 && next_random_number() % 100 < rocket_chance &&
                had_rocket == 0 && had_barn == 0) {
                had_rocket = 1;
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                plane_add_object(i, 160 - flight_rocket_launcher_sprite.frame_rows + 4, ROCKET_LAUNCHER, 2,
                                 PIXELS(flight_rocket_launcher_sprite),
                                 flight_rocket_launcher_sprite.frame_rows, object++, &count);
                plane_add_object(i, 160 - flight_rocket_sprite.frame_rows + 4, ROCKET, 0,
                                 PIXELS(flight_rocket_sprite),
                                 flight_rocket_sprite.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        case 3:
            if (plane_segments[i].ground == 0 && plane_course_has_radio_tower != 0 &&
                next_random_number() % 100 < tower_chance && had_tower == 0 && had_mountain == 0 &&
                had_lines == 0 && had_barn == 0 && had_balloon == 0) {
                had_tower = 1;
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                plane_add_object(i, 160 - flight_radio_tower_bitmap->height + 1, RADIO_TOWER, 0,
                                 flight_radio_tower_bitmap->width << 3, flight_radio_tower_bitmap->height, object++,
                                 &count);
                total += count;
                continue;
            }
            break;
        case 4:
            if (next_random_number() % 100 < balloon_chance && had_balloon == 0 && had_tower == 0 &&
                had_mountain == 0) {
                had_balloon = 1;
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                if (next_random_number() & 1)
                    chance = 0;
                plane_add_object(i, chance, BALLOON, 0,
                                 PIXELS(flight_balloon_sprite),
                                 flight_balloon_sprite.frame_rows, object++, &count);
                plane_add_object(i, chance + flight_balloon_sprite.frame_rows, BASKET, 2,
                                 PIXELS(flight_balloon_basket_sprite),
                                 flight_balloon_basket_sprite.frame_rows, object++, &count);
                chance = next_random_number() & 3;
                if (chance == 0) {
                    plane_add_object(i, 144, 0, PIANO, PIXELS(flight_piano_sprite),
                                     flight_piano_sprite.frame_rows, object++, &count);
                } else if (chance == 1) {
                    plane_add_object(i, 144, 0, REFRIGERATOR,
                                     PIXELS(flight_refrigerator_sprite),
                                     flight_refrigerator_sprite.frame_rows, object++, &count);
                } else if (chance == 2) {
                    plane_add_object(i, 144, 0, ANVIL, PIXELS(flight_anvil_sprite),
                                     flight_anvil_sprite.frame_rows, object++, &count);
                } else {
                    plane_add_object(i, 144, 0, TEN_TON_WEIGHT,
                                     PIXELS(flight_ten_ton_weight_sprite),
                                     flight_ten_ton_weight_sprite.frame_rows, object++, &count);
                }
                if (plane_segments[i].ground < 11 && plane_segments[i].ground != 5 &&
                    plane_segments[i].ground != 6 && next_random_number() % 100 > 50 &&
                    plane_segments[i].ground != 7 && plane_segments[i].ground != 8 && had_barn == 0 &&
                    had_lines == 0 && had_tower == 0 && had_mountain == 0 && had_rocket == 0) {
                    had_barn = 1;
                    plane_add_object(i, 176 - flight_barn_sprite.frame_rows, BARN, 0,
                                     PIXELS(flight_barn_sprite),
                                     flight_barn_sprite.frame_rows, object++, &count);
                }
                total += count;
                continue;
            }
            break;
        case 5:
            if (plane_segments[i].ground < 11 && plane_segments[i].ground != 5 &&
                plane_segments[i].ground != 6 && plane_segments[i].ground != 7 &&
                plane_segments[i].ground != 8 && next_random_number() % 100 < barn_chance && had_barn == 0 &&
                had_balloon == 0 && had_lines == 0 && had_rocket == 0 && had_mountain == 0 &&
                had_tower == 0) {
                if (plane_segments[i].first_object == -1)
                    plane_segments[i].first_object = total;
                had_barn = 1;
                plane_add_object(i, 176 - flight_barn_sprite.frame_rows, BARN, 0,
                                 PIXELS(flight_barn_sprite),
                                 flight_barn_sprite.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        default:
            break;
        }

        had_tower = 0;
        had_lines = 0;
        had_barn = 0;
        unused = 0;
        had_mountain = 0;
        had_whale = 0;
        had_rocket = 0;
        had_balloon = 0;
        total += count;
    }

    if (plane_segments[plane_course_segments].first_object == -1)
        plane_segments[plane_course_segments].first_object = total;
    plane_add_object(plane_course_segments, 176 - flight_shed_2_sprite.frame_rows - 8, SHED_AT_END, 0,
                     PIXELS(flight_shed_2_sprite), flight_shed_2_sprite.frame_rows,
                     object++, &count);
    plane_add_object(plane_course_segments, 176 - flight_wind_sock_sprite.frame_rows - 36, WIND_SOCK, -1,
                     PIXELS(flight_wind_sock_sprite),
                     flight_wind_sock_sprite.frame_rows, object++, &count);
}

plane_add_object(segment, y, type, state, width, height, object, count)
char segment, type, state;
int y, width, height;
struct FlightObject *object;
int *count;
{
    object->segment = segment;
    object->y = y;
    object->type = type;
    object->state = state;
    object->width = width;
    object->height = height;
    *count = *count + 1;
}

plane_set_chances(mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn,
                  new_mountain, new_saucer, new_cloud, new_storm, new_whale, new_lines, new_rocket, new_tower, new_balloon, new_barn)
char *mountain, *saucer, *cloud, *storm, *whale, *lines, *rocket, *tower, *balloon, *barn;
char new_mountain, new_saucer, new_cloud, new_storm, new_whale, new_lines, new_rocket, new_tower, new_balloon, new_barn;
{
    *mountain = new_mountain;
    *saucer = new_saucer;
    *cloud = new_cloud;
    *storm = new_storm;
    *whale = new_whale;
    *lines = new_lines;
    *rocket = new_rocket;
    *tower = new_tower;
    *balloon = new_balloon;
    *barn = new_barn;
}
