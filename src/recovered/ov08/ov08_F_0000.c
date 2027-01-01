struct Entry { unsigned char kind; char active; char rest[4]; };
struct Slot { int x; int y; int t; char pad[46]; char st; char tail; };
struct Sprite { int x; int y; int t; int u; int w; int h; long p; char data[36]; char st; char tail; };
extern char *mountain_map;
extern struct Entry *mountain_things;
extern char *mountain_player_picture;
extern char mountain_player_narrow_sprite[54];
extern char mountain_player_wide_sprite[54];
extern char mountain_player_wide_sprite_planes[1];
extern int mountain_player_wide_sprite_bitmap_bytes_per_row;
extern int mountain_player_wide_sprite_bitmap_rows;
extern int mountain_player_narrow_sprite_bitmap_bytes_per_row;
extern int mountain_player_narrow_sprite_bitmap_rows;
extern char mountain_player_narrow_sprite_planes[1];
extern char mountain_hook_directions[32];
extern char mountain_map_1[1];
extern char mountain_map_2[1];
extern char mountain_map_3[1];
extern char mountain_things_1[1];
extern char mountain_things_2[1];
extern char mountain_things_3[1];
extern char mountain_scene_palette[1];
extern int mountain_nephew_colours;
extern int G_h01_160A;
extern int G_h01_160C;
extern int G_h01_160E;
extern char palette_cycle_countdown_step;
extern long palette_cycle_callback_index;
extern char G_h01_12BB;
extern char mountain_ledge_tile_sprite_frame;
extern int mountain_ledge_tile_sprite;
extern int mountain_ledge_tile_sprite_y;
extern int mountain_life_cap_sprite;
extern int mountain_money_panel_sprite;
extern int mountain_day_calendar_sprite;
extern int mountain_shown_player_x[16];
extern int mountain_shown_player_y[16];
extern int mountain_shown_player_frame[16];
extern int mountain_shown_player_state[16];
extern int mountain_shown_bitmap;
extern char mountain_shown_bitmap_low_byte;
extern int mountain_player_x;
extern int mountain_player_y;
extern int mountain_player_frame;
extern int mountain_player_row;
extern int mountain_player_column;
extern int mountain_player_state;
extern int mountain_player_faces_left;
extern int mountain_player_countdown;
extern char mountain_rope_is_shown;
extern char mountain_player_is_at_passage;
extern int mountain_passage_x;
extern unsigned char mountain_passage_row;
extern unsigned char mountain_lives_remaining;
extern unsigned char mountain_idle_passes;
extern long mountain_background_bitmap;
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long arc_file;
extern long total_money;
extern char difficulty_level;
extern char *screen_foreground_pen;
extern int clear_input_direction_and_fire_state();
extern int play_sound();
extern int request_disk();
extern long Open();
extern int arc_read_index();
extern long LoadIT();
extern int load_mountain_sprites();
extern int free_scene_sample_set();
extern int load_scene_sample_set();
extern int fade_palette_to_black();
extern int reset_mountain_things_for_game();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int BltBitMap();
extern int draw_mountain_rows();
extern int draw_mountain_status();
extern int advance_mountain_things();
extern int draw_masked_sprite();
extern int copy_palette_to_copper_lists();
extern int reset_mountain_things_for_life();
extern int poll_controller_and_keyboard_input();
extern int mul36();
extern int SetAPen();
extern int Move();
extern int Draw();
extern int draw_decimal_value();
extern int refresh_mountain_view();
extern int free_bitmap_planes();
extern int free_bitmap();
extern int free_mountain_sprites();
extern int Close();
extern int mountain_money_panel_sprite_y;
extern int mountain_day_calendar_sprite_y;
extern int mountain_day_calendar_sprite_bitmap_bytes_per_row;
extern int mountain_day_calendar_sprite_bitmap_rows;
extern int mountain_day_calendar_sprite_planes;
extern int mountain_money_panel_sprite_bitmap_bytes_per_row;
extern int mountain_money_panel_sprite_bitmap_rows;
extern int mountain_money_panel_sprite_planes;
extern int mountain_life_cap_sprite_bitmap_bytes_per_row;
extern int mountain_life_cap_sprite_bitmap_rows;
extern int mountain_life_cap_sprite_planes;
extern int mountain_ledge_tile_sprite_bitmap_bytes_per_row;
extern int mountain_ledge_tile_sprite_bitmap_rows;
extern int mountain_ledge_tile_sprite_planes;
extern int mountain_ledge_tile_sprite_y;
extern char mountain_player_frame_low_byte;
extern int mountain_passage_x;

