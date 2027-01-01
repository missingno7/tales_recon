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
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern long G_h01_46E6;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_0FDE();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_307C();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern int F_h00_57D2();
extern int F_h00_8A46();
#define VISITED 0x10
#define SLIME_PIT 0x40
#define PARTY_STANDS 17
#define AHEAD 0
struct Cell {
    char unused;
    unsigned char ways;
};
extern char G_h01_79AA;
extern short G_h01_0476[26];
extern short G_h01_04AA[24];
extern short G_h01_04DA[24];
extern short G_h01_050A[26];
extern short G_h01_053E[26];
extern short G_h01_0572[20];
extern short G_h01_059A[30];
extern short G_h01_05D6[26];
extern struct Sprite G_h01_730E;
extern struct Sprite G_h01_7236;
extern struct Sprite G_h01_7962;
extern struct Sprite G_h01_788A;

/* The party walks a path into or out of a cell. A new cell without slime has a diamond worth 50 dollars, paid
 * when the party has come in. */
F_h10_2CF4(start, count, path, picture, cell)
int start, count;
short *path;
int picture;
struct Cell *cell;
{
    int i, frame;
    char has_column;

    if (G_h01_79AA)
        return;
    has_column = 0;
    frame = start;
    F_h00_0FDE(2);
    if (path == G_h01_0476 || path == G_h01_05D6) {
        has_column = 1;
        F_h00_291E(24, &G_h01_7962);
        G_h01_7962.x = 0;
        G_h01_7962.y = 0;
    } else if (path == G_h01_04DA || path == G_h01_0572) {
        has_column = 1;
        F_h00_291E(25, &G_h01_7962);
        G_h01_7962.x = 240;
        G_h01_7962.y = 0;
    }
    for (i = 0; i < count; i++, frame++) {
        if (frame > 3)
            frame = 0;
        G_h01_7236.frame = frame;
        G_h01_7236.x = path[2 * i];
        G_h01_7236.y = path[2 * i + 1];
        F_h10_2634(&G_h01_7236, picture, frame);
        if (path == G_h01_0476 || path == G_h01_04DA ||
            path == G_h01_053E || path == G_h01_059A) {
            if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT) && i < 8)
                F_h00_34E0(&G_h01_788A);
        }
        if (has_column)
            F_h00_34E0(&G_h01_7962);
        F_h00_307C();
    }
    if (has_column)
        FREE_SPRITE(G_h01_7962);
    if (path != G_h01_04AA && path != G_h01_050A && path != G_h01_0572 &&
        path != G_h01_05D6) {
        if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT)) {
            G_h01_46E6 += 50;
            F_h00_57D2(32);
        }
        for (i = 0; i < 4; i++) {
            DRAW_BACKGROUND();
            F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT))
                F_h00_35DC(132, 128, "$50", 14, 0, 0);
            F_h00_307C();
        }
    } else {
        DRAW_BACKGROUND();
        F_h00_307C();
    }
    FREE_SPRITE(G_h01_7236);
}
