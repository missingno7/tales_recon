extern char *screen_foreground_pen;
extern long screen_rast_port;
extern char photo_alarm_clock_sprite;
extern char photo_clock_hand_sprite;
extern char photo_film_roll_sprite;
extern char timed_scene_actions_remaining;
extern int SetAPen();
extern int Move();
extern int Draw();
extern int draw_masked_sprite();
extern int draw_decimal_value();

recovered(a)
char a;
{
    *screen_foreground_pen=4;
    SetAPen(screen_rast_port,(long)*screen_foreground_pen);
    Move(screen_rast_port,0L,176L);
    Draw(screen_rast_port,319L,176L);
    SetAPen(screen_rast_port,(long)*screen_foreground_pen);
    Move(screen_rast_port,0L,199L);
    Draw(screen_rast_port,319L,199L);
    SetAPen(screen_rast_port,(long)*screen_foreground_pen);
    Move(screen_rast_port,0L,176L);
    Draw(screen_rast_port,0L,199L);
    SetAPen(screen_rast_port,(long)*screen_foreground_pen);
    Move(screen_rast_port,319L,176L);
    Draw(screen_rast_port,319L,199L);
    draw_masked_sprite(&photo_alarm_clock_sprite);
    if (a)
        draw_masked_sprite(&photo_clock_hand_sprite);
    draw_masked_sprite(&photo_film_roll_sprite);
    draw_decimal_value(300,183,(long)timed_scene_actions_remaining,1,0,1);
}
