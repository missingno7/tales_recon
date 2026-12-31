struct DrawRecord {
    int x;
    int y;
    char unused[48];
    char pen;
};

extern long screen_rast_port;
extern char game_day;
extern long total_money;
extern char *screen_foreground_pen;
extern int jg_full_redraw_countdown;
extern int jg_player_state;
extern int jg_attempt_number;
extern int jg_player_y;
extern long jg_life_cap_sprite;
extern long jg_day_calendar_sprite;
extern long jg_money_panel_sprite;
extern int draw_decimal_value();
extern int draw_masked_sprite();
extern int Draw();
extern int Move();
extern void RectFill();
extern int SetAPen();
extern int integer_within_inclusive_range();

void recovered()
{
    char saved;
    int i;
    int bottom;
    int redraw;

    bottom = 0xb0;
    redraw = 0;
    saved = *screen_foreground_pen;
    if (jg_player_state == 6 ||
        integer_within_inclusive_range(bottom, jg_player_y + 0x20, 0xb0))
        redraw = 1;

    if (redraw || jg_full_redraw_countdown) {
        *screen_foreground_pen = 0;
        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
        RectFill(screen_rast_port, 0L, (long)bottom, 0x13fL, 0xc7L);
        *screen_foreground_pen = 0x11;
        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
        Move(screen_rast_port, 0x13fL, (long)bottom);
        Draw(screen_rast_port, 0x13fL, 0xc7L);
        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
        Move(screen_rast_port, 0L, 0xc7L);
        Draw(screen_rast_port, 0x13fL, 0xc7L);
        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
        Move(screen_rast_port, 0L, (long)bottom);
        Draw(screen_rast_port, 0L, 0xc7L);

        draw_masked_sprite(jg_day_calendar_sprite);
        draw_masked_sprite(jg_money_panel_sprite);
        ((struct DrawRecord *)jg_life_cap_sprite)->pen = 2;
        ((struct DrawRecord *)jg_life_cap_sprite)->x = 0xd8;
        ((struct DrawRecord *)jg_life_cap_sprite)->y = 0xba;
        i = 0;
        for (; i <= 3 - jg_attempt_number; ++i) {
            draw_masked_sprite(jg_life_cap_sprite);
            ((struct DrawRecord *)jg_life_cap_sprite)->pen--;
            ((struct DrawRecord *)jg_life_cap_sprite)->x += 0x20;
        }
        draw_decimal_value(0xae, 0xb5, total_money, 1, 0, 1);
        if (game_day < 10)
            draw_decimal_value(0x12, 0xb9, (long)game_day, 0, 0, 0);
        else
            draw_decimal_value(0xe, 0xb9, (long)game_day, 0, 0, 0);
    }

    *screen_foreground_pen = 0x11;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, (long)bottom);
    Draw(screen_rast_port, 0x13fL, (long)bottom);
    *screen_foreground_pen = saved;
}
