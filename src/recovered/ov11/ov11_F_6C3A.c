/* Direct reconstruction candidate for ov11_F_6C3A. */
struct Record {
    char pad0[4];
    int first;
    int first_old;
    int second;
    int second_old;
    int x;
    int y;
    int pad_between;
    int x2;
    int y2;
    char pad1[9];
    char state;
    char pad2[2];
};
extern struct Record jg_moving_object_records[16];
extern char *screen_foreground_pen;
extern long screen_rast_port;
extern int jg_camera_x;
extern int SetAPen();
extern int Move();
extern int Draw();

recovered(index)
int index;
{
    struct Record *record;

    record = &jg_moving_object_records[index];
    *screen_foreground_pen = record->state;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, (long)(record->x - jg_camera_x), (long)record->y);
    Draw(screen_rast_port, (long)(record->x2 - jg_camera_x), (long)record->y2);
    record->first_old = record->first;
    record->first = record->x2;
    record->second_old = record->second;
    record->second = record->y2;
}
