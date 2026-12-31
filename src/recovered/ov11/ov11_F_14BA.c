extern int G_h01_1708;
extern int G_h01_170A;
extern int G_h01_170C;
extern int G_h01_170E;
extern int jg_attempt_number;
extern int jg_player_state;
extern int jg_player_faces_right;
extern int G_h01_94B2;
extern int jg_player_on_platform;
extern int jg_player_on_event;
extern int jg_player_column;
extern int jg_player_row;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_player_erase_x;
extern int jg_player_erase_y;
extern int jg_player_previous_x;
extern int jg_player_previous_y;
extern int jg_ridden_event_index;
extern int jg_ridden_platform_index;
extern int jg_held_vine_index;
extern int copy_palette_to_copper_lists();
extern int jg_find_initial_occupied_cell();
extern int jg_select_player_animation();

recovered(flag)
int flag;
{
    int selector;
    if (flag)
        jg_attempt_number = 1;
    else
        jg_attempt_number++;

    selector = 3 - jg_attempt_number + 1;
    switch (selector) {
    case 3:
        G_h01_1708 = 0x62;
        G_h01_170A = 0x82;
        G_h01_170C = 0xb3;
        G_h01_170E = 0x4d8;
        break;
    case 2:
        G_h01_1708 = 5;
        G_h01_170A = 8;
        G_h01_170C = 0x11c;
        G_h01_170E = 0x44d;
        break;
    case 1:
        G_h01_1708 = 0x500;
        G_h01_170A = 0x800;
        G_h01_170C = 0xc00;
        G_h01_170E = 0xd44;
        break;
    }

    copy_palette_to_copper_lists(0);
    jg_player_state = 5;
    jg_player_faces_right = 1;
    G_h01_94B2 = 0;
    jg_player_on_event = 0;
    jg_player_on_platform = 0;
    jg_ridden_event_index = 0;
    jg_ridden_platform_index = 0;
    jg_held_vine_index = 0;
    jg_find_initial_occupied_cell(&jg_player_column, &jg_player_row);
    jg_player_x = jg_player_column * 53 + 8;
    jg_player_y = (jg_player_row << 5) + 16;
    jg_player_erase_x = jg_player_previous_x = jg_player_x - (jg_player_faces_right ? 16 : 0);
    jg_player_previous_y = jg_player_y;
    jg_player_erase_y = jg_player_y;
    jg_select_player_animation(jg_player_state);
}




