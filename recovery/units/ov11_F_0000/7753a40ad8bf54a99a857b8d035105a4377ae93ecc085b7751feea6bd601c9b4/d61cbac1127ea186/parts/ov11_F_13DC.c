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
#define OF_PLAYER 10
extern int G_h01_94C2;
extern int G_h01_94C4;
extern struct Sprite *G_h01_94CE;
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;

F_h11_13DC()
{
    if (G_h01_94CE == G_h01_9F4E ||
        G_h01_94CE == G_h01_9F56) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 40, 33, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 40, 33, OF_PLAYER);
    } else if (G_h01_94CE == G_h01_9F52) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 48, 41, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 48, 41, OF_PLAYER);
    } else if (G_h01_94CE == G_h01_9F8E) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 88, 34, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 88, 34, OF_PLAYER);
    }
}
