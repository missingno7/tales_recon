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
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_0FDE();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_307C();
extern int F_h00_330E();
extern int F_h00_34E0();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern struct Sprite G_h01_730E;
extern struct Sprite G_h01_72D8;
extern struct Sprite G_h01_741C;
extern struct Sprite G_h01_7452;
extern struct Sprite G_h01_74F4;
extern struct Sprite G_h01_752A;

/* The torch goes out; only the eyes of the party are left. */
void F_h10_3288()
{
    int i;

    for (i = 0; i < 4; i++) {
        DRAW_BACKGROUND();
        F_h10_2634(&G_h01_730E, 17, 0);
        F_h00_307C();
    }
    for (i = 0; i < 6; i++) {
        DRAW_BACKGROUND();
        F_h00_34E0(&G_h01_730E);
        if ((i & 1) && i < 4)
            G_h01_72D8.frame = 3;
        else if (i < 4)
            G_h01_72D8.frame = 4;
        else
            G_h01_72D8.frame = 4;
        F_h00_34E0(&G_h01_72D8);
        F_h00_34E0(&G_h01_74F4);
        F_h00_34E0(&G_h01_7452);
        F_h00_34E0(&G_h01_741C);
        F_h00_307C();
    }
    F_h00_0FDE(2);
    F_h00_4EC6();
    F_h00_4D04(7);
    F_h00_291E(27, &G_h01_752A);
    G_h01_752A.x = 98;
    G_h01_752A.y = 55;
    G_h01_752A.frame = 4;
    F_h00_34E0(&G_h01_752A);
    F_h00_307C();
    F_h00_86A8(50L);
    G_h01_752A.frame = 1;
    F_h00_34E0(&G_h01_752A);
    F_h00_307C();
    F_h00_86A8(5L);
    for (i = 0; i < 6; i++) {
        if (i == 4) {
            F_h00_57D2(75);
        } else {
            F_h00_8BC8(G_h01_46CA, 0L);
            G_h01_752A.frame = i;
            F_h00_34E0(&G_h01_752A);
            F_h00_307C();
            if (i == 1) {
                F_h00_86A8(5L);
            } else {
                if (i & 1)
                    F_h00_86A8(50L);
                else
                    F_h00_86A8(25L);
                if (i > 1 && i < 6) {
                    G_h01_752A.frame = 1;
                    F_h00_34E0(&G_h01_752A);
                    F_h00_307C();
                    F_h00_86A8(3L);
                }
            }
        }
    }
    G_h01_752A.frame = 0;
    F_h00_34E0(&G_h01_752A);
    F_h00_307C();
    F_h00_86A8(150L);
    F_h00_330E();
    F_h00_4EC6();
    FREE_SPRITE(G_h01_752A);
}
