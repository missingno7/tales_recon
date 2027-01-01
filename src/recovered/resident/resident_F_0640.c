/* resident_F_0640: loads the screen asset selected by case a; cases 11-14 then also set palette_fade_target and call fade_palette_to_target with it. i1 is unused: the original 4-byte frame places flag at -3(a5). */
extern int SetRast();
extern int request_disk();
extern int arc_read_index();
extern int fade_palette_to_black();
extern int LoadIT();
extern int BltBitMap();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int clear_input_direction_and_fire_state();
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern long arc_file;
extern char newspaper_palette;
extern char magazine_won_palette;
extern char magazine_lost_palette;

recovered(a)
int a;
{
    int i1;
    char flag;

    flag = 0;
    SetRast(screen_rast_port, 0L);
    request_disk(1);
    arc_read_index(arc_file);
    fade_palette_to_black();
    switch (a) {
    case 3:
        LoadIT(30, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        break;
    case 1:
    case 9:
        LoadIT(32, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        break;
    case 2:
        LoadIT(41, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        break;
    case 6:
        LoadIT(35, active_screen_bitmap);
        break;
    case 10:
        LoadIT(33, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        break;
    case 11:
        LoadIT(38, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
        palette_fade_target = &newspaper_palette;
        fade_palette_to_target(&newspaper_palette);
        break;
    case 12:
        LoadIT(39, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
        palette_fade_target = &newspaper_palette;
        fade_palette_to_target(&newspaper_palette);
        break;
    case 13:
        LoadIT(36, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
        palette_fade_target = &magazine_won_palette;
        fade_palette_to_target(&magazine_won_palette);
        break;
    case 14:
        LoadIT(37, archive_image_bitmap);
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
        palette_fade_target = &magazine_lost_palette;
        fade_palette_to_target(&magazine_lost_palette);
        break;
    default:
        switch_display_buffer();
        break;
    }
    clear_input_direction_and_fire_state();
}
