/* ov09_F_0000 v1: plain structured C; canonical declaration views where present. */
extern unsigned int next_random_number();
extern long Open();
extern int free_scene_sample_set();
extern int SetRast();
extern int request_disk();
extern int load_scene_sample_set();
extern int arc_read_index();
extern int fade_palette_to_black();
extern int switch_display_buffer();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern int BltBitMap();
extern int draw_masked_sprite();
extern int free_bitmap_planes();
extern int LoadIT();
extern int play_sound();
extern int fade_palette_to_target();
extern int copy_palette_to_color_map();
extern int copy_palette_to_copper_lists();
extern int draw_text();
extern int draw_decimal_value();
extern int wait_for_fire_input();
extern int Close();
extern int load_timed_scene_route_indices();
extern int draw_timed_scene_status_panel();
extern int update_timed_scene_event_slots();
extern unsigned char get_timed_event_frame_limit();
extern int configure_timed_item_animation();
struct FlagEntry { char value; char pad[11]; };
struct Table { int first; int second; char pad[2]; };
struct State { unsigned char kind; char pad1; unsigned int type; unsigned char mode; unsigned char step; char ticks; char pad7; int first; int second; };
extern struct Table timed_scene_event_position_offsets[64];
extern struct State timed_scene_active_events[3];
extern struct FlagEntry player_treasure_collected[35];
extern unsigned char timed_scene_event_spawn_masks[96];
extern unsigned int timed_scene_route_point_indices[6];
extern char *palette_fade_target;
extern unsigned char timed_scene_elapsed_round_count;
extern unsigned char timed_scene_event_capture_thresholds[12];
extern char G_h01_4334[12];
extern int photography_scene_palette;
extern int photography_flash_palette;
extern long palette_cycle_callback_index;
extern char palette_cycle_countdown_step;
extern int photo_foreground_1_sprite;
extern int photo_foreground_1_sprite_y;
extern int photo_foreground_1_sprite_bitmap_bytes_per_row;
extern int photo_foreground_1_sprite_bitmap_rows;
extern int photo_foreground_1_sprite_planes;
extern int photo_foreground_2_sprite;
extern int photo_foreground_2_sprite_y;
extern int photo_foreground_2_sprite_bitmap_bytes_per_row;
extern int photo_foreground_2_sprite_bitmap_rows;
extern int photo_foreground_2_sprite_planes;
extern int photo_foreground_3_sprite;
extern int photo_foreground_3_sprite_y;
extern int photo_foreground_3_sprite_bitmap_bytes_per_row;
extern int photo_foreground_3_sprite_bitmap_rows;
extern int photo_foreground_3_sprite_planes;
extern int photo_foreground_4_sprite;
extern int photo_foreground_4_sprite_y;
extern int photo_foreground_4_sprite_bitmap_bytes_per_row;
extern int photo_foreground_4_sprite_bitmap_rows;
extern int photo_foreground_4_sprite_planes;
extern int photo_foreground_5_sprite;
extern int photo_foreground_5_sprite_y;
extern int photo_foreground_5_sprite_bitmap_bytes_per_row;
extern int photo_foreground_5_sprite_bitmap_rows;
extern int photo_foreground_5_sprite_planes;
extern int photo_foreground_6_sprite;
extern int photo_foreground_6_sprite_y;
extern int photo_foreground_6_sprite_bitmap_bytes_per_row;
extern int photo_foreground_6_sprite_bitmap_rows;
extern int photo_foreground_6_sprite_planes;
extern int photo_foreground_7_sprite;
extern int photo_foreground_7_sprite_y;
extern int photo_foreground_7_sprite_bitmap_bytes_per_row;
extern int photo_foreground_7_sprite_bitmap_rows;
extern int photo_foreground_7_sprite_planes;
extern int photo_foreground_8_sprite;
extern int photo_foreground_8_sprite_y;
extern int photo_foreground_8_sprite_bitmap_bytes_per_row;
extern int photo_foreground_8_sprite_bitmap_rows;
extern int photo_foreground_8_sprite_planes;
extern int photo_foreground_9_sprite;
extern int photo_foreground_9_sprite_y;
extern int photo_foreground_9_sprite_bitmap_bytes_per_row;
extern int photo_foreground_9_sprite_bitmap_rows;
extern int photo_foreground_9_sprite_planes;
extern int photo_foreground_10_sprite;
extern int photo_foreground_10_sprite_y;
extern int photo_foreground_10_sprite_bitmap_bytes_per_row;
extern int photo_foreground_10_sprite_bitmap_rows;
extern int photo_foreground_10_sprite_planes;
extern int photo_foreground_11_sprite;
extern int photo_foreground_11_sprite_y;
extern int photo_foreground_11_sprite_bitmap_bytes_per_row;
extern int photo_foreground_11_sprite_bitmap_rows;
extern int photo_foreground_11_sprite_planes;
extern int photo_foreground_12_sprite;
extern int photo_foreground_12_sprite_y;
extern int photo_foreground_12_sprite_bitmap_bytes_per_row;
extern int photo_foreground_12_sprite_bitmap_rows;
extern int photo_foreground_12_sprite_planes;
extern int photo_foreground_13_sprite;
extern int photo_foreground_13_sprite_y;
extern int photo_foreground_13_sprite_bitmap_bytes_per_row;
extern int photo_foreground_13_sprite_bitmap_rows;
extern int photo_foreground_13_sprite_planes;
extern int photo_gorilla_sprite;
extern int photo_gorilla_sprite_y;
extern int photo_gorilla_sprite_bitmap_bytes_per_row;
extern int photo_gorilla_sprite_bitmap_rows;
extern int photo_gorilla_sprite_planes;
extern char photo_gorilla_sprite_frame;
extern int photo_bear_sprite;
extern int photo_bear_sprite_y;
extern int photo_bear_sprite_bitmap_bytes_per_row;
extern int photo_bear_sprite_bitmap_rows;
extern int photo_bear_sprite_planes;
extern char photo_bear_sprite_frame;
extern int photo_monkey_sprite;
extern int photo_monkey_sprite_y;
extern int photo_monkey_sprite_bitmap_bytes_per_row;
extern int photo_monkey_sprite_bitmap_rows;
extern int photo_monkey_sprite_planes;
extern char photo_monkey_sprite_frame;
extern int photo_elephant_1_sprite;
extern int photo_elephant_1_sprite_y;
extern int photo_elephant_1_sprite_bitmap_bytes_per_row;
extern int photo_elephant_1_sprite_bitmap_rows;
extern int photo_elephant_1_sprite_planes;
extern char photo_elephant_1_sprite_frame;
extern int photo_elephant_2_sprite;
extern int photo_elephant_2_sprite_y;
extern int photo_elephant_2_sprite_bitmap_bytes_per_row;
extern int photo_elephant_2_sprite_bitmap_rows;
extern int photo_elephant_2_sprite_planes;
extern char photo_elephant_2_sprite_frame;
extern int photo_llama_sprite;
extern int photo_llama_sprite_y;
extern int photo_llama_sprite_bitmap_bytes_per_row;
extern int photo_llama_sprite_bitmap_rows;
extern int photo_llama_sprite_planes;
extern char photo_llama_sprite_frame;
extern int photo_lynx_1_sprite;
extern int photo_lynx_1_sprite_y;
extern int photo_lynx_1_sprite_bitmap_bytes_per_row;
extern int photo_lynx_1_sprite_bitmap_rows;
extern int photo_lynx_1_sprite_planes;
extern char photo_lynx_1_sprite_frame;
extern int photo_lynx_2_sprite;
extern int photo_lynx_2_sprite_y;
extern int photo_lynx_2_sprite_bitmap_bytes_per_row;
extern int photo_lynx_2_sprite_bitmap_rows;
extern int photo_lynx_2_sprite_planes;
extern char photo_lynx_2_sprite_frame;
extern int photo_rhinoceros_1_sprite;
extern int photo_rhinoceros_1_sprite_y;
extern int photo_rhinoceros_1_sprite_bitmap_bytes_per_row;
extern int photo_rhinoceros_1_sprite_bitmap_rows;
extern int photo_rhinoceros_1_sprite_planes;
extern char photo_rhinoceros_1_sprite_frame;
extern int photo_rhinoceros_2_sprite;
extern int photo_rhinoceros_2_sprite_y;
extern int photo_rhinoceros_2_sprite_bitmap_bytes_per_row;
extern int photo_rhinoceros_2_sprite_bitmap_rows;
extern int photo_rhinoceros_2_sprite_planes;
extern char photo_rhinoceros_2_sprite_frame;
extern int photo_tiger_1_sprite;
extern int photo_tiger_1_sprite_y;
extern int photo_tiger_1_sprite_bitmap_bytes_per_row;
extern int photo_tiger_1_sprite_bitmap_rows;
extern int photo_tiger_1_sprite_planes;
extern char photo_tiger_1_sprite_frame;
extern int photo_tiger_2_sprite;
extern int photo_tiger_2_sprite_y;
extern int photo_tiger_2_sprite_bitmap_bytes_per_row;
extern int photo_tiger_2_sprite_bitmap_rows;
extern int photo_tiger_2_sprite_planes;
extern char photo_tiger_2_sprite_frame;
extern int photo_zebra_1_sprite;
extern int photo_zebra_1_sprite_y;
extern int photo_zebra_1_sprite_bitmap_bytes_per_row;
extern int photo_zebra_1_sprite_bitmap_rows;
extern int photo_zebra_1_sprite_planes;
extern char photo_zebra_1_sprite_frame;
extern int photo_zebra_2_sprite;
extern int photo_zebra_2_sprite_y;
extern int photo_zebra_2_sprite_bitmap_bytes_per_row;
extern int photo_zebra_2_sprite_bitmap_rows;
extern int photo_zebra_2_sprite_planes;
extern char photo_zebra_2_sprite_frame;
extern int photo_moose_1_sprite;
extern int photo_moose_1_sprite_y;
extern int photo_moose_1_sprite_bitmap_bytes_per_row;
extern int photo_moose_1_sprite_bitmap_rows;
extern int photo_moose_1_sprite_planes;
extern char photo_moose_1_sprite_frame;
extern int photo_moose_2_sprite;
extern int photo_moose_2_sprite_y;
extern int photo_moose_2_sprite_bitmap_bytes_per_row;
extern int photo_moose_2_sprite_bitmap_rows;
extern int photo_moose_2_sprite_planes;
extern char photo_moose_2_sprite_frame;
extern int photo_bonus_animal_sprite;
extern int photo_bonus_animal_sprite_y;
extern int photo_bonus_animal_sprite_bitmap_bytes_per_row;
extern int photo_bonus_animal_sprite_bitmap_rows;
extern int photo_bonus_animal_sprite_planes;
extern char photo_bonus_animal_sprite_frame;
extern int photo_album_page_sprite;
extern int photo_album_page_sprite_y;
extern int photo_album_page_sprite_bitmap_bytes_per_row;
extern int photo_album_page_sprite_bitmap_rows;
extern int photo_album_page_sprite_planes;
extern char photo_album_page_sprite_frame;
extern int photo_webby_sprite;
extern int photo_webby_sprite_y;
extern int photo_webby_sprite_bitmap_bytes_per_row;
extern int photo_webby_sprite_bitmap_rows;
extern int photo_webby_sprite_planes;
extern unsigned char timed_scene_selected_option_index;
extern int photo_alarm_clock_sprite;
extern int photo_alarm_clock_sprite_y;
extern int photo_alarm_clock_sprite_bitmap_bytes_per_row;
extern int photo_alarm_clock_sprite_bitmap_rows;
extern int photo_alarm_clock_sprite_planes;
extern int photo_clock_hand_sprite;
extern int photo_clock_hand_sprite_y;
extern int photo_clock_hand_sprite_bitmap_bytes_per_row;
extern int photo_clock_hand_sprite_bitmap_rows;
extern int photo_clock_hand_sprite_planes;
extern int photo_shutter_hand_sprite;
extern int photo_shutter_hand_sprite_y;
extern int photo_shutter_hand_sprite_bitmap_bytes_per_row;
extern int photo_shutter_hand_sprite_bitmap_rows;
extern int photo_shutter_hand_sprite_planes;
extern char photo_shutter_hand_sprite_frame;
extern int photo_film_roll_sprite;
extern int photo_film_roll_sprite_y;
extern int photo_film_roll_sprite_bitmap_bytes_per_row;
extern int photo_film_roll_sprite_bitmap_rows;
extern int photo_film_roll_sprite_planes;
extern unsigned int timed_scene_bonus_event_type;
extern char timed_scene_actions_remaining;
extern int G_h01_4276;
extern int G_h01_427A;
extern int G_h01_427C;
extern int G_h01_4280;
extern int G_h01_4282;
extern int G_h01_4286;
extern int G_h01_4288;
extern int G_h01_428C;
extern int G_h01_428E;
extern int G_h01_4292;
extern int G_h01_4294;
extern int G_h01_4298;
extern int G_h01_429A;
extern int G_h01_429E;
extern int G_h01_42A0;
extern int G_h01_42A4;
extern int G_h01_42A6;
extern int G_h01_42AA;
extern int G_h01_42AC;
extern int G_h01_42B0;
extern int G_h01_42B2;
extern int G_h01_42B6;
extern int G_h01_42B8;
extern int G_h01_42BC;
extern int G_h01_42BE;
extern int G_h01_42C2;
extern int G_h01_42C4;
extern int G_h01_42C8;
extern int G_h01_42CA;
extern int G_h01_42CE;
extern int G_h01_42D0;
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern long arc_file;
extern char difficulty_level;
extern char game_day;
extern char current_location;
extern long total_money;
extern long minigame_cash_winnings;
extern char unread_scene_flag;

