extern int plane_heading;
extern char plane_heading_low_byte;
extern char flight_player_plane_sprite_frame;
extern int flight_player_plane_sprite;
extern int plane_draw_scrolling_frame();
extern int switch_display_buffer();
extern unsigned int next_random_number();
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
            cur = next_random_number() & 15;
            if (cur != saved)
                flag = 0;
            if (i >= 6)
                i = 0;
        }
        plane_heading += 2;
        if (plane_heading > 15)
            plane_heading = 0;
        flight_player_plane_sprite_frame = plane_heading_low_byte;
        plane_draw_scrolling_frame(&flight_player_plane_sprite);
        switch_display_buffer();
    }
    if (cur == 4)
        cur = 5;
    plane_heading = cur;
}
