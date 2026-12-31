struct Cell {
    char pad;
    unsigned char bits;
};
extern char difficulty_level;
extern char *screen_foreground_pen;
extern long active_screen_bitmap;
extern int cave_map_cursor_sprite;
extern int cave_map_cursor_sprite_y;
extern int cave_map_cursor_sprite_frame_bytes_per_row;
extern int cave_map_cursor_sprite_frame_rows;
extern char cave_map_cursor_sprite_bitmap_bytes_per_row;
extern int draw_cave_cell_connections();
extern int BltBitMap();

recovered(p)
struct Cell *p;
{
    unsigned i,x,y;
    int shift;

    shift=3;
    i=0;
    do {
        x=((56-(i&248))>>3)+(i&7);
        y=(i>>3)+(i&7);
        if (!difficulty_level || (p->bits&16)) {
            if ((((unsigned short *)(p-1))[0]&64)==64 &&
                (i&7) && (p->bits&1) ||
                (((unsigned short *)(p+1))[0]&64)==64 &&
                (i&7)!=7 && (p->bits&2) ||
                (((unsigned short *)(p-8))[0]&64)==64 &&
                i>7 && (p->bits&8) ||
                (((unsigned short *)(p+8))[0]&64)==64 &&
                i<56 && (p->bits&4))
                *screen_foreground_pen=12;
            else
                *screen_foreground_pen=3;
            draw_cave_cell_connections(x*4+115,y*4+139,p,1);
        }
        ++i;
        ++p;
    } while (i<64);
    BltBitMap(active_screen_bitmap,(long)cave_map_cursor_sprite,(long)cave_map_cursor_sprite_y,
        &cave_map_cursor_sprite_bitmap_bytes_per_row,0L,0L,(long)(cave_map_cursor_sprite_frame_bytes_per_row<<shift),(long)cave_map_cursor_sprite_frame_rows,
        192L,255L,0L);
}
