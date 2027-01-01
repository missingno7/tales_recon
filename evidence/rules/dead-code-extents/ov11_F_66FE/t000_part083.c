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
#define OF_TREASURE 9
#define COLUMN_WIDTH 53
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern struct Goal G_h01_A6A8[3];
extern struct Sprite *G_h01_9F76;

F_h11_6FFE()
{
    struct Goal *treasure;
    int i;

    for (i = 1, treasure = G_h01_A6A8; i < 3; i++, treasure++) {
        treasure->x = treasure->column * COLUMN_WIDTH + 12;
        treasure->y = (treasure->row << 5) + 21;
        F_h11_717A(i, OF_TREASURE);
    }
    G_h01_9F76->frame = 0;
}
