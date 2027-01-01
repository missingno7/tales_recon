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
extern int F_h00_34E0();
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern struct Goal G_h01_A6A8[3];
extern struct Sprite *G_h01_9F76;

F_h11_706C(number)
int number;
{
    struct Goal *treasure;

    treasure = &G_h01_A6A8[number];
    if (G_h01_8A3C > 0 || treasure->draws > 0) {
        G_h01_9F76->x = treasure->x - G_h01_8A3E;
        G_h01_9F76->y = treasure->y;
        F_h00_34E0(G_h01_9F76);
        treasure->draws = G_h01_8A3C ? 2 : treasure->draws - 1;
    }
}
