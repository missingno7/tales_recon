/* ov05_F_3836: record and float-threshold updates; float math through m.lib FFP. */
extern int plane_current_segment;
extern int plane_course_segments;
extern char *screen_foreground_pen;
extern long screen_rast_port;
extern char game_day;
extern int plane_day_counted_segment;
extern int plane_rival_segment;
extern char plane_races_rival;
extern int flight_day_calendar_sprite;
extern int flight_progress_bar_sprite;
extern int flight_progress_player_sprite;
extern int flight_progress_player_sprite_y;
extern int flight_progress_rival_sprite;
extern int flight_progress_rival_sprite_y;
extern int SetAPen();
extern int Move();
extern int Draw();
extern int draw_masked_sprite();
extern int draw_decimal_value();

recovered()
{
    float a;
    float b;

    a = (float)plane_current_segment;
    b = (float)plane_course_segments;
    *screen_foreground_pen = 4;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xb0L);
    Draw(screen_rast_port, 0x13fL, 0xb0L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xc7L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xb1L);
    Draw(screen_rast_port, 0L, 0xc7L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0x13fL, 0xb1L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    draw_masked_sprite(&flight_day_calendar_sprite);
    if (plane_day_counted_segment + 42 <= plane_current_segment) {
        game_day++;
        plane_day_counted_segment += 42;
    }
    if (game_day < 10)
        draw_decimal_value(18, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    else
        draw_decimal_value(14, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    draw_masked_sprite(&flight_progress_bar_sprite);
    if (plane_races_rival) {
        flight_progress_player_sprite = (int)(a / b * 208.0 + 72.0);
        flight_progress_player_sprite_y = 0xb1;
        draw_masked_sprite(&flight_progress_player_sprite);
        flight_progress_rival_sprite = (int)((float)plane_rival_segment / b * 208.0 + 72.0);
        flight_progress_rival_sprite_y = 0xba;
        draw_masked_sprite(&flight_progress_rival_sprite);
    } else {
        flight_progress_player_sprite = (int)(a / b * 208.0 + 72.0);
        flight_progress_player_sprite_y = 0xb6;
        draw_masked_sprite(&flight_progress_player_sprite);
    }
}
