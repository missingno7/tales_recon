/* Direct reconstruction candidate for ov08_F_1B2A. */
extern int mountain_shown_bitmap;
extern int mountain_shown_player_x[16];
extern int mountain_shown_player_y[16];
extern int mountain_shown_player_frame[16];
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int BltBitMap();

recovered()
{
    int x;
    int y;
    int height;
    int width;

    x = mountain_shown_player_x[mountain_shown_bitmap] - 8;
    y = mountain_shown_player_y[mountain_shown_bitmap];
    switch ((long)mountain_shown_player_frame[mountain_shown_bitmap]) {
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
