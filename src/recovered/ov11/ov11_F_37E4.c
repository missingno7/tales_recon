struct Object {
    char pad00[0x1e];
    int value1e;
    int value20;
    char pad24[10];
    int state2c;
    int gate2e;
    int state30;
    int y32;
    int x34;
    char pad36[2];
    int value38;
    char pad3a[2];
    int value3c;
    char pad3e[2];
};

extern int jg_player_state;
extern int jg_player_faces_right;
extern int jg_player_on_event;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_ridden_event_index;
extern struct Object jg_actor_records[1];
extern int rectangles_intersect();
extern int jg_start_animation_sequence();
extern int jg_select_player_animation();
extern int jg_queue_background_restore_rectangle();
extern int jg_finish_event_animation();

recovered(index)
int index;
{
    int left;
    int top;
    struct Object *object;
    int hit;

    left = (8 >> jg_player_faces_right) + jg_player_x;
    top = jg_player_y + 16;
    object = &jg_actor_records[index];
    hit = 0;
    if (object->gate2e != 0) {
        hit = rectangles_intersect(left - 4, top - 6, left + 4, top + 6,
                         object->y32 + 4, object->x34 + 2,
                         object->y32 + 8, object->x34 + 12);
    }
    if (hit != 0) {
        if (object->state30 == 0) {
            object->state2c = 0x12;
            jg_start_animation_sequence(2, (char *)object + 2, 0x12,
                       object->value1e, object->value20);
        } else if (jg_player_on_event != 0) {
            jg_finish_event_animation(jg_ridden_event_index);
            jg_player_on_event = 0;
        }
        jg_player_state = 2;
        jg_select_player_animation(2);
        object->gate2e = 0;
        jg_queue_background_restore_rectangle(object->value38, object->value3c, 0x18, 0x10,
                   index + 12);
    }
    return hit;
}