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
extern char G_h01_46E0;
extern long G_h01_46D2;
extern char *G_h01_5370;
extern int F_h00_8A46();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
#define VISITED 0x10
#define SLIME_PIT 0x40
#define CELLS 64
#define ROW 8
#define SLIME_IS_NEAR(cell, number) \
    ((((unsigned short *)(cell - 1))[0] & SLIME_PIT) == SLIME_PIT && \
     (number & 7) && (cell->ways & WAY_LEFT) || \
     (((unsigned short *)(cell + 1))[0] & SLIME_PIT) == SLIME_PIT && \
     (number & 7) != 7 && (cell->ways & WAY_RIGHT) || \
     (((unsigned short *)(cell - ROW))[0] & SLIME_PIT) == SLIME_PIT && \
     number > 7 && (cell->ways & WAY_BACK) || \
     (((unsigned short *)(cell + ROW))[0] & SLIME_PIT) == SLIME_PIT && \
     number < 56 && (cell->ways & WAY_FRONT))
#define FIND_ON_MAP(cell) \
    x = ((56 - (cell & 248)) >> 3) + (cell & 7); \
    y = (cell >> 3) + (cell & 7)
struct Cell {
    char unused;
    unsigned char ways;
};
extern struct Sprite G_h01_7746;

/* In the easy game the whole map is shown, otherwise the visited cells. The picture is kept in the bitmap of
 * the cursor sprite. */
F_h10_2160(cell)
struct Cell *cell;
{
    unsigned i, x, y;
    int to_pixels;

    to_pixels = 3;
    i = 0;
    do {
        FIND_ON_MAP(i);
        if (!G_h01_46E0 || (cell->ways & VISITED)) {
            if (SLIME_IS_NEAR(cell, i))
                *G_h01_5370 = 12;
            else
                *G_h01_5370 = 3;
            F_h10_1FDE(x * 4 + 115, y * 4 + 139, cell, 1);
        }
        ++i;
        ++cell;
    } while (i < CELLS);
    F_h00_8A46(G_h01_46D2, (long)G_h01_7746.x, (long)G_h01_7746.y,
              &G_h01_7746.bitmap_bytes_per_row, 0L, 0L,
              (long)(G_h01_7746.frame_bytes_per_row << to_pixels),
              (long)G_h01_7746.frame_rows, 192L, 255L, 0L);
}
