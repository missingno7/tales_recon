/* resident_F_0D36: GAME PAUSED box; waits for p/P, then restores the screen. l1 is stored but never read, as in the original (clr.l -6(a5)). */
extern long screen_rast_port;
extern long active_screen_bitmap;
extern char *screen_foreground_pen;
extern unsigned int box_background_bytes_per_row;
extern unsigned int box_background_rows;
extern char box_background_depth;
extern long box_background_planes;
extern char pause_box_is_open;
extern int AllocPlane();
extern int free_bitmap_planes();
extern int switch_display_buffer();
extern int BltBitMap();
extern int draw_text();
extern int SetAPen();
extern int Move();
extern int Draw();
extern int Delay();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();

recovered()
{
    char c;
    long l1;

    l1 = 0L;
    pause_box_is_open = 1;
    box_background_bytes_per_row = 14;
    box_background_rows = 24;
    box_background_depth = 5;
    box_background_planes = 0L;
    AllocPlane(&box_background_planes, box_background_bytes_per_row, box_background_rows);
    switch_display_buffer();
    BltBitMap(active_screen_bitmap, 104L, 80L, &box_background_bytes_per_row, 0L, 0L, 104L, 24L, 192L, 255L, 0L);
    draw_text(104, 80, "             ", 15, 1);
    draw_text(104, 88, " GAME PAUSED ", 15, 1);
    draw_text(104, 96, "             ", 15, 1);
    *screen_foreground_pen = 15;
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 104L, 80L);
    Draw(screen_rast_port, 207L, 80L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 104L, 80L);
    Draw(screen_rast_port, 104L, 103L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 104L, 103L);
    Draw(screen_rast_port, 207L, 103L);
    SetAPen(screen_rast_port, (long)*screen_foreground_pen);
    Move(screen_rast_port, 207L, 80L);
    Draw(screen_rast_port, 207L, 103L);
    switch_display_buffer();
    Delay(25L);
    clear_input_direction_and_fire_state();
    c = poll_controller_and_keyboard_input();
    for (;;) {
        if (c == 'p' || c == 'P') {
            break;
        }
        c = poll_controller_and_keyboard_input();
    }
    BltBitMap(&box_background_bytes_per_row, 0L, 0L, active_screen_bitmap, 104L, 80L, 104L, 24L, 192L, 255L, 0L);
    switch_display_buffer();
    BltBitMap(&box_background_bytes_per_row, 0L, 0L, active_screen_bitmap, 104L, 80L, 104L, 24L, 192L, 255L, 0L);
    switch_display_buffer();
    free_bitmap_planes(&box_background_planes, box_background_bytes_per_row, box_background_rows);
    pause_box_is_open = 0;
    Delay(5L);
    clear_input_direction_and_fire_state();
}
