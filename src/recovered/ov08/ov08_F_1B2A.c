/* Direct reconstruction candidate for ov08_F_1B2A. */
extern int grid_shown_player_index;
extern int grid_shown_player_x[16];
extern int grid_shown_player_y[16];
extern int grid_shown_player_frame[16];
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int BltBitMap();

recovered()
{
    int x;
    int y;
    int height;
    int width;

    x = grid_shown_player_x[grid_shown_player_index] - 8;
    y = grid_shown_player_y[grid_shown_player_index];
    switch ((long)grid_shown_player_frame[grid_shown_player_index]) {
    case 21:
    case 27:
        x -= 40;
        y -= 40;
        width = 128;
        height = 128;
        break;
    default:
        height = 40;
        width = 56;
        break;
    }
    if (y + height > 168)
        height = 168 - y;
    if (x < 0)
        x = 0;
    else if (x + width > 320)
        width = 320 - x;
    BltBitMap(archive_image_bitmap, (long)x, (long)y, active_screen_bitmap,
        (long)x, (long)y, (long)width, (long)height,
        (long)192, (long)255, 0L);
}
