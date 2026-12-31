/* Direct reconstruction candidate for ov10_F_25A2. */
struct Flags { char pad; char bits; };
extern char cave_sprites_stay_loaded;
extern char cave_look_sprite_loaded;
extern int cave_party_looks_left_sprite_bitmap_bytes_per_row;
extern int cave_party_looks_left_sprite_bitmap_rows;
extern char cave_party_looks_left_sprite_planes;
extern int cave_party_looks_front_sprite_bitmap_bytes_per_row;
extern int cave_party_looks_front_sprite_bitmap_rows;
extern char cave_party_looks_front_sprite_planes;
extern int cave_party_looks_right_sprite_bitmap_bytes_per_row;
extern int cave_party_looks_right_sprite_bitmap_rows;
extern char cave_party_looks_right_sprite_planes;
extern int cave_party_looks_back_sprite_bitmap_bytes_per_row;
extern int cave_party_looks_back_sprite_bitmap_rows;
extern char cave_party_looks_back_sprite_planes;
extern int free_bitmap_planes();

recovered(flags)
struct Flags *flags;
{
    if (!cave_sprites_stay_loaded && cave_look_sprite_loaded) {
        cave_look_sprite_loaded = 0;
        if (flags->bits & 1) free_bitmap_planes(&cave_party_looks_left_sprite_planes, cave_party_looks_left_sprite_bitmap_bytes_per_row, cave_party_looks_left_sprite_bitmap_rows);
        if (flags->bits & 4) free_bitmap_planes(&cave_party_looks_front_sprite_planes, cave_party_looks_front_sprite_bitmap_bytes_per_row, cave_party_looks_front_sprite_bitmap_rows);
        if (flags->bits & 2) free_bitmap_planes(&cave_party_looks_right_sprite_planes, cave_party_looks_right_sprite_bitmap_bytes_per_row, cave_party_looks_right_sprite_bitmap_rows);
        if (flags->bits & 8) free_bitmap_planes(&cave_party_looks_back_sprite_planes, cave_party_looks_back_sprite_bitmap_bytes_per_row, cave_party_looks_back_sprite_bitmap_rows);
    }
}
