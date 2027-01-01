struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];

/* A vine hangs straight down at first: 192 of 256 parts of a turn. */
F_h11_69A4()
{
    struct Vine *vine;
    int i;

    i = 0;
    do {
        vine = &G_h01_A554[i];
        vine->x = vine->top_x;
        vine->y = vine->top_y + vine->length;
        vine->drawn_x = vine->previous_x = vine->x;
        vine->drawn_y = vine->previous_y = vine->y;
        vine->angle = 192;
        vine->pen = 8;
        vine->unused = 1;
        ++i;
    } while (i < 10);
}
