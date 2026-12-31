extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern unsigned short cave_carving_base_sprite;
extern unsigned short cave_carving_base_sprite_y;
extern unsigned short cave_carving_base_sprite_bitmap_bytes_per_row;
extern unsigned short cave_carving_base_sprite_bitmap_rows;
extern unsigned short cave_carving_base_sprite_planes;
extern unsigned short cave_carving_spirals_sprite;
extern unsigned short cave_carving_spirals_sprite_y;
extern unsigned short cave_carving_spirals_sprite_bitmap_bytes_per_row;
extern unsigned short cave_carving_spirals_sprite_bitmap_rows;
extern unsigned short cave_carving_spirals_sprite_planes;
extern unsigned short cave_carving_idol_sprite;
extern unsigned short cave_carving_idol_sprite_y;
extern unsigned short cave_carving_idol_sprite_bitmap_bytes_per_row;
extern unsigned short cave_carving_idol_sprite_bitmap_rows;
extern unsigned short cave_carving_idol_sprite_planes;
extern unsigned short cave_slime_sprite;
extern unsigned short cave_slime_sprite_y;
extern unsigned short cave_slime_sprite_bitmap_bytes_per_row;
extern unsigned short cave_slime_sprite_bitmap_rows;
extern unsigned short cave_slime_sprite_planes;
extern unsigned short cave_exit_arch_sprite;
extern unsigned short cave_exit_arch_sprite_y;
extern unsigned short cave_exit_arch_sprite_bitmap_bytes_per_row;
extern unsigned short cave_exit_arch_sprite_bitmap_rows;
extern unsigned short cave_exit_arch_sprite_planes;
extern unsigned short cave_player_to_finish_distance;
extern unsigned short cave_player_cell_index;
extern int BltBitMap();
extern int draw_cave_closed_walls();
extern int request_disk();
extern int LoadIT();
extern int draw_masked_sprite();
extern int free_bitmap_planes();
extern int play_sound();
extern int play_cave_distance_cue();

void recovered(p, flag)
char *p;
char flag;
{
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L,
               0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
    draw_cave_closed_walls(p);
    request_disk(2);

    if ((*((unsigned short *)p) & 0x40) == 0x40) {
        LoadIT(2, &cave_exit_arch_sprite);
        cave_exit_arch_sprite = 0x1a;
        cave_exit_arch_sprite_y = 0x5c;
        draw_masked_sprite(&cave_exit_arch_sprite);
        free_bitmap_planes(&cave_exit_arch_sprite_planes, cave_exit_arch_sprite_bitmap_bytes_per_row, cave_exit_arch_sprite_bitmap_rows);
    }

    if (cave_player_to_finish_distance < 2) {
        LoadIT(9, &cave_carving_idol_sprite);
        cave_carving_idol_sprite = 0x68;
        cave_carving_idol_sprite_y = 0x8;
        draw_masked_sprite(&cave_carving_idol_sprite);
        free_bitmap_planes(&cave_carving_idol_sprite_planes, cave_carving_idol_sprite_bitmap_bytes_per_row, cave_carving_idol_sprite_bitmap_rows);
    } else if (cave_player_to_finish_distance < 4) {
        LoadIT(8, &cave_carving_spirals_sprite);
        cave_carving_spirals_sprite = 0x68;
        cave_carving_spirals_sprite_y = 0x8;
        draw_masked_sprite(&cave_carving_spirals_sprite);
        free_bitmap_planes(&cave_carving_spirals_sprite_planes, cave_carving_spirals_sprite_bitmap_bytes_per_row, cave_carving_spirals_sprite_bitmap_rows);
    } else if (cave_player_to_finish_distance < 6) {
        LoadIT(7, &cave_carving_base_sprite);
        cave_carving_base_sprite = 0x68;
        cave_carving_base_sprite_y = 0x41;
        draw_masked_sprite(&cave_carving_base_sprite);
        free_bitmap_planes(&cave_carving_base_sprite_planes, cave_carving_base_sprite_bitmap_bytes_per_row, cave_carving_base_sprite_bitmap_rows);
    }

    if (((*((unsigned short *)(p - 2)) & 0x40) == 0x40 &&
         ((cave_player_cell_index & 7) != 0) && ((p[1] & 1) != 0)) ||
        ((*((unsigned short *)(p + 2)) & 0x40) == 0x40 &&
         ((cave_player_cell_index & 7) != 7) && (p[1] & 2)) ||
        ((*((unsigned short *)(p - 0x10)) & 0x40) == 0x40 &&
         (cave_player_cell_index > 7) && (p[1] & 8)) ||
        ((*((unsigned short *)(p + 0x10)) & 0x40) == 0x40 &&
         (cave_player_cell_index < 0x38) && (p[1] & 4))) {
        LoadIT(1, &cave_slime_sprite);
        cave_slime_sprite = 0x57;
        cave_slime_sprite_y = 0xe;
        draw_masked_sprite(&cave_slime_sprite);
        if (flag != 0)
            play_sound(0x4d);
        free_bitmap_planes(&cave_slime_sprite_planes, cave_slime_sprite_bitmap_bytes_per_row, cave_slime_sprite_bitmap_rows);
    } else if (flag != 0) {
        play_cave_distance_cue(cave_player_to_finish_distance);
    }
    BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L,
               0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
}