struct Pt { int x; int y; };
struct Rec { char kind; char pad; int first; int second; };

recovered(arg)
int arg;
{
    int w2;
    unsigned int c;
    char lim;
    int small[6];
    char flags[12];
    struct Pt pts[12];
    char sel;
    long saved;
    int cnt;
    char first;
    int t5a;
    char b5b;
    int idx;
    struct Rec *rp;
    int result;
    int changed;
    char newflag;

    result = 0;
    changed = 0;
    newflag = 0;
    first = 0;
    b5b = 0;
    idx = 0;
    sel = 0;

    minigame_cash_winnings = 0;
    free_scene_sample_set();
    SetRast(screen_rast_port, 0L);
    request_disk(2);
    load_scene_sample_set(10);
    saved = arc_file;
    request_disk(2);
    arc_file = Open("DT2:ps.arc", 0x3edL);
    arc_read_index(arc_file);
    c = next_random_number() & 0xf;

    switch (arg) {
    case 1:
        if (c < 5) timed_scene_bonus_event_type = 0x1f;
        else if (c < 10) timed_scene_bonus_event_type = 0x2c;
        else timed_scene_bonus_event_type = 0x25;
        break;
    case 2:
        if (c < 2) timed_scene_bonus_event_type = 0x1e;
        else if (c < 4) timed_scene_bonus_event_type = 0x1f;
        else if (c < 6) timed_scene_bonus_event_type = 0x25;
        else if (c < 8) timed_scene_bonus_event_type = 0x23;
        else if (c < 10) timed_scene_bonus_event_type = 0x28;
        else if (c < 12) timed_scene_bonus_event_type = 0x2b;
        else timed_scene_bonus_event_type = 0x22;
        break;
    case 3:
        if (c & 1) timed_scene_bonus_event_type = 0x23;
        else timed_scene_bonus_event_type = 0x20;
        break;
    case 4:
        if (c < 3) timed_scene_bonus_event_type = 0x26;
        else if (c < 6) timed_scene_bonus_event_type = 0x27;
        else if (c < 9) timed_scene_bonus_event_type = 0x21;
        else if (c < 12) timed_scene_bonus_event_type = 0x22;
        else if (c < 15) timed_scene_bonus_event_type = 0x2a;
        else timed_scene_bonus_event_type = 0x2b;
        break;
    case 5:
        if (c < 3) timed_scene_bonus_event_type = 0x26;
        else if (c < 6) timed_scene_bonus_event_type = 0x27;
        else if (c < 9) timed_scene_bonus_event_type = 0x21;
        else if (c < 12) timed_scene_bonus_event_type = 0x22;
        else if (c < 15) timed_scene_bonus_event_type = 0x28;
        else timed_scene_bonus_event_type = 0x29;
        break;
    case 0:
    case 6:
    default:
        if (c < 5) timed_scene_bonus_event_type = 0x1e;
        else if (c < 10) timed_scene_bonus_event_type = 0x20;
        else if (c < 13) timed_scene_bonus_event_type = 0x28;
        else timed_scene_bonus_event_type = 0x29;
        break;
    }

    unread_scene_flag = 1;
    cnt = 0;
    small[0] = 0x76; small[1] = 0x7e;
    small[2] = 0x78; small[3] = 0x7d;
    small[4] = 0xb2; small[5] = 0x70;
    pts[0].x = 0x46;  pts[0].y = 0x32;
    pts[1].x = 0x8e;  pts[1].y = 0x31;
    pts[2].x = 0xda;  pts[2].y = 0x33;
    pts[3].x = 0x11c; pts[3].y = 0x33;
    pts[4].x = 0x48;  pts[4].y = 0x6d;
    pts[5].x = 0x8e;  pts[5].y = 0x6c;
    pts[6].x = 0xd9;  pts[6].y = 0x6c;
    pts[7].x = 0x11e; pts[7].y = 0x6c;
    pts[8].x = 0x45;  pts[8].y = 0xa6;
    pts[9].x = 0x90;  pts[9].y = 0xa6;
    pts[10].x = 0xdb; pts[10].y = 0xa4;
    pts[11].x = 0x122; pts[11].y = 0xa4;

    for (c = 0; c < 12; c++)
        flags[c] = 0;
    for (c = 0; c < 6; c++)
        timed_scene_route_point_indices[c] = 0;

    request_disk(2);
    LoadIT(0, archive_image_bitmap);
    LoadIT(1, &photo_foreground_1_sprite);
    photo_foreground_1_sprite = 3;
    photo_foreground_1_sprite_y = 0x3f;
    LoadIT(2, &photo_foreground_2_sprite);
    photo_foreground_2_sprite = 1;
    photo_foreground_2_sprite_y = 0x5a;
    LoadIT(3, &photo_foreground_3_sprite);
    photo_foreground_3_sprite = 0x29;
    photo_foreground_3_sprite_y = 0x78;
    LoadIT(4, &photo_foreground_4_sprite);
    photo_foreground_4_sprite = 0x46;
    photo_foreground_4_sprite_y = 0x2f;
    LoadIT(5, &photo_foreground_5_sprite);
    photo_foreground_5_sprite = 0x8c;
    photo_foreground_5_sprite_y = 0x2f;
    LoadIT(6, &photo_foreground_6_sprite);
    photo_foreground_6_sprite = 0x8d;
    photo_foreground_6_sprite_y = 0x35;
    LoadIT(7, &photo_foreground_7_sprite);
    photo_foreground_7_sprite = 0x8d;
    photo_foreground_7_sprite_y = 0x63;
    LoadIT(8, &photo_foreground_8_sprite);
    photo_foreground_8_sprite = 0xb6;
    photo_foreground_8_sprite_y = 0x3e;
    LoadIT(9, &photo_foreground_9_sprite);
    photo_foreground_9_sprite = 0xf9;
    photo_foreground_9_sprite_y = 0x47;
    LoadIT(10, &photo_foreground_10_sprite);
    photo_foreground_10_sprite = 0x112;
    photo_foreground_10_sprite_y = 0x43;
    LoadIT(11, &photo_foreground_11_sprite);
    photo_foreground_11_sprite = 0xe8;
    photo_foreground_11_sprite_y = 0x71;
    LoadIT(12, &photo_foreground_12_sprite);
    photo_foreground_12_sprite = 0xd9;
    photo_foreground_12_sprite_y = 0x8a;
    LoadIT(13, &photo_foreground_13_sprite);
    photo_foreground_13_sprite = 0xee;
    photo_foreground_13_sprite_y = 0x1c;

    load_timed_scene_route_indices(arg);
    request_disk(2);

    for (c = 0; c < 6; c++) {
        if (c > 0 && timed_scene_route_point_indices[c] == timed_scene_route_point_indices[0])
            continue;
        switch (timed_scene_route_point_indices[c]) {
        case 14: LoadIT(14, &photo_gorilla_sprite); break;
        case 15: LoadIT(15, &photo_bear_sprite); break;
        case 16: LoadIT(16, &photo_monkey_sprite); break;
        case 17: LoadIT(17, &photo_elephant_1_sprite); break;
        case 18: LoadIT(18, &photo_elephant_2_sprite); break;
        case 19: LoadIT(19, &photo_llama_sprite); break;
        case 20: LoadIT(20, &photo_lynx_1_sprite); break;
        case 21: LoadIT(21, &photo_lynx_2_sprite); break;
        case 22: LoadIT(22, &photo_rhinoceros_1_sprite); break;
        case 23: LoadIT(23, &photo_rhinoceros_2_sprite); break;
        case 24: LoadIT(24, &photo_tiger_1_sprite); break;
        case 25: LoadIT(25, &photo_tiger_2_sprite); break;
        case 26: LoadIT(26, &photo_zebra_1_sprite); break;
        case 27: LoadIT(27, &photo_zebra_2_sprite); break;
        case 28: LoadIT(28, &photo_moose_1_sprite); break;
        case 29: LoadIT(29, &photo_moose_2_sprite); break;
        }
    }

    LoadIT(timed_scene_bonus_event_type, &photo_bonus_animal_sprite);
    LoadIT(0x2e, &photo_webby_sprite);
    photo_webby_sprite = 0x75;
    photo_webby_sprite_y = 0x70;
    timed_scene_selected_option_index = 1;
    LoadIT(0x2f, &photo_alarm_clock_sprite);
    photo_alarm_clock_sprite = 8;
    photo_alarm_clock_sprite_y = 0xb0;
    LoadIT(0x30, &photo_clock_hand_sprite);
    photo_clock_hand_sprite = 8;
    photo_clock_hand_sprite_y = 0xb0;
    timed_scene_elapsed_round_count = 0;
    LoadIT(0x31, &photo_shutter_hand_sprite);
    photo_shutter_hand_sprite_frame = 1;
    photo_shutter_hand_sprite = small[timed_scene_selected_option_index * 2];
    photo_shutter_hand_sprite_y = small[timed_scene_selected_option_index * 2 + 1];
    LoadIT(0x32, &photo_film_roll_sprite);
    photo_film_roll_sprite = 0x110;
    photo_film_roll_sprite_y = 0xb2;
    play_sound(0);
    timed_scene_actions_remaining = 0xc;

    for (c = 0; c < 3; c++) {
        timed_scene_active_events[c].kind = 0;
        timed_scene_active_events[c].type = 0;
    }

    rp = (struct Rec *)timed_scene_event_spawn_masks;
    for (c = 0; c <= 31; c++, rp++) {
        switch (c + 14) {
        case 14:
        case 30:
            rp->kind = 12; rp->first = 0x30; rp->second = 0x30; break;
        case 15:
        case 31:
            rp->kind = 12; rp->first = 0x30; rp->second = 0x2e; break;
        case 16:
        case 32:
            rp->kind = 12; rp->first = 0x20; rp->second = 0x20; break;
        case 17:
        case 33:
            rp->kind = 2; rp->first = 0x40; rp->second = 0x3e; break;
        case 18:
        case 34:
            rp->kind = 1; rp->first = 0x40; rp->second = 0x3e; break;
        case 19:
        case 35:
            rp->kind = 4; rp->first = 0x20; rp->second = 0x20; break;
        case 21:
        case 37:
            rp->kind = 2; rp->first = 0x30; rp->second = 0x30; break;
        case 22:
        case 38:
            rp->kind = 1; rp->first = 0x30; rp->second = 0x2d; break;
        case 23:
        case 39:
            rp->kind = 2; rp->first = 0x30; rp->second = 0x2d; break;
        case 24:
        case 26:
        case 40:
        case 42:
            rp->kind = 2; rp->first = 0x30; rp->second = 0x30; break;
        case 20:
        case 25:
        case 27:
        case 36:
        case 41:
        case 43:
            rp->kind = 1; rp->first = 0x30; rp->second = 0x30; break;
        case 28:
        case 44:
            rp->kind = 1; rp->first = 0x30; rp->second = 0x2c; break;
        case 29:
        case 45:
            rp->kind = 2; rp->first = 0x30; rp->second = 0x2c; break;
        default:
            break;
        }
    }

    if (difficulty_level == 0)
        lim = 0x32;
    else if (difficulty_level == 1)
        lim = 0x28;
    else
        lim = 0x1e;

    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    fade_palette_to_black();
    SetRast(screen_rast_port, 0L);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xb0L,
               0xc0L, 0xffL, 0L);
    draw_timed_scene_status_panel((int)first);
    update_timed_scene_event_slots();
    draw_masked_sprite(&photo_webby_sprite);
    photo_shutter_hand_sprite_frame = timed_scene_selected_option_index;
    photo_shutter_hand_sprite = small[timed_scene_selected_option_index * 2];
    photo_shutter_hand_sprite_y = small[timed_scene_selected_option_index * 2 + 1];
    draw_masked_sprite(&photo_shutter_hand_sprite);
    switch_display_buffer();
    palette_fade_target = (char *)&photography_scene_palette;
    fade_palette_to_target(&photography_scene_palette);
    SetRast(screen_rast_port, 0L);
    clear_input_direction_and_fire_state();

    while (!changed) {
        w2 = 0;
        w2 = poll_controller_and_keyboard_input();
        clear_input_direction_and_fire_state();
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xb0L,
                   0xc0L, 0xffL, 0L);
        draw_timed_scene_status_panel((int)first);
        if (timed_scene_active_events[timed_scene_selected_option_index].kind == 0)
            newflag = 0;
        if (!newflag && (w2 & 0x80)) {
            w2 = 0;
            play_sound(0x6a);
            timed_scene_actions_remaining--;
            if (timed_scene_actions_remaining < 0)
                break;
            if (!newflag) {
                if (!(timed_scene_event_capture_thresholds[(long)timed_scene_selected_option_index * 12] >= get_timed_event_frame_limit(&timed_scene_active_events[timed_scene_selected_option_index]))) {
                    configure_timed_item_animation(&timed_scene_active_events[timed_scene_selected_option_index]);
                    flags[idx] = (char)timed_scene_active_events[timed_scene_selected_option_index].type;
                    if (flags[idx] == timed_scene_bonus_event_type)
                        play_sound(0x6c);
                    else if (flags[c] != 0)
                        play_sound(0x6b);
                    newflag = 1;
                }
            }
            idx++;
            t5a = timed_scene_active_events[timed_scene_selected_option_index].kind;
            for (c = 0; c < 4; c++) {
                SetRast(screen_rast_port, 0L);
                BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xb0L,
                           0xc0L, 0xffL, 0L);
                draw_timed_scene_status_panel((int)first);
                update_timed_scene_event_slots();
                draw_masked_sprite(&photo_webby_sprite);
                if (t5a) ;
                if (c == 0) {
                    copy_palette_to_color_map(&photography_flash_palette);
                    copy_palette_to_copper_lists();
                    switch_display_buffer();
                    palette_fade_target = (char *)&photography_scene_palette;
                    fade_palette_to_target(&photography_scene_palette);
                } else {
                    switch_display_buffer();
                }
            }
            continue;
        }

        {
            if ((w2 & 0x3f) == 8 || (w2 & 0x3f) == 7) {
                w2 = 0;
                if (timed_scene_selected_option_index != 0)
                    play_sound(0x6d);
                timed_scene_selected_option_index = 0;
            } else if ((w2 & 0x3f) == 2 || (w2 & 0x3f) == 3) {
                w2 = 0;
                if (timed_scene_selected_option_index != 2)
                    play_sound(0x6d);
                timed_scene_selected_option_index = 2;
            } else if ((w2 & 0x3f) == 1) {
                w2 = 0;
                if (timed_scene_selected_option_index != 1)
                    play_sound(0x6d);
                timed_scene_selected_option_index = 1;
            }
        }
        update_timed_scene_event_slots();
        draw_masked_sprite(&photo_webby_sprite);
        photo_shutter_hand_sprite_frame = timed_scene_selected_option_index;
        photo_shutter_hand_sprite = small[timed_scene_selected_option_index * 2];
        photo_shutter_hand_sprite_y = small[timed_scene_selected_option_index * 2 + 1];
        draw_masked_sprite(&photo_shutter_hand_sprite);
        switch_display_buffer();
        {
            if (cnt++ > lim) {
                cnt = 0;
                if (first)
                    timed_scene_elapsed_round_count++;
                else
                    first = 1;
            }
        }
        if (timed_scene_actions_remaining <= 0 || timed_scene_elapsed_round_count > 10)
            changed = 1;
    }

    free_bitmap_planes(&photo_foreground_1_sprite_planes, photo_foreground_1_sprite_bitmap_bytes_per_row, photo_foreground_1_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_2_sprite_planes, photo_foreground_2_sprite_bitmap_bytes_per_row, photo_foreground_2_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_3_sprite_planes, photo_foreground_3_sprite_bitmap_bytes_per_row, photo_foreground_3_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_4_sprite_planes, photo_foreground_4_sprite_bitmap_bytes_per_row, photo_foreground_4_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_5_sprite_planes, photo_foreground_5_sprite_bitmap_bytes_per_row, photo_foreground_5_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_6_sprite_planes, photo_foreground_6_sprite_bitmap_bytes_per_row, photo_foreground_6_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_7_sprite_planes, photo_foreground_7_sprite_bitmap_bytes_per_row, photo_foreground_7_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_8_sprite_planes, photo_foreground_8_sprite_bitmap_bytes_per_row, photo_foreground_8_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_9_sprite_planes, photo_foreground_9_sprite_bitmap_bytes_per_row, photo_foreground_9_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_10_sprite_planes, photo_foreground_10_sprite_bitmap_bytes_per_row, photo_foreground_10_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_11_sprite_planes, photo_foreground_11_sprite_bitmap_bytes_per_row, photo_foreground_11_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_12_sprite_planes, photo_foreground_12_sprite_bitmap_bytes_per_row, photo_foreground_12_sprite_bitmap_rows);
    free_bitmap_planes(&photo_foreground_13_sprite_planes, photo_foreground_13_sprite_bitmap_bytes_per_row, photo_foreground_13_sprite_bitmap_rows);
    free_scene_sample_set();
    SetRast(screen_rast_port, 0L);

    for (c = 0; c < 32; c++) {
        switch (c + 14) {
        case 16: case 17: case 18: case 19:
        case 32: case 33: case 34: case 35:
            break;
        default:
            timed_scene_event_position_offsets[c].first = 0x2c;
            timed_scene_event_position_offsets[c].second = 0x2c;
            break;
        }
    }

    for (c = 0; c < 12; c++) {
        if (flags[c] == timed_scene_bonus_event_type)
            sel = timed_scene_bonus_event_type - 16;
        else
            sel = flags[c];
        switch ((int)sel) {
        case 14:
            photo_gorilla_sprite = pts[c].x - timed_scene_event_position_offsets[0].first;
            photo_gorilla_sprite_y = pts[c].y - timed_scene_event_position_offsets[0].second;
            photo_gorilla_sprite_frame = 0;
            draw_masked_sprite(&photo_gorilla_sprite);
            break;
        case 15:
            photo_bear_sprite = pts[c].x - timed_scene_event_position_offsets[1].first;
            photo_bear_sprite_y = pts[c].y - timed_scene_event_position_offsets[1].second;
            photo_bear_sprite_frame = 0;
            draw_masked_sprite(&photo_bear_sprite);
            break;
        case 16:
            photo_monkey_sprite = pts[c].x - timed_scene_event_position_offsets[2].first;
            photo_monkey_sprite_y = pts[c].y - timed_scene_event_position_offsets[2].second;
            photo_monkey_sprite_frame = 0;
            draw_masked_sprite(&photo_monkey_sprite);
            break;
        case 17:
            photo_elephant_1_sprite = pts[c].x - timed_scene_event_position_offsets[3].first + 8;
            photo_elephant_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[3].second + 8;
            photo_elephant_1_sprite_frame = 0;
            draw_masked_sprite(&photo_elephant_1_sprite);
            break;
        case 18:
            photo_elephant_2_sprite = pts[c].x - timed_scene_event_position_offsets[4].first + 8;
            photo_elephant_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[4].second + 8;
            photo_elephant_2_sprite_frame = 0;
            draw_masked_sprite(&photo_elephant_2_sprite);
            break;
        case 19:
            photo_llama_sprite = pts[c].x - timed_scene_event_position_offsets[5].first;
            photo_llama_sprite_y = pts[c].y - timed_scene_event_position_offsets[5].second;
            photo_llama_sprite_frame = 0;
            draw_masked_sprite(&photo_llama_sprite);
            break;
        case 20:
            photo_lynx_1_sprite = pts[c].x - timed_scene_event_position_offsets[6].first;
            photo_lynx_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[6].second;
            photo_lynx_1_sprite_frame = 0;
            draw_masked_sprite(&photo_lynx_1_sprite);
            break;
        case 21:
            photo_lynx_2_sprite = pts[c].x - timed_scene_event_position_offsets[7].first;
            photo_lynx_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[7].second;
            photo_lynx_2_sprite_frame = 0;
            draw_masked_sprite(&photo_lynx_2_sprite);
            break;
        case 22:
            photo_rhinoceros_1_sprite = pts[c].x - timed_scene_event_position_offsets[8].first;
            photo_rhinoceros_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[8].second;
            photo_rhinoceros_1_sprite_frame = 0;
            draw_masked_sprite(&photo_rhinoceros_1_sprite);
            break;
        case 23:
            photo_rhinoceros_2_sprite = pts[c].x - timed_scene_event_position_offsets[9].first;
            photo_rhinoceros_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[9].second;
            photo_rhinoceros_2_sprite_frame = 0;
            draw_masked_sprite(&photo_rhinoceros_2_sprite);
            break;
        case 24:
            photo_tiger_1_sprite = pts[c].x - timed_scene_event_position_offsets[10].first;
            photo_tiger_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[10].second;
            photo_tiger_1_sprite_frame = 0;
            draw_masked_sprite(&photo_tiger_1_sprite);
            break;
        case 25:
            photo_tiger_2_sprite = pts[c].x - timed_scene_event_position_offsets[11].first;
            photo_tiger_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[11].second;
            photo_tiger_2_sprite_frame = 0;
            draw_masked_sprite(&photo_tiger_2_sprite);
            break;
        case 26:
            photo_zebra_1_sprite = pts[c].x - timed_scene_event_position_offsets[12].first;
            photo_zebra_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[12].second;
            photo_zebra_1_sprite_frame = 0;
            draw_masked_sprite(&photo_zebra_1_sprite);
            break;
        case 27:
            photo_zebra_2_sprite = pts[c].x - timed_scene_event_position_offsets[13].first;
            photo_zebra_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[13].second;
            photo_zebra_2_sprite_frame = 0;
            draw_masked_sprite(&photo_zebra_2_sprite);
            break;
        case 28:
            photo_moose_1_sprite = pts[c].x - timed_scene_event_position_offsets[14].first;
            photo_moose_1_sprite_y = pts[c].y - timed_scene_event_position_offsets[14].second;
            photo_moose_1_sprite_frame = 0;
            draw_masked_sprite(&photo_moose_1_sprite);
            break;
        case 29:
            photo_moose_2_sprite = pts[c].x - timed_scene_event_position_offsets[15].first;
            photo_moose_2_sprite_y = pts[c].y - timed_scene_event_position_offsets[15].second;
            photo_moose_2_sprite_frame = 0;
            draw_masked_sprite(&photo_moose_2_sprite);
            break;
        default:
            break;
        }

        if (flags[c] == timed_scene_bonus_event_type) {
            photo_bonus_animal_sprite = pts[c].x - timed_scene_event_position_offsets[timed_scene_bonus_event_type - 14].first;
            photo_bonus_animal_sprite_y = pts[c].y - timed_scene_event_position_offsets[timed_scene_bonus_event_type - 14].second;
            if (timed_scene_bonus_event_type == 0x21 || timed_scene_bonus_event_type == 0x22) {
                photo_bonus_animal_sprite += 8;
                photo_bonus_animal_sprite_y += 8;
            }
            photo_bonus_animal_sprite_frame = 0;
            if (timed_scene_bonus_event_type == 0x1e)
                photo_bonus_animal_sprite_frame = 1;
            draw_masked_sprite(&photo_bonus_animal_sprite);
        }
    }

    for (c = 0; c < 6; c++) {
        if (c > 0 && timed_scene_route_point_indices[c] == timed_scene_route_point_indices[0])
            continue;
        switch (timed_scene_route_point_indices[c]) {
        case 14: free_bitmap_planes(&photo_gorilla_sprite_planes, photo_gorilla_sprite_bitmap_bytes_per_row, photo_gorilla_sprite_bitmap_rows); break;
        case 15: free_bitmap_planes(&photo_bear_sprite_planes, photo_bear_sprite_bitmap_bytes_per_row, photo_bear_sprite_bitmap_rows); break;
        case 16: free_bitmap_planes(&photo_monkey_sprite_planes, photo_monkey_sprite_bitmap_bytes_per_row, photo_monkey_sprite_bitmap_rows); break;
        case 17: free_bitmap_planes(&photo_elephant_1_sprite_planes, photo_elephant_1_sprite_bitmap_bytes_per_row, photo_elephant_1_sprite_bitmap_rows); break;
        case 18: free_bitmap_planes(&photo_elephant_2_sprite_planes, photo_elephant_2_sprite_bitmap_bytes_per_row, photo_elephant_2_sprite_bitmap_rows); break;
        case 19: free_bitmap_planes(&photo_llama_sprite_planes, photo_llama_sprite_bitmap_bytes_per_row, photo_llama_sprite_bitmap_rows); break;
        case 20: free_bitmap_planes(&photo_lynx_1_sprite_planes, photo_lynx_1_sprite_bitmap_bytes_per_row, photo_lynx_1_sprite_bitmap_rows); break;
        case 21: free_bitmap_planes(&photo_lynx_2_sprite_planes, photo_lynx_2_sprite_bitmap_bytes_per_row, photo_lynx_2_sprite_bitmap_rows); break;
        case 22: free_bitmap_planes(&photo_rhinoceros_1_sprite_planes, photo_rhinoceros_1_sprite_bitmap_bytes_per_row, photo_rhinoceros_1_sprite_bitmap_rows); break;
        case 23: free_bitmap_planes(&photo_rhinoceros_2_sprite_planes, photo_rhinoceros_2_sprite_bitmap_bytes_per_row, photo_rhinoceros_2_sprite_bitmap_rows); break;
        case 24: free_bitmap_planes(&photo_tiger_1_sprite_planes, photo_tiger_1_sprite_bitmap_bytes_per_row, photo_tiger_1_sprite_bitmap_rows); break;
        case 25: free_bitmap_planes(&photo_tiger_2_sprite_planes, photo_tiger_2_sprite_bitmap_bytes_per_row, photo_tiger_2_sprite_bitmap_rows); break;
        case 26: free_bitmap_planes(&photo_zebra_1_sprite_planes, photo_zebra_1_sprite_bitmap_bytes_per_row, photo_zebra_1_sprite_bitmap_rows); break;
        case 27: free_bitmap_planes(&photo_zebra_2_sprite_planes, photo_zebra_2_sprite_bitmap_bytes_per_row, photo_zebra_2_sprite_bitmap_rows); break;
        case 28: free_bitmap_planes(&photo_moose_1_sprite_planes, photo_moose_1_sprite_bitmap_bytes_per_row, photo_moose_1_sprite_bitmap_rows); break;
        case 29: free_bitmap_planes(&photo_moose_2_sprite_planes, photo_moose_2_sprite_bitmap_bytes_per_row, photo_moose_2_sprite_bitmap_rows); break;
        }
    }

    free_bitmap_planes(&photo_bonus_animal_sprite_planes, photo_bonus_animal_sprite_bitmap_bytes_per_row, photo_bonus_animal_sprite_bitmap_rows);
    free_bitmap_planes(&photo_webby_sprite_planes, photo_webby_sprite_bitmap_bytes_per_row, photo_webby_sprite_bitmap_rows);
    free_bitmap_planes(&photo_alarm_clock_sprite_planes, photo_alarm_clock_sprite_bitmap_bytes_per_row, photo_alarm_clock_sprite_bitmap_rows);
    free_bitmap_planes(&photo_clock_hand_sprite_planes, photo_clock_hand_sprite_bitmap_bytes_per_row, photo_clock_hand_sprite_bitmap_rows);
    free_bitmap_planes(&photo_shutter_hand_sprite_planes, photo_shutter_hand_sprite_bitmap_bytes_per_row, photo_shutter_hand_sprite_bitmap_rows);
    free_bitmap_planes(&photo_film_roll_sprite_planes, photo_film_roll_sprite_bitmap_bytes_per_row, photo_film_roll_sprite_bitmap_rows);
    fade_palette_to_black();
    request_disk(2);
    LoadIT(0x33, &photo_album_page_sprite);
    photo_album_page_sprite = 0;
    photo_album_page_sprite_y = 0;
    photo_album_page_sprite_frame = 0;
    draw_masked_sprite(&photo_album_page_sprite);
    free_bitmap_planes(&photo_album_page_sprite_planes, photo_album_page_sprite_bitmap_bytes_per_row, photo_album_page_sprite_bitmap_rows);

    for (c = 0; c < 12; c++) {
        if (flags[c] == timed_scene_bonus_event_type) {
            draw_text(pts[c].x - 38, pts[c].y + 3, "$", 0, 0);
            draw_decimal_value(pts[c].x - 30, pts[c].y + 3, 0x1f4L, 0, 0, 0);
            minigame_cash_winnings += 0x1f4;
            result = 1;
        } else if (flags[c] != 0) {
            draw_text(pts[c].x - 38, pts[c].y + 3, "$", 0, 0);
            draw_decimal_value(pts[c].x - 30, pts[c].y + 3, 0x32L, 0, 0, 0);
            minigame_cash_winnings += 0x32;
        }
    }

    draw_text(0x90, 0xb8, "$", 0, 0);
    draw_decimal_value(0x98, 0xb8, minigame_cash_winnings, 0, 0, 0);
    total_money += minigame_cash_winnings;
    switch_display_buffer();
    palette_fade_target = (char *)&photography_scene_palette;
    fade_palette_to_target(&photography_scene_palette);
    clear_input_direction_and_fire_state();
    wait_for_fire_input(0x28);
    Close(arc_file);
    arc_file = saved;
    arc_read_index(arc_file);
    if (result)
        player_treasure_collected[current_location].value = 1;
    game_day++;
    return result;
}
