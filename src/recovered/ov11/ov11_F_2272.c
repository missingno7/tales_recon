extern int jg_camera_x;
extern int jg_player_state;
extern int jg_player_faces_right;
extern int jg_player_on_event;
extern int G_h01_94B8;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern int G_h01_9F4C;
extern int G_h01_9FAA;
extern int G_h01_9FC0;
extern int G_h01_9FC2;
extern int G_h01_9FC4;
extern int G_h01_9FC6;
extern int G_h01_9FC8;
extern int G_h01_9FCA;
extern int G_h01_9FCC;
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

    switch (G_h01_9FCC) {
    case 0:
        if (G_h01_94B8 > G_h01_9F4C) {
            G_h01_9FCC = 1;
            G_h01_9FC0 = jg_camera_x + 318;
            G_h01_9FC2 = jg_player_y + 12;
            G_h01_9FC4 = G_h01_9FC0;
            G_h01_9FC6 = G_h01_9FC2;
            G_h01_9FC8 = G_h01_9FC4;
            G_h01_9FCA = G_h01_9FC6;
            jg_draw_approaching_object(12);
            jg_start_animation_sequence(33, &G_h01_9FAA, G_h01_9FCC,
                G_h01_9FC0, G_h01_9FC2);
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
                G_h01_9FC0 + 8, G_h01_9FC2 + 8,
                G_h01_9FC0 + 18, G_h01_9FC2 + 20) &&
            jg_player_state != 2 && jg_player_state != 45) {
            if (jg_player_on_event) {
                jg_finish_event_animation(jg_ridden_event_index);
                jg_player_on_event = 0;
            }
            jg_player_state = 2;
            jg_select_player_animation(2);
        }

        if (G_h01_9FC0 + 32 < jg_camera_x) {
            G_h01_9FCC = 0;
            G_h01_94B8 = 0;
        } else {
            G_h01_9FC0 -= 4;
            jg_advance_animation_sequence(33, &G_h01_9FAA);
        }
        jg_draw_approaching_object(12);
        break;
    }
}

