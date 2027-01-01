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
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_34E0();
extern int F_h00_09C0();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define SEGMENTS_A_DAY 42
extern int G_h01_5E42;
extern int G_h01_0A84;
extern int G_h01_5E56;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern struct Sprite G_h01_593E;
extern struct Sprite G_h01_5974;
extern struct Sprite G_h01_59AA;
extern struct Sprite G_h01_5C9E;

/* The day, and how far the plane and the rival have come. */
F_h05_3836()
{
    float segment;
    float segments;

    segment = (float)G_h01_0A84;
    segments = (float)G_h01_5E42;
    *G_h01_5370 = 4;
    DRAW_LINE(0, 176, 319, 176);
    DRAW_LINE(0, 199, 319, 199);
    DRAW_LINE(0, 177, 0, 199);
    DRAW_LINE(319, 177, 319, 199);
    F_h00_34E0(&G_h01_593E);
    if (G_h01_5E56 + SEGMENTS_A_DAY <= G_h01_0A84) {
        G_h01_46E1++;
        G_h01_5E56 += SEGMENTS_A_DAY;
    }
    if (G_h01_46E1 < 10)
        F_h00_09C0(18, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
    else
        F_h00_09C0(14, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
    F_h00_34E0(&G_h01_5974);
    if (G_h01_5E58) {
        G_h01_59AA.x = (int)(segment / segments * 208.0 + 72.0);
        G_h01_59AA.y = 177;
        F_h00_34E0(&G_h01_59AA);
        G_h01_5C9E.x = (int)((float)G_h01_5E52 / segments * 208.0 + 72.0);
        G_h01_5C9E.y = 186;
        F_h00_34E0(&G_h01_5C9E);
    } else {
        G_h01_59AA.x = (int)(segment / segments * 208.0 + 72.0);
        G_h01_59AA.y = 182;
        F_h00_34E0(&G_h01_59AA);
    }
}
