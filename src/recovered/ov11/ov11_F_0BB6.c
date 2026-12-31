extern short jg_player_state;
extern short jg_player_faces_right;
extern short jg_player_on_platform;
extern short jg_player_column;
extern short jg_player_row;
extern short jg_player_x;
extern short jg_player_y;
extern short jg_full_redraw_countdown;
extern short jg_grid_tile_indices[40][4];
extern short jg_tile_reward_available_flags[1];
extern long total_money;
extern int integer_within_inclusive_range();
extern int play_sound();
extern int jg_get_grid_row_right_boundary();
extern int jg_get_grid_row_left_boundary();
extern int jg_select_player_animation();

recovered()
{
    int tile, xpos, offset, ypos;

    offset = (8 >> jg_player_faces_right) + jg_player_x;
    if (((jg_player_y + 14) >> 5) < 3) {
        if ((tile = jg_grid_tile_indices[jg_player_column][((jg_player_y + 14) >> 5)]) != 0 &&
            jg_tile_reward_available_flags[tile] != 0) {
            xpos = jg_player_column * 53;
            ypos = (((jg_player_y + 14) >> 5) << 5) + 0x30;
            if (integer_within_inclusive_range(xpos + 0x0f, offset, xpos + 0x21) &&
                integer_within_inclusive_range(ypos - 0x0f, jg_player_y + 0x12, ypos)) {
                play_sound(0x20);
                jg_tile_reward_available_flags[tile] = 0;
                total_money += 0x32;
                jg_full_redraw_countdown = 3;
            }
        }
    }

    switch (jg_player_state) {
    case 1:
    case 5:
        do {
            if (jg_player_on_platform != 0) {
                break;
            }
            if (jg_grid_tile_indices[jg_player_column][((jg_player_y + 14) >> 5)] == 0 &&
                jg_player_row < 3) {
                if (jg_grid_tile_indices[jg_player_column - 1][((jg_player_y + 14) >> 5)] != 0 &&
                    offset + 1 < jg_get_grid_row_right_boundary(0, jg_player_column - 1)) {
                    break;
                }
                if (jg_grid_tile_indices[jg_player_column + 1][((jg_player_y + 14) >> 5)] != 0 &&
                    offset + 4 > jg_get_grid_row_left_boundary(0, jg_player_column + 1)) {
                    break;
                }
                jg_player_state = 2;
                jg_select_player_animation(2);
            }
        } while (0);
        break;
    }
}
