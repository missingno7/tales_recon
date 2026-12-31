extern int jg_camera_x;
extern int jg_player_state;
extern int jg_player_faces_right;
extern int jg_player_on_event;
extern int jg_ticks_since_bird;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern int jg_bird_wait_ticks;
extern int jg_bird_animation;
extern int jg_bird_x;
extern int jg_bird_y;
extern int jg_bird_previous_x;
extern int jg_bird_previous_y;
extern int jg_bird_erase_x;
extern int jg_bird_erase_y;
extern int jg_bird_state;
extern int rectangles_intersect();
extern int jg_draw_approaching_object();
extern int jg_finish_event_animation();
extern int jg_start_animation_sequence();
extern int jg_advance_animation_sequence();
extern int jg_select_player_animation();

recovered()
{
    int x;
    int y;

    switch (jg_bird_state) {
    case 0:
        if (jg_ticks_since_bird > jg_bird_wait_ticks) {
            jg_bird_state = 1;
            jg_bird_x = jg_camera_x + 318;
            jg_bird_y = jg_player_y + 12;
            jg_bird_previous_x = jg_bird_x;
            jg_bird_previous_y = jg_bird_y;
            jg_bird_erase_x = jg_bird_previous_x;
            jg_bird_erase_y = jg_bird_previous_y;
            jg_draw_approaching_object(12);
            jg_start_animation_sequence(33, &jg_bird_animation, jg_bird_state,
                jg_bird_x, jg_bird_y);
        }
        break;

    case 1:
        x = (8 >> jg_player_faces_right) + jg_player_x;
        y = jg_player_y + 16;
        switch (jg_player_state) {
        case 19:
            y += 8;
            break;
        case 6:
            x += 16;
            y += 8;
            break;
        }

        if (rectangles_intersect(x - 4, y - 6, x + 4, y + 6,
                jg_bird_x + 8, jg_bird_y + 8,
                jg_bird_x + 18, jg_bird_y + 20) &&
            jg_player_state != 2 && jg_player_state != 45) {
            if (jg_player_on_event) {
                jg_finish_event_animation(jg_ridden_event_index);
                jg_player_on_event = 0;
            }
            jg_player_state = 2;
            jg_select_player_animation(2);
        }

        if (jg_bird_x + 32 < jg_camera_x) {
            jg_bird_state = 0;
            jg_ticks_since_bird = 0;
        } else {
            jg_bird_x -= 4;
            jg_advance_animation_sequence(33, &jg_bird_animation);
        }
        jg_draw_approaching_object(12);
        break;
    }
}

