/* Direct recovery candidate for ov10_F_2CF4 (v2: inverted tail dispatch). */
struct Flags { char pad; char bits; };
extern char cave_sprites_stay_loaded;
extern char cave_walking_party_sprite_frame;
extern int cave_walking_party_sprite;
extern int cave_walking_party_sprite_y;
extern int cave_walking_party_sprite_bitmap_bytes_per_row;
extern int cave_walking_party_sprite_bitmap_rows;
extern char cave_walking_party_sprite_planes;
extern short cave_player_sprite_record;
extern char cave_treasure_diamond_sprite;
extern int cave_column_sprite;
extern int cave_column_sprite_y;
extern char cave_column_sprite_planes;
extern int cave_column_sprite_bitmap_bytes_per_row;
extern int cave_column_sprite_bitmap_rows;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern long total_money;
extern short G_h01_0476;
extern short G_h01_04AA;
extern short G_h01_04DA;
extern short G_h01_050A;
extern short G_h01_053E;
extern short G_h01_0572;
extern short G_h01_059A;
extern short G_h01_05D6;
extern int request_disk();
extern int LoadIT();
extern int switch_display_buffer();
extern int draw_masked_sprite();
extern int draw_text();
extern int free_bitmap_planes();
extern int play_sound();
extern int BltBitMap();
extern int draw_cave_actor_sprite();

recovered(start, count, pairs, kind, flags)
int start, count;
short *pairs;
int kind;
struct Flags *flags;
{
    int i, frame;
    char draw;

    if (cave_sprites_stay_loaded)
        return;
    draw = 0;
    frame = start;
    request_disk(2);
    if (pairs == &G_h01_0476 || pairs == &G_h01_05D6) {
        draw = 1;
        LoadIT(24, &cave_column_sprite);
        cave_column_sprite = 0;
        cave_column_sprite_y = 0;
    } else if (pairs == &G_h01_04DA || pairs == &G_h01_0572) {
        draw = 1;
        LoadIT(25, &cave_column_sprite);
        cave_column_sprite = 240;
        cave_column_sprite_y = 0;
    }
    for (i = 0; i < count; i++, frame++) {
        if (frame > 3)
            frame = 0;
        cave_walking_party_sprite_frame = frame;
        cave_walking_party_sprite = pairs[2 * i];
        cave_walking_party_sprite_y = pairs[2 * i + 1];
        draw_cave_actor_sprite(&cave_walking_party_sprite, kind, frame);
        if (pairs == &G_h01_0476 || pairs == &G_h01_04DA ||
            pairs == &G_h01_053E || pairs == &G_h01_059A) {
            if (!(flags->bits & 0x10) && !(flags->bits & 0x40) && i < 8)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
        }
        if (draw)
            draw_masked_sprite(&cave_column_sprite);
        switch_display_buffer();
    }
    if (draw)
        free_bitmap_planes(&cave_column_sprite_planes, cave_column_sprite_bitmap_bytes_per_row, cave_column_sprite_bitmap_rows);
    if (pairs != &G_h01_04AA && pairs != &G_h01_050A &&
        pairs != &G_h01_0572 && pairs != &G_h01_05D6) {
        if (!(flags->bits & 0x10) && !(flags->bits & 0x40)) {
            total_money += 50;
            play_sound(32);
        }
        for (i = 0; i < 4; i++) {
            BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
                0L, 0L, 320L, 200L, 192L, 255L, 0L);
            draw_cave_actor_sprite(&cave_player_sprite_record, 17, 0);
            if (!(flags->bits & 0x10) && !(flags->bits & 0x40))
                draw_text(132, 128, "$50", 14, 0, 0);
            switch_display_buffer();
        }
    } else {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
            0L, 0L, 320L, 200L, 192L, 255L, 0L);
        switch_display_buffer();
    }
    free_bitmap_planes(&cave_walking_party_sprite_planes, cave_walking_party_sprite_bitmap_bytes_per_row, cave_walking_party_sprite_bitmap_rows);
}
