extern long grid_background_bitmap;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern long grid_collision_map;
extern int grid_ledge_tile_sprite;
extern int grid_ledge_tile_sprite_y;
extern char grid_ledge_tile_sprite_frame;
extern int BltBitMap();
extern int draw_masked_sprite();

recovered(a)
int a;
{
    int block, digit, y, x;
    char *p;

    x=160;
    y=(a%5)*40;
    block=0;
    do {
        BltBitMap(grid_background_bitmap,0L,(long)y,active_screen_bitmap,
            0L,0L,320L,40L,192L,255L,0L);
        if (a+block<25) {
            p=(char *)(grid_collision_map+(long)(a+block)*21);
            grid_ledge_tile_sprite=0;
            digit=0;
            do {
                if (*p!='F') {
                    grid_ledge_tile_sprite_frame=*p-'0';
                    grid_ledge_tile_sprite_y=0;
                    draw_masked_sprite(&grid_ledge_tile_sprite);
                }
                ++p;
                grid_ledge_tile_sprite+=16;
            } while (++digit<20);
        }
        BltBitMap(active_screen_bitmap,0L,0L,archive_image_bitmap,
            0L,(long)x,320L,40L,192L,255L,0L);
        x-=40;
        y+=40;
        if (y>160)
            y=0;
    } while (++block<5);
}