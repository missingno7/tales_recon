/* ov10_F_0000: cave-map load, 8x8 grid state machine, action dispatch. Three unused locals (c1, c2, i1) are kept: the original 134-byte frame and its slot offsets require them. */
struct Rec54 { char b[54]; };
extern char unread_scene_flag;
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long arc_file;
extern char difficulty_level;
extern long total_money;
extern short cave_cell_words[64];
extern long cave_record_47_bitmap;
extern unsigned int cave_player_cell_index;
extern unsigned int cave_wandering_actor_cell_index;
extern unsigned int cave_finish_cell_index;
extern short cave_player_to_finish_distance;
extern char cave_torch_frame;
extern char cave_elapsed_time_ticks;
extern char G_h01_79A5;
extern char cave_ending;
extern char cave_sprites_stay_loaded;
extern short cave_torch_record;
extern short cave_time_limit;
extern short cave_last_torch_ticks;
extern short cave_movement_animation_pending;
extern char cave_look_sprite_loaded;
extern short cave_back_wall_sprite;
extern short cave_back_wall_sprite_y;
extern short cave_back_wall_sprite_bitmap_bytes_per_row;
extern short cave_back_wall_sprite_bitmap_rows;
extern short cave_front_wall_sprite;
extern short cave_front_wall_sprite_y;
extern short cave_right_wall_sprite;
extern short cave_right_wall_sprite_y;
extern short cave_left_wall_sprite;
extern short cave_left_wall_sprite_y;
extern short cave_small_stalagmite_sprite;
extern short cave_small_stalagmite_sprite_y;
extern short cave_large_stalagmite_sprite;
extern short cave_large_stalagmite_sprite_y;
extern short cave_front_crack_sprite;
extern short cave_front_crack_sprite_y;
extern short cave_map_cursor_sprite;
extern short cave_map_cursor_sprite_y;
extern short cave_player_sprite_record;
extern short cave_player_sprite_record_y;
extern short cave_treasure_diamond_sprite;
extern short cave_treasure_diamond_sprite_y;
extern short cave_blink_1_sprite;
extern short cave_blink_1_sprite_y;
extern short cave_blink_2_sprite;
extern short cave_blink_2_sprite_y;
extern short cave_blink_3_sprite;
extern short cave_blink_3_sprite_y;
extern short cave_blink_4_sprite;
extern short cave_blink_4_sprite_y;
extern short cave_blink_5_sprite;
extern short cave_blink_5_sprite_y;
extern short cave_party_28_sprite;
extern short cave_party_28_sprite_bitmap_bytes_per_row;
extern short cave_party_28_sprite_bitmap_rows;
extern short G_h01_7602;
extern short G_h01_7604;
extern short G_h01_7638;
extern short G_h01_763A;
extern short G_h01_766E;
extern short G_h01_7670;
extern short G_h01_76A4;
extern short G_h01_76A6;
extern short G_h01_76DA;
extern short G_h01_76DC;
extern short G_h01_7710;
extern short G_h01_7712;
extern short cave_party_30_sprite;
extern short cave_party_30_sprite_y;
extern short cave_party_30_sprite_bitmap_bytes_per_row;
extern short cave_party_30_sprite_bitmap_rows;
extern short cave_party_29_sprite_bitmap_bytes_per_row;
extern short cave_party_29_sprite_bitmap_rows;
extern short cave_mummy_sprite_frame_rows;
extern short cave_mummy_sprite_bitmap_bytes_per_row;
extern short cave_mummy_sprite_bitmap_rows;
extern short cave_mummy_sprite;
extern short cave_mummy_sprite_y;
extern short cave_treasure_chest_sprite;
extern short cave_treasure_chest_sprite_y;
extern short cave_party_29_sprite;
extern short cave_party_29_sprite_y;
extern short cave_half_torch_sprite_bitmap_bytes_per_row;
extern short cave_half_torch_sprite_bitmap_rows;
extern short cave_short_torch_sprite_bitmap_bytes_per_row;
extern short cave_short_torch_sprite_bitmap_rows;
extern short cave_long_torch_sprite_bitmap_bytes_per_row;
extern short cave_long_torch_sprite_bitmap_rows;
extern short cave_player_sprite_bitmap_bytes_per_row;
extern short cave_player_sprite_bitmap_rows;
extern short cave_party_looks_left_sprite_bitmap_bytes_per_row;
extern short cave_party_looks_left_sprite_bitmap_rows;
extern short cave_party_looks_front_sprite_bitmap_bytes_per_row;
extern short cave_party_looks_front_sprite_bitmap_rows;
extern short cave_party_looks_right_sprite_bitmap_bytes_per_row;
extern short cave_party_looks_right_sprite_bitmap_rows;
extern short cave_party_looks_back_sprite_bitmap_bytes_per_row;
extern short cave_party_looks_back_sprite_bitmap_rows;
extern short cave_front_crack_sprite_bitmap_bytes_per_row;
extern short cave_front_crack_sprite_bitmap_rows;
extern short cave_large_stalagmite_sprite_bitmap_rows;
extern short cave_large_stalagmite_sprite_bitmap_bytes_per_row;
extern short cave_small_stalagmite_sprite_bitmap_bytes_per_row;
extern short cave_small_stalagmite_sprite_bitmap_rows;
extern short cave_blink_1_sprite_bitmap_bytes_per_row;
extern short cave_blink_1_sprite_bitmap_rows;
extern short cave_blink_2_sprite_bitmap_bytes_per_row;
extern short cave_blink_2_sprite_bitmap_rows;
extern short cave_blink_3_sprite_bitmap_bytes_per_row;
extern short cave_blink_3_sprite_bitmap_rows;
extern short cave_blink_4_sprite_bitmap_bytes_per_row;
extern short cave_blink_4_sprite_bitmap_rows;
extern short cave_blink_5_sprite_bitmap_bytes_per_row;
extern short cave_blink_5_sprite_bitmap_rows;
extern short cave_map_cursor_sprite_bitmap_bytes_per_row;
extern short cave_map_cursor_sprite_bitmap_rows;
extern short cave_treasure_diamond_sprite_bitmap_bytes_per_row;
extern short cave_treasure_diamond_sprite_bitmap_rows;
extern short cave_cheering_party_sprite_bitmap_bytes_per_row;
extern short cave_cheering_party_sprite_bitmap_rows;
extern short cave_treasure_chest_sprite_bitmap_bytes_per_row;
extern short cave_treasure_chest_sprite_bitmap_rows;
extern short cave_front_wall_sprite_bitmap_bytes_per_row;
extern short cave_front_wall_sprite_bitmap_rows;
extern short cave_left_wall_sprite_bitmap_bytes_per_row;
extern short cave_left_wall_sprite_bitmap_rows;
extern short cave_right_wall_sprite_bitmap_bytes_per_row;
extern short cave_right_wall_sprite_bitmap_rows;
extern char cave_scene_palette[1];
extern char G_h01_1726[1];
extern char cave_walking_party_sprite[1];
extern char cave_long_torch_sprite[1];
extern char cave_long_torch_sprite_planes[1];
extern char cave_half_torch_sprite[1];
extern char cave_half_torch_sprite_planes[1];
extern char cave_short_torch_sprite[1];
extern char cave_short_torch_sprite_planes[1];
extern char cave_player_sprite_planes[1];
extern char cave_party_looks_left_sprite[1];
extern char cave_party_looks_left_sprite_planes[1];
extern char cave_party_looks_front_sprite[1];
extern char cave_party_looks_front_sprite_planes[1];
extern char cave_party_looks_right_sprite[1];
extern char cave_party_looks_right_sprite_planes[1];
extern char cave_party_looks_back_sprite[1];
extern char cave_party_looks_back_sprite_planes[1];
extern char cave_large_stalagmite_sprite_planes[1];
extern char cave_small_stalagmite_sprite_planes[1];
extern char cave_front_crack_sprite_planes[1];
extern char cave_party_28_sprite_planes[1];
extern char cave_party_29_sprite_planes[1];
extern char cave_party_30_sprite_planes[1];
extern char cave_map_cursor_sprite_planes[1];
extern char cave_blink_1_sprite_planes[1];
extern char cave_blink_2_sprite_planes[1];
extern char cave_blink_3_sprite_planes[1];
extern char cave_blink_4_sprite_planes[1];
extern char cave_blink_5_sprite_planes[1];
extern char cave_treasure_diamond_sprite_planes[1];
extern char cave_cheering_party_sprite[1];
extern char cave_cheering_party_sprite_planes[1];
extern char cave_treasure_chest_sprite_planes[1];
extern char cave_mummy_sprite_planes[1];
extern char cave_back_wall_sprite_planes[1];
extern char cave_front_wall_sprite_planes[1];
extern char cave_right_wall_sprite_planes[1];
extern char cave_left_wall_sprite_planes[1];
extern char G_h01_0476[1];
extern char G_h01_04AA[1];
extern char G_h01_04DA[1];
extern char G_h01_050A[1];
extern char G_h01_053E[1];
extern char G_h01_0572[1];
extern char G_h01_059A[1];
extern char G_h01_05D6[1];
extern long audio_channel_0_stream;
extern long palette_cycle_callback_index;
extern char palette_cycle_countdown_step;
extern long copy_text_line();
extern int request_disk();
extern int wait_for_fire_input();
extern int arc_read_index();
extern long LoadIT();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int fade_palette_to_black();
extern int draw_masked_sprite();
extern int draw_text();
extern int free_bitmap_planes();
extern int free_bitmap();
extern int free_text_block();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern unsigned int next_random_number();
extern int load_scene_sample_set();
extern int free_scene_sample_set();
extern int play_sound();
extern int sscanf();
extern int Close();
extern int Delay();
extern long Open();
extern int BltBitMap();
extern long SetRast();
extern int draw_cave_map();
extern int reset_cave_direction_animations();
extern int draw_cave_actor_sprite();
extern int cave_column_delta();
extern int cave_row_delta();
extern int cave_cell_manhattan_distance();
extern int play_cave_traversal_event();
extern int draw_cave_cell_scene();
extern int play_cave_timeout_sequence();

