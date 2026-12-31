struct BoardCell {
    char pad;
    unsigned char bits;
};

extern int draw_masked_sprite();
extern int cave_map_cursor_sprite;
extern char difficulty_level;
extern unsigned int cave_player_cell_index;
extern unsigned int cave_finish_cell_index;
extern unsigned int cave_wandering_actor_cell_index;

recovered(p)
struct BoardCell *p;
{
    int unused;
    unsigned x,y;
    int shift;

    shift=3;
    draw_masked_sprite(&cave_map_cursor_sprite);
    if (difficulty_level) {
        x=((56-(cave_player_cell_index&248))>>3)+(cave_player_cell_index&7);
        y=(cave_player_cell_index>>3)+(cave_player_cell_index&7);
        if ((((unsigned short *)(p-1))[0]&64)==64 &&
            (cave_player_cell_index&7) && (p->bits&1) ||
            (((unsigned short *)(p+1))[0]&64)==64 &&
            (cave_player_cell_index&7)!=7 && (p->bits&2) ||
            (((unsigned short *)(p-8))[0]&64)==64 &&
            cave_player_cell_index>7 && (p->bits&8) ||
            (((unsigned short *)(p+8))[0]&64)==64 &&
            cave_player_cell_index<56 && (p->bits&4))
            *screen_foreground_pen=12;
        else
            *screen_foreground_pen=3;
        draw_cave_cell_connections(x*4+115,y*4+139,p+cave_player_cell_index,1);
        BltBitMap(active_screen_bitmap,(long)cave_map_cursor_sprite,(long)cave_map_cursor_sprite_y,
            &cave_map_cursor_sprite_bitmap_bytes_per_row,0L,0L,(long)(cave_map_cursor_sprite_frame_bytes_per_row<<shift),(long)cave_map_cursor_sprite_frame_rows,
            192L,255L,0L);
    }
    x=((56-(cave_player_cell_index&248))>>3)+(cave_player_cell_index&7);
    y=(cave_player_cell_index>>3)+(cave_player_cell_index&7);
    *screen_foreground_pen=22;
    draw_cave_cell_connections(x*4+115,y*4+139,p+cave_player_cell_index,1);
    if (difficulty_level!=2) {
        x=((56-(cave_finish_cell_index&248))>>3)+(cave_finish_cell_index&7);
        y=(cave_finish_cell_index>>3)+(cave_finish_cell_index&7);
        *screen_foreground_pen=14;
        draw_cave_cell_connections(x*4+115,y*4+139,p+cave_finish_cell_index,1);
    }
    x=((56-(cave_wandering_actor_cell_index&248))>>3)+(cave_wandering_actor_cell_index&7);
    y=(cave_wandering_actor_cell_index>>3)+(cave_wandering_actor_cell_index&7);
    *screen_foreground_pen=8;
    draw_cave_cell_connections(x*4+115,y*4+139,p+cave_wandering_actor_cell_index,0);
}
