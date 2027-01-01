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
extern long G_h01_46E6;
extern int F_h00_34E0();
extern int F_h00_09C0();

F_h07_0E7C(sprite)
struct Sprite *sprite;
{
    sprite->x = 40;
    sprite->y = 172;
    F_h00_34E0(sprite);
    F_h00_09C0(176, 175, G_h01_46E6, 1, 9, 1);
}
