struct Item {
    int value0;
    int value2;
    char pad4[6];
    int value10;
    char pad12[20];
    int state;
    int value34;
    int value36;
    char pad38[2];
};

extern struct Item jg_contact_hazard_records[1];
extern int jg_player_state;
extern int jg_player_faces_right;
extern int jg_player_on_event;
extern int jg_player_column;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern int jg_full_redraw_countdown;
extern int point_inside_rectangle();
extern int jg_select_player_animation();
extern int jg_start_animation_sequence();
extern int play_sound();

recovered(index)
int index;
{
    struct Item *item;
    int result;
    int y;
    int x;

    item = jg_contact_hazard_records + index;
    result = 0;
    y = (8 >> jg_player_faces_right) + jg_player_x;
    x = jg_player_y + 16;
    if (jg_player_state == 19)
        x += 8;
    else if (jg_player_state == 18)
        y -= 16;

    if (item->state != 45 && jg_player_state != 2 &&
        jg_player_state != 6 && jg_player_state != 7) {
        if (point_inside_rectangle(item->value34 + 16,
                       item->value36,
                       y,
                       x,
                       item->value34 + 48,
                       item->value36 + 56) != 0) {
            if (jg_player_on_event != 0) {
                jg_player_on_event = 0;
                jg_ridden_event_index = 0;
            }
            jg_player_state = 45;
            jg_select_player_animation(jg_player_state);
            item->state = 45;
            jg_start_animation_sequence(8, &item->value10, 45,
                       item->value34, item->value36);
            play_sound(98);
            jg_full_redraw_countdown = 3;
            result = 1;
        } else if (item->value0 == jg_player_column &&
                   ((jg_player_y + 14) >> 5) == item->value2 &&
                   (jg_player_state == 12 || jg_player_state == 1 || jg_player_state == 5)) {
            jg_player_state = 14;
            jg_select_player_animation(14);
        }
    }
    return result;
}