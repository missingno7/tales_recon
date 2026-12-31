/* Direct reconstruction candidate for ov11_F_49EA. */
struct Controller { int x; int y; char pad[48]; char state; };
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern struct Controller *jg_tree_bitmap;
extern long jg_scrolling_bitmap;
extern int G_h01_A45E;
extern int jg_camera_x;
extern int SetRast();
extern int BltBitMap();
extern int draw_masked_sprite();
extern long AllocBM();

recovered()
{
    SetRast(screen_rast_port, 0L);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
        0L, 0L, 320L, 176L, 192L, 255L, 0L);
    jg_tree_bitmap->x = 48;
    jg_tree_bitmap->y = 0;
    jg_tree_bitmap->state = 1;
    draw_masked_sprite(jg_tree_bitmap);
    jg_scrolling_bitmap = AllocBM(128, 176);
    BltBitMap(active_screen_bitmap, 56L, 0L, jg_scrolling_bitmap,
        0L, 0L, 104L, 176L, 192L, 255L, 0L);
    G_h01_A45E = 0;
    jg_camera_x = 0;
}
