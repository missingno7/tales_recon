extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8C10();
struct Cell {
    char unused;
    unsigned char ways;
};

/* A cell of the map: a square, with a dot at the corner of each way out. */
F_h10_1FDE(x, y, cell, has_ways)
int x, y;
struct Cell *cell;
int has_ways;
{
    char i, j;

    for (i = 0; i <= 2; ++i)
        for (j = 0; j <= 2; ++j) {
            F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
            F_h00_8C10(G_h01_46CA, (long)(x + j), (long)(y + i));
        }
    if (has_ways) {
        *G_h01_5370 = 3;
        if (cell->ways & 8) {
            F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
            F_h00_8C10(G_h01_46CA, (long)(x + 3), (long)(y - 1));
        }
        if (cell->ways & 4) {
            F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
            F_h00_8C10(G_h01_46CA, (long)(x - 1), (long)(y + 3));
        }
        if (cell->ways & 2) {
            F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
            F_h00_8C10(G_h01_46CA, (long)(x + 3), (long)(y + 3));
        }
        if (cell->ways & 1) {
            F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
            F_h00_8C10(G_h01_46CA, (long)(x - 1), (long)(y - 1));
        }
    }
}
