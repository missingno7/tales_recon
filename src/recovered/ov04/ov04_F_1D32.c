extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *palette_fade_target;
extern char developer_palette[1];
extern char producer_palette[1];

extern int play_sound();
extern int LoadIT();
extern int fade_palette_to_black();
extern int BltBitMap();
extern int switch_display_buffer();
extern int fade_palette_to_target();
extern int show_credit_lines();
extern int wait_for_fire_input();
extern int free_scene_sample_set();

recovered()
{
    int unused;

    play_sound(0);
    LoadIT(1, archive_image_bitmap);
    fade_palette_to_black();
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
        0L, 0L, 320L, 200L, 192L, 255L, 0L);
    switch_display_buffer();
    palette_fade_target = developer_palette;
    fade_palette_to_target(developer_palette);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
        0L, 0L, 320L, 200L, 192L, 255L, 0L);
    show_credit_lines();
    LoadIT(0, archive_image_bitmap);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
        0L, 0L, 320L, 200L, 192L, 255L, 0L);
    fade_palette_to_black();
    switch_display_buffer();
    palette_fade_target = producer_palette;
    fade_palette_to_target(producer_palette);
    if (wait_for_fire_input(40))
        play_sound(36);
    play_sound(0);
    free_scene_sample_set();
}
