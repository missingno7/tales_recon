extern char *screen_foreground_pen;
extern long screen_rast_port;
extern short grid_day_calendar_sprite;
extern short grid_money_panel_sprite;
extern unsigned char grid_life_cap_sprite_frame;
extern short grid_life_cap_sprite;
extern short grid_life_cap_sprite_y;
extern unsigned char grid_lives_remaining;
extern long total_money;
extern char game_day;
extern void SetAPen();
extern void RectFill();
extern void Move();
extern void Draw();
extern void draw_masked_sprite();
extern void draw_decimal_value();

void recovered()
{
    char saved;
    int i;
    saved = *screen_foreground_pen;
    *screen_foreground_pen = 0;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    RectFill(screen_rast_port, 0L, 0xa8L, 0x13fL, 0xc7L);
    *screen_foreground_pen = 0x15;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xa8L);
    Draw(screen_rast_port, 0x13fL, 0xa8L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0x13fL, 0xa8L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xc7L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 0L, 0xa8L);
    Draw(screen_rast_port, 0L, 0xc7L);
    *screen_foreground_pen = saved;
    draw_masked_sprite(&grid_day_calendar_sprite);
    draw_masked_sprite(&grid_money_panel_sprite);
    grid_life_cap_sprite_frame = 2;
    grid_life_cap_sprite = 0xc8;
    grid_life_cap_sprite_y = 0xb2;
    for (i = 0; i < grid_lives_remaining; ++i) {
        draw_masked_sprite(&grid_life_cap_sprite);
        --grid_life_cap_sprite_frame;
        grid_life_cap_sprite += 0x20;
    }
    draw_decimal_value(0xa8, 0xae, total_money, 1, 0x1a, 1);
    if (game_day < 10)
        draw_decimal_value(0x12, 0xb6, (long)game_day, 0x1b, 1, 0);
    else
        draw_decimal_value(0xe, 0xb6, (long)game_day, 0x1b, 1, 0);
}
