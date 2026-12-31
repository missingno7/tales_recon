extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern short cave_eyes_in_the_dark_sprite;
extern short cave_eyes_in_the_dark_sprite_y;
extern short cave_eyes_in_the_dark_sprite_bitmap_bytes_per_row;
extern short cave_eyes_in_the_dark_sprite_bitmap_rows;
extern short cave_eyes_in_the_dark_sprite_planes;
extern char cave_eyes_in_the_dark_sprite_frame;
extern short cave_player_sprite_record;
extern char cave_short_torch_sprite_frame;
extern short cave_short_torch_sprite;
extern char cave_front_crack_sprite[1];
extern char cave_small_stalagmite_sprite[1];
extern char cave_large_stalagmite_sprite[1];

extern void draw_cave_actor_sprite();
extern int BltBitMap();
extern int switch_display_buffer();
extern int draw_masked_sprite();
extern int request_disk();
extern int free_scene_sample_set();
extern int load_scene_sample_set();
extern int LoadIT();
extern int Delay();
extern int play_sound();
extern int SetRast();
extern int fade_palette_to_black();
extern int free_bitmap_planes();

void recovered()
{
    int i;

    for (i = 0; i < 4; i++) {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
        draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
        switch_display_buffer();
    }
    for (i = 0; i < 6; i++) {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
        draw_masked_sprite(&cave_player_sprite_record);
        if ((i & 1) && i < 4)
            cave_short_torch_sprite_frame = 3;
        else if (i < 4)
            cave_short_torch_sprite_frame = 4;
        else
            cave_short_torch_sprite_frame = 4;
        draw_masked_sprite(&cave_short_torch_sprite);
        draw_masked_sprite(cave_front_crack_sprite);
        draw_masked_sprite(cave_small_stalagmite_sprite);
        draw_masked_sprite(cave_large_stalagmite_sprite);
        switch_display_buffer();
    }
    request_disk(2);
    free_scene_sample_set();
    load_scene_sample_set(7);
    LoadIT(0x1b, &cave_eyes_in_the_dark_sprite);
    cave_eyes_in_the_dark_sprite = 0x62;
    cave_eyes_in_the_dark_sprite_y = 0x37;
    cave_eyes_in_the_dark_sprite_frame = 4;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(0x32L);
    cave_eyes_in_the_dark_sprite_frame = 1;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(5L);
    for (i = 0; i < 6; i++) {
        if (i == 4) {
            play_sound(0x4b);
        } else {
            SetRast(screen_rast_port, 0L);
            cave_eyes_in_the_dark_sprite_frame = i;
            draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
            switch_display_buffer();
            if (i == 1) {
                Delay(5L);
            } else {
                if (i & 1)
                    Delay(0x32L);
                else
                    Delay(0x19L);
                if (i > 1 && i < 6) {
                    cave_eyes_in_the_dark_sprite_frame = 1;
                    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
                    switch_display_buffer();
                    Delay(3L);
                }
            }
        }
    }
    cave_eyes_in_the_dark_sprite_frame = 0;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(0x96L);
    fade_palette_to_black();
    free_scene_sample_set();
    free_bitmap_planes(&cave_eyes_in_the_dark_sprite_planes, cave_eyes_in_the_dark_sprite_bitmap_bytes_per_row, cave_eyes_in_the_dark_sprite_bitmap_rows);
}
