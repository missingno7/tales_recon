struct ClusterRecord { char pad0[8]; int value8; int value10; char pad12[2]; int value14; int value16; char pad18[12]; int state30; int value32; char pad34[6]; int state40; int value42; int value2c; int value2e; char tail[4]; };
extern int jg_player_state;
extern int jg_player_faces_right;
extern char G_h01_94B3;
extern int jg_player_on_platform;
extern int jg_player_on_event;
extern int jg_player_column;
extern int jg_player_row;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern int jg_ridden_platform_index;
extern int jg_held_vine_index;
extern char *jg_player_sprite;
extern int jg_player_step_index;
extern int jg_player_step_last;
extern int G_h01_94E6;
extern int G_h01_945C[1];
extern int jg_grid_tile_indices[41][4];
extern struct ClusterRecord jg_platform_records[1];
extern int play_sound();
extern int jg_find_event_at_world_x();
extern int jg_board_event();
extern int jg_advance_event_track();
extern int jg_advance_player_animation();
extern int jg_select_player_animation();
extern int jg_release_player_from_platform();
extern int jg_get_moving_object_positions();
extern int jg_is_near_moving_object();

recovered()
{
    int r2;
    int r4;
    int t6;
    int t8;
    int done;
    int prev;
    int tick;
    char *cursor;

    done = 0;
    prev = jg_player_state;
    tick = (jg_player_step_index + 1 >= jg_player_step_last);
    cursor = (char *)jg_platform_records + ((long)jg_ridden_platform_index * 52);
    if (G_h01_94E6 > 0)
        return;
    jg_player_column = ((8 >> jg_player_faces_right) + jg_player_x) / 53;
    jg_player_row = (jg_player_y - 16) >> 5;

    switch (jg_player_state) {
    case 19:
        if (tick) {
            jg_player_y += 8;
            jg_player_state = 5;
        }
        break;
    case 18:
        if (tick) {
            jg_player_state = 5;
            jg_player_x += jg_player_faces_right == 0 ? 14 : -14;
        }
        break;
    case 17:
        if (tick) {
            if ((t8 = G_h01_945C[jg_player_column]) != 0 && jg_is_near_moving_object(t8, jg_player_x + 15, jg_player_y + 24, 0x144)) {
                jg_held_vine_index = t8;
                jg_player_state = 8;
            } else {
                jg_player_state = 2;
            }
        }
        break;
    case 16:
        if (tick) {
            if ((t8 = G_h01_945C[jg_player_column]) != 0 && jg_is_near_moving_object(t8, jg_player_x + 4, jg_player_y + 8, 0x144)) {
                jg_held_vine_index = t8;
                jg_player_state = 8;
            } else {
                jg_player_state = 2;
            }
        }
        break;
    case 14:
        if (tick)
            jg_player_state = 2;
        break;
    case 12:
        if (tick) {
            jg_player_y = ((jg_player_y >> 5) << 5) + 16;
            jg_player_state = 5;
        }
        break;
    case 20:
        if (tick) {
            jg_player_y += 7;
            jg_player_state = 5;
        }
        break;
    case 21:
        if (tick) {
            jg_player_y += 6;
            jg_player_state = 5;
        } else if (jg_player_step_index == 5) {
            if (jg_grid_tile_indices[jg_player_column][jg_player_row + 1] == 0)
                jg_player_state = 2;
        }
        break;
    case 13:
        if (tick) {
            jg_player_y += 5;
            if ((t6 = jg_find_event_at_world_x(jg_player_x)) >= 0) {
                jg_ridden_event_index = t6;
                jg_board_event(jg_ridden_event_index);
                jg_player_on_event = 1;
                jg_player_state = 5;
                jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
                jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
            } else {
                jg_player_state = 2;
            }
        }
        break;
    case 10:
        if (tick)
            jg_player_state = 5;
        break;
    case 3:
        if (jg_player_step_index == 1) {
            jg_release_player_from_platform(jg_ridden_platform_index);
        } else if (jg_player_step_index == 6) {
            t8 = jg_grid_tile_indices[jg_player_column][(jg_player_y + 14) >> 5];
            if (t8 == 0 || (jg_player_on_platform && t8 == jg_ridden_platform_index)) {
                jg_player_state = 2;
                break;
            }
        } else if (tick) {
            jg_player_y = ((((jg_player_y + 14) >> 5)) << 5) + 16;
            jg_player_state = 5;
            play_sound(0x77);
        }
        if ((t8 = G_h01_945C[jg_player_column]) != 0 && jg_is_near_moving_object(t8, (8 >> jg_player_faces_right) + jg_player_x, jg_player_y + 16, 0x400)) {
            jg_held_vine_index = t8;
            jg_player_state = 8;
        }
        break;
    case 4:
        if (jg_player_step_index == 4 && ((jg_player_y + 14) >> 5) > 2) {
            jg_player_y += 8;
        } else if (tick) {
            if (jg_player_row >= 3) {
                if ((t6 = jg_find_event_at_world_x((8 >> jg_player_faces_right) + jg_player_x)) >= 0) {
                    jg_ridden_event_index = t6;
                    jg_board_event(jg_ridden_event_index);
                    jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
                    jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
                    jg_player_on_event = 1;
                } else {
                    jg_player_state = 6;
                }
            }
            jg_player_state = 5;
            play_sound(0x77);
        }
        break;
    case 1:
        if (tick) {
            play_sound(10);
            G_h01_94B3 ^= 1;
            jg_player_state = 5;
        }
        break;
    case 2:
        if (jg_player_y + 40 >= 154) {
            if ((t6 = jg_find_event_at_world_x((8 >> jg_player_faces_right) + jg_player_x)) >= 0) {
                jg_ridden_event_index = t6;
                jg_board_event(jg_ridden_event_index);
                jg_player_on_event = 1;
                jg_player_state = 5;
                jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
                jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
            } else {
                jg_player_state = 6;
            }
        } else {
            jg_player_y += 16;
            done = 1;
        }
        break;
    case 8:
        jg_get_moving_object_positions(jg_held_vine_index, &r2, &r4, &jg_player_x, &jg_player_y);
        if (jg_player_x < r2) {
            jg_player_sprite[52] = jg_player_faces_right == 1 ? 0x1c : 0x1e;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 20;
                jg_player_y -= 13;
            } else {
                jg_player_x -= 9;
                jg_player_y -= 12;
            }
        } else if (jg_player_x > r2) {
            jg_player_sprite[52] = jg_player_faces_right == 1 ? 0x1d : 0x1f;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 6;
                jg_player_y -= 12;
            } else {
                jg_player_x += 4;
                jg_player_y -= 10;
            }
        } else {
            jg_player_sprite[52] = jg_player_faces_right == 1 ? 0x17 : 0x1b;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 12;
                jg_player_y -= 1;
            } else {
                jg_player_x -= 5;
                jg_player_y += 0;
            }
        }
        done = 1;
        break;
    case 6:
        if (tick)
            jg_player_state = 7;
        break;
    default:
        done = 1;
        break;
    }

    if (!done) {
        if (prev != jg_player_state)
            jg_select_player_animation(jg_player_state);
        else
            jg_advance_player_animation();
    }
    jg_player_column = ((8 >> jg_player_faces_right) + jg_player_x) / 53;
    jg_player_row = (jg_player_y - 16) >> 5;
}
