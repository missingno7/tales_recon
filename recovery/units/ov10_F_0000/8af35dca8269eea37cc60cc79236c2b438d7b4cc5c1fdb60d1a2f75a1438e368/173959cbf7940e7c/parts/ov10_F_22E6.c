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
extern int F_h00_34E0();
extern int F_h00_8A46();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
#define SLIME_PIT 0x40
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
extern unsigned int G_h01_799E;
extern unsigned int G_h01_79A0;
extern unsigned int G_h01_79A8;
extern struct Sprite G_h01_7746;

/* The map with the party, the finish (not in the hard game) and the mummy. The colour of the cell the party
 * stands on is chosen by the ways of the first cell: the original does not add the number of the cell there. */
F_h10_22E6(cell)
struct Cell *cell;
{
    int unused;
    unsigned x, y;
    int to_pixels;

    to_pixels = 3;
    F_h00_34E0(&G_h01_7746);
    if (G_h01_46E0) {
        FIND_ON_MAP(G_h01_799E);
        if (SLIME_IS_NEAR(cell, G_h01_799E))
            *G_h01_5370 = 12;
        else
            *G_h01_5370 = 3;
        F_h10_1FDE(x * 4 + 115, y * 4 + 139, cell + G_h01_799E, 1);
        F_h00_8A46(G_h01_46D2, (long)G_h01_7746.x, (long)G_h01_7746.y,
                  &G_h01_7746.bitmap_bytes_per_row, 0L, 0L,
                  (long)(G_h01_7746.frame_bytes_per_row << to_pixels),
                  (long)G_h01_7746.frame_rows, 192L, 255L, 0L);
    }
    FIND_ON_MAP(G_h01_799E);
    *G_h01_5370 = 22;
    F_h10_1FDE(x * 4 + 115, y * 4 + 139, cell + G_h01_799E, 1);
    if (G_h01_46E0 != 2) {
        FIND_ON_MAP(G_h01_79A8);
        *G_h01_5370 = 14;
        F_h10_1FDE(x * 4 + 115, y * 4 + 139, cell + G_h01_79A8, 1);
    }
    FIND_ON_MAP(G_h01_79A0);
    *G_h01_5370 = 8;
    F_h10_1FDE(x * 4 + 115, y * 4 + 139, cell + G_h01_79A0, 0);
}
