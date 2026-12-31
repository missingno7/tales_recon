extern int jg_player_state;
extern int jg_player_on_platform;
extern int jg_player_on_event;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern int jg_ridden_platform_index;
extern int jg_follow_moving_platform();
extern int F_h11_405A();
extern int jg_select_player_animation();
extern int jg_advance_event_track();
extern int jg_set_event_draw_state();

recovered()
{
    if (jg_player_on_platform) {
        jg_follow_moving_platform(jg_ridden_platform_index, &jg_player_y);
    } else if (jg_player_on_event) {
        if (F_h11_405A(jg_ridden_event_index)) {
            jg_player_state = 2;
            jg_select_player_animation(2);
            jg_player_on_event = 0;
        } else {
            jg_advance_event_track(jg_ridden_event_index, &jg_player_x, &jg_player_y);
            jg_set_event_draw_state(jg_ridden_event_index, 10);
        }
    }
}
