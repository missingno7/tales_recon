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
#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern char G_h01_46E1;
extern long G_h01_46E6;
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_34E0();
extern int F_h00_09C0();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define SPLASH 6
#define PLAY_HEIGHT 176
extern int G_h01_94AC;
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94C0;
extern struct Sprite *G_h01_9F92;
extern struct Sprite *G_h01_9F96;
extern struct Sprite *G_h01_9F9A;
extern int F_h00_8B76();

/* Below the world: the day, the money and a cap for each attempt left. A splash reaches into it. */
void F_h11_27CC()
{
    char saved_pen;
    int i;
    int top;
    int is_touched;

    top = PLAY_HEIGHT;
    is_touched = 0;
    saved_pen = *G_h01_5370;
    if (G_h01_94AE == SPLASH || F_h11_25D6(top, G_h01_94C0 + 32, PLAY_HEIGHT))
        is_touched = 1;
    if (is_touched || G_h01_8A3C) {
        *G_h01_5370 = 0;
        F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
        F_h00_8B76(G_h01_46CA, 0L, (long)top, 319L, 199L);
        *G_h01_5370 = 17;
        DRAW_LINE(319, top, 319, 199);
        DRAW_LINE(0, 199, 319, 199);
        DRAW_LINE(0, top, 0, 199);
        F_h00_34E0(G_h01_9F96);
        F_h00_34E0(G_h01_9F9A);
        G_h01_9F92->frame = 2;
        G_h01_9F92->x = 216;
        G_h01_9F92->y = 186;
        i = 0;
        for (; i <= 3 - G_h01_94AC; ++i) {
            F_h00_34E0(G_h01_9F92);
            G_h01_9F92->frame--;
            G_h01_9F92->x += 32;
        }
        F_h00_09C0(174, 181, G_h01_46E6, 1, 0, 1);
        if (G_h01_46E1 < 10)
            F_h00_09C0(18, 185, (long)G_h01_46E1, 0, 0, 0);
        else
            F_h00_09C0(14, 185, (long)G_h01_46E1, 0, 0, 0);
    }
    *G_h01_5370 = 17;
    DRAW_LINE(0, top, 319, top);
    *G_h01_5370 = saved_pen;
}
