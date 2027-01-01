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
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_35DC();
extern int F_h00_8A46();
#define MONEY_SPRITE 2
extern struct Sprite G_h01_3232[8];

F_h07_03CC()
{
    DRAW_BACKGROUND();
    F_h07_0E06(G_h01_3232);
    F_h07_0E7C(&G_h01_3232[MONEY_SPRITE]);
    F_h00_35DC(100, 8, "STOCK PORTFOLIO", 7, 15);
    F_h00_35DC(40, 22, "COMPANY NAME", 1, 7);
    F_h00_35DC(196, 22, "PRICE", 1, 7);
    F_h00_35DC(244, 22, "SHARES", 1, 7);
}
