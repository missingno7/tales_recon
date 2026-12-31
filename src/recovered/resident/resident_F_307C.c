extern unsigned char screen_bitmap_index;
extern long screen_bitmap_pair;
extern long screen_copper_list_1;
extern long screen_view_copper_list;
extern long screen_view_port;
extern long screen_view;
extern long screen_rast_port;
extern long active_screen_bitmap;
extern int WaitBOVP();
extern int LoadView();

recovered()
{
    screen_view_copper_list = ((long *)&screen_copper_list_1)[screen_bitmap_index];
    screen_bitmap_index ^= 1;
    ((long *)screen_rast_port)[1] = ((long *)&screen_bitmap_pair)[screen_bitmap_index];
    active_screen_bitmap = ((long *)&screen_bitmap_pair)[screen_bitmap_index];
    WaitBOVP(&screen_view_port);
    LoadView(&screen_view);
}
