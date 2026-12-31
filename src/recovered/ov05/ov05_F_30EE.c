extern int plane_heading;
extern char G_h01_5E41;
extern char G_h01_5482;
extern int G_h01_544E;
extern int plane_draw_scrolling_frame();
extern int switch_display_buffer();
extern unsigned int F_h00_463E();
extern int play_sound();

recovered()
{
    int i;
    int saved;
    int cur;
    int flag;

    saved = plane_heading;
    cur = plane_heading;
    flag = 1;
    play_sound(46);
    for (i = 0; i < 6 || flag; i++) {
        if (flag) {
            cur = F_h00_463E() & 15;
            if (cur != saved)
                flag = 0;
            if (i >= 6)
                i = 0;
        }
        plane_heading += 2;
        if (plane_heading > 15)
            plane_heading = 0;
        G_h01_5482 = G_h01_5E41;
        plane_draw_scrolling_frame(&G_h01_544E);
        switch_display_buffer();
    }
    if (cur == 4)
        cur = 5;
    plane_heading = cur;
}
