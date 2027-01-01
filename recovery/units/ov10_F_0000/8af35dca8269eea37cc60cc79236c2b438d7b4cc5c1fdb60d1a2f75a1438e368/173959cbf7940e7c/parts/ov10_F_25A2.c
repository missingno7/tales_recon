struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern int F_h00_3AE4();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
struct Cell {
    char unused;
    unsigned char ways;
};
extern char G_h01_79AA;
extern char G_h01_79B4;
extern struct Sprite G_h01_7344;
extern struct Sprite G_h01_737A;
extern struct Sprite G_h01_73B0;
extern struct Sprite G_h01_73E6;

F_h10_25A2(cell)
struct Cell *cell;
{
    if (!G_h01_79AA && G_h01_79B4) {
        G_h01_79B4 = 0;
        if (cell->ways & WAY_LEFT)
            FREE_SPRITE(G_h01_7344);
        if (cell->ways & WAY_FRONT)
            FREE_SPRITE(G_h01_737A);
        if (cell->ways & WAY_RIGHT)
            FREE_SPRITE(G_h01_73B0);
        if (cell->ways & WAY_BACK)
            FREE_SPRITE(G_h01_73E6);
    }
}
