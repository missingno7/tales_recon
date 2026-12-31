/* ov05_F_3836: record and float-threshold updates; float math through m.lib FFP. */
extern int plane_current_segment;
extern int plane_course_segments;
extern char *G_h01_5370;
extern long screen_rast_port;
extern char game_day;
extern int G_h01_5E56;
extern int plane_rival_segment;
extern char plane_races_rival;
extern int G_h01_593E;
extern int G_h01_5974;
extern int G_h01_59AA;
extern int G_h01_59AC;
extern int G_h01_5C9E;
extern int G_h01_5CA0;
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
    *G_h01_5370 = 4;
    SetAPen(screen_rast_port, (long)*G_h01_5370);
    Move(screen_rast_port, 0L, 0xb0L);
    Draw(screen_rast_port, 0x13fL, 0xb0L);
    SetAPen(screen_rast_port, (long)*G_h01_5370);
    Move(screen_rast_port, 0L, 0xc7L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    SetAPen(screen_rast_port, (long)*G_h01_5370);
    Move(screen_rast_port, 0L, 0xb1L);
    Draw(screen_rast_port, 0L, 0xc7L);
    SetAPen(screen_rast_port, (long)*G_h01_5370);
    Move(screen_rast_port, 0x13fL, 0xb1L);
    Draw(screen_rast_port, 0x13fL, 0xc7L);
    draw_masked_sprite(&G_h01_593E);
    if (G_h01_5E56 + 42 <= plane_current_segment) {
        game_day++;
        G_h01_5E56 += 42;
    }
    if (game_day < 10)
        draw_decimal_value(18, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    else
        draw_decimal_value(14, 184, (long)(game_day > 30 ? 30 : game_day), 7, 1, 0);
    draw_masked_sprite(&G_h01_5974);
    if (plane_races_rival) {
        G_h01_59AA = (int)(a / b * 208.0 + 72.0);
        G_h01_59AC = 0xb1;
        draw_masked_sprite(&G_h01_59AA);
        G_h01_5C9E = (int)((float)plane_rival_segment / b * 208.0 + 72.0);
        G_h01_5CA0 = 0xba;
        draw_masked_sprite(&G_h01_5C9E);
    } else {
        G_h01_59AA = (int)(a / b * 208.0 + 72.0);
        G_h01_59AC = 0xb6;
        draw_masked_sprite(&G_h01_59AA);
    }
}
