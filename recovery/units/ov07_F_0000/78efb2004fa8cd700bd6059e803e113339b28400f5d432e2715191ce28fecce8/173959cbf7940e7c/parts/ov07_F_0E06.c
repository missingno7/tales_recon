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
extern char G_h01_46E1;
extern int F_h00_34E0();
extern int F_h00_09C0();

F_h07_0E06(sprite)
struct Sprite *sprite;
{
    int unused1;
    int unused2;

    sprite->x = 8;
    sprite->y = 175;
    F_h00_34E0(sprite);
    if (G_h01_46E1 < 10)
        F_h00_09C0(18, 182, (long)G_h01_46E1, 7, 1, 0);
    else
        F_h00_09C0(14, 182, (long)G_h01_46E1, 7, 1, 0);
}
