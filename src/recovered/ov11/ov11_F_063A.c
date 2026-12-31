struct ClusterRecord {
    char pad0[8];
    int value8;
    int value10;
    char pad12[2];
    int value14;
    int value16;
    char pad18[12];
    int state30;
    int value32;
    char pad34[6];
    int state40;
    int value42;
    int value2c;
    int value2e;
    char tail[4];
};

extern int jg_grid_tile_indices[41][4];
extern struct ClusterRecord jg_platform_records[1];
extern int G_h01_945C[1];
extern int jg_player_state;
extern int jg_player_faces_right;
extern int jg_player_on_platform;
extern int jg_player_on_event;
extern int jg_ticks_since_bird;
extern int jg_player_column;
extern int jg_player_row;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_platform_index;
extern int jg_held_vine_index;
extern int G_h01_7A90;
extern int grid_shown_player_frame[16];
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern int jg_select_player_animation();
extern int jg_get_grid_row_right_boundary();
extern int jg_get_grid_row_left_boundary();
extern int jg_find_adjacent_occupied_cell();
extern int jg_release_player_from_platform();
extern int jg_find_event_at_world_x();
extern int jg_is_near_moving_object();

void recovered()
{
    unsigned int key;
    int found;
    int animated;
    int old_state;
    int old_direction;
    struct ClusterRecord *record;

    animated = 0;
    old_state = jg_player_state;
    old_direction = jg_player_faces_right;
    record = &jg_platform_records[jg_ridden_platform_index];
    key = poll_controller_and_keyboard_input();
    G_h01_7A90 = key;

    if (key & 0x80)
        key |= 0x80;
    if (grid_shown_player_frame[7] > 0) {
        --grid_shown_player_frame[7];
        return;
    }

    if (jg_player_state == 5) {
        switch (key) {
        case 3:
            jg_player_state = 1;
            if (jg_player_faces_right == 0)
                jg_player_faces_right = 1;
            if ((8 >> jg_player_faces_right) + jg_player_x + 20 >
                jg_get_grid_row_right_boundary(0, jg_player_column)) {
                if (jg_player_on_platform) {
                    jg_player_y = ((int *)record)[1] * 32 + 16;
                    jg_release_player_from_platform(jg_ridden_platform_index);
                } else if (!jg_player_on_event &&
                           !jg_grid_tile_indices[jg_player_column + 1][jg_player_row]) {
                    if (jg_find_adjacent_occupied_cell(1, 3, &found) ||
                        (jg_player_row == 2 &&
                         jg_find_event_at_world_x((8 >> jg_player_faces_right) +
                                    jg_player_x + 16) > 0))
                        jg_player_state = 4;
                }
            }
            break;

        case 7:
            if (jg_player_x - 16 <= 0) {
                jg_player_state = 5;
                break;
            } else {
                jg_player_state = 1;
                if (jg_player_faces_right == 1)
                    jg_player_faces_right = 0;
                if ((8 >> jg_player_faces_right) + jg_player_x - 18 <
                    jg_get_grid_row_left_boundary(0, jg_player_column)) {
                    if (jg_player_on_platform &&
                        jg_grid_tile_indices[jg_player_column + 1][((int *)record)[1]]) {
                        jg_player_y = ((int *)record)[1] * 32 + 16;
                        jg_release_player_from_platform(jg_ridden_platform_index);
                    } else if (!jg_player_on_event &&
                               !jg_grid_tile_indices[jg_player_column - 1][jg_player_row]) {
                        if (jg_find_adjacent_occupied_cell(0, 3, &found) ||
                            (jg_player_row == 2 &&
                             jg_find_event_at_world_x((8 >> jg_player_faces_right) +
                                        jg_player_x - 16) > 0))
                            jg_player_state = 4;
                    }
                }
            }
            break;

        case 128:
            jg_player_state = 18;
            break;

        case 1:
            if (jg_player_on_platform && jg_player_faces_right == 1) {
                jg_player_state = 3;
            } else if (jg_find_adjacent_occupied_cell(2, 2, &found)) {
                if (jg_player_on_event) {
                    jg_player_on_event = 0;
                    jg_player_y = 0x82;
                    jg_player_row = (jg_player_y - 16) >> 5;
                    jg_player_state = 12;
                } else
                    jg_player_state = 20;
            } else {
                if (G_h01_945C[jg_player_column]) {
                    if (jg_player_on_event) {
                        jg_player_state = 19;
                    } else if (jg_player_faces_right == 1 &&
                               G_h01_945C[jg_player_column + 1]) {
                        jg_player_state = 17;
                    } else if (jg_player_faces_right == 0 &&
                               G_h01_945C[jg_player_column - 1]) {
                        jg_player_state = 16;
                    } else {
                        jg_player_state = 19;
                    }
                } else {
                    jg_player_state = 19;
                }
            }
            break;

        case 5:
            if (jg_player_on_event)
                jg_player_state = 10;
            else if (((jg_player_y + 14) >> 5) >= 2) {
                if (jg_player_on_platform) {
                    jg_player_y = ((int *)record)[1] * 32 + 16;
                    jg_release_player_from_platform(jg_ridden_platform_index);
                }
                jg_player_state = 13;
            } else
                jg_player_state = 21;
            break;

        default:
            ++jg_ticks_since_bird;
            break;
        }
    } else if (jg_player_state == 8) {
        grid_shown_player_frame[7] = 2;
        switch (key) {
        case 5:
            ++jg_player_row;
            jg_player_y = jg_player_row * 32 + 16;
            jg_held_vine_index = 0;
            if (jg_player_y + 16 > 0x70)
                jg_player_state = 2;
            else
                jg_player_state = 5;
            break;

        case 3:
            if (jg_is_near_moving_object(jg_held_vine_index + 1,
                           (8 >> jg_player_faces_right) + jg_player_x,
                           jg_player_y + 16, 0x100)) {
                ++jg_held_vine_index;
                animated = 1;
            } else {
                ++jg_player_row;
                jg_player_y = jg_player_row * 32 + 16;
                if (jg_player_y + 16 > 0x70)
                    jg_player_state = 2;
                else
                    jg_player_state = 5;
                jg_held_vine_index = 0;
            }
            break;

        case 7:
            if (jg_is_near_moving_object(jg_held_vine_index - 1,
                           (8 >> jg_player_faces_right) + jg_player_x,
                           jg_player_y + 16, 0x100)) {
                --jg_held_vine_index;
                animated = 1;
            } else {
                ++jg_player_row;
                jg_player_y = jg_player_row * 32 + 16;
                jg_held_vine_index = 0;
                if (jg_player_y + 16 > 0x70)
                    jg_player_state = 2;
                else
                    jg_player_state = 5;
            }
            break;

        default:
            grid_shown_player_frame[7] = 0;
            break;
        }
    }

    if (!animated &&
        (jg_player_state != old_state || jg_player_faces_right != old_direction))
        jg_select_player_animation(jg_player_state);
    jg_player_column = ((8 >> jg_player_faces_right) + jg_player_x) / 53;
    jg_player_row = (jg_player_y - 16) >> 5;
    clear_input_direction_and_fire_state();
}
