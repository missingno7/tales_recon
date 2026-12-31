struct ScreenRecord {
    char prefix[12];
    int slot0c;
    char reserved0e[8];
    int mode;
    int frame;
    int x;
    int y;
    int row;
    int column;
    int id;
    int flags;
    int tail;
};

extern struct ScreenRecord jg_scenery_object_records[1];
extern int G_h01_00A8;
extern int G_h01_00CC;
extern int jg_twig_first_chance;
extern int jg_twig_second_chance;
extern int jg_twig_period;
extern int jg_twig_countdown;
extern int jg_camera_x;
extern int G_h01_8A6A[1];
extern int jg_full_redraw_countdown;
extern int jg_player_state;
extern int jg_player_faces_right;
extern int G_h01_94B2;
extern int jg_ticks_since_bird;
extern int jg_player_erase_x;
extern int jg_player_on_event;
extern int jg_player_column;
extern int jg_player_x;
extern int jg_player_y;
extern int jg_foliage_sprite[1];
extern int jg_set_p_section_object_state();
extern int point_inside_rectangle();
extern int jg_select_player_animation();
extern int jg_animation_is_at_last_step();
extern int jg_advance_animation_sequence();
extern long squared_distance_long();
extern int jg_start_animation_sequence();
extern int next_random_number();
extern int play_sound();

recovered(index)
int index;
{
    struct ScreenRecord *record;
    int changed,step,row_index;

    record=&jg_scenery_object_records[index];
    changed=0;
    step=0;
    if (jg_full_redraw_countdown) jg_twig_countdown=jg_twig_period;
    else jg_twig_countdown--;
    switch (record->mode) {
    case 14:
        if (jg_twig_countdown==0) {
            record->mode=18;
            changed=1;
            step=1;
        }
        break;
    case 18:
        if (record->row==jg_player_column &&
            record->column==((jg_player_y+14)>>5) &&
            (jg_player_state==5 || jg_player_state==1 || jg_player_state==12)) {
            jg_player_state=14;
            jg_select_player_animation(14);
        }
        if (jg_twig_countdown!=0) goto shared_tail;
        {
                if ((next_random_number()%100)<jg_twig_first_chance) {
                    record->mode=14;
                    jg_twig_countdown=jg_twig_period*3;
                    changed=1;
                    step=1;
                } else if ((next_random_number()%100)<jg_twig_second_chance) {
                    if (point_inside_rectangle(record->x+6,record->y+12,
                        jg_player_x+(8>>jg_player_faces_right),jg_player_y+16,
                        record->x+58,record->y+64) && jg_player_state!=8) {
                        record->mode=19;
                        changed=1;
                        step=1;
                        play_sound(99);
                    }
                }
        }
        break;
    case 19:
        if (jg_player_state!=10) {
            if (point_inside_rectangle(record->x,record->y,
                jg_player_x+(8>>jg_player_faces_right),jg_player_y+16,
                record->x+64,record->y+48)) {
                jg_player_y-=24;
                if (jg_player_on_event) jg_player_on_event=0;
                jg_player_state=2;
                jg_select_player_animation(2);
            }
        }
        if (jg_animation_is_at_last_step(record)) {
            record->mode=18;
            changed=1;
            step=1;
        } else {
            changed=1;
            jg_advance_animation_sequence(11,record);
        }
        break;
    }
shared_tail:
    if (jg_full_redraw_countdown) {
        jg_set_p_section_object_state(index,0);
    } else {
        if (changed || squared_distance_long(record->x+32,record->y+24,
            jg_player_x+(8>>jg_player_faces_right),jg_player_y+16)<10000) {
            jg_set_p_section_object_state(index,5);
        } else {
            row_index=record->x/104;
            if (*((int *)((char *)G_h01_8A6A+((long)row_index*14))) ||
                *((int *)((char *)G_h01_8A6A+((long)(row_index-1)*14))))
                record->slot0c++;
        }
    }
    if (step)
        jg_start_animation_sequence(11,record,record->mode,record->x,record->y);
    if (jg_twig_countdown<=0)
        jg_twig_countdown=jg_twig_period;
}