recovered(arg)
int arg;
{
    long saved_handle;
    long exp_handle;
    int i;
    int j;
    char *bitmap;
    short *cell;
    long grid_base;
    char *text;
    char c1;
    char line[80];
    int action;
    char c2;
    char kind;
    char kind2;
    char tile;
    unsigned int tick;
    unsigned int phase;
    int last;
    int dx;
    int dy;
    char flag7f;
    char flag80;
    char flag81;
    char flag82;
    int res;
    int i1;

    /* A: state reset and grid clear. */
    flag82 = 0;
    res = 0;
    unread_scene_flag = 0;
    action = 0;
    tile = 0;
    tick = 0;
    phase = 0;
    last = 0;
    cave_ending = 0;
    flag7f = 0;
    flag80 = 0;
    saved_handle = arc_file;
    for (i = 0; i < 64; i++)
        cave_cell_words[i] = 0;

    /* B: open cave map, parse 8 rows of 8 cell words. */
    request_disk(2);
    arc_file = Open("DT2:cavemaps.arc", 1005L);
    arc_read_index(arc_file);
    bitmap = LoadIT(arg, 0L);
    text = *(char **)(bitmap + 2);
    for (i = 0; i < 64; i += 8) {
        text = (char *)copy_text_line(text, line);
        sscanf(line, "%d %d %d %d %d %d %d %d",
                   &cave_cell_words[i], &cave_cell_words[i + 1], &cave_cell_words[i + 2], &cave_cell_words[i + 3],
                   &cave_cell_words[i + 4], &cave_cell_words[i + 5], &cave_cell_words[i + 6], &cave_cell_words[i + 7]);
    }
    free_text_block(bitmap);
    Close(arc_file);

    /* C: open exp.arc, draw static panels, set panel geometry. */
    request_disk(2);
    arc_file = Open("DT2:exp.arc", 1005L);
    arc_read_index(arc_file);
    exp_handle = arc_file;
    LoadIT(17, &cave_player_sprite_record);
    cave_player_sprite_record = 82;
    cave_player_sprite_record_y = 38;
    if (cave_sprites_stay_loaded != 0) {
        LoadIT(18, cave_party_looks_left_sprite);
        LoadIT(19, cave_party_looks_front_sprite);
        LoadIT(20, cave_party_looks_back_sprite);
        LoadIT(21, cave_party_looks_right_sprite);
    }
    LoadIT(4, &cave_back_wall_sprite);
    cave_back_wall_sprite = 220;
    cave_back_wall_sprite_y = 40;
    LoadIT(5, &cave_front_wall_sprite);
    cave_front_wall_sprite = 0;
    cave_front_wall_sprite_y = 144;
    LoadIT(6, &cave_right_wall_sprite);
    cave_right_wall_sprite = 240;
    cave_right_wall_sprite_y = 122;
    LoadIT(3, &cave_left_wall_sprite);
    cave_left_wall_sprite = 40;
    cave_left_wall_sprite_y = 24;
    LoadIT(22, &cave_small_stalagmite_sprite);
    cave_small_stalagmite_sprite = 71;
    cave_small_stalagmite_sprite_y = 141;
    LoadIT(23, &cave_large_stalagmite_sprite);
    cave_large_stalagmite_sprite = 176;
    cave_large_stalagmite_sprite_y = 110;
    LoadIT(26, &cave_front_crack_sprite);
    cave_front_crack_sprite = 141;
    cave_front_crack_sprite_y = 3;
    LoadIT(37, &cave_map_cursor_sprite);
    cave_map_cursor_sprite = 112;
    cave_map_cursor_sprite_y = 137;
    LoadIT(38, &cave_blink_1_sprite);
    LoadIT(39, &cave_blink_2_sprite);
    LoadIT(40, &cave_blink_3_sprite);
    LoadIT(41, &cave_blink_4_sprite);
    LoadIT(42, &cave_blink_5_sprite);
    LoadIT(43, &cave_treasure_diamond_sprite);
    cave_blink_1_sprite = cave_player_sprite_record + 16;
    cave_blink_2_sprite = cave_player_sprite_record + 28;
    cave_blink_3_sprite = cave_player_sprite_record + 53;
    cave_blink_4_sprite = cave_player_sprite_record + 99;
    cave_blink_5_sprite = cave_player_sprite_record + 112;
    cave_blink_1_sprite_y = cave_player_sprite_record_y + 61;
    cave_blink_2_sprite_y = cave_player_sprite_record_y + 39;
    cave_blink_3_sprite_y = cave_player_sprite_record_y + 15;
    cave_blink_4_sprite_y = cave_player_sprite_record_y + 41;
    cave_blink_5_sprite_y = cave_player_sprite_record_y + 59;
    cave_treasure_diamond_sprite = 160;
    cave_treasure_diamond_sprite_y = 115;
    cave_record_47_bitmap = 0;
    cave_record_47_bitmap = LoadIT(47, cave_record_47_bitmap);
    LoadIT(14, cave_long_torch_sprite);
    cave_torch_record = 14;
    free_scene_sample_set();
    request_disk(2);
    load_scene_sample_set(21);
    arc_file = exp_handle;
    request_disk(2);
    arc_read_index(arc_file);
    SetRast(screen_rast_port, 0L);
    draw_masked_sprite(&cave_map_cursor_sprite);

    /* D: locate the marked start cell (bit 5) and the goal cell (bit 4). */
    grid_base = (long)(cell = cave_cell_words);
    draw_cave_map(cell);
    for (i = 0; i < 64; i++, cell++) {
        if (*cell & 0x20)
            cave_finish_cell_index = i;
        else if (*cell & 0x10)
            cave_player_cell_index = i;
    }
    for (;;) {
        if ((cave_wandering_actor_cell_index = next_random_number() & 63) != cave_player_cell_index)
            break;
    }
    cell = cave_cell_words + cave_player_cell_index;
    cave_movement_animation_pending = 1;
    kind = 0;
    kind2 = 0;
    cave_torch_frame = 0;
    cave_elapsed_time_ticks = 0;
    G_h01_79A5 = 0;
    switch (difficulty_level) {
    case 0:
        flag81 = 20;
        cave_time_limit = 64;
        break;
    case 1:
        flag81 = 16;
        cave_time_limit = 48;
        break;
    case 2:
        flag81 = 7;
        cave_time_limit = 32;
        break;
    }
    cave_last_torch_ticks = cave_time_limit >> 2;
    play_sound(0);
    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    fade_palette_to_black();
    clear_input_direction_and_fire_state();

    /* E: main input loop. Sentinel actions (-1, -2, -3) leave the loop for section F. */
    for (;;) {
        if (cave_player_cell_index == cave_finish_cell_index)
            break;
        cave_player_to_finish_distance = cave_cell_manhattan_distance(cave_finish_cell_index, cave_player_cell_index);
        if (cave_movement_animation_pending != 0) {
            cave_elapsed_time_ticks++;
            if (cave_elapsed_time_ticks == (cave_time_limit >> 1) && cave_torch_record == 14) {
                free_bitmap_planes(&cave_long_torch_sprite_planes, cave_long_torch_sprite_bitmap_bytes_per_row, cave_long_torch_sprite_bitmap_rows);
                cave_torch_record = 15;
                request_disk(2);
                LoadIT(15, cave_half_torch_sprite);
            } else if (cave_elapsed_time_ticks == (cave_time_limit - cave_last_torch_ticks) && cave_torch_record == 15) {
                free_bitmap_planes(cave_half_torch_sprite_planes, cave_half_torch_sprite_bitmap_bytes_per_row, cave_half_torch_sprite_bitmap_rows);
                cave_torch_record = 16;
                request_disk(2);
                LoadIT(16, cave_short_torch_sprite);
            }
            if ((*cell & 0x40) != 0)
                cave_ending = 1;
            phase++;
            fade_palette_to_black();
            request_disk(2);
            LoadIT(0, archive_image_bitmap);
            draw_cave_cell_scene(cell, 1);
            if (kind == 0 || cave_sprites_stay_loaded != 0)
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            if (cave_elapsed_time_ticks > 1 && (*cell & 0x10) == 0 && (*cell & 0x40) == 0)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
            switch_display_buffer();
            draw_cave_cell_scene(cell, 0);
            if (kind == 0 || cave_sprites_stay_loaded != 0)
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            if (cave_elapsed_time_ticks > 1 && (*cell & 0x10) == 0 && (*cell & 0x40) == 0)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
            switch_display_buffer();
            palette_fade_target = cave_scene_palette;
            fade_palette_to_target(cave_scene_palette);
            cave_movement_animation_pending = 0;
            if (cave_sprites_stay_loaded != 0) {
                if (cave_elapsed_time_ticks > 1 && (*cell & 0x10) == 0 && (*cell & 0x40) == 0) {
                    draw_cave_cell_scene(cell, 0);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    Delay(50L);
                    total_money += 50;
                    play_sound(32);
                    draw_text(132, 128, "$50", 14, 0, 0);
                    switch_display_buffer();
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                }
            } else {
                if (kind == 1) {
                    LoadIT(10, cave_walking_party_sprite);
                    play_cave_traversal_event(3, 13, G_h01_0476, 10, cell);
                } else if (kind == 2) {
                    LoadIT(11, cave_walking_party_sprite);
                    play_cave_traversal_event(0, 12, G_h01_04DA, 11, cell);
                } else if (kind == 3) {
                    LoadIT(12, cave_walking_party_sprite);
                    play_cave_traversal_event(0, 13, G_h01_053E, 12, cell);
                } else if (kind == 4) {
                    LoadIT(13, cave_walking_party_sprite);
                    play_cave_traversal_event(3, 15, G_h01_059A, 13, cell);
                }
                for (i = 0; i < 2; i++) {
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                }
            }
            *cell = *cell | 0x10;
            if ((*cell & 0x40) == 0x40) {
                action = -2;
                break;
            }
            if (cave_elapsed_time_ticks >= cave_time_limit) {
                action = -1;
                break;
            }
            if (cave_sprites_stay_loaded == 0) {
                request_disk(2);
                if (*cell & 1) {
                    LoadIT(18, cave_party_looks_left_sprite);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                    cave_look_sprite_loaded |= 1;
                }
                if (*cell & 4) {
                    LoadIT(19, cave_party_looks_front_sprite);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                    cave_look_sprite_loaded |= 1;
                }
                if (*cell & 8) {
                    LoadIT(20, cave_party_looks_back_sprite);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                    cave_look_sprite_loaded |= 1;
                }
                if (*cell & 2) {
                    LoadIT(21, cave_party_looks_right_sprite);
                    draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                    switch_display_buffer();
                    cave_look_sprite_loaded |= 1;
                }
                play_sound(36);
            }
            clear_input_direction_and_fire_state();
        }
        action = 0;
        action = poll_controller_and_keyboard_input();

        /* Action class from the low five bits decides the feedback draw. */
        if ((action & 31) == 1 || (action & 31) == 2) {
            if (*cell & 8) {
                draw_cave_actor_sprite(&cave_party_looks_back_sprite, 17, 5);
                flag82 = 0;
            } else {
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                if (flag82 == 0) {
                    play_sound(70);
                    flag82 = 1;
                }
            }
        } else if ((action & 31) == 3 || (action & 31) == 4) {
            if (*cell & 2) {
                draw_cave_actor_sprite(&cave_party_looks_right_sprite, 17, 4);
                flag82 = 0;
            } else {
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                if (flag82 == 0) {
                    play_sound(70);
                    flag82 = 1;
                }
            }
        } else if ((action & 31) == 7 || (action & 31) == 8) {
            if (*cell & 1) {
                draw_cave_actor_sprite(&cave_party_looks_left_sprite, 17, 2);
                flag82 = 0;
            } else {
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                if (flag82 == 0) {
                    play_sound(70);
                    flag82 = 1;
                }
            }
        } else if ((action & 31) == 5 || (action & 31) == 6) {
            if (*cell & 4) {
                draw_cave_actor_sprite(&cave_party_looks_front_sprite, 17, 3);
                flag82 = 0;
            } else {
                draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
                if (flag82 == 0) {
                    play_sound(70);
                    flag82 = 1;
                }
            }
        } else {
            draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            flag82 = 0;
            if ((next_random_number() & 0xff) > 230 && tile == 0) {
                tile = next_random_number() % 5;
                if (tile == 0)
                    draw_masked_sprite(&cave_blink_1_sprite);
                else if (tile == 1)
                    draw_masked_sprite(&cave_blink_2_sprite);
                else if (tile == 2)
                    draw_masked_sprite(&cave_blink_3_sprite);
                else if (tile == 3)
                    draw_masked_sprite(&cave_blink_4_sprite);
                else
                    draw_masked_sprite(&cave_blink_5_sprite);
                tile = 1;
            } else {
                tile = 0;
            }
            if (tick > 14) {
                cave_elapsed_time_ticks++;
                tick = 0;
                if (cave_elapsed_time_ticks == (cave_time_limit >> 1) && cave_torch_record == 14) {
                    free_bitmap_planes(&cave_long_torch_sprite_planes, cave_long_torch_sprite_bitmap_bytes_per_row, cave_long_torch_sprite_bitmap_rows);
                    cave_torch_record = 15;
                    request_disk(2);
                    LoadIT(15, cave_half_torch_sprite);
                } else if (cave_elapsed_time_ticks == (cave_time_limit - cave_last_torch_ticks) && cave_torch_record == 15) {
                    free_bitmap_planes(cave_half_torch_sprite_planes, cave_half_torch_sprite_bitmap_bytes_per_row, cave_half_torch_sprite_bitmap_rows);
                    cave_torch_record = 16;
                    request_disk(2);
                    LoadIT(16, cave_short_torch_sprite);
                }
                if (cave_elapsed_time_ticks >= cave_time_limit) {
                    action = -1;
                    break;
                }
            }
        }

        flag7f = 0;
        if (phase++ > flag81) {
            if ((cave_player_cell_index - 8 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 4))
                || (cave_player_cell_index - 1 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 2))
                || (cave_player_cell_index + 1 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 1))
                || (cave_player_cell_index + 8 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 8))
                || (cave_player_cell_index - 8 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 1))
                || cave_wandering_actor_cell_index == cave_player_cell_index) {
            if (cave_player_cell_index + 1 == cave_wandering_actor_cell_index || cave_wandering_actor_cell_index == cave_player_cell_index)
                cave_wandering_actor_cell_index = cave_player_cell_index - 8;
            else if (cave_player_cell_index + 8 == cave_wandering_actor_cell_index)
                cave_wandering_actor_cell_index = cave_player_cell_index - 1;
            cave_ending = 1;
            action = -3;
            break;
            }
            if ((unsigned int)cave_player_to_finish_distance <= 6) {
                dx = cave_column_delta();
                dy = cave_row_delta();
                if (dy == 0) {
                    if (dx < 0)
                        phase = 0;
                    else if (dx > 0)
                        phase = 1;
                } else if (dy < 0) {
                    phase = 2;
                } else if (dy > 0) {
                    phase = 3;
                }
            } else {
                phase = next_random_number() & 3;
            }
            switch (phase) {
            case 0:
                if (cave_wandering_actor_cell_index > 0 && (cave_wandering_actor_cell_index & 7) != 0 && last + 1 != cave_wandering_actor_cell_index) {
                    if (cave_player_cell_index + 1 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 1) == 0)
                        ;
                    else {
                        last = cave_wandering_actor_cell_index;
                        cave_wandering_actor_cell_index--;
                        flag7f = 1;
                    }
                }
                break;
            case 1:
                if (cave_wandering_actor_cell_index + 1 <= 63 && (cave_wandering_actor_cell_index & 7) != 7 && cave_wandering_actor_cell_index + 1 != last) {
                    if (cave_player_cell_index == cave_wandering_actor_cell_index + 1 && (cave_cell_words[cave_wandering_actor_cell_index] & 2) == 0)
                        ;
                    else {
                        last = cave_wandering_actor_cell_index;
                        cave_wandering_actor_cell_index++;
                        flag7f = 1;
                    }
                }
                break;
            case 2:
                if (cave_wandering_actor_cell_index >= 8 && last + 8 != cave_wandering_actor_cell_index) {
                    if (cave_player_cell_index + 8 == cave_wandering_actor_cell_index && (cave_cell_words[cave_wandering_actor_cell_index] & 8) == 0)
                        ;
                    else {
                        last = cave_wandering_actor_cell_index;
                        cave_wandering_actor_cell_index -= 8;
                        flag7f = 1;
                    }
                }
                break;
            case 3:
                if (cave_wandering_actor_cell_index + 8 <= 63 && last != cave_wandering_actor_cell_index + 8) {
                    if (cave_player_cell_index == cave_wandering_actor_cell_index + 8 && (cave_cell_words[cave_wandering_actor_cell_index] & 4) == 0)
                        ;
                    else {
                        last = cave_wandering_actor_cell_index;
                        cave_wandering_actor_cell_index += 8;
                        flag7f = 1;
                    }
                }
                break;
            }
            phase = 0;
            if (flag7f != 0) {
                play_sound(82);
                flag7f = 0;
            }
        }
        if (tick++ > 60000)
            tick = 0;
        switch_display_buffer();
        if ((action & 128) && ((action & 31) == 1 || (action & 31) == 2)) {
            if (*cell & 8) {
                request_disk(2);
                play_sound(36);
                reset_cave_direction_animations(cell);
                cell -= 8;
                cave_player_cell_index -= 8;
                kind = 3;
                cave_movement_animation_pending = 1;
                phase++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(12, cave_walking_party_sprite);
                    kind2 = kind;
                    play_cave_traversal_event(0, 10, G_h01_0572, 12, cell);
                }
            }
        } else if ((action & 128) && ((action & 31) == 5 || (action & 31) == 6)) {
            if (*cell & 4) {
                play_sound(36);
                reset_cave_direction_animations(cell);
                cell += 8;
                cave_player_cell_index += 8;
                cave_movement_animation_pending = 1;
                kind = 2;
                phase++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(11, cave_walking_party_sprite);
                    kind2 = kind;
                    play_cave_traversal_event(0, 13, G_h01_050A, 11, cell);
                }
            }
        } else if ((action & 128) && ((action & 31) == 3 || (action & 31) == 4)) {
            if (*cell & 2) {
                play_sound(36);
                reset_cave_direction_animations(cell);
                cell += 1;
                cave_player_cell_index += 1;
                cave_movement_animation_pending = 1;
                kind = 1;
                phase++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(10, cave_walking_party_sprite);
                    kind2 = kind;
                    play_cave_traversal_event(1, 12, G_h01_04AA, 10, cell);
                }
            }
        } else if ((action & 128) && ((action & 31) == 7 || (action & 31) == 8)) {
            if (*cell & 1) {
                play_sound(36);
                reset_cave_direction_animations(cell);
                cell -= 1;
                cave_player_cell_index -= 1;
                cave_movement_animation_pending = 1;
                kind = 4;
                phase++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(13, cave_walking_party_sprite);
                    kind2 = kind;
                    play_cave_traversal_event(2, 13, G_h01_05D6, 13, cell);
                }
            }
        }
        action = 0;
    }

    /* F: action sentinels after the loop. */
    if (action == -1) {
        free_bitmap_planes(&cave_back_wall_sprite_planes, cave_back_wall_sprite_bitmap_bytes_per_row, cave_back_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_front_wall_sprite_planes, cave_front_wall_sprite_bitmap_bytes_per_row, cave_front_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_left_wall_sprite_planes, cave_left_wall_sprite_bitmap_bytes_per_row, cave_left_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_right_wall_sprite_planes, cave_right_wall_sprite_bitmap_bytes_per_row, cave_right_wall_sprite_bitmap_rows);
        res = 0;
        play_cave_timeout_sequence();
        free_bitmap(cave_record_47_bitmap);
        reset_cave_direction_animations(cell);
    } else if (action == -3) {
        free_bitmap_planes(&cave_back_wall_sprite_planes, cave_back_wall_sprite_bitmap_bytes_per_row, cave_back_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_front_wall_sprite_planes, cave_front_wall_sprite_bitmap_bytes_per_row, cave_front_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_left_wall_sprite_planes, cave_left_wall_sprite_bitmap_bytes_per_row, cave_left_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_right_wall_sprite_planes, cave_right_wall_sprite_bitmap_bytes_per_row, cave_right_wall_sprite_bitmap_rows);
        res = 0;
        request_disk(2);
        LoadIT(46, &cave_mummy_sprite);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        cave_mummy_sprite = 102;
        cave_mummy_sprite_y = 200 - cave_mummy_sprite_frame_rows;
        LoadIT(29, &cave_party_29_sprite);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        cave_party_29_sprite = 76;
        cave_party_29_sprite_y = 43;
        draw_masked_sprite(&cave_mummy_sprite);
        play_sound(83);
        switch_display_buffer();
        LoadIT(30, &cave_party_30_sprite);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        cave_party_30_sprite = 70;
        cave_party_30_sprite_y = 43;
        draw_masked_sprite(&cave_mummy_sprite);
        switch_display_buffer();
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        draw_masked_sprite(&cave_mummy_sprite);
        BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        for (i = 0; i < 16; i++) {
            BltBitMap(archive_image_bitmap, 64L, 5L, active_screen_bitmap, 64L, 5L, 176L, 195L, 192L, 255L, 0L);
            draw_masked_sprite((char *)((struct Rec54 *)&cave_party_29_sprite + (i & 1)));
            draw_masked_sprite(&cave_mummy_sprite);
            switch_display_buffer();
        }
        free_bitmap_planes(&cave_party_30_sprite_planes, cave_party_30_sprite_bitmap_bytes_per_row, cave_party_30_sprite_bitmap_rows);
        free_bitmap_planes(&cave_party_29_sprite_planes, cave_party_29_sprite_bitmap_bytes_per_row, cave_party_29_sprite_bitmap_rows);
        free_bitmap_planes(&cave_mummy_sprite_planes, cave_mummy_sprite_bitmap_bytes_per_row, cave_mummy_sprite_bitmap_rows);
        reset_cave_direction_animations(cell);
        free_bitmap(cave_record_47_bitmap);
        fade_palette_to_black();
        while (audio_channel_0_stream != 0)
            ;
    } else if (action == -2) {
        free_bitmap_planes(&cave_back_wall_sprite_planes, cave_back_wall_sprite_bitmap_bytes_per_row, cave_back_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_front_wall_sprite_planes, cave_front_wall_sprite_bitmap_bytes_per_row, cave_front_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_left_wall_sprite_planes, cave_left_wall_sprite_bitmap_bytes_per_row, cave_left_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_right_wall_sprite_planes, cave_right_wall_sprite_bitmap_bytes_per_row, cave_right_wall_sprite_bitmap_rows);
        res = 0;
        request_disk(2);
        LoadIT(28, &cave_party_28_sprite);
        for (i = 0; i < 2; i++) {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
            switch_display_buffer();
        }
        LoadIT(29, &cave_party_29_sprite);
        cave_party_29_sprite = 76;
        cave_party_29_sprite_y = 43;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        LoadIT(30, &cave_party_30_sprite);
        cave_party_30_sprite = 70;
        cave_party_30_sprite_y = 43;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        LoadIT(31, &G_h01_7602);
        G_h01_7602 = 88;
        G_h01_7604 = 43;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        LoadIT(32, &G_h01_7638);
        G_h01_7638 = 90;
        G_h01_763A = 43;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        LoadIT(33, &G_h01_766E);
        G_h01_766E = 88;
        G_h01_7670 = 64;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        LoadIT(34, &G_h01_76A4);
        G_h01_76A4 = 70;
        G_h01_76A6 = 73;
        draw_cave_actor_sprite(&cave_party_28_sprite, 17, 6);
        switch_display_buffer();
        free_bitmap_planes(&cave_party_28_sprite_planes, cave_party_28_sprite_bitmap_bytes_per_row, cave_party_28_sprite_bitmap_rows);
        free_bitmap(cave_record_47_bitmap);
        LoadIT(35, &G_h01_76DA);
        G_h01_76DA = 61;
        G_h01_76DC = 54;
        LoadIT(36, &G_h01_7710);
        G_h01_7710 = 70;
        G_h01_7712 = 42;
        play_sound(0);
        for (i = 0; i < 2; i++) {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            switch_display_buffer();
        }
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(22);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(72);
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) {
                if (j == 0)
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
                else
                    BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L, 192L, 255L, 0L);
                draw_masked_sprite((char *)((struct Rec54 *)&cave_party_29_sprite + i));
                switch_display_buffer();
            }
            if (j == 0)
                BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            else
                BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L, 192L, 255L, 0L);
            draw_masked_sprite(&cave_party_30_sprite);
            switch_display_buffer();
        }
        for (i = 0; i < 3; i++) {
            BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L, 192L, 255L, 0L);
            draw_masked_sprite((char *)((struct Rec54 *)&cave_party_29_sprite + i));
            switch_display_buffer();
        }
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(40);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(71);
        for (i = 3; i < 8; i++) {
            BltBitMap(archive_image_bitmap, 64L, 10L, active_screen_bitmap, 64L, 10L, 176L, 190L, 192L, 255L, 0L);
            draw_masked_sprite((char *)((struct Rec54 *)&cave_party_29_sprite + i));
            switch_display_buffer();
            Delay(1L);
        }
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
        for (i = 0; i < 8; i++)
            free_bitmap_planes((char *)((struct Rec54 *)&cave_party_29_sprite_planes + i), *(short *)((struct Rec54 *)&cave_party_29_sprite_bitmap_bytes_per_row + i),
                       *(short *)((struct Rec54 *)&cave_party_29_sprite_bitmap_rows + i));
        while (audio_channel_0_stream != 0)
            ;
    } else {
        cave_ending = 1;
        reset_cave_direction_animations(cell);
        request_disk(2);
        LoadIT(44, &cave_cheering_party_sprite);
        LoadIT(45, &cave_treasure_chest_sprite);
        cave_treasure_chest_sprite = 96;
        cave_treasure_chest_sprite_y = 94;
        fade_palette_to_black();
        LoadIT(0, archive_image_bitmap);
        draw_cave_cell_scene(cell, 0);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        draw_masked_sprite(&cave_treasure_chest_sprite);
        draw_masked_sprite(&cave_small_stalagmite_sprite);
        switch_display_buffer();
        palette_fade_target = cave_scene_palette;
        fade_palette_to_target(cave_scene_palette);
        draw_cave_cell_scene(cell, 0);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        draw_masked_sprite(&cave_treasure_chest_sprite);
        draw_masked_sprite(&cave_small_stalagmite_sprite);
        switch_display_buffer();
        for (i = 0; i < 3; i++) {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            draw_masked_sprite(&cave_treasure_chest_sprite);
            draw_masked_sprite(&cave_small_stalagmite_sprite);
            switch_display_buffer();
        }
        cave_ending = 2;
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(24);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(73);
        for (i = 0; i < 10; i++) {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
            draw_cave_actor_sprite(&cave_cheering_party_sprite, 17, 0);
            draw_masked_sprite(&cave_treasure_chest_sprite);
            draw_masked_sprite(&cave_small_stalagmite_sprite);
            switch_display_buffer();
        }
        free_bitmap_planes(&cave_cheering_party_sprite_planes, cave_cheering_party_sprite_bitmap_bytes_per_row, cave_cheering_party_sprite_bitmap_rows);
        free_bitmap_planes(&cave_treasure_chest_sprite_planes, cave_treasure_chest_sprite_bitmap_bytes_per_row, cave_treasure_chest_sprite_bitmap_rows);
        free_bitmap_planes(&cave_back_wall_sprite_planes, cave_back_wall_sprite_bitmap_bytes_per_row, cave_back_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_front_wall_sprite_planes, cave_front_wall_sprite_bitmap_bytes_per_row, cave_front_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_left_wall_sprite_planes, cave_left_wall_sprite_bitmap_bytes_per_row, cave_left_wall_sprite_bitmap_rows);
        free_bitmap_planes(&cave_right_wall_sprite_planes, cave_right_wall_sprite_bitmap_bytes_per_row, cave_right_wall_sprite_bitmap_rows);
        res = 1;
        while (audio_channel_0_stream != 0)
            ;
        free_scene_sample_set();
        free_bitmap(cave_record_47_bitmap);
    }

    /* G: teardown, restore the saved map handle, return the result word. */
    play_sound(0);
    switch (cave_torch_record) {
    case 14:
        free_bitmap_planes(&cave_long_torch_sprite_planes, cave_long_torch_sprite_bitmap_bytes_per_row, cave_long_torch_sprite_bitmap_rows);
        break;
    case 15:
        free_bitmap_planes(&cave_half_torch_sprite_planes, cave_half_torch_sprite_bitmap_bytes_per_row, cave_half_torch_sprite_bitmap_rows);
        break;
    case 16:
        free_bitmap_planes(&cave_short_torch_sprite_planes, cave_short_torch_sprite_bitmap_bytes_per_row, cave_short_torch_sprite_bitmap_rows);
        break;
    }
    free_bitmap_planes(&cave_small_stalagmite_sprite_planes, cave_small_stalagmite_sprite_bitmap_bytes_per_row, cave_small_stalagmite_sprite_bitmap_rows);
    free_bitmap_planes(&cave_large_stalagmite_sprite_planes, cave_large_stalagmite_sprite_bitmap_bytes_per_row, cave_large_stalagmite_sprite_bitmap_rows);
    free_bitmap_planes(&cave_player_sprite_planes, cave_player_sprite_bitmap_bytes_per_row, cave_player_sprite_bitmap_rows);
    if (cave_sprites_stay_loaded != 0) {
        free_bitmap_planes(&cave_party_looks_left_sprite_planes, cave_party_looks_left_sprite_bitmap_bytes_per_row, cave_party_looks_left_sprite_bitmap_rows);
        free_bitmap_planes(&cave_party_looks_front_sprite_planes, cave_party_looks_front_sprite_bitmap_bytes_per_row, cave_party_looks_front_sprite_bitmap_rows);
        free_bitmap_planes(&cave_party_looks_right_sprite_planes, cave_party_looks_right_sprite_bitmap_bytes_per_row, cave_party_looks_right_sprite_bitmap_rows);
        free_bitmap_planes(&cave_party_looks_back_sprite_planes, cave_party_looks_back_sprite_bitmap_bytes_per_row, cave_party_looks_back_sprite_bitmap_rows);
    }
    free_bitmap_planes(&cave_front_crack_sprite_planes, cave_front_crack_sprite_bitmap_bytes_per_row, cave_front_crack_sprite_bitmap_rows);
    free_bitmap_planes(&cave_blink_1_sprite_planes, cave_blink_1_sprite_bitmap_bytes_per_row, cave_blink_1_sprite_bitmap_rows);
    free_bitmap_planes(&cave_blink_2_sprite_planes, cave_blink_2_sprite_bitmap_bytes_per_row, cave_blink_2_sprite_bitmap_rows);
    free_bitmap_planes(&cave_blink_3_sprite_planes, cave_blink_3_sprite_bitmap_bytes_per_row, cave_blink_3_sprite_bitmap_rows);
    free_bitmap_planes(&cave_blink_4_sprite_planes, cave_blink_4_sprite_bitmap_bytes_per_row, cave_blink_4_sprite_bitmap_rows);
    free_bitmap_planes(&cave_blink_5_sprite_planes, cave_blink_5_sprite_bitmap_bytes_per_row, cave_blink_5_sprite_bitmap_rows);
    free_bitmap_planes(&cave_map_cursor_sprite_planes, cave_map_cursor_sprite_bitmap_bytes_per_row, cave_map_cursor_sprite_bitmap_rows);
    free_bitmap_planes(&cave_treasure_diamond_sprite_planes, cave_treasure_diamond_sprite_bitmap_bytes_per_row, cave_treasure_diamond_sprite_bitmap_rows);
    Close(arc_file);
    arc_file = saved_handle;
    arc_read_index(arc_file);
    fade_palette_to_black();
    free_scene_sample_set();
    if (res == 0) {
        request_disk(1);
        arc_read_index(arc_file);
        fade_palette_to_black();
        LoadIT(34, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        draw_text(176, 60, "Launchpad McQuack", 1, 0);
        draw_text(188, 76, "saves the day!", 1, 0);
        switch_display_buffer();
        palette_fade_target = G_h01_1726;
        fade_palette_to_target(G_h01_1726);
        if (wait_for_fire_input(20) != 0)
            play_sound(36);
        free_scene_sample_set();
    }
    return res;
}
