/* Direct reconstruction candidate for ov11_F_70DC. */
struct Record {
    int value;
    int value2;
    int value4;
    int value6;
    char tail[2];
};

extern int jg_level_finished;
extern int jg_player_faces_right;
extern int jg_player_column;
extern int jg_player_x;
extern int jg_player_y;
extern struct Record jg_end_trigger_records[1];
extern int integer_within_inclusive_range();
extern int point_inside_rectangle();
extern int jg_set_end_trigger_effect_state();

recovered(a)
int a;
{
    struct Record *record;

    record = &jg_end_trigger_records[a];
    if (integer_within_inclusive_range(record->value - 2, jg_player_column,
                    record->value + 1)) {
        jg_set_end_trigger_effect_state(a, 9);
        if (point_inside_rectangle(record->value4, record->value6,
                        (8 >> jg_player_faces_right) + jg_player_x,
                        jg_player_y + 16, record->value4 + 48,
                        record->value6 + 30))
            jg_level_finished = 1;
    }
}
