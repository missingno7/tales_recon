struct MotionRecord {
    char prefix[32];
    int field20;
    int field22;
    int field24;
    int field26;
};
extern struct MotionRecord jg_contact_hazard_records[1];
extern int jg_full_redraw_countdown;
extern int jg_player_state;
extern int jg_animation_is_at_last_step();
extern int jg_set_hazard_record_state();
extern int jg_start_animation_sequence();
extern int jg_select_player_animation();
extern int jg_advance_animation_sequence();

recovered(index)
int index;
{
    struct MotionRecord *state;
    state = &jg_contact_hazard_records[index];
    state->field26--;
    switch (state->field20) {
    case 20:
        break;
    case 45:
        jg_full_redraw_countdown = 3;
        if (jg_animation_is_at_last_step((char *)state + 10)) {
            state->field20 = 20;
            jg_set_hazard_record_state(index, 8);
            jg_start_animation_sequence(8, (char *)state + 10, 20, state->field22, state->field24);
            jg_player_state = 2;
            jg_select_player_animation(2);
        } else {
            jg_set_hazard_record_state(index, 8);
            jg_advance_animation_sequence(8, (char *)state + 10);
        }
        break;
    }
    if (jg_full_redraw_countdown != 0)
        jg_set_hazard_record_state(index, 8);
    if (state->field26 <= 0)
        state->field26 = 20;
}
