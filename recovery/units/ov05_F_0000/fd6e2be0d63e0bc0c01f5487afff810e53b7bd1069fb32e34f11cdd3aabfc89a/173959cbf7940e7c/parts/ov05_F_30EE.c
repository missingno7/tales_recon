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
extern int F_h00_307C();
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
extern int G_h01_5E40;
extern struct Sprite G_h01_544E;
#define LOW_BYTE(value) ((char *)&value)[1]

/* A cloud turns the plane around and leaves it with another heading. */
F_h05_30EE()
{
    int i;
    int old_heading;
    int new_heading;
    int must_choose;

    old_heading = G_h01_5E40;
    new_heading = G_h01_5E40;
    must_choose = 1;
    F_h00_57D2(46);
    for (i = 0; i < 6 || must_choose; i++) {
        if (must_choose) {
            new_heading = F_h00_463E() & 15;
            if (new_heading != old_heading)
                must_choose = 0;
            if (i >= 6)
                i = 0;
        }
        G_h01_5E40 += 2;
        if (G_h01_5E40 > 15)
            G_h01_5E40 = 0;
        G_h01_544E.frame = LOW_BYTE(G_h01_5E40);
        F_h05_131C(&G_h01_544E);
        F_h00_307C();
    }
    if (new_heading == 4)
        new_heading = 5;
    G_h01_5E40 = new_heading;
}
