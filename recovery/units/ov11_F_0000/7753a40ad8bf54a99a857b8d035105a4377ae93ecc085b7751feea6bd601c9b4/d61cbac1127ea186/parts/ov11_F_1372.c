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
#define BITTEN 45
extern int G_h01_8A3E;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94C2;
extern int G_h01_94C4;
extern int G_h01_94C6;
extern int G_h01_94C8;
extern struct Sprite *G_h01_94DA;
extern struct Sprite *G_h01_94CA;
extern struct Sprite *G_h01_94CE;

/* Draws the player and keeps where he was for the two passes until his place is restored. */
F_h11_1372()
{
    long unused;

    G_h01_94C2 = G_h01_94C6;
    G_h01_94C4 = G_h01_94C8;
    G_h01_94CE = G_h01_94CA;
    G_h01_94C6 = G_h01_94BE - (G_h01_94B0 ? 16 : 0);
    G_h01_94C8 = G_h01_94C0;
    G_h01_94CA = G_h01_94DA;
    G_h01_94DA->x = G_h01_94C6 - G_h01_8A3E;
    G_h01_94DA->y = G_h01_94C0 + 1;
    if (G_h01_94AE != BITTEN)
        F_h00_34E0(G_h01_94DA);
}
