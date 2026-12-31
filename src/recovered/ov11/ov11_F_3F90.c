/* Direct reconstruction candidate for ov11_F_3F90. */
struct Event {
    char pad0[4];
    int value4;
    char pad6[2];
    int value8;
    char padA[2];
    int valueC;
    int valueE;
    char tail[16];
};

extern int jg_player_faces_right;
extern int jg_player_x;
extern int G_h01_A152;
extern int G_h01_A154;
extern int G_h01_A158;
extern struct Event jg_event_records[1];
extern int integer_within_inclusive_range();

int recovered(a)
int a;
{
    struct Event *event;
    int page;
    int index;
    int screen_x;
    int result;

    result=-1;
    page=a/128+1;
    if (a%128<G_h01_A154)
        --page;
    screen_x=(page-1)*128+G_h01_A154;
    index=(G_h01_A158+page)%G_h01_A152;
    event=&jg_event_records[index];
    if (event->value4==1 && event->valueC<event->valueE)
        if (integer_within_inclusive_range(event->valueC+screen_x+10,
                        (8>>jg_player_faces_right)+jg_player_x,
                        event->value8+screen_x))
            result=index;
    return result;
}
