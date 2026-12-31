/* Direct recovery candidate for ov04_F_07CA. */
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int office_vault_door_sprite; extern int office_vault_door_sprite_y; extern char office_vault_door_sprite_frame;
extern int office_vault_door_sprite_bitmap_bytes_per_row; extern int office_vault_door_sprite_bitmap_rows; extern char office_vault_door_sprite_planes;
extern int office_scrooge_arm_sprite; extern int office_scrooge_arm_sprite_y; extern char office_scrooge_arm_sprite_frame;
extern int office_scrooge_arm_sprite_bitmap_bytes_per_row; extern int office_scrooge_arm_sprite_bitmap_rows; extern char office_scrooge_arm_sprite_planes;
extern int office_vault_wheel_sprite; extern int office_vault_wheel_sprite_y; extern char office_vault_wheel_sprite_frame;
extern int office_vault_wheel_sprite_bitmap_bytes_per_row; extern int office_vault_wheel_sprite_bitmap_rows; extern char office_vault_wheel_sprite_planes;
extern int office_vault_bolt_sprite; extern int office_vault_bolt_sprite_y; extern char office_vault_bolt_sprite_frame;
extern int office_vault_bolt_sprite_bitmap_bytes_per_row; extern int office_vault_bolt_sprite_bitmap_rows; extern char office_vault_bolt_sprite_planes;
extern int request_disk();
extern int LoadIT();
extern int BltBitMap();
extern int draw_masked_sprite();
extern int free_bitmap_planes();

recovered()
{
    request_disk(1);
    LoadIT(3, archive_image_bitmap);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
        0L, 0L, 320L, 200L, 192L, 255L, 0L);

    LoadIT(4, &office_vault_door_sprite);
    office_vault_door_sprite = 120;
    office_vault_door_sprite_y = 8;
    office_vault_door_sprite_frame = 0;
    draw_masked_sprite(&office_vault_door_sprite);
    free_bitmap_planes(&office_vault_door_sprite_planes, office_vault_door_sprite_bitmap_bytes_per_row, office_vault_door_sprite_bitmap_rows);

    LoadIT(5, &office_scrooge_arm_sprite);
    office_scrooge_arm_sprite = 32;
    office_scrooge_arm_sprite_y = 48;
    office_scrooge_arm_sprite_frame = 0;
    draw_masked_sprite(&office_scrooge_arm_sprite);
    free_bitmap_planes(&office_scrooge_arm_sprite_planes, office_scrooge_arm_sprite_bitmap_bytes_per_row, office_scrooge_arm_sprite_bitmap_rows);

    LoadIT(6, &office_vault_wheel_sprite);
    office_vault_wheel_sprite = 136;
    office_vault_wheel_sprite_y = 32;
    office_vault_wheel_sprite_frame = 0;
    draw_masked_sprite(&office_vault_wheel_sprite);
    free_bitmap_planes(&office_vault_wheel_sprite_planes, office_vault_wheel_sprite_bitmap_bytes_per_row, office_vault_wheel_sprite_bitmap_rows);

    LoadIT(7, &office_vault_bolt_sprite);
    office_vault_bolt_sprite = 120;
    office_vault_bolt_sprite_y = 48;
    office_vault_bolt_sprite_frame = 0;
    draw_masked_sprite(&office_vault_bolt_sprite);
    free_bitmap_planes(&office_vault_bolt_sprite_planes, office_vault_bolt_sprite_bitmap_bytes_per_row, office_vault_bolt_sprite_bitmap_rows);

    BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap,
        0L, 0L, 320L, 200L, 192L, 255L, 0L);
}