recovered(P)
int P;
{
    long saved;
    long handle;
    struct Sprite spr;
    int local40, local42, local44, local46, local48, local4a, local4c, local4e;
    int local50, local52, local54, local56, local58, local5a;
    unsigned char c5b, c5c, c5d, c5e, c5f, c60, c61;
    unsigned char dummy62;
    unsigned char c63;
    char c64;
    unsigned char c65;
    int local68, local6a;
    int ret;

    c5d = 0;
    dummy62 = 1;
    clear_input_direction_and_fire_state();
    play_sound(0x21);
    saved = arc_file;
    request_disk(2);
    handle = Open("DT2:mt.arc", 1005L);
    arc_file = handle;
    arc_read_index(arc_file);
    LoadIT(0x11, &mountain_money_panel_sprite);
    LoadIT(0x10, &mountain_day_calendar_sprite);
    mountain_money_panel_sprite = 0x28;
    mountain_money_panel_sprite_y = 0xab;
    mountain_day_calendar_sprite = 8;
    mountain_day_calendar_sprite_y = 0xaf;
    mountain_background_bitmap = 0;
    mountain_background_bitmap = LoadIT(0, mountain_background_bitmap);
    LoadIT(1, &mountain_ledge_tile_sprite);
    LoadIT(2, mountain_player_narrow_sprite);
    LoadIT(3, mountain_player_wide_sprite);
    LoadIT(4, &spr);
    LoadIT(12, &mountain_life_cap_sprite);
    load_mountain_sprites();
    switch (P) {
    case 0:
        mountain_map = mountain_map_1;
        mountain_things = (struct Entry *)mountain_things_1;
        break;
    case 1:
        mountain_map = mountain_map_2;
        mountain_things = (struct Entry *)mountain_things_2;
        break;
    case 2:
        mountain_map = mountain_map_3;
        mountain_things = (struct Entry *)mountain_things_3;
        break;
    default:
        mountain_map = mountain_map_1;
        mountain_things = (struct Entry *)mountain_things_1;
        break;
    }
    free_scene_sample_set();
    request_disk(2);
    load_scene_sample_set(4);
    request_disk(2);
    arc_read_index(arc_file);
    palette_cycle_countdown_step = 0;
    palette_cycle_callback_index = 0;
    fade_palette_to_black();
    G_h01_12BB = 0;
    mountain_lives_remaining = 3;
    c65 = 0;
    reset_mountain_things_for_game();
    clear_input_direction_and_fire_state();
    while (mountain_lives_remaining > 0 && !c65) {
        mountain_player_row = 0;
        for (local42 = 1; mountain_map[local42] == 'F'; local42++)
            ;
        mountain_player_picture = mountain_player_narrow_sprite;
        mountain_player_column = local42;
        mountain_player_x = mountain_player_column * 16;
        mountain_player_y = 0x83;
        mountain_player_frame = 0x14;
        mountain_player_state = 0;
        mountain_shown_player_x[0] = mountain_player_x;
        mountain_shown_player_y[0] = mountain_player_y;
        mountain_shown_player_frame[0] = mountain_player_frame;
        mountain_shown_player_state[0] = mountain_player_state;
        mountain_shown_player_x[1] = mountain_player_x;
        mountain_shown_player_y[1] = mountain_player_y;
        mountain_shown_player_frame[1] = mountain_player_frame;
        mountain_shown_player_state[1] = mountain_player_state;
        mountain_player_picture[0x34] = 20;
        mountain_player_faces_left = 0;
        c63 = 0;
        mountain_rope_is_shown = 0;
        local40 = 0;
        c5d = 0;
        reset_mountain_things_for_life();
        switch (mountain_lives_remaining) {
        case 3:
            mountain_nephew_colours = 0x500;
            G_h01_160A = 0x800;
            G_h01_160C = 0xc00;
            G_h01_160E = 0xd44;
            break;
        case 2:
            mountain_nephew_colours = 5;
            G_h01_160A = 8;
            G_h01_160C = 0x11c;
            G_h01_160E = 0x44d;
            break;
        case 1:
            mountain_nephew_colours = 0x62;
            G_h01_160A = 0x82;
            G_h01_160C = 0xb3;
            G_h01_160E = 0x4d8;
            break;
        }
        copy_palette_to_copper_lists(0);
        *(int *)mountain_player_picture = mountain_player_x;
        ((int *)mountain_player_picture)[1] = mountain_player_y;
        draw_mountain_rows(c5d);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
        draw_mountain_status();
        advance_mountain_things(c5d, 0);
        draw_masked_sprite(mountain_player_picture);
        switch_display_buffer();
        palette_fade_target = mountain_scene_palette;
        fade_palette_to_target(mountain_scene_palette);
        draw_mountain_rows(c5d);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
        draw_mountain_status();
        advance_mountain_things(c5d, 0);
        draw_masked_sprite(mountain_player_picture);
        switch_display_buffer();
        c5e = 0;
        while (!c5e) {
            c5b = 0;
            c5b = poll_controller_and_keyboard_input();
            c5c = (c5b & 0x80) ? 1 : 0;
            if (--local40 <= 0) {
                local40 = 0;
                switch (mountain_player_state) {
                case 0:
                    mountain_player_picture = mountain_player_narrow_sprite;
                    if (c5c) {
                        if (mountain_player_faces_left == 0) {
                            mountain_player_frame = 0x15;
                            c64 = 0;
                            local48 = 0xb;
                            local4a = 0xe;
                            local4c = mountain_hook_directions[c64 * 2] * 4 + mountain_player_x + 0xb;
                            local4e = mountain_hook_directions[c64 * 2 + 1] * 4 + mountain_player_y + 0xe;
                        } else {
                            mountain_player_frame = 0x1b;
                            c64 = 8;
                            local48 = 0x17;
                            local4a = 0xe;
                            local4c = mountain_hook_directions[c64 * 2] * 4 + mountain_player_x + 0x17;
                            local4e = mountain_hook_directions[c64 * 2 + 1] * 4 + mountain_player_y + 0xe;
                        }
                        mountain_player_state = 4;
                        play_sound(0x10);
                        mountain_player_countdown = 10;
                        mountain_rope_is_shown = 1;
                    } else {
                        mountain_rope_is_shown = 0;
                        switch ((unsigned char)c5b) {
                        case 1:
                            if (mountain_player_is_at_passage != 0) {
                                mountain_player_state = 10;
                                play_sound(0x13);
                            } else {
                                if (mountain_player_faces_left == 0) {
                                    if (mountain_map[(long)(mountain_player_row + 1) * 21 + (mountain_player_column + 1)] == '0') {
                                        mountain_player_frame = 0x16;
                                        mountain_player_x += 0x10;
                                        mountain_player_state = 3;
                                        play_sound(0x19);
                                        mountain_player_countdown = 0;
                                        local40 = 1;
                                    } else {
                                        mountain_player_frame = 0x16;
                                        mountain_player_x += 0x10;
                                        mountain_player_state = 2;
                                        local40 = 1;
                                        mountain_player_countdown = 1;
                                    }
                                } else if (mountain_player_faces_left == 1) {
                                    if (mountain_map[(long)(mountain_player_row + 1) * 21 + (mountain_player_column - 1)] == '8') {
                                        mountain_player_frame = 0x1c;
                                        mountain_player_x -= 16;
                                        mountain_player_state = 3;
                                        play_sound(0x19);
                                        mountain_player_countdown = 0;
                                        local40 = 1;
                                    } else {
                                        mountain_player_frame = 0x1c;
                                        mountain_player_x -= 16;
                                        mountain_player_state = 2;
                                        local40 = 1;
                                        mountain_player_countdown = 1;
                                    }
                                }
                            }
                            break;
                        case 5:
                            if (mountain_player_faces_left == 0) {
                                if (mountain_player_frame == 0x14)
                                    mountain_player_x += 16;
                                mountain_player_frame = 0x16;
                                local40 = 5;
                            } else if (mountain_player_faces_left == 1) {
                                if (mountain_player_frame == 0x1a)
                                    mountain_player_x -= 16;
                                mountain_player_frame = 0x1c;
                                local40 = 5;
                            }
                            break;
                        case 7:
                            if (mountain_player_faces_left == 0) {
                                mountain_player_frame = 0x1a;
                                mountain_player_faces_left = 1;
                                mountain_player_x += 16;
                                local40 = 2;
                            } else {
                                if (c63 == 0)
                                    mountain_player_frame = 0xa;
                                else
                                    mountain_player_frame = 0xf;
                                c63 ^= 1;
                                mountain_player_x -= 16;
                                mountain_player_state = 1;
                                mountain_player_countdown = 0;
                            }
                            break;
                        case 3:
                            if (mountain_player_faces_left == 1) {
                                mountain_player_frame = 0x14;
                                mountain_player_faces_left = 0;
                                mountain_player_x -= 16;
                                local40 = 2;
                            } else {
                                if (c63 == 0)
                                    mountain_player_frame = 0;
                                else
                                    mountain_player_frame = 5;
                                c63 ^= 1;
                                mountain_player_x += 16;
                                mountain_player_state = 1;
                                mountain_player_countdown = 0;
                            }
                            break;
                        default:
                            if (mountain_player_frame == 0x16)
                                mountain_player_x -= 16;
                            else if (mountain_player_frame == 0x1c)
                                mountain_player_x += 16;
                            mountain_player_frame = (mountain_player_faces_left == 0) ? 0x14 : 0x1a;
                            break;
                        }
                    }
                    break;
                case 1:
                    mountain_player_picture = mountain_player_narrow_sprite;
                    local40 = 0;
                    mountain_player_countdown++;
                    if (mountain_player_countdown == 3)
                        play_sound(10);
                    if (mountain_player_faces_left == 0) {
                        if (mountain_player_countdown < 5)
                            mountain_player_frame++;
                        else
                            mountain_player_state = 0;
                    } else {
                        if (mountain_player_countdown < 5)
                            mountain_player_frame++;
                        else
                            mountain_player_state = 0;
                    }
                    break;
                case 2:
                    if (mountain_player_countdown != 0) {
                        mountain_player_picture = mountain_player_wide_sprite;
                        if (mountain_player_faces_left == 0)
                            mountain_player_frame = 0;
                        else
                            mountain_player_frame = 6;
                        local40 = 1;
                        mountain_player_y -= 8;
                        mountain_player_countdown = 0;
                    } else {
                        mountain_player_picture = mountain_player_narrow_sprite;
                        play_sound(10);
                        if (mountain_player_faces_left == 0) {
                            mountain_player_frame = 0x14;
                            mountain_player_x += 16;
                        } else {
                            mountain_player_frame = 0x1a;
                            mountain_player_x -= 16;
                        }
                        mountain_player_y += 8;
                        local40 = 0;
                        mountain_player_state = 0;
                    }
                    break;
                case 3:
                    mountain_player_countdown++;
                    mountain_player_picture = mountain_player_wide_sprite;
                    if (mountain_player_faces_left == 0) {
                        switch (mountain_player_countdown) {
                        case 1:
                            mountain_player_frame = 0;
                            mountain_player_x -= 8;
                            mountain_player_y -= 16;
                            break;
                        case 2:
                            mountain_player_frame = 1;
                            mountain_player_x += 8;
                            mountain_player_y -= 10;
                            local40 = 2;
                            break;
                        case 3:
                            mountain_player_frame = 2;
                            local40 = 2;
                            break;
                        case 4:
                            mountain_player_frame = 3;
                            mountain_player_y++;
                            local40 = 2;
                            break;
                        case 0:
                        case 5:
                        default:
                            mountain_player_frame = 0x14;
                            mountain_player_picture = mountain_player_narrow_sprite;
                            mountain_player_y -= 15;
                            mountain_player_state = 0;
                            mountain_player_row++;
                            local40 = 0;
                            break;
                        }
                    } else {
                        switch (mountain_player_countdown) {
                        case 1:
                            mountain_player_frame = 6;
                            mountain_player_y -= 16;
                            break;
                        case 2:
                            mountain_player_frame = 7;
                            mountain_player_x -= 8;
                            mountain_player_y -= 10;
                            local40 = 2;
                            break;
                        case 3:
                            mountain_player_frame = 8;
                            local40 = 2;
                            break;
                        case 4:
                            mountain_player_frame = 9;
                            mountain_player_y += 1;
                            local40 = 2;
                            break;
                        case 0:
                        case 5:
                        default:
                            mountain_player_frame = 0x1a;
                            mountain_player_picture = mountain_player_narrow_sprite;
                            mountain_player_x += 8;
                            mountain_player_y -= 15;
                            mountain_player_state = 0;
                            mountain_player_row++;
                            local40 = 0;
                            break;
                        }
                    }
                    break;
                case 4:
                    local40 = 0;
                    if (!c5c && mountain_player_countdown > 0)
                        c5c = 1;
                    if (c5c) {
                        if (mountain_player_faces_left == 0) {
                            c64--;
                            c64 &= 0xf;
                            local4c = mountain_hook_directions[c64 * 2] * 4 + mountain_player_x + 11;
                            local4e = mountain_hook_directions[c64 * 2 + 1] * 4 + mountain_player_y + 14;
                        } else {
                            c64++;
                            c64 &= 0xf;
                            local4c = mountain_hook_directions[c64 * 2] * 4 + mountain_player_x + 0x17;
                            local4e = mountain_hook_directions[c64 * 2 + 1] * 4 + mountain_player_y + 14;
                        }
                        mountain_player_countdown--;
                        if (c64 == 4)
                            play_sound(0x10);
                        else if (c64 == 12)
                            play_sound(0x1d);
                    } else {
                        if (mountain_player_faces_left == 0) {
                            local50 = -mountain_hook_directions[2 * (15 - c64) + 1];
                            local52 = -mountain_hook_directions[2 * (15 - c64)];
                            c64 -= 2;
                            c64 &= 0xf;
                        } else {
                            local50 = -mountain_hook_directions[2 * c64 + 1];
                            local52 = mountain_hook_directions[2 * c64];
                            c64 += 2;
                            c64 &= 0xf;
                        }
                        local4c += local50;
                        local4e += local52;
                        mountain_player_countdown = (4 >> (difficulty_level)) + 8;
                        mountain_player_state = 5;
                        play_sound(12);
                    }
                    break;
                case 5:
                    if (mountain_player_countdown > 0) {
                        mountain_player_countdown--;
                        local4c += local50;
                        local4e += local52;
                        if (local4e <= 0 || ((local4e + 8) % 40 < 16 && local4e < mountain_player_y + 16)) {
                            if (local4e < 0)
                                local4e = 0;
                            if (local4c < 0)
                                local4c = 0;
                            if (local4c > 320)
                                local4c = 320;
                            c5f = c5d + (160 - (local4e + 8)) / 40 + 1;
                            if (c5f < 25) {
                                c60 = (int)mountain_map[(long)c5f * 21 + (local4c >> 4)];
                                switch (c60) {
                                case '0': case '8':
                                    if (local4c > mountain_player_x + 12) {
                                        local56 = (local4c - (mountain_player_x + 12) >> 1) + mountain_player_y + 16;
                                        local58 = (local4c - (mountain_player_x + 12) >> 2) - 8;
                                        local5a = 0;
                                        c61 = 1;
                                        mountain_player_x += 24;
                                    } else {
                                        local56 = (mountain_player_x + 12 - local4c >> 1) + mountain_player_y + 16;
                                        local58 = (mountain_player_x + 12 - local4c >> 2) - 8;
                                        local5a = 0;
                                        c61 = 0;
                                        mountain_player_x -= 24;
                                    }
                                    if (local56 > 128)
                                        local56 = 128;
                                    if (c60 == '0') {
                                        mountain_player_frame = 0x18;
                                        mountain_player_faces_left = 0;
                                        local48 = 0x15;
                                        local4c = (local4c & 0xfff0) + 5;
                                        local54 = local4c - 0x15;
                                    } else {
                                        mountain_player_frame = 0x1e;
                                        mountain_player_faces_left = 1;
                                        local48 = 0xb;
                                        local4c = (local4c & 0xfff0) + 0xb;
                                        local54 = local4c - 0xb;
                                    }
                                    local4e = 160 - (c5f - c5d) * 40;
                                    local4a = 0;
                                    play_sound(0x11);
                                    mountain_player_state = 6;
                                    break;
                                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                                    if (local52 > 0) {
                                        local52 = -4;
                                        local4e -= 16;
                                    } else {
                                        local52 = 4;
                                        local4e += 16;
                                    }
                                    break;
                                case 'F':
                                default:
                                    break;
                                }
                            }
                        }
                    } else {
                        play_sound(0x16);
                        mountain_rope_is_shown = 0;
                        mountain_player_state = 0;
                        if (mountain_player_faces_left == 0)
                            mountain_player_frame = 0x14;
                        else
                            mountain_player_frame = 0x1a;
                    }
                    break;
                case 6:
                    if (local54 > mountain_player_x) {
                        if (c61 == 1) {
                            mountain_player_x += 8;
                            mountain_player_y += 2;
                        } else {
                            mountain_player_x -= 8;
                            mountain_player_y -= 2;
                        }
                    } else {
                        if (c61 == 1) {
                            mountain_player_x += 8;
                            mountain_player_y -= 2;
                        } else {
                            mountain_player_x -= 8;
                            mountain_player_y += 2;
                        }
                    }
                    if (mountain_player_y > 128)
                        mountain_player_y = 128;
                    if (mountain_player_x < 0) {
                        mountain_player_x = 0;
                        local58--;
                    } else if (mountain_player_y > 0x118) {
                        mountain_player_x = 0x118;
                        local58--;
                    }
                    local5a++;
                    if (local5a >= local58) {
                        local58 -= 8;
                        local5a = 0;
                        c61 ^= 1;
                        play_sound(c61 ? 0x5a : 0x5d);
                    }
                    if (local58 <= 0) {
                        mountain_player_x = local54;
                        mountain_player_state = 7;
                        play_sound(0);
                        mountain_player_countdown = 0;
                        local40 = 1;
                    }
                    break;
                case 7:
                    if (mountain_player_y - 16 < local4e) {
                        mountain_player_picture = mountain_player_wide_sprite;
                        switch (mountain_player_countdown) {
                        case 0:
                            mountain_rope_is_shown = 0;
                            mountain_player_y = local4e - 16;
                            if (mountain_player_faces_left == 0)
                                mountain_player_frame = 1;
                            else
                                mountain_player_frame = 7;
                            local40 = 3;
                            break;
                        case 1:
                            mountain_player_frame = mountain_player_faces_left == 0 ? 2 : 8;
                            local40 = 3;
                            break;
                        case 2:
                            play_sound(0x77);
                            mountain_player_frame = mountain_player_faces_left == 0 ? 3 : 9;
                            local40 = 3;
                            break;
                        case 3:
                        default:
                            mountain_player_x = local4c & 0xfff0;
                            if (mountain_player_faces_left == 1)
                                mountain_player_y -= 16;
                            mountain_player_y = local4e - 29;
                            mountain_player_state = 0;
                            mountain_player_picture = mountain_player_narrow_sprite;
                            if (mountain_player_faces_left == 0)
                                mountain_player_frame = 0x14;
                            else
                                mountain_player_frame = 0x1a;
                            local40 = 0;
                            break;
                        }
                        mountain_player_countdown++;
                    } else {
                        mountain_player_picture = mountain_player_narrow_sprite;
                        switch (mountain_player_frame) {
                        case 30:
                            mountain_player_y -= 9;
                            mountain_player_frame = 0x1f;
                            local40 = 2;
                            break;
                        case 31:
                            mountain_player_y -= 6;
                            mountain_player_frame = 0x1e;
                            local40 = 3;
                            break;
                        case 24:
                            mountain_player_y -= 9;
                            mountain_player_frame = 0x19;
                            local40 = 2;
                            break;
                        case 25:
                            mountain_player_y -= 6;
                            mountain_player_frame = 0x18;
                            local40 = 3;
                            break;
                        }
                    }
                    break;
                case 8:
                    if (mountain_player_y > 128) {
                        mountain_lives_remaining--;
                        c5e = 1;
                        continue;
                    }
                    mountain_player_picture = mountain_player_wide_sprite;
                    if (mountain_map[(long)mountain_player_row * 21 + mountain_player_column] != 'F' && mountain_player_y % 40 < 16) {
                        mountain_player_frame = mountain_player_faces_left == 0 ? 5 : 11;
                        local40 = 0;
                    } else {
                        mountain_player_frame = mountain_player_faces_left == 0 ? 4 : 10;
                        local40 = 1;
                    }
                    mountain_player_y += 8;
                    mountain_rope_is_shown = 0;
                    break;
                case 9:
                    mountain_player_picture = mountain_player_wide_sprite;
                    if (mountain_player_y > 120) {
                        mountain_player_picture = mountain_player_narrow_sprite;
                        mountain_player_frame = mountain_player_faces_left == 0 ? 20 : 26;
                        mountain_player_y = 0x83;
                        mountain_player_state = 0;
                        play_sound(0x77);
                        local40 = 0;
                    } else if (mountain_map[(long)mountain_player_row * 21 + mountain_player_column] != 'F' && mountain_player_y % 40 > 16 && mountain_player_countdown > 10) {
                        mountain_player_picture = mountain_player_narrow_sprite;
                        mountain_player_frame = mountain_player_faces_left == 0 ? 20 : 26;
                        mountain_player_y = 160 - (mountain_player_row - c5d) * 40 - 29;
                        mountain_player_state = 0;
                        play_sound(0x77);
                        local40 = 0;
                    } else {
                        mountain_player_y += 8;
                        mountain_player_frame = 10;
                        mountain_player_countdown++;
                    }
                    mountain_rope_is_shown = 0;
                    break;
                case 10:
                    if (mountain_player_row < mountain_passage_row)
                        mountain_player_y -= 40;
                    else if (mountain_player_row > mountain_passage_row)
                        mountain_player_y += 40;
                    else {
                        mountain_player_x = mountain_passage_x;
                        mountain_player_state = 0;
                        play_sound(0x14);
                        mountain_player_picture = mountain_player_narrow_sprite;
                        mountain_player_frame = mountain_player_faces_left == 0 ? 20 : 26;
                    }
                    mountain_rope_is_shown = 0;
                    break;
                }
            }
            if (mountain_player_x < 0)
                mountain_player_x = 0;
            if (mountain_player_x > 0x120)
                mountain_player_x = 0x120;
            mountain_player_row = c5d + (160 - (mountain_player_y + 16)) / 40;
            mountain_player_column = (mountain_player_x >> 4) - mountain_player_faces_left + 1;
            if (mountain_player_frame == 0x16)
                mountain_player_column--;
            else if (mountain_player_frame == 0x1c)
                mountain_player_column++;
            if (mountain_player_column == local68 && mountain_player_row == local6a && (mountain_player_frame == 0x14 || mountain_player_frame == 0x1a))
                mountain_idle_passes++;
            else {
                local68 = mountain_player_column;
                local6a = mountain_player_row;
                mountain_idle_passes = 0;
            }
            if (mountain_player_state == 0 && mountain_map[(long)mountain_player_row * 21 + mountain_player_column] == 'F' && mountain_player_row != 0) {
                if (mountain_map[(long)(mountain_player_row - 1) * 21 + mountain_player_column] != 'F') {
                    mountain_player_row--;
                    mountain_player_y = 160 - (mountain_player_row - c5d) * 40 - 29;
                    mountain_player_picture = mountain_player_narrow_sprite;
                    if (mountain_player_faces_left == 0) {
                        mountain_player_frame = 0x16;
                        mountain_player_x += 16;
                    } else {
                        mountain_player_frame = 0x1c;
                        mountain_player_x -= 16;
                    }
                    local40 = 2;
                } else {
                    mountain_player_state = 8;
                    play_sound(0xf);
                    mountain_player_y += 8;
                    mountain_player_countdown = 0;
                }
            }
            if (mountain_player_row > c5d + 2) {
                local42 = 10;
                do {
                    mountain_player_y += 10;
                    local4e += 10;
                    local46 = (((unsigned int)(c5d + 5)) % 5) * 40;
                    BltBitMap(mountain_background_bitmap, 0L, (long)(local46 + 40 - local42), active_screen_bitmap, 0L, 0L, 320L, (long)local42, 192L, 255L, 0L);
                    if (c5d + 5 < 25) {
                        local44 = 0;
                        do {
                            if (mountain_map[(long)(c5d + 5) * 21 + local44] != 'F') {
                                mountain_ledge_tile_sprite_frame = mountain_map[(long)(c5d + 5) * 21 + local44] - '0';
                                mountain_ledge_tile_sprite = local44 * 16;
                                mountain_ledge_tile_sprite_y = local42 - 40;
                                draw_masked_sprite(&mountain_ledge_tile_sprite);
                            }
                            local44++;
                        } while (local44 < 20);
                    }
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, (long)local42, 320L, (long)(168 - local42), 192L, 255L, 0L);
                    advance_mountain_things(c5d, local42);
                    *(int *)mountain_player_picture = mountain_player_x;
                    ((int *)mountain_player_picture)[1] = mountain_player_y;
                    mountain_player_picture[0x34] = mountain_player_frame_low_byte;
                    if (mountain_player_state != 10)
                        draw_masked_sprite(mountain_player_picture);
                    if (mountain_rope_is_shown != 0) {
                        if (local4c < 0)
                            local4c = 0;
                        else if (local4c > 0x136)
                            local4c = 0x136;
                        if (local4e < 0)
                            local4e = 0;
                        else if (local4e > 0xbe)
                            local4e = 0xbe;
                        *screen_foreground_pen = 0x10;
                        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
                        Move(screen_rast_port, (long)(mountain_player_x + local48), (long)(mountain_player_y + local4a));
                        Draw(screen_rast_port, (long)local4c, (long)local4e);
                    }
                    draw_mountain_status();
                    mountain_shown_player_x[mountain_shown_bitmap] = mountain_player_x;
                    mountain_shown_player_y[mountain_shown_bitmap] = mountain_player_y;
                    mountain_shown_player_frame[mountain_shown_bitmap] = mountain_player_frame;
                    mountain_shown_player_state[mountain_shown_bitmap] = mountain_player_state;
                    mountain_shown_bitmap_low_byte ^= 1;
                    switch_display_buffer();
                    local42 += 10;
                } while (local42 <= 40);
                c5d++;
                draw_mountain_rows(c5d);
                BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
            } else {
                if (mountain_player_row <= c5d && c5d > 0 && mountain_player_state != 8 && mountain_player_state != 6 && mountain_player_state != 7) {
                    local42 = 10;
                    do {
                        mountain_player_y -= 10;
                        local4e -= 10;
                        BltBitMap(archive_image_bitmap, 0L, (long)local42, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
                        if (local42 > 32 && c5d > 0) {
                            local46 = ((unsigned int)(c5d - 1) % 5) * 40;
                            BltBitMap(mountain_background_bitmap, 0L, (long)local46, active_screen_bitmap, 0L, (long)(200 - local42), 320L, (long)(local42 - 32), 192L, 255L, 0L);
                            local44 = 0;
                            do {
                                if (mountain_map[(long)(c5d - 1) * 21 + local44] != 'F') {
                                    mountain_ledge_tile_sprite_frame = mountain_map[(long)(c5d - 1) * 21 + local44] - '0';
                                    mountain_ledge_tile_sprite = local44 * 16;
                                    mountain_ledge_tile_sprite_y = 200 - local42;
                                    draw_masked_sprite(&mountain_ledge_tile_sprite);
                                }
                                local44++;
                            } while (local44 < 20);
                        }
                        advance_mountain_things(c5d, -local42);
                        *(int *)mountain_player_picture = mountain_player_x;
                        ((int *)mountain_player_picture)[1] = mountain_player_y;
                        mountain_player_picture[0x34] = mountain_player_frame_low_byte;
                        if (mountain_player_state != 10)
                            draw_masked_sprite(mountain_player_picture);
                        if (mountain_rope_is_shown != 0) {
                            if (local4c < 0)
                                local4c = 0;
                            else if (local4c > 0x136)
                                local4c = 0x136;
                            if (local4e < 0)
                                local4e = 0;
                            else if (local4e > 0xbe)
                                local4e = 0xbe;
                            *screen_foreground_pen = 0x10;
                            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
                            Move(screen_rast_port, (long)(mountain_player_x + local48), (long)(mountain_player_y + local4a));
                            Draw(screen_rast_port, (long)local4c, (long)local4e);
                        }
                        draw_mountain_status();
                        mountain_shown_player_x[mountain_shown_bitmap] = mountain_player_x;
                        mountain_shown_player_y[mountain_shown_bitmap] = mountain_player_y;
                        mountain_shown_player_frame[mountain_shown_bitmap] = mountain_player_frame;
                        mountain_shown_player_state[mountain_shown_bitmap] = mountain_player_state;
                        mountain_shown_bitmap_low_byte ^= 1;
                        switch_display_buffer();
                        local42 += 10;
                    } while (local42 <= 40);
                    c5d--;
                    draw_mountain_rows(c5d);
                    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
                } else {
                    refresh_mountain_view(c5d);
                    draw_masked_sprite(&mountain_money_panel_sprite);
                    draw_decimal_value(168, 174, total_money, 1, 26, 1);
                }
            }
            if (mountain_player_row == 24 && mountain_player_state == 0) {
                c65 = 1;
                c5e = 1;
            }
            advance_mountain_things(c5d, 0);
            *(int *)mountain_player_picture = mountain_player_x;
            ((int *)mountain_player_picture)[1] = mountain_player_y;
            mountain_player_picture[0x34] = mountain_player_frame_low_byte;
            if (mountain_player_state != 10)
                draw_masked_sprite(mountain_player_picture);
            if (mountain_rope_is_shown != 0) {
                *screen_foreground_pen = 0x10;
                if (local4c < 0)
                    local4c = 0;
                else if (local4c > 0x136)
                    local4c = 0x136;
                if (local4e < 0)
                    local4e = 0;
                else if (local4e > 0xbe)
                    local4e = 0xbe;
                SetAPen(screen_rast_port, (long)*screen_foreground_pen);
                Move(screen_rast_port, (long)(mountain_player_x + local48), (long)(mountain_player_y + local4a));
                Draw(screen_rast_port, (long)local4c, (long)local4e);
            }
            if (mountain_player_state == 4 || mountain_player_state == 5) {
                spr.x = local4c;
                spr.y = local4e - 3;
                spr.st = c64;
                draw_masked_sprite(&spr);
                if (spr.y > 160)
                    draw_mountain_status();
            }
            mountain_shown_player_x[mountain_shown_bitmap] = mountain_player_x;
            mountain_shown_player_y[mountain_shown_bitmap] = mountain_player_y;
            mountain_shown_player_frame[mountain_shown_bitmap] = mountain_player_frame;
            mountain_shown_player_state[mountain_shown_bitmap] = mountain_player_state;
            mountain_shown_bitmap_low_byte ^= 1;
            switch_display_buffer();
        }
        play_sound(0);
        ret = c65;
        fade_palette_to_black();
    }
    fade_palette_to_black();
    free_scene_sample_set();
    free_bitmap_planes(&mountain_player_narrow_sprite_planes, mountain_player_narrow_sprite_bitmap_bytes_per_row, mountain_player_narrow_sprite_bitmap_rows);
    free_bitmap_planes(&mountain_player_wide_sprite_planes, mountain_player_wide_sprite_bitmap_bytes_per_row, mountain_player_wide_sprite_bitmap_rows);
    free_bitmap_planes(&mountain_ledge_tile_sprite_planes, mountain_ledge_tile_sprite_bitmap_bytes_per_row, mountain_ledge_tile_sprite_bitmap_rows);
    free_bitmap_planes(&mountain_money_panel_sprite_planes, mountain_money_panel_sprite_bitmap_bytes_per_row, mountain_money_panel_sprite_bitmap_rows);
    free_bitmap_planes(&mountain_day_calendar_sprite_planes, mountain_day_calendar_sprite_bitmap_bytes_per_row, mountain_day_calendar_sprite_bitmap_rows);
    free_bitmap_planes(&mountain_life_cap_sprite_planes, mountain_life_cap_sprite_bitmap_bytes_per_row, mountain_life_cap_sprite_bitmap_rows);
    free_bitmap_planes(spr.data, spr.w, spr.h);
    free_bitmap(mountain_background_bitmap);
    free_mountain_sprites();
    Close(handle);
    arc_file = saved;
    arc_read_index(arc_file);
    return ret;
}
