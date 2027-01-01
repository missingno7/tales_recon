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
extern int F_h00_0FDE();
extern int F_h00_34E0();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
union CellWord {
    int word;
    struct { char passages; char ways; } bytes;
};
extern struct Sprite G_h01_79B6;
extern struct Sprite G_h01_79EC;
extern struct Sprite G_h01_7A22;
extern struct Sprite G_h01_7A58;

F_h10_320C(cell)
union CellWord *cell;
{
    if ((cell->word & (WAY_LEFT | WAY_RIGHT | WAY_FRONT | WAY_BACK)) == 15)
        return;
    F_h00_0FDE(2);
    if (!(cell->bytes.ways & WAY_BACK))
        F_h00_34E0(&G_h01_79B6);
    if (!(cell->bytes.ways & WAY_FRONT))
        F_h00_34E0(&G_h01_79EC);
    if (!(cell->bytes.ways & WAY_RIGHT))
        F_h00_34E0(&G_h01_7A22);
    if (!(cell->bytes.ways & WAY_LEFT))
        F_h00_34E0(&G_h01_7A58);
}
