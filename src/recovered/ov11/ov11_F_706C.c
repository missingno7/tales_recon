struct Record {
    int unused0;
    int unused1;
    int first;
    int second;
    int count;
};
struct Output {
    int first;
    int second;
};

extern struct Record jg_end_trigger_records[1];
extern int jg_full_redraw_countdown;
extern int jg_camera_x;
extern struct Output *jg_treasure_sprite;
extern int draw_masked_sprite();

recovered(n)
int n;
{
    struct Record *record;

    record=&jg_end_trigger_records[n];
    if (jg_full_redraw_countdown>0 || record->count>0) {
        jg_treasure_sprite->first=record->first-jg_camera_x;
        jg_treasure_sprite->second=record->second;
        draw_masked_sprite(jg_treasure_sprite);
        record->count=jg_full_redraw_countdown ? 2 : record->count-1;
    }
}
